#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"

// @f4 0x140ec90f0
// <lambda_09d1b6570448e4977e391e4cdb580d88>::operator()   tes.h:712
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ec9100 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019
class TESObjectCELL
{
public:
    int GetDataX() const; // src: PC_PDB_2019 0x1403b1040
    int GetDataY() const; // src: PC_PDB_2019 0x1403b1060
};

struct CellCoord_140ec9100
{
    CellCoord_140ec9100(int aiX, int aiY) : x(aiX), y(aiY) {}

    int x;
    int y;
};

struct CellVisibilityFunctor_140ec9100;
int lambda_50357a28_op_call(const CellVisibilityFunctor_140ec9100* apFunctor, TESObjectCELL* apCell);

// src: PC_PDB_2019 0x140ec9100
class lambda_09d1b6570448e4977e391e4cdb580d88
{
public:
    const CellCoord_140ec9100* pkCenterCell;
    const NiPoint3* pkPosition;
    const float* pfRadius;
    const CellVisibilityFunctor_140ec9100* pkVisitor;

    int operator()(TESObjectCELL* arCell) const;
};

// src: PC_PDB_2019 0x140ec9100
int lambda_09d1b6570448e4977e391e4cdb580d88::operator()(TESObjectCELL* arCell) const
{
    const CellCoord_140ec9100 kCellCoord(arCell->GetDataX(), arCell->GetDataY());
    const NiPoint3 kClosestPoint(
        (kCellCoord.x > pkCenterCell->x) ? static_cast<float>(kCellCoord.x << 12)
            : ((kCellCoord.x < pkCenterCell->x) ? static_cast<float>((kCellCoord.x + 1) << 12) : pkPosition->x),
        (kCellCoord.y > pkCenterCell->y) ? static_cast<float>(kCellCoord.y << 12)
            : ((kCellCoord.y < pkCenterCell->y) ? static_cast<float>((kCellCoord.y + 1) << 12) : pkPosition->y),
        pkPosition->z);

    if ((kClosestPoint - *pkPosition).SqrXYLength() <= *pfRadius * *pfRadius)
        return lambda_50357a28_op_call(pkVisitor, arCell);

    return 1;
}
}   // namespace f4m_140ec9100
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
