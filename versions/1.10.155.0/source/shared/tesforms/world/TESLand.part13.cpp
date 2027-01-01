#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <float.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <cstdint>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x1403a9f90
// hknpBSMaterialProperties::operator new   hknpbsmaterial.h:35
namespace f4m_1403a9fa0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSMaterialProperties_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1403a9fa0

// @f4 0x1403a9fd0
// hknpBSMaterialProperties::operator delete   hknpbsmaterial.h:35
namespace f4m_1403a9fe0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1403a9fe0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1403a9fe0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpBSMaterialProperties_op_delete(uint64_t a2);
};

void Cls1403a9fe0::hknpBSMaterialProperties_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1403a9fe0* tgt = *(DispatchTarget_1403a9fe0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1403a9fe0

// @f4 0x1403aa810
// TESLandTexture::GetTextureSet   teslandtexture.h:85
namespace f4m_1403aa820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* TESLandTexture_GetTextureSet(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1403aa820

// @f4 0x1403aa820
// TESGrass::GetWaveOffsetRange   tesgrass.h:171
namespace f4m_1403aa830 {
extern float DAT_1436e35e8;

float TESGrass_GetWaveOffsetRange()
{
    return DAT_1436e35e8;
}
}   // namespace f4m_1403aa830

// @f4 0x1403aa890
// BSMultiBoundAABB::QCenter   bsmultiboundaabb.h:57
namespace f4m_1403aa8a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSMultiBoundAABB_QCenter(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_1403aa8a0

// @f4 0x1403aa8a0
// BSMultiBoundAABB::QHalfExtents   bsmultiboundaabb.h:60
namespace f4m_1403aa8b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSMultiBoundAABB_QHalfExtents(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1403aa8b0

// @f4 0x1403aa8d0
// NiPointer<NiAlphaProperty>::Release   nismartpointer.h:82
namespace f4m_1403aa8e0 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1403aa8e0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1403aa8e0 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_1403aa8e0* a_object);
};

void Object_1403aa8e0::NiPointer_Release(Inner_1403aa8e0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1403aa8e0

// @f4 0x1403aa8f0
// NiBound::SetCenterAndRadius   nibound.inl:58
namespace f4m_1403aa900 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	float fc;
};



void NiBound_SetCenterAndRadius(Object* apThis, Arg1* apArg1, float afArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
	apThis->fc = afArg2;
}
}   // namespace f4m_1403aa900

// @f4 0x1403aa950
// TESLandTexture::SetTextureSet   teslandtexture.h:87
namespace f4m_1403aa960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void TESLandTexture_SetTextureSet(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_1403aa960
