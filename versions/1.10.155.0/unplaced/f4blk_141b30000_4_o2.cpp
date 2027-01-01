#include "f4_common.h"
#include <string.h>
#include <type_traits>


// 1.10.163: 0x141b346a0
namespace f4m_141b346a0 {
struct Object_141b346a0 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
};

struct Context_141b346a0 {
    uint64_t unk00;                   
    uint32_t unk08;                   
    uint8_t unk0C[0x2384];            
    Object_141b346a0* pending;        
    Object_141b346a0* nextBuffer;     
};

int FUN_141b357e0(void* context, void* param, uint32_t index);
Context_141b346a0* FUN_141b35480(uint32_t index);
int FUN_141b35810();

typedef int (*Handler_141b346a0)(void*, void*, uint32_t);
void FUN_141b384c0(uint32_t owner, Object_141b346a0* buffer, uint32_t size, Handler_141b346a0 handler);

extern uint8_t DAT_141b346a0;

int FUN_141b346a0(void* context, void* param, uint32_t index)
{
    int status = FUN_141b357e0(context, param, index);
    if (status != 0)
        return status;

    Context_141b346a0* obj = FUN_141b35480(index);
    if (obj != 0)
    {
        Object_141b346a0* buffer = obj->pending;
        if (buffer != 0)
            memset(buffer, 0, sizeof(Object_141b346a0));

        Object_141b346a0* next = obj->nextBuffer;
        if (next != 0)
        {
            obj->pending = next;
            obj->nextBuffer = 0;
        }
        else
        {
            obj->pending = 0;
        }

        Object_141b346a0* remaining = obj->pending;
        if (remaining != 0)
            FUN_141b384c0(obj->unk08, remaining, 0x20, reinterpret_cast<Handler_141b346a0>(&DAT_141b346a0));
    }

    return FUN_141b35810();
}
}   // namespace f4m_141b346a0

// 1.10.163: 0x141b34740
namespace f4m_141b34740 {
// src: reasoned; reads a little-endian 16-bit value. Name unknown.
unsigned int FUN_141b34740(const unsigned char* bytes)
{
    return (bytes[1] << 8) | bytes[0];
}
}   // namespace f4m_141b34740

// 1.10.163: 0x141b34750
namespace f4m_141b34750 {
// src: reasoned; reads a little-endian 32-bit value. Name unknown.
unsigned int FUN_141b34750(const unsigned char* bytes)
{
    return (((((bytes[3] << 8) | bytes[2]) << 8) | bytes[1]) << 8) | bytes[0];
}
}   // namespace f4m_141b34750

// 1.10.163: 0x141b34770
namespace f4m_141b34770 {
struct PadDevice
{
    uint8_t m00;
    uint8_t pad01[7];
    int32_t m08;
    uint8_t pad0c[0x138 - 0xc];
    int32_t m138;
    int32_t m13c;
    int32_t m140;
    uint8_t pad144[4];
    void* m148;
};

extern unsigned char DAT_145b65ce0[];
extern unsigned char DAT_145b5ce00[];

int FUN_141b357e0(void);
void FUN_141b35810(void);
void FUN_141b35a90(void*, void*, void*);

extern "C" void* memset(void*, int, size_t);

void FUN_141b34770(int a1, uint64_t* a2)
{
    if (FUN_141b357e0() != 0)
        return;

    PadDevice* pc4 = (PadDevice*)DAT_145b5ce00;
    PadDevice* end = (PadDevice*)DAT_145b65ce0;

    do
    {
        if (pc4->m00 != 0 && pc4->m08 == a1)
        {
            char* _Dst = (char*)pc4 + (int64_t)pc4->m140 * 0x88 + 0x150;
            memset(_Dst, 0, 0x88);

            uint64_t tmp_val = *a2;
            int r9d = 0;
            *(uint64_t*)_Dst = tmp_val;
            *(uint32_t*)(_Dst + 0xc) = *(uint32_t*)((int64_t)a2 + 0xc);
            _Dst[0x10] = *(char*)(a2 + 2);
            _Dst[0x11] = *(char*)((int64_t)a2 + 0x11);
            _Dst[0x12] = *(char*)((int64_t)a2 + 0x12);
            _Dst[0x13] = *(char*)((int64_t)a2 + 0x13);
            _Dst[0x14] = *(char*)((int64_t)a2 + 0x14);
            _Dst[0x15] = *(char*)((int64_t)a2 + 0x15);
            _Dst[0x16] = *(char*)(a2 + 1);
            _Dst[0x80] = *(int8_t*)((int64_t)a2 + 9);
            _Dst[0x17] = *(char*)((int64_t)a2 + 0x26);

            signed char val27 = *(signed char*)((int64_t)a2 + 0x27);
            if (val27 >= 0)
            {
                r9d = 1;
                _Dst[0x1a] = val27 & 0x7f;
                *(uint16_t*)(_Dst + 0x1c) = *(uint16_t*)((int64_t)a2 + 0x2a);
                *(uint16_t*)(_Dst + 0x1e) = *(uint16_t*)((int64_t)a2 + 0x2c);
            }

            unsigned char val5 = *(unsigned char*)(a2 + 5);
            if ((signed char)val5 >= 0)
            {
                int u3 = r9d;
                int64_t l1 = (int64_t)u3 * 6;
                (&_Dst[l1 + 0x1a])[0] = val5 & 0x7f;
                r9d++;
                *(uint16_t*)(_Dst + l1 + 0x1c) = *(uint16_t*)((int64_t)a2 + 0x2e);
                *(uint16_t*)(_Dst + (int64_t)u3 * 6 + 0x1e) = *(uint16_t*)(a2 + 6);
            }

            _Dst[0x18] = 0;
            _Dst[0x19] = (char)r9d;
            FUN_141b35a90(pc4, _Dst, a2);

            if ((&pc4->m138)[0] < 0x40)
            {
                pc4->m140 = (pc4->m140 + 1) % 0x40;
                (&pc4->m138)[0]++;
            }
            else
            {
                pc4->m140 = (pc4->m140 + 1) % 0x40;
                pc4->m13c = pc4->m140;
            }
            pc4->m148 = _Dst;
            break;
        }
        pc4 = (PadDevice*)((char*)pc4 + 0x23b8);
    } while ((int64_t)pc4 < (int64_t)end);

    FUN_141b35810();
}
}   // namespace f4m_141b34770

// 1.10.163: 0x141b34910
namespace f4m_141b34910 {
// The motion-device table record, as in the submitted sibling 0x141b34b50 (same table, 4 records of 0x23b8 bytes).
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
extern unsigned char DAT_145b65ce0;   // handle generation counter (the byte after the table)
extern void FUN_141b35680(MotionDevice*);
extern void FUN_141b351c0(MotionDevice*);

// src: device table, from the submitted sibling 0x141b34b50 (no PDB name)
int FUN_141b34910(int userIndex, int* pHandle)
{
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = DAT_145b5ce00[index];
        if (device.padHandle && !device.moveHandle) {
            if (++DAT_145b65ce0 == 0)
                DAT_145b65ce0 = 1;
            device.moveHandle = *pHandle = (DAT_145b65ce0 << 8) + userIndex;
            device.userIndex = userIndex;
            device.portInfo = 9;
            FUN_141b35680(&device);
            FUN_141b351c0(&device);
            return 0;
        }
    }
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = DAT_145b5ce00[index];
        if (!device.moveHandle) {
            if (++DAT_145b65ce0 == 0)
                DAT_145b65ce0 = 1;
            device.moveHandle = *pHandle = (DAT_145b65ce0 << 8) + userIndex;
            device.userIndex = userIndex;
            device.portInfo = 9;
            switch (userIndex) {
            case 0:   // its own exit: the listing tests 0 before the 1..4 chain (an empty case 0 is folded into default)
                FUN_141b351c0(&device);
                return 0;
            case 1:
                device.indicator.red = 0;
                device.indicator.green = 0;
                device.indicator.blue = 0x40;
                break;
            case 2:
                device.indicator.red = 0x40;
                device.indicator.green = 0;
                device.indicator.blue = 0;
                break;
            case 3:
                device.indicator.red = 0;
                device.indicator.green = 0x40;
                device.indicator.blue = 0;
                break;
            case 4:
                device.indicator.red = 0x20;
                device.indicator.green = 0;
                device.indicator.blue = 0x20;
                break;
            }
            FUN_141b351c0(&device);
            return 0;
        }
    }
    return 0x8001002d;
}
}   // namespace f4m_141b34910

// 1.10.163: 0x141b34a90
namespace f4m_141b34a90 {
// src: reasoned; the four 0x23b8-byte controller slots at 0x145b5ce00 (in-use flag, handle, id)
struct ControllerSlot_145b5ce00 {
    bool used;            // 00
    char pad01[3];
    int handle;           // 04
    int id;               // 08
    char rest[0x23ac];
};

extern ControllerSlot_145b5ce00 DAT_145b5ce00[4];

// src: reasoned; 0 when a slot has the handle, else 0x80010002 (not found). Name unknown.
unsigned int FUN_141b34a90(int handle)
{
    if (handle > 0) {
        for (int i = 0; i < 4; ++i) {
            if (DAT_145b5ce00[i].handle == handle) {
                return 0;
            }
        }
    }
    return 0x80010002;
}
}   // namespace f4m_141b34a90

// 1.10.163: 0x141b34ac0
namespace f4m_141b34ac0 {
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

int FUN_141b357e0();
int FUN_141b35810();
int FUN_141b34090(int handle, int largeMotorSpeed, int smallMotorSpeed);

// src: reasoned from the device lookup and vibration timeout.
struct LibpadDeviceSlot
{
    bool inUse;
    int handle;
    int deviceId;
    std::aligned_storage<0x2394, 4>::type deviceState;
    bool vibrating;
    volatile int64_t vibrationStartTime;  // src: reasoned from the device timestamp read.
    std::aligned_storage<8, 8>::type deviceStateTail;
};

extern LibpadDeviceSlot DAT_145b5ce00[4];

// src: reasoned from the millisecond clock and microsecond device timer.
struct LibpadClockSample
{
    int64_t microseconds;

    int64_t ElapsedSince(const volatile int64_t& startMicroseconds) const
    {
        return microseconds - startMicroseconds;
    }
};

// src: PDB 1.10.155 (_libpadCheckVibrationTimeOut).
int _libpadCheckVibrationTimeOut(int deviceId)
{
    const int lockResult = FUN_141b357e0();
    if (lockResult != 0)
    {
        return lockResult;
    }

    for (int index = 0; index < 4; ++index)
    {
        const LibpadDeviceSlot& device = DAT_145b5ce00[index];
        if (device.inUse && device.deviceId == deviceId)
        {
            if (device.vibrating)
            {
                const int64_t microsecondsPerMillisecond = 1000;
                const int64_t vibrationTimeoutMicroseconds = 5000000;
                const LibpadClockSample now = {static_cast<int64_t>(timeGetTime()) * microsecondsPerMillisecond};
                if (now.ElapsedSince(device.vibrationStartTime) > vibrationTimeoutMicroseconds)
                {
                    FUN_141b34090(device.handle, 0, 0);
                }
            }
            return FUN_141b35810();
        }
    }
    return FUN_141b35810();
}
}   // namespace f4m_141b34ac0

// 1.10.163: 0x141b34db0
namespace f4m_141b34db0 {
struct Slot_141b34db0
{
    bool used;              // 0x00
    char pad01[0x8 - 0x1];
    uint32_t id;            // 0x08
    char pad0C[0x23B8 - 0xC];
};

extern Slot_141b34db0 DAT_145b5ce00[4];

int FUN_141b357e0();        // locks the slots (0 on success)
void FUN_141b35810();       // unlocks them

// Frees the slot holding the id.
void FUN_141b34db0(uint32_t id)
{
    if (FUN_141b357e0())
        return;
    for (int i = 0; i < 4; ++i)
    {
        Slot_141b34db0& slot = DAT_145b5ce00[i];
        if (slot.used && slot.id == id)
        {
            slot.id = 0;
            slot.used = false;
            break;
        }
    }
    FUN_141b35810();
}
}   // namespace f4m_141b34db0

// 1.10.163: 0x141b34e10
namespace f4m_141b34e10 {
struct VoiceSlot {
    uint8_t unk00;
    bool active;
    uint8_t unk02[2];
    uint32_t id;
    uint32_t unk08;
    uint32_t state;
    uint8_t unk10[0x23a8];
};

extern VoiceSlot DAT_145b5ce00[4];
void FUN_141b353e0(VoiceSlot* slot);

// Stops the voice with the id; 0x8001002d when none has it.
int32_t FUN_141b34e10(uint32_t id) {
    for (int32_t i = 0; i < 4; ++i) {
        VoiceSlot* slot = &DAT_145b5ce00[i];
        if (slot->id == id) {
            FUN_141b353e0(slot);
            slot->active = false;
            slot->id = 0;
            slot->state = 0;
            return 0;
        }
    }
    return static_cast<int32_t>(0x8001002d);
}
}   // namespace f4m_141b34e10

// 1.10.163: 0x141b34e60
namespace f4m_141b34e60 {
// Converts a four-digit binary-coded decimal value to an integer; a nibble above 9 counts as 9.  src: reasoned name
unsigned int BcdToDecimal(unsigned short bcd)
{
    unsigned int ones = (bcd & 0xF) > 9 ? 9 : bcd & 0xF;
    unsigned int tens = (bcd & 0xF0) > 0x90 ? 9 : (bcd >> 4) & 0xF;
    unsigned int hundreds = (bcd & 0xF00) > 0x900 ? 9 : (bcd >> 8) & 0xF;
    unsigned int thousands = (bcd & 0xF000) > 0x9000 ? 9 : bcd >> 12;
    return ((thousands * 10 + hundreds) * 10 + tens) * 10 + ones;
}
}   // namespace f4m_141b34e60

// 1.10.163: 0x141b34f10
namespace f4m_141b34f10 {
// Packs 1 to 9999 as four binary-coded decimal digits.
uint16_t FUN_141b34f10(int aiValue)
{
    if (aiValue <= 0 || aiValue >= 10000) {
        return 0;
    }
    uint16_t result = (uint16_t)(aiValue / 1000) * 0x1000;
    aiValue %= 1000;
    result += (uint16_t)(aiValue / 100) * 0x100;
    aiValue %= 100;
    result += (uint16_t)(aiValue / 10) * 0x10;
    aiValue %= 10;
    return result + aiValue;
}
}   // namespace f4m_141b34f10

// 1.10.163: 0x141b34fa0
namespace f4m_141b34fa0 {
// Slot record of a fixed-size table; only the leading key is read here.
struct SlotRecord {
    int key;
    unsigned char reserved[0x23b4];
};

extern SlotRecord DAT_145b5ce0c[4];

int FUN_141b34910(int index, void* context);

// Looks up the requested slot key (clamped to 4). A registered key reports
// a fixed status code; otherwise the call is forwarded and its result is
// reduced to a non-positive value.
int FUN_141b34fa0(int index, void* context)
{
    if (index > 4) {
        index = 4;
    }
    for (int i = 0; i < 4; ++i) {
        if (DAT_145b5ce0c[i].key == index) {
            return static_cast<int>(0x80010001);
        }
    }
    int result = FUN_141b34910(index, context);
    return result < 0 ? result : 0;
}
}   // namespace f4m_141b34fa0

// 1.10.163: 0x141b34ff0
namespace f4m_141b34ff0 {
struct Entry_141b34ff0
{
    uint8_t active;              
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint32_t id;                 
    uint8_t pad08[0x23b8 - 8];
};

extern Entry_141b34ff0 DAT_145b5ce00[];
extern Entry_141b34ff0 DAT_145b65ce0;

int FUN_141b34ff0(uint32_t id, Entry_141b34ff0** out, uint8_t requireActive)
{
    Entry_141b34ff0* entry = DAT_145b5ce00;

    while (true)
    {
        if (!(requireActive && entry->active == 0))
        {
            if (entry->id == id)
                break;
        }
        entry += 1;
        if ((intptr_t)entry >= (intptr_t)&DAT_145b65ce0)
        {
            entry = 0;
            break;
        }
    }

    *out = entry;
    return entry != 0 ? 0 : 0x8001002d;
}
}   // namespace f4m_141b34ff0
