#ifndef  __DRIVERS_SERVO_H__
#define  __DRIVERS_SERVO_H__

#include "utility/log.h"
#include "devices/tof/vl53l4cx.h"
#include "devices/servo/servo.h"
#include "devices/robot_arm/robot_arm.h"

static VL53LX_Dev_t              vl53_dev;        // static/global, the struct is large
static VL53LX_MultiRangingData_t ranging;

static Servo_t  tof_servo;

void servo_tof_main(void) {
    TOF_Init(&vl53_dev, 0x29);
    Servo_Init(&tof_servo, CCU42, CCU42_CC42, 44999, 1100, 5400);

    Servo_SetAngle(&tof_servo, 90);

    Robot_arm robot_arm;
    Robot_arm_init(&robot_arm);

    int mm;
    bool down = false;
    uint16_t CR_val = 90;
    int i = 0;
    int min_distance = 6000; // Max rated distance of TOF
    int min_angle = 0;
    while (1) {
        uint32_t input = XMC_GPIO_GetInput(CYBSP_USER_BTN_PORT, CYBSP_USER_BTN_PIN);
        if (input == 0) {
            XMC_GPIO_SetOutputHigh(CYBSP_USER_LED2_PORT, CYBSP_USER_LED2_PIN);
            TOF_Reset(&vl53_dev);
        }
        else {
            XMC_GPIO_SetOutputLow(CYBSP_USER_LED2_PORT, CYBSP_USER_LED2_PIN);
        }

        VL53LX_Error e = TOF_TakeMeasurement(&vl53_dev, &ranging);
        if (e != VL53LX_ERROR_NONE) {
            LOG_ERROR("Error: %d\n", e);
            LOG_DEBUG("SDA=%lu SCL=%lu\n",
                (unsigned long)XMC_GPIO_GetInput(XMC_GPIO_PORT0, 5),
                (unsigned long)XMC_GPIO_GetInput(XMC_GPIO_PORT0, 11));
            TOF_Reset(&vl53_dev); // Reset the ToF because otherwise it keeps outputting stale data
        }
        for (int i = 0; i < ranging.NumberOfObjectsFound; i++) {
            // LOG_DEBUG("no error\n");
            if (ranging.RangeData[i].RangeStatus == 0) {   // 0 = valid
                mm = ranging.RangeData[i].RangeMilliMeter;
                // LOG_DEBUG("obj %d: %d mm\n", i, mm);
                if (mm < min_distance) {
                    min_distance = mm;
                    min_angle = Servo_GetAngle(&tof_servo);
                }
            }
        }

        XMC_Delay(100);
        Servo_SetAngle(&tof_servo, CR_val);
        LOG_DEBUG("Servo angle: %d\n", Servo_GetAngle(&tof_servo));
        if (down) {
            CR_val = 135 - 10 * i;
        } else {
            CR_val = 45 + 10 * i;
        }
        i++;
        if (i == 10) {
            down = !down;
            i = 0;
            if (down) {
                if (min_distance != 6000) {
                    LOG_DEBUG("Closest target is %dmm away at angle %d degrees\n", min_distance, min_angle);
                    int16_t pan_target = 2 * (min_angle - 90);
                    Robot_arm_pan_set_position(&robot_arm.tp, pan_target);
                } else {
                    LOG_DEBUG("No target detected\n");
                }
                min_distance = 6000;
            }
        }
        Robot_arm_tick(&robot_arm);
        XMC_Delay(50);
    }
}

#endif //__DRIVERS_SERVO_H__
