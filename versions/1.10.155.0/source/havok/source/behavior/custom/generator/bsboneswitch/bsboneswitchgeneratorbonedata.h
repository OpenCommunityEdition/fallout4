#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    BSBoneSwitchGeneratorBoneData(const BSBoneSwitchGeneratorBoneData &);
public:
    BSBoneSwitchGeneratorBoneData(hkFinishLoadedObjectFlag);
    BSBoneSwitchGeneratorBoneData();
    virtual void collectBindables(hkbBindableCollector &);
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_pGenerator;  // 0x30
    hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;  // 0x38
};
