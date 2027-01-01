#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141f499f0
// hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes   hkbcustomtestgenerator.cpp:38
namespace f4m_141f49a00 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
    const char* m_stringAndFlag;
};

class hkbCustomTestGeneratorHiddenTypes_FUN_141f49940
{
public:
    hkbCustomTestGeneratorHiddenTypes_FUN_141f49940(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorHiddenTypes_FUN_141f49940();
    char pad08[0x98 - 8];
};

// src: RTTI
class hkbCustomTestGeneratorSimpleTypes : public hkbCustomTestGeneratorHiddenTypes_FUN_141f49940
{
public:
    hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorSimpleTypes();
    char pad98[0xb8 - 0x98];
    hkStringPtr m_simpleTypeHkStringPtr;    // 0xb8
    char padc0[0x100 - 0xc0];
};

// src: PC_PDB_2019 0x141f49a00
hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorHiddenTypes_FUN_141f49940(flag), m_simpleTypeHkStringPtr(flag)
{
}
}   // namespace f4m_141f49a00

// @f4 0x141f49b00
// hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase   hkbcustomtestgenerator.cpp:63
namespace f4m_141f49b10 {
// A behavior graph node that produces a pose.  src: PC_PDB_2019 (class name)
class hkbGenerator : public hkReferencedObject {
};
// A behavior graph node that changes a pose.  src: PC_PDB_2019 (class name)
class hkbModifier : public hkReferencedObject {
};
// A custom id selector of the behavior tools.  src: PC_PDB_2019 (class name)
class hkbCustomIdSelector : public hkReferencedObject {
};
// A test generator with members of many Havok types.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorComplexTypes : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorComplexTypes(const hkbCustomTestGeneratorComplexTypes& gen);
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkUint8 m_complexTypes[0x170];
};

// A test generator with pointer, counted-pointer and array members.  src: PC_PDB_2019 (class name, field names and types of 0x141f49b10)
struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    // src: PC_PDB_2019 0x141f49b10
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase& gen);

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;                                                            // +180
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;                                                // +188
    hkbModifier* m_nestedTypeHkbModifierPtr;                                                              // +190
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;                                                  // +198
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;                                              // +1A0
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;                                  // +1A8
    hkArray<bool, hkContainerHeapAllocator> m_nestedTypeArrayBool;                                        // +1B0
    hkArray<hkBool, hkContainerHeapAllocator> m_nestedTypeArrayHkBool;                                    // +1C0
    hkArray<const char*, hkContainerHeapAllocator> m_nestedTypeArrayCString;                              // +1D0
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_nestedTypeArrayHkStringPtr;                          // +1E0
    hkArray<signed char, hkContainerHeapAllocator> m_nestedTypeArrayHkInt8;                               // +1F0
    hkArray<short, hkContainerHeapAllocator> m_nestedTypeArrayHkInt16;                                    // +200
    hkArray<int, hkContainerHeapAllocator> m_nestedTypeArrayHkInt32;                                      // +210
    hkArray<unsigned char, hkContainerHeapAllocator> m_nestedTypeArrayHkUint8;                            // +220
    hkArray<unsigned short, hkContainerHeapAllocator> m_nestedTypeArrayHkUint16;                          // +230
    hkArray<unsigned int, hkContainerHeapAllocator> m_nestedTypeArrayHkUint32;                            // +240
    hkArray<float, hkContainerHeapAllocator> m_nestedTypeArrayHkReal;                                     // +250
    hkArray<hkbGenerator*, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorPtr;                    // +260
    hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorRefPtr;        // +270
    hkArray<hkbModifier*, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierPtr;                      // +280
    hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierRefPtr;          // +290
    hkArray<hkbCustomIdSelector*, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorPtr;      // +2A0
    hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorRefPtr;  // +2B0
};

// src: PC_PDB_2019 0x141f49b10
hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase(
    const hkbCustomTestGeneratorNestedTypesBase& gen) :
    hkbCustomTestGeneratorComplexTypes(gen), m_nestedTypeHkbGeneratorPtr(gen.m_nestedTypeHkbGeneratorPtr),
    m_nestedTypeHkbGeneratorRefPtr(gen.m_nestedTypeHkbGeneratorRefPtr),
    m_nestedTypeHkbModifierPtr(gen.m_nestedTypeHkbModifierPtr),
    m_nestedTypeHkbModifierRefPtr(gen.m_nestedTypeHkbModifierRefPtr),
    m_nestedTypeHkbCustomIdSelectorPtr(gen.m_nestedTypeHkbCustomIdSelectorPtr),
    m_nestedTypeHkbCustomIdSelectorRefPtr(gen.m_nestedTypeHkbCustomIdSelectorRefPtr)
{
    m_nestedTypeArrayBool = gen.m_nestedTypeArrayBool;
    m_nestedTypeArrayHkBool = gen.m_nestedTypeArrayHkBool;
    m_nestedTypeArrayCString = gen.m_nestedTypeArrayCString;
    m_nestedTypeArrayHkStringPtr = gen.m_nestedTypeArrayHkStringPtr;
    m_nestedTypeArrayHkInt8 = gen.m_nestedTypeArrayHkInt8;
    m_nestedTypeArrayHkInt16 = gen.m_nestedTypeArrayHkInt16;
    m_nestedTypeArrayHkInt32 = gen.m_nestedTypeArrayHkInt32;
    m_nestedTypeArrayHkUint8 = gen.m_nestedTypeArrayHkUint8;
    m_nestedTypeArrayHkUint16 = gen.m_nestedTypeArrayHkUint16;
    m_nestedTypeArrayHkUint32 = gen.m_nestedTypeArrayHkUint32;
    m_nestedTypeArrayHkReal = gen.m_nestedTypeArrayHkReal;
    m_nestedTypeArrayHkbGeneratorPtr = gen.m_nestedTypeArrayHkbGeneratorPtr;
    m_nestedTypeArrayHkbGeneratorRefPtr = gen.m_nestedTypeArrayHkbGeneratorRefPtr;
    m_nestedTypeArrayHkbModifierPtr = gen.m_nestedTypeArrayHkbModifierPtr;
    m_nestedTypeArrayHkbModifierRefPtr = gen.m_nestedTypeArrayHkbModifierRefPtr;
    m_nestedTypeArrayHkbCustomIdSelectorPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorPtr;
    m_nestedTypeArrayHkbCustomIdSelectorRefPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
}
}   // namespace f4m_141f49b10

// @f4 0x141f4ade0
// hkbCustomTestGeneratorNestedTypes::hkbCustomTestGeneratorNestedTypes   hkbcustomtestgenerator.cpp:110
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141f4adf0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned


    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
class hkbEventPayload : public hkReferencedObject {
};
// An event with its payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(int id) { m_id = id; }
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
// An event as stored in a behavior file.  src: modding community (Buffout 4 PDB)
class hkbEventProperty : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other.m_id) { m_payload = other.m_payload.val(); }
};
// A test generator with pointer, counted-pointer and array members.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorNestedTypesBase : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorNestedTypesBase();
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase& gen);
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorNestedTypesBase& operator=(const hkbCustomTestGeneratorNestedTypesBase& other);
    uint8_t pad10[0x2b0];
};

// A test generator that also holds nested-types objects.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorNestedTypes : public hkbCustomTestGeneratorNestedTypesBase {
    // src: PC_PDB_2019 0x141f4adf0
    hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes& gen);

    hkbCustomTestGeneratorNestedTypesBase m_nestedTypeStruct;                                       // +2C0
    hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator> m_nestedTypeArrayStruct;  // +580
};

// src: PC_PDB_2019 0x141f4adf0
hkbCustomTestGeneratorNestedTypes::hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes& gen) :
    hkbCustomTestGeneratorNestedTypesBase(gen)
{
    m_nestedTypeStruct = gen.m_nestedTypeStruct;
    m_nestedTypeArrayStruct = gen.m_nestedTypeArrayStruct;
}
}   // namespace f4m_141f4adf0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f4af80
// hkbCustomTestGeneratorNestedTypes::hkbCustomTestGeneratorNestedTypes   hkbcustomtestgenerator.cpp:118
namespace f4m_141f4af90 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// src: RTTI
class hkbCustomTestGeneratorNestedTypesBase
{
public:
    hkbCustomTestGeneratorNestedTypesBase(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad08[0x2c0 - 8];
};

// src: RTTI
class hkbCustomTestGeneratorNestedTypes : public hkbCustomTestGeneratorNestedTypesBase
{
public:
    hkbCustomTestGeneratorNestedTypes(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorNestedTypes();
    hkbCustomTestGeneratorNestedTypesBase m_nestedTypeStruct;   // 0x2c0
};

// src: PC_PDB_2019 0x141f4af90
hkbCustomTestGeneratorNestedTypes::hkbCustomTestGeneratorNestedTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorNestedTypesBase(flag), m_nestedTypeStruct(flag)
{
}
}   // namespace f4m_141f4af90

// @f4 0x141f4afc0
// hkbCustomTestGeneratorBoneTypes::hkbCustomTestGeneratorBoneTypes   hkbcustomtestgenerator.cpp:124
namespace f4m_141f4afd0 {
extern void hkString_memCpy(void* destination, const void* source, int bytes);

struct hkbCustomTestGeneratorNestedTypes {
    virtual ~hkbCustomTestGeneratorNestedTypes();
    hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes&);
    char nestedFields[1416];
};
class hkbBindable : public hkReferencedObject {
public:
    void* m_variableBindingSet;
    char bindingState[24];
};
class hkbBoneWeightArray : public hkbBindable {
public:
    hkArray<float> m_boneWeights;
    hkbBoneWeightArray(const hkbBoneWeightArray&);
};
class hkbBoneIndexArray : public hkbBindable {
public:
    hkArray<short> m_boneIndices;
    hkbBoneIndexArray(const hkbBoneIndexArray&);
};
struct hkbCustomTestGeneratorBoneTypes : hkbCustomTestGeneratorNestedTypes {
    bool m_boneHiddenTypeCopyStart;
    short m_oldBoneIndex, m_oldBoneIndexNoVar, m_boneIndex, m_boneIndexNoVar;
    short m_boneChainIndex0, m_boneChainIndex1, m_boneChainIndex2;
    short m_boneContractIndex0, m_boneContractIndex1, m_boneContractIndex2;
    bool m_boneHiddenTypeCopyEnd;
    hkRefPtr<hkbBoneWeightArray> m_boneWeightArray;
    hkRefPtr<hkbBoneIndexArray> m_boneIndexArray;
    hkbCustomTestGeneratorBoneTypes(const hkbCustomTestGeneratorBoneTypes&);
    virtual ~hkbCustomTestGeneratorBoneTypes();
};
// src: PC_PDB_2019 0x141f4afd0
hkbCustomTestGeneratorBoneTypes::hkbCustomTestGeneratorBoneTypes(const hkbCustomTestGeneratorBoneTypes& gen)
    : hkbCustomTestGeneratorNestedTypes(gen)
{
    hkString_memCpy(&m_boneHiddenTypeCopyStart, &gen.m_boneHiddenTypeCopyStart, 23);
    if (gen.m_boneWeightArray && gen.m_boneWeightArray->m_variableBindingSet)
        m_boneWeightArray.setAndDontIncrementRefCount(new hkbBoneWeightArray(*gen.m_boneWeightArray));
    else
        m_boneWeightArray = gen.m_boneWeightArray;
    if (gen.m_boneIndexArray && gen.m_boneIndexArray->m_variableBindingSet)
        m_boneIndexArray.setAndDontIncrementRefCount(new hkbBoneIndexArray(*gen.m_boneIndexArray));
    else
        m_boneIndexArray = gen.m_boneIndexArray;
}
}   // namespace f4m_141f4afd0

// @f4 0x141f4b3e0
// hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes   hkbcustomtestgenerator.cpp:184
namespace f4m_141f4b3f0 {
// src: PC_PDB_2019 0x141f4b3f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

struct hkbCustomTestGeneratorBoneTypes
{
public:
    hkbCustomTestGeneratorBoneTypes(hkFinishLoadedObjectFlag);
    virtual ~hkbCustomTestGeneratorBoneTypes();
    uint8_t pad08[0x5b8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes
{
public:
    hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag);

    void* m_annotatedTypeCStringFilename;   // 5C0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrFilename;   // 5C8
    void* m_annotatedTypeCStringScript;   // 5D0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrScript;   // 5D8
    void* m_annotatedTypeCStringBoneAttachment;   // 5E0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrBoneAttachment;   // 5E8
    void* m_annotatedTypeCStringLocalFrame;   // 5F0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrLocalFrame;   // 5F8
    bool m_annotatedHiddenTypeCopyStart;   // 600
    int m_annotatedTypeHkInt32EventID;   // 604
    int m_annotatedTypeHkInt32VariableIndex;   // 608
    int m_annotatedTypeHkInt32AttributeIndex;   // 60C
    float m_annotatedTypeHkRealTime;   // 610
    bool m_annotatedTypeBoolNoVar;   // 614
    uint8_t m_annotatedTypeHkBoolNoVar[0x1];   // 615 hkBool
    char m_annotatedTypeHkInt8NoVar;   // 616
    short m_annotatedTypeHkInt16NoVar;   // 618
    int m_annotatedTypeHkInt32NoVar;   // 61C
    unsigned char m_annotatedTypeHkUint8NoVar;   // 620
    unsigned short m_annotatedTypeHkUint16NoVar;   // 622
    unsigned int m_annotatedTypeHkUint32NoVar;   // 624
    float m_annotatedTypeHkRealNoVar;   // 628
    bool m_annotatedTypeBoolOutput;   // 62C
    uint8_t m_annotatedTypeHkBoolOutput[0x1];   // 62D hkBool
    char m_annotatedTypeHkInt8Output;   // 62E
    short m_annotatedTypeHkInt16Output;   // 630
    int m_annotatedTypeHkInt32Output;   // 634
    unsigned char m_annotatedTypeHkUint8Output;   // 638
    unsigned short m_annotatedTypeHkUint16Output;   // 63A
    unsigned int m_annotatedTypeHkUint32Output;   // 63C
    float m_annotatedTypeHkRealOutput;   // 640
    bool m_annotatedHiddenTypeBool;   // 644
    uint8_t m_annotatedHiddenTypeHkBool[0x3];   // 645 hkBool
    void* m_annotatedHiddenTypeCString1;   // 648 const char*
    hkStringPtr m_annotatedHiddenTypeHkStringPtr1;   // 650
    void* m_annotatedHiddenTypeCString2;   // 658 const char*
    hkStringPtr m_annotatedHiddenTypeHkStringPtr2;   // 660
    char m_annotatedHiddenTypeHkInt8;   // 668
    short m_annotatedHiddenTypeHkInt16;   // 66A
    int m_annotatedHiddenTypeHkInt32;   // 66C
    unsigned char m_annotatedHiddenTypeHkUint8;   // 670
    unsigned short m_annotatedHiddenTypeHkUint16;   // 672
    unsigned int m_annotatedHiddenTypeHkUint32;   // 674
    bool m_annotatedHiddenTypeCopyEnd;   // 678
};

hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorBoneTypes(flag), m_annotatedTypeHkStringPtrFilename(flag), m_annotatedTypeHkStringPtrScript(flag), m_annotatedTypeHkStringPtrBoneAttachment(flag), m_annotatedTypeHkStringPtrLocalFrame(flag), m_annotatedHiddenTypeHkStringPtr1(flag), m_annotatedHiddenTypeHkStringPtr2(flag)
{
}
}   // namespace f4m_141f4b3f0

// @f4 0x141f4f350
// hkbCustomTestGenerator::`scalar deleting destructor'
namespace f4m_141f4f360 {
// src: PC_PDB_2019 0x141f4f360
// hkbCustomTestGenerator's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x10];
};

class hkbCustomTestGeneratorBoneTypes : public hkReferencedObject
{
public:
    virtual ~hkbCustomTestGeneratorBoneTypes();

    uint8_t unk10[0x5c8 - 0x10];
};

class __declspec(novtable) hkbCustomTestGenerator : public hkbCustomTestGeneratorBoneTypes
{
public:
    virtual ~hkbCustomTestGenerator() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbCustomTestGenerator) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbCustomTestGenerator_scalar_deleting_destructor(unsigned int auiFlags);

    hkStringPtr m_member5c8;
    hkStringPtr m_member5d8;
    hkStringPtr m_member5e8;
    hkStringPtr m_member5f8;
    uint8_t unk608[0x650 - 0x608];
    hkStringPtr m_member650;
    hkStringPtr m_member660;
    uint8_t unk670[0x690 - 0x670];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbCustomTestGenerator::hkbCustomTestGenerator_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkbCustomTestGenerator::~hkbCustomTestGenerator();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141f4f360

// @f4 0x141f4f400
// hkbCustomTestGeneratorAnnotatedTypes::`scalar deleting destructor'
namespace f4m_141f4f410 {
// src: PC_PDB_2019 0x141f4f410
// hkbCustomTestGeneratorAnnotatedTypes's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x10];
};

class hkbCustomTestGeneratorBoneTypes : public hkReferencedObject
{
public:
    virtual ~hkbCustomTestGeneratorBoneTypes();

    uint8_t unk10[0x5c8 - 0x10];
};

class __declspec(novtable) hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes
{
public:
    virtual ~hkbCustomTestGeneratorAnnotatedTypes() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbCustomTestGeneratorAnnotatedTypes) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_destructor(unsigned int auiFlags);

    hkStringPtr m_member5c8;
    hkStringPtr m_member5d8;
    hkStringPtr m_member5e8;
    hkStringPtr m_member5f8;
    uint8_t unk608[0x650 - 0x608];
    hkStringPtr m_member650;
    hkStringPtr m_member660;
    uint8_t unk670[0x680 - 0x670];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkbCustomTestGeneratorAnnotatedTypes::~hkbCustomTestGeneratorAnnotatedTypes();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141f4f410
