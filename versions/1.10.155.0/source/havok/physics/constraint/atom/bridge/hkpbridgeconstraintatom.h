#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintData;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkInternalClassMember;
struct hkpConstraintAtom;

struct hkpBridgeConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBridgeConstraintAtom);
    static const hkClass &staticClass();
    hkpBridgeConstraintAtom(hkFinishLoadedObjectFlag flag) : hkpConstraintAtom(flag) {}
    hkpBridgeConstraintAtom();
    void init(hkpConstraintData *);
    hkpConstraintAtom *next();
    int numSolverResults() const;
    static const hkInternalClassMember Members[];
    void (*m_buildJacobianFunc)(hkpConstraintData *, const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    hkpConstraintData *m_constraintData;
    unsigned char m_padding[4];
};

struct __declspec(align(16)) hkpBridgeAtoms {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBridgeAtoms);
    hkpBridgeAtoms(hkFinishLoadedObjectFlag flag) : m_bridgeAtom(flag) {}
    hkpBridgeAtoms();
    const hkpConstraintAtom *getAtoms() const { return &m_bridgeAtom; }
    int getSizeOfAllAtoms() const { return 32; }
    static const hkInternalClassMember Members[];
    hkpBridgeConstraintAtom m_bridgeAtom;
};
