#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141ce2df0
// BSGeometryConstructor::AddDisk   bsgeometryconstructor.cpp:348
namespace f4m_141ce2e00 {
class NiPoint3;
class NiColorA;
class NiMatrix3;

class BSShapeConstructor
{
public:
    BSShapeConstructor() {}
    virtual ~BSShapeConstructor();
};

extern float DEG_360;

class BSDiskConstructor : public BSShapeConstructor
{
public:
    BSDiskConstructor(float afRadius) : fRadius(afRadius), fInnerRadius(0.0f), fThickness(DEG_360), uiSegments(0x24) {}

    float fRadius;
    float fInnerRadius;
    float fThickness;
    uint32_t uiSegments;
};

class BSGeometryConstructor
{
public:
    void AddDisk(float afRadius, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
};

// src: PC_PDB_2019 0x141ce2e00
void BSGeometryConstructor::AddDisk(float afRadius, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation)
{
    BSDiskConstructor kDisk(afRadius);
    AddShape(kDisk, arCenter, arColor, arOrientation);
}
}   // namespace f4m_141ce2e00
