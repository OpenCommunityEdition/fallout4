#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b8cc0
// hkaAnimationBinding::hkaAnimationBinding   hkaanimationbinding.inl:32
namespace f4m_1418b8cd0 {
// src: PC_PDB_2019 0x1418b8cd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkaAnimationBinding(hkFinishLoadedObjectFlag);

    hkStringPtr m_originalSkeletonName;   // 10
    uint8_t m_animation[0x8];   // 18 hkRefPtr<hkaAnimation>
    uint8_t m_transformTrackToBoneIndices[0x10];   // 20 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_floatTrackToFloatSlotIndices[0x10];   // 30 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_partitionIndices[0x10];   // 40 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_blendHint[0x8];   // 50 hkEnum<enum hkaAnimationBinding::BlendHint,signed char>
};

hkaAnimationBinding::hkaAnimationBinding(hkFinishLoadedObjectFlag flag)
    : m_originalSkeletonName(flag)
{
}
}   // namespace f4m_1418b8cd0
