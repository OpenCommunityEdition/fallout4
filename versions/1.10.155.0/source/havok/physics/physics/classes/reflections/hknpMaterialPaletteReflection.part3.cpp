#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e066d0
// hknpMaterialPalette::staticClass   hknpmaterialpalettereflection.cpp:63
namespace f4m_141e066e0 {
extern unsigned char hknpMaterialPaletteClass_f[];

void* hknpMaterialPalette_staticClass()
{
    return hknpMaterialPaletteClass_f;
}
}   // namespace f4m_141e066e0

// @f4 0x141e066e0
// finishLoadedObjecthknpMaterialPalette   hknpmaterialpalettereflection.cpp:70
namespace f4m_141e066f0 {
extern uint8_t DAT_142e918f8;

void finishLoadedObjecthknpMaterialPalette_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e918f8;
    }
}
}   // namespace f4m_141e066f0

// @f4 0x141e06700
// cleanupLoadedObjecthknpMaterialPalette   hknpmaterialpalettereflection.cpp:76
namespace f4m_141e06710 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpMaterialPalette_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06710

// @f4 0x141e06710
// getVtablehknpMaterialPalette   hknpmaterialpalettereflection.cpp:80
namespace f4m_141e06720 {
extern unsigned char DAT_142e918f8[];

void* getVtablehknpMaterialPalette_f()
{
    return DAT_142e918f8;
}
}   // namespace f4m_141e06720

// @f4 0x141e06a20
// hknpMaterialPalette::`scalar deleting destructor'
namespace f4m_141e06a30 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

extern void hknpMaterialPalette_dtor(hkReferencedObject* self);

void* hknpMaterialPalette_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hknpMaterialPalette_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e06a30

// @f4 0x142b11490
// `dynamic initializer for 'hknpMaterialPaletteClass''   hknpmaterialpalettereflection.cpp:60
namespace f4m_142b114a0 {
extern unsigned char hknpMaterialPalette_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpMaterialPaletteClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMaterialPaletteClass()
{
    hkClass_ctor(hknpMaterialPaletteClass_f, "hknpMaterialPalette", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hknpMaterialPalette_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b114a0

// @f4 0x142b11500
// `dynamic initializer for 'hknpMaterialPaletteTypeInfo''   hknpmaterialpalettereflection.cpp:102
namespace f4m_142b11510 {
extern const char* hknpMaterialPaletteTypeInfo_f;
extern const char* DAT_1465750b8;
extern void* DAT_1465750c0;
extern void* DAT_1465750c8;
extern void* DAT_1465750d0;
extern unsigned __int64 DAT_1465750d8;
void* getVtablehknpMaterialPalette_f();
void finishLoadedObjecthknpMaterialPalette_f(void* apObject);
void cleanupLoadedObjecthknpMaterialPalette_f(void* apObject);

void init_hknpMaterialPaletteTypeInfo()
{
	void* pType = getVtablehknpMaterialPalette_f();
	hknpMaterialPaletteTypeInfo_f = "hknpMaterialPalette";
	DAT_1465750b8 = "!hknpMaterialPalette";
	DAT_1465750c0 = finishLoadedObjecthknpMaterialPalette_f;
	DAT_1465750c8 = cleanupLoadedObjecthknpMaterialPalette_f;
	DAT_1465750d0 = pType;
	DAT_1465750d8 = 0x20;
}
}   // namespace f4m_142b11510
