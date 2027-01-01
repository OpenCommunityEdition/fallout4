#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"

class hkpConstraintInstance;
class hkpJacobianSchema;
class hkpSolverResults;
class hkpVelocityAccumulator;

class __declspec(align(16)) hkpJacobianHeaderSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianHeaderSchema);
    void initHeader(hkpConstraintInstance *, const int, const int, hkpSolverResults *, const int);
    const hkpVelocityAccumulator *getBodyA(unsigned short *, const hkpVelocityAccumulator *) const;
    const hkpVelocityAccumulator *getBodyA(const hkpVelocityAccumulator *) const;
    hkpVelocityAccumulator *getBodyA(unsigned short *, hkpVelocityAccumulator *) const;
    hkpVelocityAccumulator *getBodyA(hkpVelocityAccumulator *) const;
    const hkpVelocityAccumulator *getBodyB(unsigned short *, const hkpVelocityAccumulator *) const;
    const hkpVelocityAccumulator *getBodyB(const hkpVelocityAccumulator *) const;
    hkpVelocityAccumulator *getBodyB(unsigned short *, hkpVelocityAccumulator *) const;
    hkpVelocityAccumulator *getBodyB(hkpVelocityAccumulator *) const;
private:
    unsigned char m_padding0;
public:
    unsigned char m_solverResultStriding;
private:
    unsigned short m_padding1;
public:
    unsigned short m_bodyAIndex;
    unsigned short m_bodyBIndex;
    hkpSolverResults *m_solverResultInMainMemory;
    hkpConstraintInstance *m_constraintInstance;
};

class hkpJacobianGotoSchema : public hkpJacobianSchemaInfo::Goto {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacobianGotoSchema);
    void initGoto(hkpJacobianSchema *);
    void initOffset(__int64);
    unsigned int m_padding0;
    unsigned int m_padding1;
    __int64 m_offset;
};
