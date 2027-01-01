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
