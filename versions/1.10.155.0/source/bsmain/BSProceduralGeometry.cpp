#include <math.h>
#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace BSProceduralGeometry { namespace Lightning { void OffsetHelper(NiPoint2 *apOffsets, unsigned short ausLeftIndex, unsigned short ausRightIndex, float afMagnitude); } }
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

void OffsetHelper(NiPoint2 *apOffsets, unsigned short ausLeftIndex, unsigned short ausRightIndex, float afMagnitude) {
    float fstep = RandomFloatTwoPi();
    NiPoint2 offset(BSCos(fstep) * afMagnitude, BSSin(fstep) * afMagnitude);
    unsigned short usmidIndex = ausRightIndex - ausLeftIndex;
    NiPoint2 *pstart = &apOffsets[ausLeftIndex];
    float frandomAngle = 1.0f / usmidIndex;
    for (unsigned short i = 1; i < usmidIndex; ++i) {
        NiPoint2 kScaled = offset;
        float fweight = 1.0f - fabsf(i * frandomAngle - 0.5f) * 2.0f;
        kScaled *= fweight;
        pstart[i] += kScaled;
    }
    unsigned short usMidIndex = ausLeftIndex + (usmidIndex >> 1);
    if (usMidIndex + 1 < ausRightIndex) {
        float fnewMag = afMagnitude * 0.5f;
        OffsetHelper(apOffsets, ausLeftIndex, usMidIndex, fnewMag);
        OffsetHelper(apOffsets, usMidIndex, ausRightIndex, fnewMag);
    }
}

void GetRandomBranchPos(const Instance::BranchInfo &arBranch, const NiPoint3 *apVerts, NiPoint3 &arPoint) {
    unsigned int uiindex = RandomUnsignedInt(0, 1 << arBranch.usSubdivisions - 1);
    unsigned int uinumSegments = uiindex * 4;
    NiPoint3 sum;
    sum.x = apVerts[uinumSegments].x + apVerts[uinumSegments + 1].x;
    sum.y = apVerts[uinumSegments].y + apVerts[uinumSegments + 1].y;
    sum.z = apVerts[uinumSegments].z + apVerts[uinumSegments + 1].z;
    NiPoint3 midpoint;
    midpoint.y = sum.y * 0.5f;
    midpoint.z = sum.z * 0.5f;
    midpoint.x = sum.x * 0.5f;
    arPoint = midpoint;
}

}}  // namespace BSProceduralGeometry::Lightning

void BSProceduralGeometry::Lightning::GenerationParams::SaveBinary(NiStream &arStream) {
    arStream.Ostr().Write(this, 2);
    NiStreamSaveBinary(arStream, usNumBranches);
    NiStreamSaveBinary(arStream, usNumBranchesVar);
}

void BSProceduralGeometry::Lightning::GenerationParams::LoadBinary(NiStream &arStream) {
    arStream.Istr().Read(this, 2);
    NiStreamLoadBinary(arStream, usNumBranches);
    NiStreamLoadBinary(arStream, usNumBranchesVar);
}

namespace BSProceduralGeometry { namespace Lightning {

bool operator==(const GenerationParams &apLhs, const GenerationParams &aRhs) {
    return apLhs.usSubdivisions == aRhs.usSubdivisions && apLhs.usNumBranches == aRhs.usNumBranches &&
        apLhs.usNumBranchesVar == aRhs.usNumBranchesVar;
}

}}  // namespace BSProceduralGeometry::Lightning

void BSProceduralGeometry::Lightning::ProcessParams::SaveBinary(NiStream &arStream) {
    arStream.Ostr().Write(this, 4);
    NiStreamSaveBinary(arStream, fLengthVar);
    NiStreamSaveBinary(arStream, fWidth);
    NiStreamSaveBinary(arStream, fChildWidthMultiplier);
    NiStreamSaveBinary(arStream, fArcOffset);
    NiStreamSaveBinary(arStream, bFadeMainBolt);
    NiStreamSaveBinary(arStream, bFadeChildBolts);
    NiStreamSaveBinary(arStream, bAnimateArcOffset);
}

void BSProceduralGeometry::Lightning::ProcessParams::LoadBinary(NiStream &arStream) {
    arStream.Istr().Read(this, 4);
    NiStreamLoadBinary(arStream, fLengthVar);
    NiStreamLoadBinary(arStream, fWidth);
    NiStreamLoadBinary(arStream, fChildWidthMultiplier);
    NiStreamLoadBinary(arStream, fArcOffset);
    NiStreamLoadBinary(arStream, bFadeMainBolt);
    NiStreamLoadBinary(arStream, bFadeChildBolts);
    NiStreamLoadBinary(arStream, bAnimateArcOffset);
}

namespace BSProceduralGeometry { namespace Lightning {

bool operator==(const ProcessParams &arParam1,
    const ProcessParams &arParam2) {
    return arParam1.fLength == arParam2.fLength && arParam1.fLengthVar == arParam2.fLengthVar && arParam1.fWidth == arParam2.fWidth
        && arParam1.fChildWidthMultiplier == arParam2.fChildWidthMultiplier && arParam1.fArcOffset == arParam2.fArcOffset
        && arParam1.bFadeMainBolt == arParam2.bFadeMainBolt && arParam1.bFadeChildBolts == arParam2.bFadeChildBolts;
}

}}  // namespace BSProceduralGeometry::Lightning
