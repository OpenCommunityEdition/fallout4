#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>
#include <stdint.h>

// @f4 0x1414b0940
// hknpMaterial::hknpMaterial   hknpmaterial.cpp:38
namespace f4m_1414b0950 {
void hkStringPtr_ctor(void* apThis);

void* hknpMaterial_ctor(void* apThis)
{
	hkStringPtr_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1414b0950

// @f4 0x1414b0960
// hknpMaterial::hknpMaterial   hknpmaterial.cpp:43
namespace f4m_1414b0970 {
extern "C" void hkStringPtr_ctor_2(void* self, void* src);
extern "C" void hkStringPtr_op_assign(void* self, void* src);
extern "C" void hkString_memCpy(void* dst, void* src, uint64_t size);

extern "C" void* hknpMaterial_ctor_2(void* self, void* src)
{
    hkStringPtr_ctor_2(self, src);
    hkStringPtr_op_assign(self, src);
    hkString_memCpy(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<uint8_t*>(src) + 8, 0x48);
    return self;
}
}   // namespace f4m_1414b0970

// @f4 0x1414b0e00
// hknpRefMaterial::hknpRefMaterial   hknpmaterial.cpp:140
namespace f4m_1414b0e10 {
extern void* DAT_142dba168[];
void hknpMaterial_ctor(void* apThis);

void** hknpRefMaterial_ctor(void** apThis)
{
	*apThis = DAT_142dba168;
	hknpMaterial_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1414b0e10

// @f4 0x1414b0e30
// hknpMaterialDescriptor::hknpMaterialDescriptor   hknpmaterial.cpp:148
namespace f4m_1414b0e40 {
void hkStringPtr_ctor(void* apThis);

void* hknpMaterialDescriptor_ctor(void* apThis)
{
	hkStringPtr_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1414b0e40

// @f4 0x1414b0f20
// hkMath::max2<hkUFloat8,hkUFloat8>   hkssemathfuncs.inl:823
namespace f4m_1414b0f30 {
// src: PC_PDB_2019 0x1414b0f30
template hkUFloat8 hkMath::max2<hkUFloat8, hkUFloat8>(hkUFloat8, hkUFloat8);
}   // namespace f4m_1414b0f30

// @f4 0x1414b1060
// hkRefPtr<hknpRefMaterial>::~hkRefPtr<hknpRefMaterial>   hkrefptr.inl:61
namespace f4m_1414b1070 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// src: reasoned name (releases a Havok reference held through a pointer slot, then clears the slot)
void hkRefPtr_Release(hkReferencedObject** slot)
{
    if (*slot)
        (*slot)->removeReference();
    *slot = 0;
}
}   // namespace f4m_1414b1070

// @f4 0x1414b10c0
// hknpRefMaterial::~hknpRefMaterial
namespace f4m_1414b10d0 {
extern void* DAT_142c4a7c0[];
void hkStringPtr_dtor(void* apThis);

void hknpRefMaterial_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = DAT_142c4a7c0;
}
}   // namespace f4m_1414b10d0

// @f4 0x1414b10f0
// hknpRefMaterial::operator delete   hknpmaterial.h:278
namespace f4m_1414b1100 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpRefMaterial_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1414b1100

// @f4 0x1414b11c0
// hkUFloat8::operator float   hkufloat8.h:86
namespace f4m_1414b11d0 {
uint16_t hkUFloat8_getEncodedFloat(uint8_t v);

union FloatBits_1414b11d0 { uint32_t u; float f; };

struct Src_1414b11d0 { uint8_t v; float hkUFloat8_op_convert(); };
float Src_1414b11d0::hkUFloat8_op_convert()
{
    uint16_t h = hkUFloat8_getEncodedFloat(v);
    FloatBits_1414b11d0 b;
    b.u = ((uint32_t)h + 0x3b800) << 12;
    return h ? b.f : 0.0f;
}
}   // namespace f4m_1414b11d0

// @f4 0x1414b1200
// hknpRefMaterial::`scalar deleting destructor'
namespace f4m_1414b1210 {
void hkStringPtr_dtor(void* self);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char DAT_142c4a7c0;

struct Allocator_1414b1210 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_1414b1210 {
    char pad00[0x58];
    Allocator_1414b1210* allocator;
};

struct Object_1414b1210 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
    char pad0c[0x4];
};

Object_1414b1210* hknpRefMaterial_scalar_deleting_destructor(Object_1414b1210* self, int flags)
{
    char* base = (char*)self;
    hkStringPtr_dtor(base + 0x10);

    *(char**)base = &DAT_142c4a7c0;

    if ((flags & 1) == 0)
        return self;

    uint16_t stored = *(uint16_t*)(base + 0xa);
    uint32_t size;
    if (stored == 0xffff)
        size = 0x60;
    else
        size = stored;

    void* tls = TlsGetValue(*(DWORD*)&hkMemoryRouter_s_memoryRouter);
    Allocator_1414b1210* allocator = *(Allocator_1414b1210**)((char*)tls + 0x58);
    allocator->unk10(base, size);

    return self;
}
}   // namespace f4m_1414b1210
