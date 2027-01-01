#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x141b359c0
// ?_libpadGetMotionFilter@@YAHHPEAI@Z
namespace f4m_141b359d0 {
uint64_t getDeviceByHandle(uint64_t, uint32_t);

uint32_t libpadGetMotionFilter(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = getDeviceByHandle(arg1, 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x48);
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        return 0;
    }
    return 0x8001002du;
}
}   // namespace f4m_141b359d0

// @f4 0x141b359f0
// ?_libpadResetAccl@@YAXPEAUSceFVector3@@@Z
namespace f4m_141b35a00 {
// Reasoned: resets an id, a scale of 1.0 and a count.
struct FUN_141b35a00_Object
{
    void libpadResetAccl();

    uint32_t id;    // 0x00
    float    scale; // 0x04
    uint32_t count; // 0x08
};

void FUN_141b35a00_Object::libpadResetAccl()
{
    scale = 1.0f;
    count = 0;
    id = 0;
}
}   // namespace f4m_141b35a00

// @f4 0x141b35a00
// ?_libpadResetAngvel@@YAXPEAUSceFVector3@@@Z
namespace f4m_141b35a10 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
}
}   // namespace f4m_141b35a10

// @f4 0x141b35a10
// ?_libpadResetIdentity@@YAXPEAUSceFQuaternion@@@Z
namespace f4m_141b35a20 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsCAnd0And8(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 12) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
}
}   // namespace f4m_141b35a20

// @f4 0x141b35a20
// ?_libpadSetMotionFilter@@YAHHI@Z
namespace f4m_141b35a30 {
// One record of the engine's fixed-size record table.  src: reasoned name
struct Record {
    uint8_t pad00[0x48];
    int32_t field48; // +0x48
};

// Finds the record with the requested id.  src: reasoned name
extern "C" Record* getDeviceByHandle(uint32_t id, uint8_t onlyUsed);

// Stores a value in the record with the given id and reports whether the
// record exists.  src: reasoned name
int32_t SetRecordValue(uint32_t id, int32_t value)
{
    Record* record = getDeviceByHandle(id, 0);
    if (record != NULL) {
        record->field48 = value;
        return 0;
    }

    return (int32_t)0x8001002d;
}
}   // namespace f4m_141b35a30

// @f4 0x141b35a50
// ?_libpadSetUpdateCounter@@YAHHI@Z
namespace f4m_141b35a60 {
struct Result0;

struct Result0
{
	char pad00[0x128];
	unsigned int u128;
};

Result0* getDeviceByHandle(unsigned __int64, unsigned int);

unsigned int libpadSetUpdateCounter(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	Result0* r0 = getDeviceByHandle(auiArg0, 0);
	Result0* v0 = r0;
	if (v0)
	{
	v0->u128 = (unsigned int)auiArg1;
	return 0;
	}
	return 0x8001002d;
}
}   // namespace f4m_141b35a60

// @f4 0x141b35c20
// ?_libpadUpdateMotionCalibData@@YAHPEAUDevice@@AEAUMotionCalibRawData@@@Z
namespace f4m_141b35c30 {
struct MotionCalibrationReport {
    short gyroBias[3];
    short gyroLimits[3][2];
    short referenceSpeed[2];
    short accelLimits[3][2];
};
struct MotionDevice {
    unsigned char deviceHeader[16];
    int version;
    unsigned char deviceInfo[0x38];
    bool calibrated;
    float gyroBias[3], gyroScale[3], accelBias[3], accelScale[3];
    float motionParameter;
};

// src: reasoned from the gyro and accelerometer calibration ranges
int ApplyMotionCalibration(MotionDevice &device, MotionCalibrationReport &report) {
    const int version = device.version;
    float biasX = report.gyroBias[0];
    float biasY = report.gyroBias[1];
    float biasZ = report.gyroBias[2];
    float gyroPlusX = report.gyroLimits[0][0];
    float gyroMinusX = report.gyroLimits[0][1];
    float gyroPlusY = report.gyroLimits[1][0];
    float gyroMinusY = report.gyroLimits[1][1];
    float gyroPlusZ = report.gyroLimits[2][0];
    float gyroMinusZ = report.gyroLimits[2][1];

    float positiveSpeed, negativeSpeed;
    if (version == 17) {
        report.referenceSpeed[0] = 540;
        report.referenceSpeed[1] = 540;
        positiveSpeed = 540.0f;
        negativeSpeed = 540.0f;
    } else {
        positiveSpeed = report.referenceSpeed[0];
        negativeSpeed = report.referenceSpeed[1];
    }

    float accelPlusX = report.accelLimits[0][0];
    float accelMinusX = report.accelLimits[0][1];
    float accelPlusY = report.accelLimits[1][0];
    float accelMinusY = report.accelLimits[1][1];
    float accelPlusZ = report.accelLimits[2][0];
    float accelMinusZ = report.accelLimits[2][1];

    float gyroRangeX = fabsf(gyroPlusX - biasX) + fabsf(gyroMinusX - biasX);
    float gyroRangeY = fabsf(gyroPlusY - biasY) + fabsf(gyroMinusY - biasY);
    float gyroRangeZ = fabsf(gyroPlusZ - biasZ) + fabsf(gyroMinusZ - biasZ);
    if (0.0f == gyroRangeX || 0.0f == gyroRangeY || 0.0f == gyroRangeZ)
        return static_cast<int>(0x80010002u);

    const float radiansPerDegree = 0.01745329252f;
    float speed = (positiveSpeed + negativeSpeed) * 0.5f * radiansPerDegree;
    device.gyroBias[0] = biasX;
    device.gyroBias[1] = biasY;
    device.gyroBias[2] = biasZ;
    device.gyroScale[0] = speed / (gyroRangeX * 0.5f);
    device.gyroScale[1] = speed / (gyroRangeY * 0.5f);
    device.gyroScale[2] = speed / (gyroRangeZ * 0.5f);

    float accelRangeX = fabsf(accelPlusX) + fabsf(accelMinusX);
    device.accelBias[0] = accelPlusX - accelRangeX * 0.5f;
    float accelRangeY = fabsf(accelPlusY) + fabsf(accelMinusY);
    device.accelBias[1] = accelPlusY - accelRangeY * 0.5f;
    float accelRangeZ = fabsf(accelPlusZ) + fabsf(accelMinusZ);
    device.accelBias[2] = accelPlusZ - accelRangeZ * 0.5f;
    device.accelScale[0] = 2.0f / accelRangeX;
    device.accelScale[1] = 2.0f / accelRangeY;
    device.accelScale[2] = 2.0f / accelRangeZ;
    if (version > 18)
        device.motionParameter = 5.33f;
    else
        device.motionParameter = 7.1f;
    device.calibrated = true;
    return 0;
}
}   // namespace f4m_141b35c30
