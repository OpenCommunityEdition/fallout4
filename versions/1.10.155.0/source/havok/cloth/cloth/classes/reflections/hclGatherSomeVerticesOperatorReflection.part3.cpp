#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfba50
// cleanupLoadedObjecthclGatherSomeVerticesOperatorVertexPair   hclgathersomeverticesoperatorreflection.cpp:68
namespace f4m_141dfba60 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclGatherSomeVerticesOperatorVertexPair_f()
{
}
}   // namespace f4m_141dfba60

// @f4 0x141dfbaa0
// cleanupLoadedObjecthclGatherSomeVerticesOperator   hclgathersomeverticesoperatorreflection.cpp:125
namespace f4m_141dfbab0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclGatherSomeVerticesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfbab0

// @f4 0x141dfbab0
// getVtablehclGatherSomeVerticesOperator   hclgathersomeverticesoperatorreflection.cpp:129
namespace f4m_141dfbac0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e88738[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfbac0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclGatherSomeVerticesOperator_f()
{
    ConstraintSet141dfbac0 object;
    object.vftable = DAT_142e858f8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e88738;
}
}   // namespace f4m_141dfbac0

// @f4 0x141dfbb10
// hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator   hclgathersomeverticesoperator.h:105
namespace f4m_141dfbb20 {
struct OperatorName;
OperatorName* hkStringPtr_ctor(OperatorName* name);

struct OperatorName
{
    const char* text;

    OperatorName()
    {
        hkStringPtr_ctor(this);
    }
};

class hclOperator
{
public:
    virtual ~hclOperator();

protected:
    uint32_t referenceState;
    OperatorName name;
    uint32_t operatorType;

    hclOperator() {}
};

class hclGatherSomeVerticesOperator : public hclOperator
{
public:
    hclGatherSomeVerticesOperator()
    {
        operatorType = 3;
    }

    hclGatherSomeVerticesOperator* hclGatherSomeVerticesOperator_ctor();
};

hclGatherSomeVerticesOperator* hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator_ctor()
{
    this->hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator();
    return this;
}
}   // namespace f4m_141dfbb20

// @f4 0x141dfbbc0
// hclGatherSomeVerticesOperator::~hclGatherSomeVerticesOperator   hclgathersomeverticesoperator.h:34
namespace f4m_141dfbbd0 {
// Havok's memory allocator interface.  src: RTTI; layout: Havok SDK
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// The allocator Havok containers use (hkContainerHeapAllocator::s_alloc).  src: Havok SDK
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Returns a container buffer to the container allocator.  src: Havok SDK (hkContainerHeapAllocator)
inline void FreeBuffer(void* p, int numBytes) throw()
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->bufFree(p, numBytes);
}

// A Havok dynamic array; capacity's top bit means the buffer is not owned.  src: Havok SDK
template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            FreeBuffer(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkStringPtr;
void hkStringPtr_dtor(hkStringPtr* string) throw();

// A string pointer whose low bit marks ownership.  src: Havok SDK
struct hkStringPtr {
    const char* m_stringAndFlag;
    ~hkStringPtr() throw() { hkStringPtr_dtor(this); }
};

// src: RTTI; layout: Havok SDK
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A cloth operator.  src: RTTI; layout: Havok SDK
class hclOperator : public hkBaseObject {
public:
    virtual ~hclOperator() throw() {}

    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    hkStringPtr m_name;
    uint32_t m_operatorID;
};

// src: RTTI
class hclGatherSomeVerticesOperator : public hclOperator {
public:
    virtual ~hclGatherSomeVerticesOperator() throw();

    hkArray<uint32_t> m_entries;
};

hclGatherSomeVerticesOperator::~hclGatherSomeVerticesOperator() throw()
{
}
}   // namespace f4m_141dfbbd0

// @f4 0x141dfbca0
// hclGatherSomeVerticesOperator::`scalar deleting destructor'
namespace f4m_141dfbcb0 {
void hclGatherSomeVerticesOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclGatherSomeVerticesOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclGatherSomeVerticesOperator(void* object, uint32_t flags) {
    hclGatherSomeVerticesOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfbcb0

// @f4 0x142b0c6f0
// `dynamic initializer for 'hclGatherSomeVerticesOperatorClass''   hclgathersomeverticesoperatorreflection.cpp:109
namespace f4m_142b0c700 {
extern unsigned char hclGatherSomeVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclGatherSomeVerticesOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclGatherSomeVerticesOperatorClass()
{
    hkClass_ctor(hclGatherSomeVerticesOperatorClass_f, "hclGatherSomeVerticesOperator", hclOperatorClass, 64, 0, 0, 0, 0, hclGatherSomeVerticesOperatorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c700

// @f4 0x142b0c760
// `dynamic initializer for 'hclGatherSomeVerticesOperatorTypeInfo''   hclgathersomeverticesoperatorreflection.cpp:151
namespace f4m_142b0c770 {
extern const char* hclGatherSomeVerticesOperatorTypeInfo_f;
extern const char* DAT_146571ce8;
extern void* DAT_146571cf0;
extern void* DAT_146571cf8;
extern void* DAT_146571d00;
extern unsigned __int64 DAT_146571d08;
void* getVtablehclGatherSomeVerticesOperator_f();
void finishLoadedObjecthclGatherSomeVerticesOperator(void* apObject);
void cleanupLoadedObjecthclGatherSomeVerticesOperator_f(void* apObject);

void init_hclGatherSomeVerticesOperatorTypeInfo()
{
	void* pType = getVtablehclGatherSomeVerticesOperator_f();
	hclGatherSomeVerticesOperatorTypeInfo_f = "hclGatherSomeVerticesOperator";
	DAT_146571ce8 = "!hclGatherSomeVerticesOperator";
	DAT_146571cf0 = finishLoadedObjecthclGatherSomeVerticesOperator;
	DAT_146571cf8 = cleanupLoadedObjecthclGatherSomeVerticesOperator_f;
	DAT_146571d00 = pType;
	DAT_146571d08 = 0x40;
}
}   // namespace f4m_142b0c770

// @f4 0x142b0c7c0
// `dynamic initializer for 'hclGatherSomeVerticesOperatorVertexPairClass''   hclgathersomeverticesoperatorreflection.cpp:58
namespace f4m_142b0c7d0 {
struct hkClass;
struct hkClassInterface;
struct hkClassEnum;
struct hkClassMember;
struct hkClassDefaults;
struct hkCustomAttributes;

extern hkClass hclGatherSomeVerticesOperatorVertexPairClass_f;
extern const hkClassMember hclGatherSomeVerticesOperator_VertexPairClass_Members[];
hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent, int objectSize,
                       const hkClassInterface* interfaces, int interfaceCount,
                       const hkClassEnum* enums, int enumCount,
                       const hkClassMember* members, int memberCount,
                       const hkClassDefaults* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, int version);

void init_hclGatherSomeVerticesOperatorVertexPairClass()
{
    hkClass_ctor(&hclGatherSomeVerticesOperatorVertexPairClass_f, "hclGatherSomeVerticesOperatorVertexPair", 0, 4,
                  0, 0, 0, 0, hclGatherSomeVerticesOperator_VertexPairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c7d0
