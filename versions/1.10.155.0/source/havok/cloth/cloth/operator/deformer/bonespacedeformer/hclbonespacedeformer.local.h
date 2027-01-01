#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkBool;
class hkMatrix4f;
class hkVector4f;
struct hclVectorBuffer;
struct hkPackedVector3;

namespace hclNSBoneSpaceDeformer {

struct IgnoreComponent {
    struct BlendData;
    struct BlockData {
        BlockData(const hkPackedVector3 *);
        void next();
    };
    struct VertexData {
        void initBlend();
        void blend(hclNSBoneSpaceDeformer::IgnoreComponent::BlendData &);
    };
    struct BlendData {
        void unpack(const hclNSBoneSpaceDeformer::IgnoreComponent::BlockData &);
        void transform(const hkMatrix4f &);
    };
    IgnoreComponent(const hclVectorBuffer &, unsigned short, unsigned short, unsigned short, hkBool);
    IgnoreComponent(const hclVectorBuffer &, unsigned short, unsigned short);
    void store(unsigned int, hclNSBoneSpaceDeformer::IgnoreComponent::BlendData &) const;
    void store(unsigned int, hclNSBoneSpaceDeformer::IgnoreComponent::VertexData &) const;
    void nextBatch();
};

struct BaseComponent {
    struct BlendData;
    struct VertexData {
        void initBlend();
        void blend(hclNSBoneSpaceDeformer::BaseComponent::BlendData &);
        hkVector4f m_blendValue;  // 0x0
    };
    struct BlendData {
        void transform(const hkMatrix4f &);
        hkVector4f m_component;  // 0x0
    };
};

struct PackedBlockData {
    PackedBlockData(const hkPackedVector3 *currentPacked) : m_currentPacked(currentPacked) {}
    void next();
    void unpack(hclNSBoneSpaceDeformer::IgnoreComponent::BlendData &);
    void unpack(hclNSBoneSpaceDeformer::BaseComponent::BlendData &);
    const hkPackedVector3 * m_currentPacked;  // 0x0
};

struct UnpackedBlockData {
    UnpackedBlockData(const hkVector4f *currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
    void next();
    void unpack(hclNSBoneSpaceDeformer::IgnoreComponent::BlendData &);
    void unpack(hclNSBoneSpaceDeformer::BaseComponent::BlendData &);
    const hkVector4f * m_currentUnpacked;  // 0x0
};

struct SIMDComponent : public hclNSBoneSpaceDeformer::BaseComponent {
    SIMDComponent(const hclVectorBuffer &, unsigned short, unsigned short);
    void store(unsigned int, const hkVector4f &) const;
    void store(unsigned int, hclNSBoneSpaceDeformer::BaseComponent::BlendData &) const;
    void store(unsigned int, hclNSBoneSpaceDeformer::BaseComponent::VertexData &) const;
    void nextBatch();
    const hclVectorBuffer & m_vectorBuffer;  // 0x0
};

struct PPUComponent : public hclNSBoneSpaceDeformer::SIMDComponent {
    PPUComponent(const hclVectorBuffer &, unsigned short, unsigned short);
    void store(unsigned int, const hkVector4f &) const;
    void store(unsigned int, hclNSBoneSpaceDeformer::BaseComponent::BlendData &) const;
    void store(unsigned int, hclNSBoneSpaceDeformer::BaseComponent::VertexData &) const;
    void nextBatch();
    unsigned short m_currentBaseIndex;  // 0x8
    unsigned short m_batchSize;  // 0xa
};

struct FloatComponent : public hclNSBoneSpaceDeformer::BaseComponent {
    FloatComponent(const hclVectorBuffer &, unsigned short, unsigned short);
    void store(unsigned int, const hkVector4f &) const;
    void store(unsigned int, hclNSBoneSpaceDeformer::BaseComponent::BlendData &) const;
    void store(unsigned int, hclNSBoneSpaceDeformer::BaseComponent::VertexData &) const;
    void nextBatch();
    const hclVectorBuffer & m_vectorBuffer;  // 0x0
};

}  // namespace hclNSBoneSpaceDeformer
