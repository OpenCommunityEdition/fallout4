#pragma once
#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/common/base/types/hkrefptr.h"

class BSBoneSwitchGeneratorBoneData;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBindableCollector;
class hkbBoneWeightArray;
class hkbGenerator;
struct hkInternalClassMember;

class BSBoneSwitchGeneratorBoneData : public hkbBindable {
public:
    HK_DECLARE_CLASS_ALLOCATOR(BSBoneSwitchGeneratorBoneData);
    static const hkClass & staticClass();
private:
    BSBoneSwitchGeneratorBoneData(const BSBoneSwitchGeneratorBoneData &);
public:
    BSBoneSwitchGeneratorBoneData(hkFinishLoadedObjectFlag flag) : hkbBindable(flag), m_spBoneWeight(flag) {}
    BSBoneSwitchGeneratorBoneData() : m_pGenerator(0) {}
    virtual void collectBindables(hkbBindableCollector &);
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_pGenerator;  // 0x30
    hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;  // 0x38
};
