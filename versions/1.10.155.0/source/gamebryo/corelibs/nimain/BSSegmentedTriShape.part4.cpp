#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc5070
// BSSegmentedTriShape::CopyMembers   bssegmentedtrishape.cpp:101
namespace f4m_141bc5080 {
struct Arg1;

struct Member150_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x150];
	Member150_Arg1 k150;
};

void NiTriShape_CopyMembers();
void BSGeometrySegmentData_CopyMembers(void*, void*, unsigned __int64);

void BSSegmentedTriShape_CopyMembers(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	NiTriShape_CopyMembers();
	BSGeometrySegmentData_CopyMembers(&apArg1->k150, &apArg1->k150, auiArg2);
}
}   // namespace f4m_141bc5080

// @f4 0x141bc50b0
// BSSegmentedTriShape::LoadBinary   bssegmentedtrishape.cpp:71
namespace f4m_141bc50c0 {
extern "C" void NiTriShape_LoadBinary(void* self);

struct VTable_141bc50c0 {
    uint64_t unk_field_1[27];
    void* slot_d8;
};

struct Object_141bc50c0 {
    uint64_t unk_field_2[42];
    VTable_141bc50c0* vtable;
};

extern "C" void BSSegmentedTriShape_LoadBinary(Object_141bc50c0* self, void* arg)
{
    NiTriShape_LoadBinary(self);
    VTable_141bc50c0* vt = self->vtable;
    void* fn = vt->slot_d8;
    reinterpret_cast<void (*)(void*, void*)>(fn)(reinterpret_cast<uint8_t*>(self) + 0x150, arg);
}
}   // namespace f4m_141bc50c0

// @f4 0x141bc5110
// BSSegmentedTriShape::SaveBinary   bssegmentedtrishape.cpp:87
namespace f4m_141bc5120 {
extern "C" void NiTriShape_SaveBinary(void* self);

struct Cls_141bc5120 {
    uint8_t unk00[0x150];
    void* vtable;
};

extern "C" void BSSegmentedTriShape_SaveBinary(Cls_141bc5120* self, void* arg)
{
    NiTriShape_SaveBinary(self);
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x150);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vtbl[0x1e]);
    fn(reinterpret_cast<uint8_t*>(self) + 0x150, arg);
}
}   // namespace f4m_141bc5120

// @f4 0x141bc5160
// BSSegmentedTriShape::CreateObject   bssegmentedtrishape.cpp:68
namespace f4m_141bc5170 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bc5170
{
    explicit ScopedMemoryContext_141bc5170(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141bc5170() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// base class: ctor at 0x141bca4a0
class BSTriShape_FUN_141bca4a0
{
public:
    BSTriShape_FUN_141bca4a0() throw();
    virtual ~BSTriShape_FUN_141bca4a0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }

    char data08[0x150 - 0x8];
};

// segment data member: ctor at 0x141b9c4b0
struct Segments_FUN_141b9c4b0
{
    Segments_FUN_141b9c4b0() throw();

    char data[0x40];
};

// src: RTTI
class BSSegmentedTriShape : public BSTriShape_FUN_141bca4a0
{
public:
    virtual ~BSSegmentedTriShape() throw();

    Segments_FUN_141b9c4b0 segments;    // 0x150
};

BSSegmentedTriShape* BSSegmentedTriShape_CreateObject()
{
    ScopedMemoryContext_141bc5170 context(0x3b);
    return new BSSegmentedTriShape;
}
}   // namespace f4m_141bc5170

// @f4 0x141bc5470
// NiGeometry::AttachProperty   nigeometry.h:153
namespace f4m_141bc5480 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x120.  src: reasoned name
struct Holder {
    char unknown000[0x120];
    RefObject* object;

    void NiGeometry_AttachProperty(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::NiGeometry_AttachProperty(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141bc5480

// @f4 0x142aef670
// `dynamic initializer for 'BSSegmentedTriShape::ms_RTTI''   bssegmentedtrishape.cpp:18
namespace f4m_142aef680 {
struct NiRTTI;

extern NiRTTI BSSegmentedTriShape_ms_RTTI;
extern const NiRTTI NiTriShape_ms_RTTI;
NiRTTI* NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* baseType);

NiRTTI* init_ms_RTTI()
{
    return NiRTTI_ctor(&BSSegmentedTriShape_ms_RTTI, "BSSegmentedTriShape", &NiTriShape_ms_RTTI);
}
}   // namespace f4m_142aef680
