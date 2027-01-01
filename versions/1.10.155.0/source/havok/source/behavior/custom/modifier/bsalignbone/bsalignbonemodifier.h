#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class BSAlignBoneModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class BSAlignBoneModifier : public hkbModifier {
public:
    enum CONTEXT {
        None,
        WeaponGrip,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSAlignBoneModifier(const BSAlignBoneModifier &);
public:
    BSAlignBoneModifier(hkFinishLoadedObjectFlag);
    BSAlignBoneModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkEnum<BSAlignBoneModifier::CONTEXT, signed char> m_context;  // 0x58
    short m_boneIndex;  // 0x5a
    hkStringPtr m_targetName;  // 0x60
    hkBool m_rotation;  // 0x68
    hkBool m_translation;  // 0x69
    hkBool m_mirrored;  // 0x6a
    short m_weaponBoneIndex;  // 0x6c
    short m_weaponMirroredBoneIndex;  // 0x6e
    hkBool m_debugVisuals;  // 0x70
    hkBool m_debugMode;  // 0x71
    hkVector4f m_debugTargetLocation;  // 0x80
    hkQuaternionf m_debugTargetRotation;  // 0x90
private:
    hkBool m_hasTarget;  // 0xa0
    hkQsTransformf m_targetMS;  // 0xb0
};
