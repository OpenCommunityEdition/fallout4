#pragma once
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpConstraintInstance;
class hkpJacobianSchema;
class hkpSolverResults;
class hkpVelocityAccumulator;

class hkpJacobianHeaderSchema {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initHeader(hkpConstraintInstance *, const int, const int, hkpSolverResults *, const int);
    const hkpVelocityAccumulator * getBodyA(unsigned short *, const hkpVelocityAccumulator *) const;
    const hkpVelocityAccumulator * getBodyA(const hkpVelocityAccumulator *) const;
    hkpVelocityAccumulator * getBodyA(unsigned short *, hkpVelocityAccumulator *) const;
    hkpVelocityAccumulator * getBodyA(hkpVelocityAccumulator *) const;
    const hkpVelocityAccumulator * getBodyB(unsigned short *, const hkpVelocityAccumulator *) const;
    const hkpVelocityAccumulator * getBodyB(const hkpVelocityAccumulator *) const;
    hkpVelocityAccumulator * getBodyB(unsigned short *, hkpVelocityAccumulator *) const;
    hkpVelocityAccumulator * getBodyB(hkpVelocityAccumulator *) const;
private:
    unsigned char m_padding0;  // 0x0
public:
    unsigned char m_solverResultStriding;  // 0x1
private:
    unsigned short m_padding1;  // 0x2
public:
    unsigned short m_bodyAIndex;  // 0x4
    unsigned short m_bodyBIndex;  // 0x6
    hkpSolverResults * m_solverResultInMainMemory;  // 0x8
    hkpConstraintInstance * m_constraintInstance;  // 0x10
};

class hkpJacobianGotoSchema : public hkpJacobianSchemaInfo::Goto {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initGoto(hkpJacobianSchema *);
    void initOffset(__int64);
    unsigned int m_padding0;  // 0x0
    unsigned int m_padding1;  // 0x4
    __int64 m_offset;  // 0x8
};
