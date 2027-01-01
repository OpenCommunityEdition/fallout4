#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbCombineTransformsModifier;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbCombineTransformsModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCombineTransformsModifier(hkFinishLoadedObjectFlag);
protected:
    hkbCombineTransformsModifier(const hkbCombineTransformsModifier &);
public:
    hkbCombineTransformsModifier();
    virtual void activate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_translationOut;  // 0x60
    hkQuaternionf m_rotationOut;  // 0x70
    hkVector4f m_leftTranslation;  // 0x80
    hkQuaternionf m_leftRotation;  // 0x90
    hkVector4f m_rightTranslation;  // 0xa0
    hkQuaternionf m_rightRotation;  // 0xb0
    hkBool m_invertLeftTransform;  // 0xc0
    hkBool m_invertRightTransform;  // 0xc1
    hkBool m_invertResult;  // 0xc2
};
