#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpPulleyConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[1];
    };
    struct Atoms {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_translations(flag), m_pulley(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_translations; }
        int getSizeOfAllAtoms() const { return 112; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTranslationsConstraintAtom m_translations;
        hkpPulleyConstraintAtom m_pulley;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpPulleyConstraintData);
    static const hkClass &staticClass();
    hkpPulleyConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpPulleyConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float);
    void setInBodySpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float);
    float getRopeLength();
    float getLeverageOnBodyB();
    void setRopeLength(float);
    void setLeverageOnBodyB(float);
    const Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
