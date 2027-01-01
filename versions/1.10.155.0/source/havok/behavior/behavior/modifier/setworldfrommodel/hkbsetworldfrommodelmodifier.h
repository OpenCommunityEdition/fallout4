#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
class hkbSetWorldFromModelModifier;
struct hkInternalClassMember;

class hkbSetWorldFromModelModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag);
    hkbSetWorldFromModelModifier(const hkbSetWorldFromModelModifier &);
    hkbSetWorldFromModelModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    static const hkInternalClassMember Members[0];
    hkVector4f m_translation;  // 0x60
    hkQuaternionf m_rotation;  // 0x70
    hkBool m_setTranslation;  // 0x80
    hkBool m_setRotation;  // 0x81
};
