#ifndef  __DRIVERS_SERVO_H__
#define  __DRIVERS_SERVO_H__

#include "devices/tof/vl53l4cx.h"
#include "devices/servo/servo.h"

static VL53LX_Dev_t              vl53_dev;        // static/global, the struct is large
static VL53LX_MultiRangingData_t ranging;

static Servo_t  tof_servo;

static void servo_tof_main(void) {
    // Initialize devices
    TOF_Init(&vl53_dev, 0x29);
    Servo_Init(&tof_servo, CCU41, CCU41_CC41, 44999, 1100, 5400);

    Servo_SetAngle(&tof_servo, 1350);

    int mm;
    bool down = false;
    uint16_t CR_val = 1350;
    int i = 0;
    int min_distance = 6000; // Max rated distance of TOF
    int min_angle = 0;
    while (1) {
        // Test to make sure code is executing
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
            printf("Error: %d\n", e);
            printf("SDA=%d SCL=%d\n", XMC_GPIO_GetInput(XMC_GPIO_PORT0, 5), XMC_GPIO_GetInput(XMC_GPIO_PORT0, 11));
            TOF_Reset(&vl53_dev); // Reset the ToF because otherwise it keeps outputting stale data
        }
        for (int i = 0; i < ranging.NumberOfObjectsFound; i++) {
            // printf("no error\n");
            if (ranging.RangeData[i].RangeStatus == 0) {   // 0 = valid
                mm = ranging.RangeData[i].RangeMilliMeter;
                // printf("obj %d: %d mm\n", i, mm);
                if (mm < min_distance) {
                    min_distance = mm;
                    min_angle = Servo_GetAngle(&tof_servo);
                }
            }
        }

        XMC_Delay(100);
        Servo_SetAngle(&tof_servo, CR_val);
        // printf("Servo angle: %d\n", Servo_GetAngle(&tof_servo));

        if (down) {
            // CR_val = 5400 - 225*i;
            CR_val = 180 - 10*i;
        }
        else {
            // CR_val = 1350 + 225*i;
            CR_val = 10*i;
        }
        i = (i + 1);

        if (i == 18) {
            down = !down;
            i = 0;

            // Quick and dirty, will fix later
            if (down) { // every other pass
                if (min_distance != 6000) {
                    printf("Closest target is %dmm away at angle %d degrees\n", min_distance, min_angle);
                }
                else {
                    printf("No target detected\n");
                }
                min_distance = 6000;
            }
        }
    }
}

#endif //__DRIVERS_SERVO_H__