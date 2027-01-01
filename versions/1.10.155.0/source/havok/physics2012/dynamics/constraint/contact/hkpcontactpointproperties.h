#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpointmaterial.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

struct hkpSimpleContactConstraintAtom;

class hkpContactPointProperties : public hkpSolverResults, public hkContactPointMaterial {
public:
    typedef unsigned int UserData;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpContactPointProperties);
    bool wasUsed();
    static int getNumExtendedUserDatas(const hkpSimpleContactConstraintAtom *, int);
    unsigned int *getStartOfExtendedUserData(const hkpSimpleContactConstraintAtom *);
    unsigned int &getExtendedUserData(const hkpSimpleContactConstraintAtom *, int, int);
    float m_internalDataA;
};

class hkContactPointPropertiesWithExtendedUserData16 : public hkpContactPointProperties {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContactPointPropertiesWithExtendedUserData16);
    void set(const hkContactPointPropertiesWithExtendedUserData16 &);
    unsigned int m_extendedUserDatas[7];
};

class hkpContactPointPropertiesStream {
public:
    const hkpContactPointProperties *asProperties() const;
    hkpContactPointProperties *asProperties();
};
