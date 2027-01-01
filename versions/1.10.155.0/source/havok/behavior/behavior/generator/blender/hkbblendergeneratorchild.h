#pragma once
#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBindableCollector;
class hkbBlenderGeneratorChild;
class hkbBoneWeightArray;
class hkbGenerator;
struct hkInternalClassMember;

class __declspec(align(16)) hkbBlenderGeneratorChild : public hkbBindable {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbBlenderGeneratorChild);
    static const hkClass & staticClass();
    hkbBlenderGeneratorChild(hkFinishLoadedObjectFlag flag) : hkbBindable(flag), m_boneWeights(flag) {}
private:
    hkbBlenderGeneratorChild(const hkbBlenderGeneratorChild &);
public:
    hkbBlenderGeneratorChild() : m_generator(0), m_weight(1.0f), m_worldFromModelWeight(1.0f) {}
    virtual ~hkbBlenderGeneratorChild();
    virtual void collectBindables(hkbBindableCollector &);
    float getBoneWeight(int) const;
    float getWorldFromModelWeight() const { return m_worldFromModelWeight; }
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_generator;  // 0x30
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;  // 0x38
    float m_weight;  // 0x40
    float m_worldFromModelWeight;  // 0x44
};
