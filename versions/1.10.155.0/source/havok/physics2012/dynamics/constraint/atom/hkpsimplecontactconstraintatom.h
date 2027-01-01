#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics2012/internal/solver/contact/hkpsimplecontactconstraintinfo.h"

class hkClass;
class hkContactPoint;
class hkFinishLoadedObjectFlag;
class hkpContactPointPropertiesStream;
struct hkInternalClassMember;
struct hkpConstraintInfo;

struct hkpSimpleContactConstraintAtom : public hkpConstraintAtom {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSimpleContactConstraintAtom);
    hkpSimpleContactConstraintAtom(hkFinishLoadedObjectFlag);
    hkpSimpleContactConstraintAtom();
    hkContactPoint *getContactPoints() const;
    int getContactPointPropertiesStriding() const { return m_contactPointPropertiesStriding; }
    hkpContactPointPropertiesStream *getContactPointPropertiesStream(int) const;
    hkpContactPointPropertiesStream *getContactPointPropertiesStream() const;
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned short m_sizeOfAllAtoms;
    unsigned short m_numContactPoints;
    unsigned short m_numReservedContactPoints;
    unsigned char m_numUserDatasForBodyA;
    unsigned char m_numUserDatasForBodyB;
    unsigned char m_contactPointPropertiesStriding;
    unsigned short m_maxNumContactPoints;
    hkpSimpleContactConstraintDataInfo m_info;
};
