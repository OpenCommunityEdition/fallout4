#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBindableCollector;
class hkbBoneIndexArray;
class hkbJigglerGroup;
struct hkInternalClassMember;

class hkbJigglerGroup : public hkbBindable {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbJigglerGroup(hkFinishLoadedObjectFlag);
    hkbJigglerGroup(const hkbJigglerGroup &);
    hkbJigglerGroup();
    virtual ~hkbJigglerGroup();
    virtual void collectBindables(hkbBindableCollector &);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;  // 0x30
    float m_mass;  // 0x38
    float m_stiffness;  // 0x3c
    float m_damping;  // 0x40
    float m_maxElongation;  // 0x44
    float m_maxCompression;  // 0x48
    hkBool m_propagateToChildren;  // 0x4c
    hkBool m_affectSiblings;  // 0x4d
    hkBool m_rotateBonesForSkinning;  // 0x4e
    hkBool m_pad[5];  // 0x4f
};
