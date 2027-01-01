#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141f5b410
// BSAlignBoneModifier::BSAlignBoneModifier   bsalignbonemodifier.cpp:55
namespace f4m_141f5b420 {
// Havok part of the modifier (an interface class); its out-of-line set-up builds the base object.
class __declspec(novtable) hkbAlignBoneModifier {
public:
    hkbAlignBoneModifier()
    {
        hkbNode_ctor();
    }
    void hkbNode_ctor();
    virtual void Update();

    char pad08[0x43 - 8];
    uint8_t flags;          // 43
    char pad44[0x60 - 0x44];
};

// Alignment mode, passed by value as a one-field struct.
struct AlignMode141f5b420 {
    int value;
};

struct AlignTarget141f5b420 {
    AlignTarget141f5b420(AlignMode141f5b420 mode)
    {
        hkStringPtr_ctor(mode);
    }
    void hkStringPtr_ctor(AlignMode141f5b420 mode);

    void* data;
};

// src: RTTI (BSAlignBoneModifier vtable); the Havok base hkbAlignBoneModifier is reasoned from the RTTI names
class BSAlignBoneModifier : public hkbAlignBoneModifier {
public:
    BSAlignBoneModifier(AlignMode141f5b420 mode);
    virtual void Update();

    AlignTarget141f5b420 target;    // 60
};

// Builds the modifier; a non-zero mode also sets the 0x7e flag bits.
BSAlignBoneModifier::BSAlignBoneModifier(AlignMode141f5b420 mode) : target(mode)
{
    if (mode.value)
        flags = 0x7e;
}
}   // namespace f4m_141f5b420

// @f4 0x141f5b460
// BSAlignBoneModifier::cloneNode   bsalignbonemodifier.cpp:89
namespace f4m_141f5b470 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

struct Allocator_141f5b470 {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct BSAlignBoneModifier_141f5b470;

void* BSAlignBoneModifier_ctor(void* memory, const BSAlignBoneModifier_141f5b470* source);

// src: RTTI (slot 15 of BSAlignBoneModifier's vtable); the function's name is not known. Clones the modifier: a
// 0xE0-byte block from the thread's heap, copy-constructed with BSAlignBoneModifier_ctor (null when out of memory).
void* BSAlignBoneModifier_cloneNode(const BSAlignBoneModifier_141f5b470* object)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = (*reinterpret_cast<Allocator_141f5b470**>(router + 0x58))->BlockAlloc(0xE0);
    if (memory) {
        return BSAlignBoneModifier_ctor(memory, object);
    }
    return 0;
}
}   // namespace f4m_141f5b470

// @f4 0x141f5ba90
// BSAlignBoneModifier::~BSAlignBoneModifier
namespace f4m_141f5baa0 {
// BSAlignBoneModifier_dtor: runs hkStringPtr_dtor on its part at +0x60, then hkbNode_dtor on itself.
// src: reasoned (name unknown)
struct Inner_141f5baa0 {
    uint64_t unk00;  // 00

    void hkStringPtr_dtor();
};

struct Object_141f5baa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    Inner_141f5baa0 part;  // 60

    void hkbNode_dtor();
    void BSAlignBoneModifier_dtor();
};

void Object_141f5baa0::BSAlignBoneModifier_dtor()
{
    part.hkStringPtr_dtor();
    hkbNode_dtor();
}
}   // namespace f4m_141f5baa0

// @f4 0x141f5bab0
// BSAlignBoneModifier::operator new   bsalignbonemodifier.h:29
namespace f4m_141f5bac0 {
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
void* BSAlignBoneModifier_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f5bac0

// @f4 0x141f5bae0
// BSAlignBoneModifier::operator delete   bsalignbonemodifier.h:29
namespace f4m_141f5baf0 {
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
void BSAlignBoneModifier_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f5baf0

// @f4 0x141f5bb40
// BSAlignBoneModifier::`scalar deleting destructor'
namespace f4m_141f5bb50 {
struct Object;
struct Result2;
class Type2_58;

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xa];
	unsigned short ua;
	char pad0c[0x54];
	Member60_Object k60;
};

struct Result2
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*);
void hkbNode_dtor(Object*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* BSAlignBoneModifier_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	hkStringPtr_dtor(&apThis->k60);
	hkbNode_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0xe0;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result2* r2 = (Result2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r2->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141f5bb50

// @f4 0x141f5bbb0
// BSIAlignBoneModifierSingleton::GetTargetInfo   bsialignbonemodifiersingleton.h:44
namespace f4m_141f5bbc0 {
class Type_145b067d8;

class Type_145b067d8
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64, unsigned int, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

extern Type_145b067d8* BSIAlignBoneModifierSingleton_pInstanceS;

void BSIAlignBoneModifierSingleton_GetTargetInfo(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned __int64 auiArg8)
{
	Type_145b067d8* v0 = BSIAlignBoneModifierSingleton_pInstanceS;
	if (v0)
	{
	v0->V1(auiArg0, (unsigned int)auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4, auiArg5, auiArg6, auiArg7, auiArg8);
	}
}
}   // namespace f4m_141f5bbc0
