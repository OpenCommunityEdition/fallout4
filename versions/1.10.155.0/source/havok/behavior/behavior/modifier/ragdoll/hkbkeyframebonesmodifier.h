#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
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
class hkbKeyframeBonesModifier;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbKeyframeBonesModifier : public hkbModifier {
public:
    struct KeyframeInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        KeyframeInfo(hkFinishLoadedObjectFlag);
        KeyframeInfo();
        static const hkInternalClassMember Members[0];
        hkVector4f m_keyframedPosition;  // 0x0
        hkQuaternionf m_keyframedRotation;  // 0x10
        short m_boneIndex;  // 0x20
        hkBool m_isValid;  // 0x22
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbKeyframeBonesModifier(hkFinishLoadedObjectFlag);
    hkbKeyframeBonesModifier(const hkbKeyframeBonesModifier &);
    hkbKeyframeBonesModifier();
    virtual ~hkbKeyframeBonesModifier();
    virtual void collectBindables(hkbBindableCollector &);
    virtual void activate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    void setKeyframedBone(int);
    static const hkInternalClassMember Members[0];
    hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator> m_keyframeInfo;  // 0x58
    hkRefPtr<hkbBoneIndexArray> m_keyframedBonesList;  // 0x68
};
