#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkBool;
class hkMatrix4f;
class hkVector4f;
struct hclVectorBuffer;
struct hkPackedVector3;

namespace hclNSObjectSpaceDeformer {

struct IgnoreComponent {
    struct BlendData;
    struct BlockData {
        BlockData(const hkPackedVector3 *);
        void next();
    };
    struct VertexData {
        void initBlend();
        void blend(hclNSObjectSpaceDeformer::IgnoreComponent::BlendData &, const hkVector4f &);
    };
    struct BlendData {
        void unpack(const hclNSObjectSpaceDeformer::IgnoreComponent::BlockData &);
        void transformDirection(const hkMatrix4f &);
        void transformPosition(const hkMatrix4f &);
    };
    IgnoreComponent(const hclVectorBuffer &, unsigned short, unsigned short, unsigned short, hkBool);
    IgnoreComponent(const hclVectorBuffer &, unsigned short, unsigned short);
    void store(unsigned short, hclNSObjectSpaceDeformer::IgnoreComponent::BlendData &) const;
    void store(unsigned short, hclNSObjectSpaceDeformer::IgnoreComponent::VertexData &) const;
    void nextBatch();
};

struct BaseComponent {
    struct BlendData;
    struct VertexData {
        void initBlend();
        void blend(hclNSObjectSpaceDeformer::BaseComponent::BlendData &, const hkVector4f &);
        hkVector4f m_blendValue;  // 0x0
    };
    struct BlendData {
        void transformDirection(const hkMatrix4f &);
        void transformPosition(const hkMatrix4f &);
        hkVector4f m_component;  // 0x0
    };
};

struct PackedBlockData {
    PackedBlockData(const hkPackedVector3 *currentPacked) : m_currentPacked(currentPacked) {}
    void next();
    void unpack(hclNSObjectSpaceDeformer::IgnoreComponent::BlendData &);
    void unpack(hclNSObjectSpaceDeformer::BaseComponent::BlendData &);
    const hkPackedVector3 * m_currentPacked;  // 0x0
};

struct UnpackedBlockData {
    UnpackedBlockData(const hkVector4f *currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
    void next();
    void unpack(hclNSObjectSpaceDeformer::IgnoreComponent::BlendData &);
    void unpack(hclNSObjectSpaceDeformer::BaseComponent::BlendData &);
    const hkVector4f * m_currentUnpacked;  // 0x0
};

struct SIMDComponent : public hclNSObjectSpaceDeformer::BaseComponent {
    SIMDComponent(const hclVectorBuffer &, unsigned short, unsigned short);
    void store(unsigned short, hclNSObjectSpaceDeformer::BaseComponent::BlendData &) const;
    void store(unsigned short, hclNSObjectSpaceDeformer::BaseComponent::VertexData &) const;
    void nextBatch();
    const hclVectorBuffer & m_vectorBuffer;  // 0x0
};

struct PPUComponent : public hclNSObjectSpaceDeformer::SIMDComponent {
    PPUComponent(const hclVectorBuffer &, unsigned short, unsigned short);
    void store(unsigned short, hclNSObjectSpaceDeformer::BaseComponent::BlendData &) const;
    void store(unsigned short, hclNSObjectSpaceDeformer::BaseComponent::VertexData &) const;
    void nextBatch();
    unsigned short m_currentBaseIndex;  // 0x8
    unsigned short m_batchSize;  // 0xa
};

struct FloatComponent : public hclNSObjectSpaceDeformer::BaseComponent {
    FloatComponent(const hclVectorBuffer &, unsigned short, unsigned short);
    void store(unsigned short, hclNSObjectSpaceDeformer::BaseComponent::BlendData &) const;
    void store(unsigned short, hclNSObjectSpaceDeformer::BaseComponent::VertexData &) const;
    void nextBatch();
    const hclVectorBuffer & m_vectorBuffer;  // 0x0
};

}  // namespace hclNSObjectSpaceDeformer
