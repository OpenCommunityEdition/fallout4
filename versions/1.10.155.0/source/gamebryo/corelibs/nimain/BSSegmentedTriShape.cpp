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

// @f4 0x141bc50f0
// BSSegmentedTriShape::LinkObject   bssegmentedtrishape.cpp:77
namespace f4m_141bc5100 {
void NiTriShape_LinkObject();

void BSSegmentedTriShape_LinkObject(void)
{
    NiTriShape_LinkObject();
    return;
}
}   // namespace f4m_141bc5100

// @f4 0x141bc5100
// BSSegmentedTriShape::RegisterStreamables   bssegmentedtrishape.cpp:82
namespace f4m_141bc5110 {
void NiTriShape_RegisterStreamables();

void BSSegmentedTriShape_RegisterStreamables(void)
{
    NiTriShape_RegisterStreamables();
    return;
}
}   // namespace f4m_141bc5110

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

// @f4 0x141bc5150
// BSSegmentedTriShape::IsEqual   bssegmentedtrishape.cpp:93
namespace f4m_141bc5160 {
void NiTriShape_IsEqual();

void BSSegmentedTriShape_IsEqual(void)
{
    NiTriShape_IsEqual();
    return;
}
}   // namespace f4m_141bc5160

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

// @f4 0x141bc52d0
// BSSegmentedTriShape::~BSSegmentedTriShape   bssegmentedtrishape.cpp:49
namespace f4m_141bc52e0 {
struct Member150
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x148];
	Member150 k150;
};
extern void* DAT_142e18098[];
void BSGeometrySegmentData_dtor(void* apThis);
void NiTriShape_dtor(Object* apThis);

void BSSegmentedTriShape_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e18098;
	BSGeometrySegmentData_dtor(&apThis->k150);
	NiTriShape_dtor(apThis);
}
}   // namespace f4m_141bc52e0

// @f4 0x141bc5380
// BSSegmentedTriShape::BSSegmentedTriShape   bssegmentedtrishape.cpp:44
namespace f4m_141bc5390 {
struct Member150
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x148];
	Member150 k150;
};
void NiTriShape_ctor(Object* apThis);
extern void* DAT_142e18098[];
void BSGeometrySegmentData_ctor(void* apThis);

Object* BSSegmentedTriShape_ctor(Object* apThis)
{
	NiTriShape_ctor(apThis);
	apThis->pVtable = DAT_142e18098;
	BSGeometrySegmentData_ctor(&apThis->k150);
	return apThis;
}
}   // namespace f4m_141bc5390

// @f4 0x141bc53f0
// BSSegmentedTriShape::`scalar deleting destructor'
namespace f4m_141bc5400 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x148];
    unsigned char m150; // +0x150
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e18098[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometrySegmentData_dtor(void*, int);
void* NiTriShape_dtor(void*);

void* BSSegmentedTriShape_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e18098;
    BSGeometrySegmentData_dtor(&apArg1->m150, apArg2);
    NiTriShape_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bc5400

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

// @f4 0x141bc54b0
// BSSegmentedTriShape::GetRTTI   bssegmentedtrishape.h:34
namespace f4m_141bc54c0 {
struct NiRTTI;
extern const NiRTTI BSSegmentedTriShape_ms_RTTI;

class BSSegmentedTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSegmentedTriShape::GetRTTI() const
{
    return &BSSegmentedTriShape_ms_RTTI;
}
}   // namespace f4m_141bc54c0

// @f4 0x141bc54c0
// BSSegmentedTriShape::GetSegmentData   bssegmentedtrishape.h:66
namespace f4m_141bc54d0 {
struct Obj { char m_pad[1]; };
Obj* BSSegmentedTriShape_GetSegmentData(Obj* self) { return (Obj*)((char*)self + 0x150); }
}   // namespace f4m_141bc54d0

// @f4 0x141bc54d0
// NiGeometry::IsMultiIndexTriShape   nigeometry.h:155
namespace f4m_141bc54e0 {
class BSSegmentedTriShape;

int NiGeometry_IsMultiIndexTriShape(const BSSegmentedTriShape*)
{
    return 0;
}
}   // namespace f4m_141bc54e0

// @f4 0x141bc54e0
// NiGeometry::IsNiGeometry   nigeometry.h:157
namespace f4m_141bc54f0 {
class BSSegmentedTriShape;

BSSegmentedTriShape* NiGeometry_IsNiGeometry(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc54f0

// @f4 0x141bc54f0
// NiTriBasedGeom::IsNiTriBasedGeom   nitribasedgeom.h:48
namespace f4m_141bc5500 {
class BSSegmentedTriShape;

BSSegmentedTriShape* NiTriBasedGeom_IsNiTriBasedGeom(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc5500

// @f4 0x141bc5500
// NiTriShape::IsNiTriShape   nitrishape.h:80
namespace f4m_141bc5510 {
class BSSegmentedTriShape;

BSSegmentedTriShape* NiTriShape_IsNiTriShape(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc5510

// @f4 0x141bc5510
// BSSegmentedTriShape::IsSegmentedTriShape   bssegmentedtrishape.h:61
namespace f4m_141bc5520 {
class BSSegmentedTriShape;

BSSegmentedTriShape* BSSegmentedTriShape_IsSegmentedTriShape(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace f4m_141bc5520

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
