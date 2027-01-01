#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141df7f80
// finishLoadedObjecthclBufferDefinition   hclbufferdefinitionreflection.cpp:100
namespace f4m_141df7f90 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e868c8[];

void finishLoadedObjecthclBufferDefinition_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e868c8);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141df7f90

// @f4 0x141df7fb0
// cleanupLoadedObjecthclBufferDefinition   hclbufferdefinitionreflection.cpp:106
namespace f4m_141df7fc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBufferDefinition_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df7fc0

// @f4 0x141df7fc0
// getVtablehclBufferDefinition   hclbufferdefinitionreflection.cpp:110
namespace f4m_141df7fd0 {
// The hclBufferDefinition vtable, used as the class's key.  src: RTTI
extern "C" char DAT_142e868c8[];

// Returns the pointer it is given.  src: reasoned name
extern "C" char* hkStringPtr_ctor(char* object, int value);

// The temporary the class registration builds: its vtable slot and the buffer
// the helper fills.  src: reasoned name
struct TempDefinition {
    void* vtable;       // +0x00
    char pad08[8];
    char storage[0x40]; // +0x10
};

// Produces the vtable pointer the class registration stores.  src: reasoned name
void* getVtablehclBufferDefinition_f()
{
    TempDefinition temp;
    temp.vtable = DAT_142e868c8;

    hkStringPtr_ctor(temp.storage, 0);

    return temp.vtable;
}
}   // namespace f4m_141df7fd0

// @f4 0x141df8040
// hclBufferDefinition::hclBufferDefinition   hclbufferdefinition.h:117
namespace f4m_141df8050 {
extern void* DAT_142e868c8[];
void hkStringPtr_ctor(void* apThis);

void** hclBufferDefinition_ctor(void** apThis)
{
	*apThis = DAT_142e868c8;
	hkStringPtr_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_141df8050

// @f4 0x141df8080
// hclBufferDefinition::~hclBufferDefinition
namespace f4m_141df8090 {
extern void* DAT_142c4a7c0[];
void hkStringPtr_dtor(void* apThis);

void hclBufferDefinition_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = DAT_142c4a7c0;
}
}   // namespace f4m_141df8090

// @f4 0x141df80c0
// hclBufferDefinition::operator delete   hclbufferdefinition.h:70
namespace f4m_141df80d0 {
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
void hclBufferDefinition_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df80d0

// @f4 0x141df8110
// hclBufferDefinition::`scalar deleting destructor'
namespace f4m_141df8120 {
struct Object;
struct Result1;
class Type2_58;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	Member10_Object k10;
};

struct Result1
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
extern void* DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* hclBufferDefinition_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x48;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141df8120

// @f4 0x142b0ba50
// `dynamic initializer for 'hclBufferDefinitionClass''   hclbufferdefinitionreflection.cpp:90
namespace f4m_142b0ba60 {
extern const char DAT_142ddff60[];          // "hclBufferDefinition"
extern const unsigned char hclBufferDefinitionClass_Members[]; // member descriptions
extern unsigned char hkReferencedObjectClass_f[];       // hkReferencedObjectClass
extern unsigned char hclBufferDefinitionClass_f[];       // hclBufferDefinitionClass

extern "C" void* hkClass_ctor(const void* cls, const char* name, const void* parent,
                               int size, const void* a5, int a6, const void* a7, int a8,
                               const void* members, int memberCount, const void* a11,
                               const void* a12, int a13, unsigned int a14);

void* init_hclBufferDefinitionClass() // src: PDB 1.10.155 dynamic initializer for 'hclBufferDefinitionClass'
{
    return hkClass_ctor(hclBufferDefinitionClass_f, DAT_142ddff60, hkReferencedObjectClass_f, 72,
                         nullptr, 0, nullptr, 0, hclBufferDefinitionClass_Members, 6,
                         nullptr, nullptr, 0, 1u);
}
}   // namespace f4m_142b0ba60

// @f4 0x142b0bac0
// `dynamic initializer for 'hclBufferDefinitionTypeInfo''   hclbufferdefinitionreflection.cpp:132
namespace f4m_142b0bad0 {
extern const void* hclBufferDefinitionTypeInfo_f;
extern const void* DAT_146571488;
extern void (*DAT_146571490)();
extern void (*DAT_146571498)();
extern void* DAT_1465714a0;
extern unsigned __int64 DAT_1465714a8;
extern char DAT_142ddff60[];
extern char DAT_142e868f8[];
void* getVtablehclBufferDefinition_f();
void finishLoadedObjecthclBufferDefinition_f();
void cleanupLoadedObjecthclBufferDefinition_f();

void init_hclBufferDefinitionTypeInfo()
{
	void* pResult = getVtablehclBufferDefinition_f();
	hclBufferDefinitionTypeInfo_f = DAT_142ddff60;
	DAT_146571488 = DAT_142e868f8;
	DAT_146571490 = finishLoadedObjecthclBufferDefinition_f;
	DAT_146571498 = cleanupLoadedObjecthclBufferDefinition_f;
	DAT_1465714a0 = pResult;
	DAT_1465714a8 = 0x48;
}
}   // namespace f4m_142b0bad0
