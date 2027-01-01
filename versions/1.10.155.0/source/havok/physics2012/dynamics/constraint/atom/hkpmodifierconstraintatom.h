#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"

class hkClass;
class hkContactPoint;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkpBodyVelocity;
struct hkpConstraintInfo;
struct hkpSimpleConstraintInfoInitInput;

struct hkpModifierConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpModifierConstraintAtom);
    static const hkClass &staticClass();
protected:
    hkpModifierConstraintAtom(hkpConstraintAtom::AtomType, int);
public:
    hkpModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}
    int addModifierDataToConstraintInfo(hkpConstraintInfo &, unsigned char &) const;
    static int addAllModifierDataToConstraintInfo(hkpModifierConstraintAtom *, hkpConstraintInfo &, unsigned char &);
    static const hkInternalClassMember Members[];
    __declspec(align(16)) unsigned short m_modifierAtomSize;
    unsigned short m_childSize;
    hkpConstraintAtom *m_child;
    unsigned int m_pad[2];
};

struct hkpMassChangerModifierConstraintAtom : public hkpModifierConstraintAtom {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMassChangerModifierConstraintAtom);
    hkpMassChangerModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}
    hkpMassChangerModifierConstraintAtom();
    int numSolverResults() const { return 0; }
    void collisionResponseBeginCallback(const hkContactPoint &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    void collisionResponseEndCallback(const hkContactPoint &, float, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    int getConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    static const unsigned short ADDITIONAL_SCHEMA_SIZE;
    hkVector4f m_factorA;
    hkVector4f m_factorB;
};

struct hkpCenterOfMassChangerModifierConstraintAtom : public hkpModifierConstraintAtom {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCenterOfMassChangerModifierConstraintAtom);
    hkpCenterOfMassChangerModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}
    hkpCenterOfMassChangerModifierConstraintAtom();
    int numSolverResults() const { return 0; }
    void collisionResponseBeginCallback(const hkContactPoint &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    void collisionResponseEndCallback(const hkContactPoint &, float, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    int getConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    static const unsigned short ADDITIONAL_SCHEMA_SIZE;
    hkVector4f m_displacementA;
    hkVector4f m_displacementB;
};

struct hkpSoftContactModifierConstraintAtom : public hkpModifierConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSoftContactModifierConstraintAtom);
    static const hkClass &staticClass();
    hkpSoftContactModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}
    hkpSoftContactModifierConstraintAtom();
    void collisionResponseBeginCallback(const hkContactPoint &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    void collisionResponseEndCallback(const hkContactPoint &, float, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    int numSolverResults() const { return 0; }
    int getConstraintInfo(hkpConstraintInfo &) const { return 0; }
    static const hkInternalClassMember Members[];
    static const unsigned short ADDITIONAL_SCHEMA_SIZE;
    float m_tau;
    float m_maxAcceleration;
};

struct hkpViscousSurfaceModifierConstraintAtom : public hkpModifierConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpViscousSurfaceModifierConstraintAtom);
    static const hkClass &staticClass();
    hkpViscousSurfaceModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}
    hkpViscousSurfaceModifierConstraintAtom();
    int getConstraintInfo(hkpConstraintInfo &) const { return 0; }
    int numSolverResults() const { return 0; }
    static const hkInternalClassMember Members[];
    static const unsigned short ADDITIONAL_SCHEMA_SIZE;
};

struct hkpMovingSurfaceModifierConstraintAtom : public hkpModifierConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMovingSurfaceModifierConstraintAtom);
    static const hkClass &staticClass();
    hkpMovingSurfaceModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}
    hkpMovingSurfaceModifierConstraintAtom();
    int numSolverResults() const { return 0; }
    int getConstraintInfo(hkpConstraintInfo &) const;
    void collisionResponseBeginCallback(const hkContactPoint &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    void collisionResponseEndCallback(const hkContactPoint &, float, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    const hkVector4f &getVelocity() const { return m_velocity; }
    hkVector4f &getVelocity() { return m_velocity; }
    static const hkInternalClassMember Members[];
    static const unsigned short ADDITIONAL_SCHEMA_SIZE;
    hkVector4f m_velocity;
};

struct hkpIgnoreModifierConstraintAtom : public hkpModifierConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpIgnoreModifierConstraintAtom);
    static const hkClass &staticClass();
    hkpIgnoreModifierConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpModifierConstraintAtom(flag) {}
    hkpIgnoreModifierConstraintAtom();
    int numSolverResults() const { return 0; }
    int getConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
};
