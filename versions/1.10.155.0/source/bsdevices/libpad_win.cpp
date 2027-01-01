#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b32a20
// scePadClose
namespace f4m_141b32a30 {
extern "C" uint8_t DAT_145b5cdf0;
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int id);
extern "C" void libpadGiantUnlock();
extern "C" int libpadFreeHandle(int id);

extern "C" int scePadClose_f(int id)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(id) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    int result = libpadFreeHandle(id);
    if (result < 0) {
        result = 0x809200ff;
    }
    libpadGiantUnlock();
    return result;
}
}   // namespace f4m_141b32a30

// @f4 0x141b32a90
// scePadGetControllerInformation
namespace f4m_141b32aa0 {
// scePadGetControllerInformation // src: PDB 1.10.155
// DualShock4 support: fills a controller-information record for a pad handle.

extern const float DAT_142c4b7a8;   // 100.0f touch-pad pixel-density divisor
extern unsigned char DAT_145b5cdf0; // libpad initialized flag

// src: reasoned (fields from the PDB pseudocode, layout from the disassembly)
struct PadReport_141b32aa0 {
    unsigned char connected;      // +0x000
    unsigned char connectionType; // +0x001
    unsigned char pad02[0x12A];
    unsigned int touchResolutionScale; // +0x12c
    unsigned short touchResolutionX;   // +0x130
    unsigned short touchResolutionY;   // +0x132
    unsigned char touchPadInfo;        // +0x134
    unsigned char touchPadMode;        // +0x135
    unsigned char pad136[0x12];
    unsigned __int64 reportData; // +0x148
};

// ScePadControllerInformation // src: reasoned (PS4 libpad layout)
struct PadInfo_141b32aa0 {
    float touchPadPixelDensity;   // +0x00
    unsigned short touchResolutionX; // +0x04
    unsigned short touchResolutionY; // +0x06
    unsigned char touchPadInfo;      // +0x08
    unsigned char connectionType;    // +0x09
    unsigned char connectedCount;    // +0x0a
    unsigned char deviceClass;       // +0x0b
    unsigned char deviceClassData;   // +0x0c
    unsigned char pad0d[15];         // record is 28 bytes
};

extern "C" {
int libpadGiantLock();                                        // _libpadGiantLock
int libpadCheckValidHandle(unsigned int handle);                     // _libpadCheckValidHandle
int libpadGetReport(unsigned int handle, PadReport_141b32aa0** report, int block); // _libpadGetReport
void libpadGiantUnlock();                                       // _libpadGiantUnlock
}

// releases the libpad giant lock on scope exit // src: reasoned
struct GiantLock_141b32aa0 {
    ~GiantLock_141b32aa0() { libpadGiantUnlock(); }
};

// SCE_PAD_ERROR_* // src: reasoned
int scePadGetControllerInformation_f(unsigned int handle, PadInfo_141b32aa0* info)
{
    if (DAT_145b5cdf0 == 0)
        return (int)0x80920005; // not initialized
    if (info == 0)
        return (int)0x80920001; // invalid argument
    if (libpadGiantLock() != 0)
        return (int)0x809200ff; // already locked

    PadReport_141b32aa0* report;
    int ret;
    if (libpadCheckValidHandle(handle) < 0) {
        libpadGiantUnlock();
        return (int)0x80920003; // invalid handle
    }

    GiantLock_141b32aa0 lock;
    if (libpadGetReport(handle, &report, 0) == 0) {
        memset(info, 0, sizeof(PadInfo_141b32aa0));
        if (report->connected != 0 && report->reportData != 0) {
            info->touchPadPixelDensity = (float)report->touchResolutionScale / DAT_142c4b7a8;
            info->touchResolutionX = report->touchResolutionX;
            info->touchResolutionY = report->touchResolutionY;
            info->touchPadInfo = report->touchPadInfo;
            info->connectionType = report->touchPadMode;
            info->connectedCount = 0;
            info->deviceClass = report->connectionType;
            info->deviceClassData = 1;
            ret = 0;
            return ret;
        }
        info->deviceClassData = 0;
        info->deviceClass = report->connectionType;
        ret = 0;
        return ret;
    }
    ret = (int)0x80920003;
    return ret;
}
}   // namespace f4m_141b32aa0

// @f4 0x141b32be0
// scePadInit
namespace f4m_141b32bf0 {
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* block);
extern "C" __declspec(dllimport) uint32_t __stdcall timeGetDevCaps(void* caps, uint32_t size);

extern uint8_t DAT_145b5cdf0;
void registerMallocFunction(void* allocFunc);
void registerFreeFunction(void* freeFunc);
void setTimerResolution(uint32_t period);
bool initPadLibrary();

struct TimeCaps {
    uint32_t periodMin;
    uint32_t periodMax;
};

uint32_t scePadInit_f()
{
    if (!DAT_145b5cdf0) {
        if (&free == 0 || &malloc == 0)
            return 0x80920001;
        registerMallocFunction((void*)malloc);
        registerFreeFunction((void*)free);
        uint32_t period = 1;
        TimeCaps caps;
        if (timeGetDevCaps(&caps, period + 7) == 0 && caps.periodMin > period)
            period = caps.periodMin;
        setTimerResolution(period);
        if (!initPadLibrary())
            return 0x809200ff;
        DAT_145b5cdf0 = 1;
    }
    return 0;
}
}   // namespace f4m_141b32bf0

// @f4 0x141b32c80
// scePadInit2
namespace f4m_141b32c90 {
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetDevCaps(void* ptc, unsigned int cbtc);

struct TimeCaps { unsigned int wPeriodMin; unsigned int wPeriodMax; };

struct TimerObj { void* handle; void* data; };

extern bool DAT_145b5cdf0;
void registerMallocFunction(void*);
void registerFreeFunction(void*);
void setTimerResolution(unsigned int);
bool initPadLibrary();

int scePadInit2_f(TimerObj* obj)
{
    if (DAT_145b5cdf0)
        return 0;
    if (!obj || !obj->data || !obj->handle)
        return 0x80920001;
    registerMallocFunction(obj->handle);
    registerFreeFunction(obj->data);
    unsigned int period = 1;
    TimeCaps caps;
    if (timeGetDevCaps(&caps, 8) == 0 && caps.wPeriodMin > period)
        period = caps.wPeriodMin;
    setTimerResolution(period);
    if (!initPadLibrary())
        return 0x809200ff;
    DAT_145b5cdf0 = true;
    return 0;
}
}   // namespace f4m_141b32c90

// @f4 0x141b32d10
// scePadOpen
namespace f4m_141b32d20 {
extern "C" {

// Set once the record store this entry point reads from exists; calls that arrive before it
// are refused outright.
extern unsigned char DAT_145b5cdf0;

// Takes and hands back the lock that guards those records. Taking it only fails when the lock
// was never created.
long libpadGiantLock();
void libpadGiantUnlock();

// Reserves a record for one of the known ids and writes the handle it is given.
long libpadGetHandle(unsigned long record, long* handle);

// Locked request for one of the four known records. Both of the middle arguments have to be
// unused, and the fourth one is not looked at here.
long scePadOpen_f(unsigned long record, unsigned long a2, unsigned long a3, unsigned long a4)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005L;
    }
    if (a2 != 0) {
        return 0x80920001L;
    }
    if (a3 != 0) {
        return 0x80920001L;
    }
    if (record - 1 > 3) {
        return 0x80920001L;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ffL;
    }

    long handle;
    long code = libpadGetHandle(record, &handle);
    if (code < 0) {
        code = code == 0x80010001L ? 0x80920004L : 0x809200ffL;
    }
    else {
        code = handle;
    }
    libpadGiantUnlock();
    return code;
}

}
}   // namespace f4m_141b32d20

// @f4 0x141b32da0
// scePadRead
namespace f4m_141b32db0 {
class MotionDevice;
extern unsigned char DAT_145b5cdf0;
extern int libpadGiantLock();
extern void libpadGiantUnlock();
extern int libpadCheckValidHandle(int);
extern int libpadGetReport(int, MotionDevice **, unsigned char);
extern void libpadGetMotionFilter(int, unsigned *);
extern bool libpadGetInternalMode();
extern void FUN_141b329d0(void *);
extern void libpadResetAccl(unsigned char *);
extern void InitializeFieldsCAnd0And8(unsigned char *);
extern void InitializeFields0And8(unsigned char *);

struct MotionTouch {
    unsigned char id;
    unsigned char pad;
    unsigned short x, y;
};
struct MotionRecord {
    unsigned long long timestamp;
    unsigned char reserved8[4];
    unsigned buttons;
    unsigned char analog[6];
    unsigned char reserved16[3];
    unsigned char touchCount;
    MotionTouch touches[9];
    unsigned char reserved50[4];
    float angularVelocity[3];
    float acceleration[3];
    unsigned char reserved6c[4];
    float orientation[4];
    unsigned char reserved80[8];
};
class MotionDevice {
public:
    unsigned char active, slot;
    unsigned char reserved2[0x4a];
    unsigned char fullPrecision;
    unsigned char reserved4d[0x138 - 0x4d];
    struct Cursor {
        volatile int pending;
        int committed;
        int head;
        unsigned char reserved144[4];
        void *samples;
    } cursor;
    MotionRecord ring[64];
};
struct MotionSampleTouch {
    unsigned short x, y;
    unsigned char id;
    unsigned char pad[3];
};
struct MotionSample {
    unsigned buttons;
    unsigned char analog[6];
    unsigned char reserved0a[2];
    float orientation[4];
    float acceleration[3];
    float angularVelocity[3];
    unsigned char touchCount;
    unsigned char reserved35[7];
    MotionSampleTouch touches[2];
    unsigned char connected;
    unsigned char reserved4d[3];
    unsigned long long timestamp;
    unsigned char reserved58[0x10];
    unsigned char slot;
    unsigned char reserved69[0x78 - 0x69];
};

// Read the newest available samples in chronological order.
int scePadRead_f(int handle, MotionSample *out, int count) {
    int result = 0;
    int start = 0;
    if (!DAT_145b5cdf0)
        return 0x80920005;
    if (!out || count < 1 || count > 64)
        return 0x80920001;
    if (libpadGiantLock())
        return 0x809200ff;
    if (libpadCheckValidHandle(handle) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    MotionDevice *device;
    if (libpadGetReport(handle, &device, 1) == 0) {
        unsigned flags;
        libpadGetMotionFilter(handle, &flags);
        MotionDevice::Cursor *state = &device->cursor;
        int pending = state->pending;
        if (pending < count)
            count = pending;
        if (state->samples != 0) {
            if (count > 0)
                start = (state->head - count + 64) % 64;
            for (int i = 0; i < count; ++i) {
                int index = (i + start) % 64;
                out[i].buttons = libpadGetInternalMode() ? device->ring[index].buttons
                                                 : (device->ring[index].buttons & 0xfffefffe);
                out[i].analog[0] = device->ring[index].analog[0];
                out[i].analog[1] = device->ring[index].analog[1];
                out[i].analog[2] = device->ring[index].analog[2];
                out[i].analog[3] = device->ring[index].analog[3];
                out[i].analog[5] = device->ring[index].analog[5];
                out[i].analog[4] = device->ring[index].analog[4];
                if (device->fullPrecision == 1 && (flags & 8)) {
                    out[i].orientation[0] = device->ring[index].orientation[0];
                    out[i].orientation[1] = device->ring[index].orientation[1];
                    out[i].orientation[2] = device->ring[index].orientation[2];
                    out[i].orientation[3] = device->ring[index].orientation[3];
                    out[i].acceleration[0] = device->ring[index].acceleration[0];
                    out[i].acceleration[1] = device->ring[index].acceleration[1];
                    out[i].acceleration[2] = device->ring[index].acceleration[2];
                    out[i].angularVelocity[0] = device->ring[index].angularVelocity[0];
                    out[i].angularVelocity[1] = device->ring[index].angularVelocity[1];
                    out[i].angularVelocity[2] = device->ring[index].angularVelocity[2];
                } else {
                    InitializeFieldsCAnd0And8(reinterpret_cast<unsigned char *>(out[i].orientation));
                    libpadResetAccl(reinterpret_cast<unsigned char *>(out[i].acceleration));
                    InitializeFields0And8(reinterpret_cast<unsigned char *>(out[i].angularVelocity));
                }
                out[i].connected = 1;
                out[i].slot = device->slot;
                out[i].timestamp = device->ring[index].timestamp;
                out[i].touchCount = device->ring[index].touchCount > 2 ? 2 : device->ring[index].touchCount;
                const MotionTouch *touches = device->ring[index].touches;
                for (int k = 0; k < device->ring[index].touchCount; ++k) {
                    out[i].touches[k].x = touches[k].x;
                    out[i].touches[k].y = touches[k].y;
                    out[i].touches[k].id = touches[k].id;
                }
                ++result;
            }
            if (count > 0) {
                state->committed = state->head;
                state->pending = 0;
            } else {
                result = 0;
            }
            // Successful reads skip the fallback sample and share the final unlock.
            goto unlock;
        }
    }
    FUN_141b329d0(out);
    result = 1;
unlock:
    libpadGiantUnlock();
    return result;
}
}   // namespace f4m_141b32db0

// @f4 0x141b33120
// scePadReadState
namespace f4m_141b33130 {
extern unsigned char DAT_145b5cdf0;

// src: PDB 1.10.155
struct ScePadAnalogStick
{
  unsigned char x;
  unsigned char y;
};

struct ScePadAnalogButtons
{
  unsigned char l2;
  unsigned char r2;
  unsigned char padding[2];
};

struct SceFQuaternion
{
  float x;
  float y;
  float z;
  float w;
};

struct SceFVector3
{
  float x;
  float y;
  float z;
};

struct ScePadTouch
{
  unsigned __int16 x;
  unsigned __int16 y;
  unsigned char id;
  unsigned char reserve[3];
};

struct ScePadTouchData
{
  unsigned char touchNum;
  unsigned char reserve[7];
  ScePadTouch touch[2];
};

struct ScePadExtensionUnitData
{
  unsigned int extensionUnitId;
  unsigned char reserve[1];
  unsigned char dataLength;
  unsigned char data[10];
};

struct ScePadData
{
  unsigned int buttons;
  ScePadAnalogStick leftStick;
  ScePadAnalogStick rightStick;
  ScePadAnalogButtons analogButtons;
  SceFQuaternion orientation;
  SceFVector3 acceleration;
  SceFVector3 angularVelocity;
  ScePadTouchData touchData;
  bool connected;
  unsigned __int64 timestamp;
  ScePadExtensionUnitData extensionUnitData;
  unsigned __int8 connectedCount;
  unsigned char reserve[2];
  unsigned char deviceUniqueDataLen;
  unsigned char deviceUniqueData[12];
};

// src: reasoned - the state of one pad report decoded by the pad library
struct PadTouch
{
  unsigned char id;
  unsigned char reserve;
  unsigned __int16 x;
  unsigned __int16 y;
};

struct PadRawData
{
  unsigned __int64 timestamp;
  unsigned int unk08;
  int buttons;
  unsigned char leftX;
  unsigned char leftY;
  unsigned char rightX;
  unsigned char rightY;
  unsigned char brake;
  unsigned char throttle;
  unsigned char unk16;
  unsigned char unk17;
  unsigned char unk18;
  unsigned char touchNum;
  PadTouch touch[2];
  unsigned char reserve26[0x2e];
  SceFVector3 angularVelocity;
  SceFVector3 acceleration;
  unsigned int unk6c;
  SceFQuaternion orientation;
};

struct Device
{
  unsigned char unk00;
  unsigned char connectedCount;
  unsigned char reserve02[0x4a];
  unsigned char connected;
  unsigned char reserve4d[0xfb];
  PadRawData* padData;
};

void FUN_141b329d0(ScePadData* data);
int libpadCheckValidHandle(int handle);
int libpadGetReport(int handle, Device** device, char wait);
int libpadGiantLock();
void libpadGiantUnlock();
void libpadGetMotionFilter(int handle, unsigned int* filter);
void libpadResetAccl(SceFVector3* value);
void libpadResetAngvel(SceFVector3* value);
void libpadResetIdentity(SceFQuaternion* value);
char libpadGetInternalMode();

// src: PDB 1.10.155
int scePadReadState(int handle, ScePadData* data)
{
  unsigned int motionFilter;
  Device* device;

  if (!DAT_145b5cdf0)
    return 0x80920005;
  if (!data)
    return 0x80920001;
  if (libpadGiantLock() != 0)
    return 0x809200ff;
  if (libpadCheckValidHandle(handle) < 0)
  {
    libpadGiantUnlock();
    return 0x80920003;
  }
  FUN_141b329d0(data);
  if (libpadGetReport(handle, &device, 1) == 0)
  {
    libpadGetMotionFilter(handle, &motionFilter);
    if (device->padData)
    {
      if (libpadGetInternalMode())
        data->buttons = device->padData->buttons;
      else
        data->buttons = device->padData->buttons & 0xFFFEFFFE;
      data->leftStick.x = device->padData->leftX;
      data->leftStick.y = device->padData->leftY;
      data->rightStick.x = device->padData->rightX;
      data->rightStick.y = device->padData->rightY;
      data->analogButtons.r2 = device->padData->throttle;
      data->analogButtons.l2 = device->padData->brake;
      if (device->connected == 1 && (motionFilter & 8) != 0)
      {
        data->orientation = device->padData->orientation;
        data->acceleration.x = device->padData->acceleration.x;
        data->acceleration.y = device->padData->acceleration.y;
        data->acceleration.z = device->padData->acceleration.z;
        data->angularVelocity.x = device->padData->angularVelocity.x;
        data->angularVelocity.y = device->padData->angularVelocity.y;
        data->angularVelocity.z = device->padData->angularVelocity.z;
      }
      else
      {
        libpadResetIdentity(&data->orientation);
        libpadResetAccl(&data->acceleration);
        libpadResetAngvel(&data->angularVelocity);
      }
      data->connected = true;
      data->connectedCount = device->connectedCount;
      data->timestamp = device->padData->timestamp;
      PadRawData* raw = device->padData;

      data->touchData.touchNum = raw->touchNum > 2 ? 2 : raw->touchNum;

      for (int i = 0; i < raw->touchNum; i++)
      {
        data->touchData.touch[i].x = raw->touch[i].x;
        data->touchData.touch[i].y = raw->touch[i].y;
        data->touchData.touch[i].id = raw->touch[i].id;
      }
    }
  }
  libpadGiantUnlock();
  return 0;
}
}   // namespace f4m_141b33130

// @f4 0x141b33370
// scePadResetLightBar
namespace f4m_141b33380 {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int id);
extern "C" int libpadResetLightBar(int id);
extern "C" void libpadGiantUnlock();
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int scePadResetLightBar_f(int id)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(id) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    int result = libpadResetLightBar(id);
    if (result < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return result;
}
}   // namespace f4m_141b33380

// @f4 0x141b333e0
// scePadResetOrientation
namespace f4m_141b333f0 {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int id);
extern "C" void libpadGiantUnlock();
extern "C" int libpadGetReport(int id, void** out, bool flag);
extern "C" void libpadResetIdentity(uint8_t* p);
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int scePadResetOrientation_f(int id)
{
    void* out = nullptr;
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(id) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    if (libpadGetReport(id, &out, true) == 0) {
        libpadResetIdentity(reinterpret_cast<uint8_t*>(out) + 0x118);
    }
    libpadGiantUnlock();
    return 0;
}
}   // namespace f4m_141b333f0

// @f4 0x141b33470
// scePadSetAngularVelocityDeadbandState
namespace f4m_141b33480 {
extern "C" char DAT_145b5cdf0;
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int id);
extern "C" void libpadGiantUnlock();
extern "C" int libpadGetMotionFilter(int id, int* out);
extern "C" int libpadSetMotionFilter(int id, int flags);

extern "C" int scePadSetAngularVelocityDeadbandState_f(int id, uint8_t enable)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(id) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    int flags;
    if (libpadGetMotionFilter(id, &flags) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    if (enable != 0) {
        flags |= 2;
    } else {
        flags &= 0xfffffffd;
    }
    if (libpadSetMotionFilter(id, flags) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return 0;
}
}   // namespace f4m_141b33480

// @f4 0x141b33520
// scePadSetLightBar
namespace f4m_141b33530 {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int a);
extern "C" int libpadSetLightBar2(int a, void* b);
extern "C" void libpadGiantUnlock();
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int scePadSetLightBar_f(int a, uint8_t* b)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (b == nullptr) {
        return 0x80920001;
    }
    if (b[0] < 0xd && b[1] < 0xd && b[2] < 0xd) {
        return 0x80920006;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(a) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    int r = libpadSetLightBar2(a, b);
    if (r < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return r;
}
}   // namespace f4m_141b33530

// @f4 0x141b335e0
// scePadSetMotionSensorState
namespace f4m_141b335f0 {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(uint32_t id);
extern "C" int libpadGetMotionFilter(uint32_t id, uint32_t* out);
extern "C" int libpadSetUpdateCounter(uint32_t id, uint32_t value);
extern "C" int libpadSetMotionFilter(uint32_t id, uint32_t value);
extern "C" void libpadGiantUnlock();
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int scePadSetMotionSensorState_f(uint32_t id, uint8_t enable)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(id) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    uint32_t value;
    if (libpadGetMotionFilter(id, &value) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    if (enable != 0) {
        value |= 8;
    } else {
        value &= 0xfffffff7U;
        libpadSetUpdateCounter(id, 9);
    }
    if (libpadSetMotionFilter(id, value) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return 0;
}
}   // namespace f4m_141b335f0

// @f4 0x141b336a0
// scePadSetTiltCorrectionState
namespace f4m_141b336b0 {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(uint32_t id);
extern "C" int libpadGiantUnlock();
extern "C" int libpadGetMotionFilter(uint32_t id, uint32_t* out);
extern "C" int libpadSetMotionFilter(uint32_t id, uint32_t value);
extern "C" uint8_t DAT_145b5cdf0;

extern "C" int scePadSetTiltCorrectionState_f(uint32_t id, uint8_t flag)
{
    if (DAT_145b5cdf0 == 0) {
        return 0x80920005;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(id) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    uint32_t value;
    if (libpadGetMotionFilter(id, &value) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    if (flag != 0) {
        value |= 4;
    } else {
        value &= 0xfffffffb;
    }
    if (libpadSetMotionFilter(id, value) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return 0;
}
}   // namespace f4m_141b336b0

// @f4 0x141b33750
// scePadSetVibration
namespace f4m_141b33760 {
struct Vibration
{
    uint8_t largeMotor;
    uint8_t smallMotor;
};

extern bool DAT_145b5cdf0;
int32_t libpadGiantLock();
void libpadGiantUnlock();
int32_t libpadCheckValidHandle(int32_t controller);
int32_t libpadRumbleStartDualShockEffect2(int32_t controller, uint8_t smallMotor, uint8_t largeMotor);

int32_t scePadSetVibration_f(int32_t controller, const Vibration* vibration)
{
    const int32_t notInitialized = static_cast<int32_t>(0x80920005u);
    const int32_t invalidArgument = static_cast<int32_t>(0x80920001u);
    const int32_t invalidController = static_cast<int32_t>(0x80920003u);
    const int32_t operationFailed = static_cast<int32_t>(0x809200ffu);

    if (!DAT_145b5cdf0)
    {
        return notInitialized;
    }
    if (!vibration)
    {
        return invalidArgument;
    }
    if (libpadGiantLock() != 0)
    {
        return operationFailed;
    }
    if (libpadCheckValidHandle(controller) < 0)
    {
        libpadGiantUnlock();
        return invalidController;
    }
    const int32_t result = libpadRumbleStartDualShockEffect2(controller, vibration->smallMotor, vibration->largeMotor);
    if (result < 0)
    {
        libpadGiantUnlock();
        return operationFailed;
    }
    libpadGiantUnlock();
    return result;
}
}   // namespace f4m_141b33760

// @f4 0x141b33800
// scePadTerminate
namespace f4m_141b33810 {
extern unsigned char DAT_145b5cdf0;
void termPadLibrary();

void scePadTerminate_f()
{
    if (DAT_145b5cdf0 != 0)
    {
        termPadLibrary();
        DAT_145b5cdf0 = 0;
    }
}
}   // namespace f4m_141b33810
