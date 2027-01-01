#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <float.h>
#include <atomic>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x1407950f0
// PathingRequestFlyLand::GetType   pathingrequestflyland.cpp:72
namespace f4m_140795100 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyLand_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyLand", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140795100

// @f4 0x140795130
// PathingRequestFlyLand::GetClassType   pathingrequestflyland.cpp:78
namespace f4m_140795140 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyLand_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyLand", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140795140

// @f4 0x140795170
// PathingRequestFlyLand::Write   pathingrequestflyland.cpp:88
namespace f4m_140795180 {
class SaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05();
    virtual void WriteUInt16(uint16_t value);
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void WriteUInt8(uint8_t value);
    virtual void WriteFormID(uint32_t formID);
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR** result);

struct PackageData {
    void PathingRequestFlyLand_Write(SaveStream* stream);
    void PathingRequestFly_Write(SaveStream* stream);

    uint8_t unk00[0x160];
    uint32_t targetHandle;
    float x;
    float y;
    float z;
    uint32_t count;
    float minRange;
    float maxRange;
    uint16_t flags;
    uint8_t type;
};

// Saves the package data including the target's form ID.
void PackageData::PathingRequestFlyLand_Write(SaveStream* stream) {
    PathingRequestFly_Write(stream);
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
    stream->WriteUInt32(count);
    stream->WriteFloat(minRange);
    stream->WriteFloat(maxRange);
    stream->WriteUInt16(flags);
    stream->WriteUInt8(type);
    TESObjectREFR* target = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&targetHandle, &target);
    TESObjectREFR* held = target;
    uint32_t formID = 0;
    if (held) {
        formID = held->iFormID;
    }
    stream->WriteFormID(formID);
    if (held) {
        static_cast<BSHandleRefObject*>(held)->DecRefCount();
    }
}
}   // namespace f4m_140795180

// @f4 0x142a66360
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFlyLand''   pathingrequestflyland.cpp:21
namespace f4m_142a66370 {
extern int icrc;
extern unsigned char DAT_145a075a0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFlyLand();

void init_autoRegisterPathingRequestFlyLand()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyLand", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075a0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFlyLand);
}
}   // namespace f4m_142a66370

// @f4 0x142bbe4d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbe4e0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbe4e0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbe4e0

// @f4 0x142bbe550
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFlyLand''
namespace f4m_142bbe560 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075a0;

void destroy_autoRegisterPathingRequestFlyLand()
{
    DAT_145a075a0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe560
