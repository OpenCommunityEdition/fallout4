#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfc6d0
// cleanupLoadedObjecthclMeshMeshDeformOperatorTriangleVertexPair   hclmeshmeshdeformoperatorreflection.cpp:106
namespace f4m_141dfc6e0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclMeshMeshDeformOperatorTriangleVertexPair_f()
{
}
}   // namespace f4m_141dfc6e0

// @f4 0x141dfc720
// cleanupLoadedObjecthclMeshMeshDeformOperator   hclmeshmeshdeformoperatorreflection.cpp:189
namespace f4m_141dfc730 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMeshMeshDeformOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc730

// @f4 0x141dfc7a0
// hclMeshMeshDeformOperator::hclMeshMeshDeformOperator   hclmeshmeshdeformoperator.h:147
namespace f4m_141dfc7b0 {
// The default constructor of hclMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (5).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc7b0 {
    NameString_141dfc7b0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfc7b0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator();
    virtual ~hclMeshMeshDeformOperator();
};

hclMeshMeshDeformOperator::hclMeshMeshDeformOperator()
{
    type = 5;
}
}   // namespace f4m_141dfc7b0

// @f4 0x141dfc850
// hclMeshMeshDeformOperator::~hclMeshMeshDeformOperator   hclmeshmeshdeformoperator.h:34
namespace f4m_141dfc860 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkStringPtr {
    const char* m_stringAndFlag;
};

void hkStringPtr_dtor(hkStringPtr* string) throw();

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hclOperator : public hkReferencedObject
{
public:
    virtual ~hclOperator() { hkStringPtr_dtor(&m_name); }

    hkStringPtr m_name;
    uint32_t m_operatorID;
};

struct hclMeshMeshDeformTriangleVertexWeights {
    char data[0x30];
};

class hclMeshMeshDeformOperator : public hclOperator
{
public:
    virtual ~hclMeshMeshDeformOperator() throw();

    hkArray<uint16_t> m_inputTrianglesSubset;
    hkArray<hclMeshMeshDeformTriangleVertexWeights> m_triangleVertexPairs;
    hkArray<uint16_t> m_triangleVertexStartForVertex;
};

// src: RTTI hclMeshMeshDeformOperator
hclMeshMeshDeformOperator::~hclMeshMeshDeformOperator() throw()
{
}
}   // namespace f4m_141dfc860

// @f4 0x141dfc9a0
// hclMeshMeshDeformOperator::`scalar deleting destructor'
namespace f4m_141dfc9b0 {
void hclMeshMeshDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclMeshMeshDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclMeshMeshDeformOperator(void* object, uint32_t flags) {
    hclMeshMeshDeformOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfc9b0

// @f4 0x142b0cb60
// `dynamic initializer for 'hclMeshMeshDeformOperatorClass''   hclmeshmeshdeformoperatorreflection.cpp:173
namespace f4m_142b0cb70 {
extern unsigned char hclMeshMeshDeformOperator_Default[];
extern unsigned char hclMeshMeshDeformOperatorEnums[];
extern unsigned char hclMeshMeshDeformOperatorClass_Members_f[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclMeshMeshDeformOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hclMeshMeshDeformOperatorClass()
{
    hkClass_ctor(hclMeshMeshDeformOperatorClass_f, "hclMeshMeshDeformOperator", hclOperatorClass, 104, 0, 0, hclMeshMeshDeformOperatorEnums, 1, hclMeshMeshDeformOperatorClass_Members_f, 10, hclMeshMeshDeformOperator_Default, 0, 0, 2);
}
}   // namespace f4m_142b0cb70

// @f4 0x142b0cbe0
// `dynamic initializer for 'hclMeshMeshDeformOperatorClass_Members''   hclmeshmeshdeformoperatorreflection.cpp:134
namespace f4m_142b0cbf0 {
extern uint64_t hclMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern uint64_t DAT_143860848;

// src: REASONED; Copies the static scalar value.
void init_hclMeshMeshDeformOperatorClass_Members() {
    DAT_143860848 = hclMeshMeshDeformOperatorScaleNormalBehaviourEnum;
}
}   // namespace f4m_142b0cbf0

// @f4 0x142b0cbf0
// `dynamic initializer for 'hclMeshMeshDeformOperatorTriangleVertexPairClass''   hclmeshmeshdeformoperatorreflection.cpp:96
namespace f4m_142b0cc00 {
// init_hclMeshMeshDeformOperatorTriangleVertexPairClass: static initialiser for the reflection class record of
// hclMeshMeshDeformOperatorTriangleVertexPair (object size 0x30, 4 members, with defaults).

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern hkClassRecord hclMeshMeshDeformOperatorTriangleVertexPairClass_f;
extern unsigned char hclMeshMeshDeformOperator_TriangleVertexPairClass_Members[];
extern unsigned char hclMeshMeshDeformOperatorTriangleVertexPair_Default[];

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hclMeshMeshDeformOperatorTriangleVertexPairClass()
{
    hkClass_ctor(&hclMeshMeshDeformOperatorTriangleVertexPairClass_f, "hclMeshMeshDeformOperatorTriangleVertexPair", 0, 0x30, 0, 0, 0, 0,
                  hclMeshMeshDeformOperator_TriangleVertexPairClass_Members, 4, hclMeshMeshDeformOperatorTriangleVertexPair_Default, 0, 0, 0);
}
}   // namespace f4m_142b0cc00

// @f4 0x142b0cc60
// `dynamic initializer for 'hclMeshMeshDeformOperatorTypeInfo''   hclmeshmeshdeformoperatorreflection.cpp:215
namespace f4m_142b0cc70 {
extern const void* hclMeshMeshDeformOperatorTypeInfo_f;
extern const void* DAT_146571fd8;
extern void (*DAT_146571fe0)();
extern void (*DAT_146571fe8)();
extern void* DAT_146571ff0;
extern unsigned __int64 DAT_146571ff8;
extern char DAT_142ddfa28[];
extern char DAT_142e89030[];
void* getVtablehclMeshMeshDeformOperator();
void finishLoadedObjecthclMeshMeshDeformOperator();
void cleanupLoadedObjecthclMeshMeshDeformOperator_f();

void init_hclMeshMeshDeformOperatorTypeInfo()
{
	void* pResult = getVtablehclMeshMeshDeformOperator();
	hclMeshMeshDeformOperatorTypeInfo_f = DAT_142ddfa28;
	DAT_146571fd8 = DAT_142e89030;
	DAT_146571fe0 = finishLoadedObjecthclMeshMeshDeformOperator;
	DAT_146571fe8 = cleanupLoadedObjecthclMeshMeshDeformOperator_f;
	DAT_146571ff0 = pResult;
	DAT_146571ff8 = 0x68;
}
}   // namespace f4m_142b0cc70
