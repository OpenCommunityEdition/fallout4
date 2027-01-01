#include "f4_common.h"


// @f4 0x141df0130
// hkpRagdollConstraintData::hkpRagdollConstraintData   hkpragdollconstraintdata.inl:96
namespace f4m_141df0140 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag f);
    virtual ~hkpConstraintData();

    char pad08[0x20 - 8];
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    hkpRagdollConstraintData(hkFinishLoadedObjectFlag f);
    void setConeLimitStabilization(hkBool enable);

    struct Atoms
    {
        Atoms(hkFinishLoadedObjectFlag f);
        char pad00[0x156 - 0x20];
        char m_coneLimitStabilization;      // 0x156
        char pad157[0x180 - 0x157];
    };

    Atoms m_atoms;      // 0x20
};

// src: PC_PDB_2019 0x141df0140
hkpRagdollConstraintData::hkpRagdollConstraintData(hkFinishLoadedObjectFlag f)
    : hkpConstraintData(f), m_atoms(f)
{
    if (f.m_finishing && m_atoms.m_coneLimitStabilization)
        setConeLimitStabilization(true);
}
}   // namespace f4m_141df0140
