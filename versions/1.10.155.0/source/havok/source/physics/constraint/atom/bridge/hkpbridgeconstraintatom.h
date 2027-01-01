#pragma once
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpConstraintData;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkInternalClassMember;
struct hkpConstraintAtom;

struct hkpBridgeConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpBridgeConstraintAtom(hkFinishLoadedObjectFlag);
    hkpBridgeConstraintAtom();
    void init(hkpConstraintData *);
    hkpConstraintAtom * next();
    int numSolverResults() const;
    static const hkInternalClassMember Members[0];
    void (*m_buildJacobianFunc)(hkpConstraintData *, const hkpConstraintQueryIn &, hkpConstraintQueryOut &);  // 0x8
    hkpConstraintData * m_constraintData;  // 0x10
    unsigned char m_padding[4];  // 0x18
};

struct hkpBridgeAtoms {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpBridgeAtoms(hkFinishLoadedObjectFlag);
    hkpBridgeAtoms();
    const hkpConstraintAtom * getAtoms() const;
    int getSizeOfAllAtoms() const;
    static const hkInternalClassMember Members[0];
    hkpBridgeConstraintAtom m_bridgeAtom;  // 0x0
};
