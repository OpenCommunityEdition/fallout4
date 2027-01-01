#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141f80250
// hclBoneSpaceSkinOperator::hclBoneSpaceSkinOperator   hclbonespaceskinoperatorcpu.cpp:22
namespace f4m_141f80260 {
extern "C" void* DAT_142e858f8;
extern "C" void* DAT_142e86168;
extern "C" void hkStringPtr_ctor(void* self, const char* s);
extern "C" void* hkStringPtr_op_assign(void* self, const char* s);

struct hkStringPtr {
    const char* m_stringAndFlag;
    hkStringPtr(const char* s) { hkStringPtr_ctor(this, s); }
    hkStringPtr& operator=(const char* s) { hkStringPtr_op_assign(this, s); return *this; }
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hclOperator {
    virtual void Dummy() {}
    uint32_t m_memSizeAndFlags;
    uint32_t m_pad;
    hkStringPtr m_name;
    int m_type;

    hclOperator(int type) : m_memSizeAndFlags(0xffff0001), m_name(0), m_type(type) {
        ((void**)this)[0] = &DAT_142e858f8;
    }
};

struct hclBoneSpaceDeformer {
    hkArray<uint8_t> m_fourBlendEntries;
    hkArray<uint8_t> m_threeBlendEntries;
    hkArray<uint8_t> m_twoBlendEntries;
    hkArray<uint8_t> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint64_t m_pad;
};

class hclBoneSpaceSkinOperator : public hclOperator {
public:
    virtual void Dummy() {}
    hkArray<uint16_t> m_transformSubset;
    uint32_t m_outputBufferIndex;
    uint32_t m_transformSetIndex;
    hclBoneSpaceDeformer m_boneSpaceDeformer;

    hclBoneSpaceSkinOperator(int type);
};

hclBoneSpaceSkinOperator::hclBoneSpaceSkinOperator(int type)
    : hclOperator(type)
    , m_outputBufferIndex(0)
    , m_transformSetIndex(0)
{
    m_name = "Skin Operator";
}
}   // namespace f4m_141f80260

// @f4 0x141f80320
// hclBoneSpaceSkinOperator::~hclBoneSpaceSkinOperator   hclbonespaceskinoperatorcpu.cpp:27
namespace f4m_141f80330 {
// src: RTTI (class names)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(void* p) throw();

struct hkStringPtr_FUN_1414b01c0
{
    ~hkStringPtr_FUN_1414b01c0() throw();
    void* data;
};

struct Member_FUN_141df6320
{
    ~Member_FUN_141df6320() throw();
    char pad[0x10];
};

struct ByteArray_141f80330
{
    ~ByteArray_141f80330() throw()
    {
        count = 0;
        const uint32_t capacity = capacityAndFlags;
        if ((int32_t)capacity >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(data, (capacity & 0x3fffffff) * 2);
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    void* data;                 // 0x20
    int count;                  // 0x28
    uint32_t capacityAndFlags;  // 0x2c
};

class hclOperator : public hkBaseObject
{
public:
    virtual ~hclOperator() throw() {}

    char pad08[8];
    hkStringPtr_FUN_1414b01c0 name;     // 0x10
    char pad18[8];
};

class hclBoneSpaceSkinOperator : public hclOperator
{
public:
    virtual ~hclBoneSpaceSkinOperator() throw();

    ByteArray_141f80330 array;          // 0x20
    char pad30[8];
    Member_FUN_141df6320 member;        // 0x38
};

// src: RTTI (class name)
hclBoneSpaceSkinOperator::~hclBoneSpaceSkinOperator() throw()
{
}
}   // namespace f4m_141f80330

// @f4 0x141f803b0
// hclBoneSpaceSkinOperator::getTransformSetUsage   hclbonespaceskinoperatorcpu.cpp:32
namespace f4m_141f803c0 {
// src: RTTI (hclBoneSpaceSkinOperator) and Havok Cloth's operator shape. Virtual slot 8: registers which transforms
// of the transform set (+0x34) the operator reads: each listed bone index when the subset (+0x20) is non-empty,
// otherwise everything the member at +0x38 describes. Real Havok names unknown.

struct hclTransformSetUsage141f803c0;
void hclTransformSetUsageTracker_flagTransformRead(hclTransformSetUsage141f803c0* usage, uint32_t transformSetIndex, uint32_t transformIndex,
                   uint32_t flags);

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f803c0
{
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Skinning141f803c0
{
    void hclBoneSpaceDeformer_flagTransformsRead(hclTransformSetUsage141f803c0* usage, uint32_t transformSetIndex);
};

// src: RTTI (hclBoneSpaceSkinOperator)
class hclBoneSpaceSkinOperator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void UpdateTransformUsage(hclTransformSetUsage141f803c0* usage);   // slot 8

    char unk08[0x20 - 0x08];
    hkArray141f803c0<uint16_t> m_transformSubset;   // 20
    uint32_t unk30;                                // 30
    uint32_t m_transformSetIndex;                  // 34
    Skinning141f803c0 m_skinning;                  // 38
};

void hclBoneSpaceSkinOperator::UpdateTransformUsage(hclTransformSetUsage141f803c0* usage)
{
    const int numTransforms = m_transformSubset.getSize();
    if (numTransforms > 0) {
        for (int i = 0; i < numTransforms; i++)
            hclTransformSetUsageTracker_flagTransformRead(usage, m_transformSetIndex, m_transformSubset[i], 0);
    } else {
        m_skinning.hclBoneSpaceDeformer_flagTransformsRead(usage, m_transformSetIndex);
    }
}
}   // namespace f4m_141f803c0
