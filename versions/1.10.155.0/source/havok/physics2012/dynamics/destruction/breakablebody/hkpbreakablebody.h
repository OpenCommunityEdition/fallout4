#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics2012/dynamics/destruction/breakableshape/hkpbreakableshape.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkUFloat8;
class hkpRigidBody;
struct hkInternalClassMember;

class hkpBreakableBody : public hkReferencedObject {
public:
    class Controller : public hkReferencedObject {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(Controller);
        static const hkClass &staticClass();
        Controller(hkFinishLoadedObjectFlag);
        Controller();
        virtual ~Controller();
        float getBreakingImpulse() const;
        void setBreakingImpulse(float);
        static hkBool getBodyStrengthAt(const hkpBreakableBody *, const hkpRigidBody *, unsigned int, hkUFloat8 &);
        static const hkInternalClassMember Members[];
    protected:
        float m_breakingImpulse;
    };
    virtual hkpBreakableBody *cloneBreakableBody(hkpRigidBody *) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpBreakableBody);
    static const hkClass &staticClass();
    hkpBreakableBody(hkFinishLoadedObjectFlag);
    hkpBreakableBody(const hkpBreakableShape *, unsigned char);
    virtual ~hkpBreakableBody();
    float getConstraintStrength() const;
    void setConstraintStrength(float);
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<Controller> m_controller;
    hkRefPtr<const hkpBreakableShape> m_breakableShape;
public:
    unsigned char m_bodyTypeAndFlags;
protected:
    hkHalf m_constraintStrength;
};
