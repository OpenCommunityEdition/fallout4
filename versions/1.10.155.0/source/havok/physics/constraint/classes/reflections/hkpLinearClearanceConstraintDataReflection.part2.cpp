#include "f4_common.h"
#include <new>

// @f4 0x141df24e0
// getVtablehkpLinearClearanceConstraintData   hkplinearclearanceconstraintdatareflection.cpp:172
namespace f4m_141df24f0 {
// src: PC_PDB_2019 0x141df24f0

class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkpConstraintData {
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);
    virtual void getType() const;
    unsigned char m_pad[0x18];
};

class hkpLinearClearanceConstraintData : public hkpConstraintData {
public:
    struct Atoms {
        Atoms(hkFinishLoadedObjectFlag flag);
        unsigned char m_pad[0x120];
    };

    hkpLinearClearanceConstraintData(hkFinishLoadedObjectFlag flag)
        : hkpConstraintData(flag), m_atoms(flag) {}
    virtual void getType() const;

    Atoms m_atoms;
};

const void* getVtablehkpLinearClearanceConstraintData() {
    union {
        void* ptr;
        char buf[sizeof(hkpLinearClearanceConstraintData)];
    } u;
    new (u.buf) hkpLinearClearanceConstraintData(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace f4m_141df24f0
