#pragma once
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBindableCollector;
class hkbBlenderGeneratorChild;
class hkbBoneWeightArray;
class hkbGenerator;
struct hkInternalClassMember;

class hkbBlenderGeneratorChild : public hkbBindable {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbBlenderGeneratorChild(hkFinishLoadedObjectFlag);
private:
    hkbBlenderGeneratorChild(const hkbBlenderGeneratorChild &);
public:
    hkbBlenderGeneratorChild();
    virtual ~hkbBlenderGeneratorChild();
    virtual void collectBindables(hkbBindableCollector &);
    float getBoneWeight(int) const;
    float getWorldFromModelWeight() const;
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_generator;  // 0x30
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;  // 0x38
    float m_weight;  // 0x40
    float m_worldFromModelWeight;  // 0x44
};
