/*
 * scheduler.c
 *
 *  Created on: Oct 30, 2025
 *      Author: DuongDepTrai
 */
#include "scheduler.h"

// Mảng toàn cục chứa tất cả các tác vụ
sTask SCH_tasks_G[SCH_MAX_TASKS];

/**
 * @brief Khởi tạo bộ lập lịch (dọn dẹp mảng tác vụ)
 */
void SCH_Init(void) {
    unsigned char i;
    for (i = 0; i < SCH_MAX_TASKS; i++) {
        // Xóa tất cả tác vụ hiện có
        SCH_Delete_Task(i);

    }
}

/**
 * @brief Xóa một tác vụ khỏi bộ lập lịch
 * @param taskID: Vị trí (index) của tác vụ trong mảng
 * @return 1 nếu thành công, 0 nếu thất bại
 */
uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID < SCH_MAX_TASKS) {
        // Gán pTask = 0 (NULL) để đánh dấu slot này là trống
        SCH_tasks_G[taskID].pTask = 0x0000;
        SCH_tasks_G[taskID].Delay = 0;
        SCH_tasks_G[taskID].Period = 0;
        SCH_tasks_G[taskID].RunMe = 0;
        return 1; // Thành công
    }
    return 0; // Lỗi (taskID không hợp lệ)
}

/**
 * @brief Thêm một tác vụ mới vào bộ lập lịch
 * @param pFunction: Con trỏ đến hàm của tác vụ
 * @param DELAY: Số tick cần trễ trước khi chạy lần đầu
 * @param PERIOD: Chu kỳ lặp lại (0 = chạy 1 lần)
 * @return Index của tác vụ trong mảng (hoặc mã lỗi nếu đầy)
 */
uint32_t SCH_Add_Task(void (* pFunction)(), uint32_t DELAY, uint32_t PERIOD) {
    unsigned char Index = 0;

    // 1. Tìm một slot trống
    while ((SCH_tasks_G[Index].pTask != 0) && (Index < SCH_MAX_TASKS)) {
        Index++;
    }

    // 2. Nếu mảng đã đầy, trả về lỗi
    if (Index == SCH_MAX_TASKS) {
        // Đặt mã lỗi (nếu có dùng hệ thống lỗi)
        // Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return SCH_MAX_TASKS; // Trả về mã lỗi
    }

    // 3. Nếu tìm thấy slot trống, gán thông tin tác vụ
    SCH_tasks_G[Index].pTask = pFunction;
    SCH_tasks_G[Index].Delay = DELAY;
    SCH_tasks_G[Index].Period = PERIOD;
    SCH_tasks_G[Index].RunMe = 0;

    // 4. Trả về vị trí của tác vụ
    return Index;
}


/**
 * @brief Hàm cập nhật bộ đếm, được gọi bởi ISR Timer
 */
void SCH_Update(void) {
    unsigned char Index;

    // Duyệt qua tất cả các tác vụ
    for (Index = 0; Index < SCH_MAX_TASKS; Index++) {
        // Kiểm tra xem có tác vụ ở slot này không
        if (SCH_tasks_G[Index].pTask) {
            // Kiểm tra xem có phải chờ không
            if (SCH_tasks_G[Index].Delay == 0) {
                // Đã đến lúc chạy!
                // Tăng cờ RunMe
                SCH_tasks_G[Index].RunMe += 1;

                // Nếu là tác vụ định kỳ, đặt lại delay
                if (SCH_tasks_G[Index].Period) {
                    SCH_tasks_G[Index].Delay = SCH_tasks_G[Index].Period;
                }
            } else {
                // Chưa đến lúc, giảm delay đi 1 tick
                SCH_tasks_G[Index].Delay -= 1;
            }
        }
    }
}


/**
 * @brief Hàm điều phối tác vụ, gọi trong vòng lặp while(1)
 */
void SCH_Dispatch_Tasks(void) {
    unsigned char Index;

    // Duyệt qua tất cả các tác vụ
    for (Index = 0; Index < SCH_MAX_TASKS; Index++) {
        // Kiểm tra cờ RunMe
        if (SCH_tasks_G[Index].RunMe > 0) {
            // Đã đến lúc chạy tác vụ này
            (*SCH_tasks_G[Index].pTask)();
            // Chạy xong, giảm cờ RunMe
            SCH_tasks_G[Index].RunMe -= 1;

            // Nếu đây là tác vụ 1 lần (Period = 0), xóa nó
            if (SCH_tasks_G[Index].Period == 0) {
                SCH_Delete_Task(Index);
            }
        }
    }
}


