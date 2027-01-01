#pragma once
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbBoneIndexArray;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbPinBonesGenerator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbNodeChildInfo;
template <class T, class U> class hkArray;

class hkbPinBonesGenerator : public hkbGenerator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbPinBonesGenerator);
    static const hkClass & staticClass();

    hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag)
        : hkbGenerator(flag), m_referenceFrameGenerator(flag), m_pinnedGenerator(flag), m_boneIndices(flag) {}

protected:
    hkbPinBonesGenerator(const hkbPinBonesGenerator &);
public:
    hkbPinBonesGenerator() : hkbGenerator(HKB_NODE_TYPE_PIN_BONE_GENERATOR), m_fraction(1.0f) {}
    virtual ~hkbPinBonesGenerator();
    virtual void collectBindables(hkbBindableCollector &);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> &, const hkbContext &);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbGenerator> m_referenceFrameGenerator;  // 0x88
    hkRefPtr<hkbGenerator> m_pinnedGenerator;  // 0x90
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;  // 0x98
    float m_fraction;  // 0xa0
};
