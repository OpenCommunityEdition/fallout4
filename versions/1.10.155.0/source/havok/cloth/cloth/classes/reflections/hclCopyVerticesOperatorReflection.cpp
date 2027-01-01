#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb640
// hclCopyVerticesOperator::staticClass   hclcopyverticesoperatorreflection.cpp:65
namespace f4m_141dfb650 {
extern char hclCopyVerticesOperatorClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclCopyVerticesOperator_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclCopyVerticesOperator_staticClass() const
{
    return &hclCopyVerticesOperatorClass_f;
}
}   // namespace f4m_141dfb650

// @f4 0x141dfb690
// cleanupLoadedObjecthclCopyVerticesOperator   hclcopyverticesoperatorreflection.cpp:78
namespace f4m_141dfb6a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCopyVerticesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfb6a0

// @f4 0x141dfb6a0
// getVtablehclCopyVerticesOperator   hclcopyverticesoperatorreflection.cpp:82
namespace f4m_141dfb6b0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e88458[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfb6b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclCopyVerticesOperator_f()
{
    ConstraintSet141dfb6b0 object;
    object.vftable = DAT_142e858f8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e88458;
}
}   // namespace f4m_141dfb6b0

// @f4 0x141dfb6d0
// hclCopyVerticesOperator::hclCopyVerticesOperator   hclcopyverticesoperator.h:119
namespace f4m_141dfb6e0 {
// The default constructor of hclCopyVerticesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfb6e0 {
    NameString_141dfb6e0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfb6e0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCopyVerticesOperator : public hclOperator {
public:
    hclCopyVerticesOperator();
    virtual ~hclCopyVerticesOperator();
};

hclCopyVerticesOperator::hclCopyVerticesOperator()
{
    type = 4;
}
}   // namespace f4m_141dfb6e0

// @f4 0x141dfb710
// hclCopyVerticesOperator::~hclCopyVerticesOperator   hclcopyverticesoperator.h:33
namespace f4m_141dfb720 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142e858f8[];
void hkStringPtr_dtor(void* apThis);
extern void* DAT_142c4a7c0[];

void hclCopyVerticesOperator_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e858f8;
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141dfb720

// @f4 0x141dfb750
// hclCopyVerticesOperator::operator delete   hclcopyverticesoperator.h:26
namespace f4m_141dfb760 {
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
void hclCopyVerticesOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfb760

// @f4 0x141dfb7a0
// hclCopyVerticesOperator::`scalar deleting destructor'
namespace f4m_141dfb7b0 {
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
extern void* DAT_142e858f8[];
extern void* DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* hclCopyVerticesOperator_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142e858f8;
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x38;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141dfb7b0

// @f4 0x142b0c550
// `dynamic initializer for 'hclCopyVerticesOperatorClass''   hclcopyverticesoperatorreflection.cpp:62
namespace f4m_142b0c560 {
extern unsigned char hclCopyVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclCopyVerticesOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCopyVerticesOperatorClass()
{
    hkClass_ctor(hclCopyVerticesOperatorClass_f, "hclCopyVerticesOperator", hclOperatorClass, 56, 0, 0, 0, 0, hclCopyVerticesOperatorClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c560

// @f4 0x142b0c5c0
// `dynamic initializer for 'hclCopyVerticesOperatorTypeInfo''   hclcopyverticesoperatorreflection.cpp:104
namespace f4m_142b0c5d0 {
extern const void* hclCopyVerticesOperatorTypeInfo_f;
extern const void* DAT_146571b98;
extern void (*DAT_146571ba0)();
extern void (*DAT_146571ba8)();
extern void* DAT_146571bb0;
extern unsigned __int64 DAT_146571bb8;
extern char DAT_142ddf320[];
extern char DAT_142e884c0[];
void* getVtablehclCopyVerticesOperator_f();
void finishLoadedObjecthclCopyVerticesOperator();
void cleanupLoadedObjecthclCopyVerticesOperator_f();

void init_hclCopyVerticesOperatorTypeInfo()
{
	void* pResult = getVtablehclCopyVerticesOperator_f();
	hclCopyVerticesOperatorTypeInfo_f = DAT_142ddf320;
	DAT_146571b98 = DAT_142e884c0;
	DAT_146571ba0 = finishLoadedObjecthclCopyVerticesOperator;
	DAT_146571ba8 = cleanupLoadedObjecthclCopyVerticesOperator_f;
	DAT_146571bb0 = pResult;
	DAT_146571bb8 = 0x38;
}
}   // namespace f4m_142b0c5d0
