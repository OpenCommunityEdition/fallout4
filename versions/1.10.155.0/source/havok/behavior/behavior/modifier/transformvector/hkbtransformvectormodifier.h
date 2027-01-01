#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
class hkbTransformVectorModifier;
struct hkInternalClassMember;

class hkbTransformVectorModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbTransformVectorModifier(hkFinishLoadedObjectFlag);
    hkbTransformVectorModifier(const hkbTransformVectorModifier &);
    hkbTransformVectorModifier();
    virtual void activate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkQuaternionf m_rotation;  // 0x60
    hkVector4f m_translation;  // 0x70
    hkVector4f m_vectorIn;  // 0x80
    hkVector4f m_vectorOut;  // 0x90
    hkBool m_rotateOnly;  // 0xa0
    hkBool m_inverse;  // 0xa1
    hkBool m_computeOnActivate;  // 0xa2
    hkBool m_computeOnModify;  // 0xa3
};
