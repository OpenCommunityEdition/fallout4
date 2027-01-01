#include "f4_common.h"
#include <string.h>


// 1.10.163: 0x141b34b50
namespace f4m_141b34b50 {
struct MotionCalibrationReport {
    short gyroBias[3];
    short gyroLimits[3][2];
    short referenceSpeed[2];
    short accelLimits[3][2];
};
struct MotionDeviceInfo {
    unsigned char identification[0x22];
    unsigned short firmware;
    unsigned char capabilities[0x0c];
};
struct Indicator { unsigned char red, green, blue, reserved; };
struct MotionDevice {
    unsigned char active, generation;
    int moveHandle, padHandle, userIndex, version;
    MotionDeviceInfo info;
    int connection, portInfo;
    unsigned char calibration[0x38];
    unsigned char tracker[0x94];
    unsigned char filter[0x10];
    int samples, mode, timing;
    unsigned char inputChannel, outputChannel;
    unsigned char transferState[0x227a];
    Indicator indicator;
    int reserved;
};
extern MotionDevice DAT_145b5ce00[4];
extern int FUN_141b357e0();
extern void FUN_141b35810();
extern void FUN_141b351c0(MotionDevice*);
extern void InitializeFieldsCAnd0And8(unsigned char*);
extern int ApplyMotionCalibration(MotionDevice&, MotionCalibrationReport&);
extern void FUN_141b3d300(unsigned char*);
extern void FUN_141b3d360(unsigned char*, short*);

// src: device table registration and motion calibration
int FUN_141b34b50(int padHandle, int version, const char*, const MotionDeviceInfo* info,
                  int connection, MotionCalibrationReport* report, unsigned char calibrate)
{
    if (FUN_141b357e0())
        return 0x80010001;
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = DAT_145b5ce00[index];
        if (device.active == 1 && device.padHandle == padHandle) {
            device.version = version;
            device.connection = connection;
            FUN_141b351c0(&device);
            FUN_141b35810();
            return 0;
        }
    }
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = DAT_145b5ce00[index];
        if (!device.active) {
            Indicator indicator = device.indicator;
            unsigned char generation = device.generation;
            int portInfo = device.portInfo;
            int moveHandle = device.moveHandle;
            int userIndex = device.userIndex;
            memset(&device, 0, sizeof(device));
            device.padHandle = padHandle;
            device.version = version;
            memcpy_s(&device.info, sizeof(device.info), info, sizeof(*info));
            device.connection = connection;
            if (calibrate == 1) {
                InitializeFieldsCAnd0And8(device.filter);
                device.samples = 0;
                ApplyMotionCalibration(device, *report);
                FUN_141b3d300(device.tracker);
                short calibration[8] = {};
                calibration[0] = report->gyroBias[0];
                calibration[1] = report->gyroBias[1];
                calibration[2] = report->gyroBias[2];
                calibration[3] = report->gyroLimits[0][0];
                calibration[4] = report->gyroLimits[1][0];
                calibration[5] = report->gyroLimits[2][0];
                calibration[6] = report->referenceSpeed[0];
                calibration[7] = report->referenceSpeed[1];
                FUN_141b3d360(device.tracker, calibration);
            }
            if (device.info.firmware >= 0x2250) {
                device.mode = 0x1186;
                device.timing = 0x3ae0780;
            } else {
                device.mode = 0x107c;
                device.timing = 0x2f20780;
            }
            device.inputChannel = 13;
            device.outputChannel = 13;
            device.indicator = indicator;
            device.portInfo = portInfo;
            device.userIndex = userIndex;
            device.generation = generation + 1;
            device.moveHandle = moveHandle;
            device.active = 1;
            FUN_141b351c0(&device);
            FUN_141b35810();
            return 0;
        }
    }
    FUN_141b35810();
    return 0x8001002d;
}
}   // namespace f4m_141b34b50
