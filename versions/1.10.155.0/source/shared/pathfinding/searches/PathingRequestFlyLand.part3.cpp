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

// @f4 0x140794f30
// PathingRequestFlyLand::PathingRequestFlyLand   pathingrequestflyland.cpp:33
namespace f4m_140794f40 {
extern uint8_t DAT_142d00bf8[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void PathingRequestFly_ctor(void);

uint64_t * PathingRequestFlyLand_ctor(uint64_t *argument1)
{
  PathingRequestFly_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d00bf8);
  *(uint32_t *)(argument1 + 0x2c) = 0;
  *(float *)((int64_t)argument1 + 0x164) = NiPoint3_ZERO;
  *(float *)(argument1 + 0x2d) = DAT_145c08da4;
  *(float *)((int64_t)argument1 + 0x16c) = DAT_145c08da8;
  argument1[0x2e] = 0;
  *(uint32_t *)(argument1 + 0x2f) = 0;
  *(uint16_t *)((int64_t)argument1 + 0x17c) = 1;
  *(uint8_t *)((int64_t)argument1 + 0x17e) = 0;
  return argument1;
}
}   // namespace f4m_140794f40

// @f4 0x140794fb0
// PathingRequestFlyLand::PathingRequestFlyLand   pathingrequestflyland.cpp:45
namespace f4m_140794fc0 {
extern "C" void PathingRequestFly_ctor_2(void* self, void* other);
extern "C" uint8_t DAT_142d00bf8[];

struct Cls_140794fc0 {
    uint8_t unk00[0x160];
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint16_t unk17c;
    uint8_t unk17e;
};

extern "C" Cls_140794fc0* PathingRequestFlyLand_ctor_2(Cls_140794fc0* self, Cls_140794fc0* other)
{
    PathingRequestFly_ctor_2(self, other);
    void* vtbl = DAT_142d00bf8;
    *reinterpret_cast<void**>(self) = vtbl;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk160 = 0;
    self->unk164 = other->unk164;
    self->unk168 = other->unk168;
    self->unk16c = other->unk16c;
    self->unk170 = other->unk170;
    self->unk174 = other->unk174;
    self->unk178 = other->unk178;
    self->unk17c = other->unk17c;
    self->unk17e = other->unk17e;
    return self;
}
}   // namespace f4m_140794fc0

// @f4 0x140795050
// PathingRequestFlyLand::operator=   pathingrequestflyland.cpp:50
namespace f4m_140795060 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyLand_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140795060

// @f4 0x140795080
// PathingRequestFlyLand::CopyTo   pathingrequestflyland.cpp:59
namespace f4m_140795090 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x164];
	unsigned int u164;
	unsigned int u168;
	unsigned int u16c;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned short u17c;
	unsigned char u17e;
};

struct Arg1
{
	char pad00[0x164];
	unsigned int u164;
	unsigned int u168;
	unsigned int u16c;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned short u17c;
	unsigned char u17e;
};

void PathingRequestFly_CopyTo();

void PathingRequestFlyLand_CopyTo(Object* apThis, Arg1* apArg1)
{
	apArg1->u164 = apThis->u164;
	apArg1->u168 = apThis->u168;
	apArg1->u16c = apThis->u16c;
	apArg1->u170 = apThis->u170;
	apArg1->u174 = apThis->u174;
	apArg1->u178 = apThis->u178;
	apArg1->u17c = (unsigned short)apThis->u17c;
	apArg1->u17e = (unsigned char)apThis->u17e;
	PathingRequestFly_CopyTo();
}
}   // namespace f4m_140795090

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

// @f4 0x140795960
// PathingRequestFlyLand::`scalar deleting destructor'
namespace f4m_140795970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyLand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140795970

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
