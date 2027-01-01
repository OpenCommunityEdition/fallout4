#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace BSProceduralGeometry { namespace BendableSpline { extern bool bCreateDynamic; } }

SettingT<INISettingCollection> fBendableSplineSagPct("fBendableSplineSagPct:General", 1.4f);

namespace BSProceduralGeometry {

void Geometry::Initialize(unsigned short ausNumVerts, unsigned short ausNumTris, NiGeometryData::TPtrAllocation<NiPoint3> aVerts,
                          NiGeometryData::TPtrAllocation<NiPoint2> aTexCoords, unsigned short *apTriIndices,
                          NiGeometryData::TPtrAllocation<NiColorA> aVertColors, NiGeometryData::TPtrAllocation<NiPoint3> aNormals,
                          bool abTangentSpace) {
    usNumVerts = ausNumVerts;
    usNumTris = ausNumTris;
    TexCoords = aTexCoords;
    Verts = aVerts;
    pTriIndices = apTriIndices;
    VertColors = aVertColors;
    Normals = aNormals;
    bTangentSpace = abTangentSpace;
}

}  // namespace BSProceduralGeometry

namespace BSProceduralGeometry { namespace BendableSpline {

SettingT<INISettingCollection> fBendableSplineSegmentLengthPct("fBendableSplineSegmentLengthPct:General", 0.04f);

void SetCreateDyanmic() {
    bCreateDynamic = true;
}

}}  // namespace BSProceduralGeometry::BendableSpline

namespace BSProceduralGeometry { namespace Lightning {

unsigned short GetBranchVerts(unsigned short ausSubdivisions) {
    return (1 << ausSubdivisions) * 4 + 4;
}

unsigned short GetBranchTris(unsigned short ausSubdivisions) {
    return 1 << ausSubdivisions << 2;
}

unsigned short GetBranchSubdivisions(unsigned short ausParentSubdivisions) {
    if (ausParentSubdivisions > 1)
        return ausParentSubdivisions - 1;
    return 0;
}

bool operator==(const GenerationParams &apLhs, const GenerationParams &aRhs) {
    return apLhs.usSubdivisions == aRhs.usSubdivisions && apLhs.usNumBranches == aRhs.usNumBranches &&
        apLhs.usNumBranchesVar == aRhs.usNumBranchesVar;
}

}}  // namespace BSProceduralGeometry::Lightning
