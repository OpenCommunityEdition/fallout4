#pragma once
#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBoneWeightArray;
class hkbGenerator;
class hkbLayer;
struct hkInternalClassMember;

class hkbLayer : public hkbBindable {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbLayer);
    static const hkClass & staticClass();
    hkbLayer(hkFinishLoadedObjectFlag flag) : hkbBindable(flag), m_boneWeights(flag) {}
private:
    hkbLayer(const hkbLayer &);
public:

    hkbLayer()
        : m_generator(0), m_weight(1.0f), m_fadeInDuration(0.0f), m_fadeOutDuration(0.0f), m_onEventId(-1), m_offEventId(-1),
          m_onByDefault(false), m_useMotion(true), m_forceFullFadeDurations(false) {}

    virtual ~hkbLayer();
    float getBoneWeight(int) const;
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_generator;  // 0x30
    float m_weight;  // 0x38
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;  // 0x40
    float m_fadeInDuration;  // 0x48
    float m_fadeOutDuration;  // 0x4c
    int m_onEventId;  // 0x50
    int m_offEventId;  // 0x54
    hkBool m_onByDefault;  // 0x58
    hkBool m_useMotion;  // 0x59
    hkBool m_forceFullFadeDurations;  // 0x5a
};
