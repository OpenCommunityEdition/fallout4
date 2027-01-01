#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSTArrayHeapAllocator;
class NiColorA;
class NiPoint2;
class NiPoint3;
class NiStream;
namespace BSProceduralGeometry { class Geometry; }
namespace BSProceduralGeometry { namespace Lightning { class Instance; }}

namespace BSProceduralGeometry {

class Geometry {
public:
    Geometry();
    ~Geometry() { Clear(); }
    void Clear();
    void Initialize(unsigned short ausNumVerts, unsigned short ausNumTris, NiGeometryData::TPtrAllocation<NiPoint3> aVerts, NiGeometryData::TPtrAllocation<NiPoint2> aTexCoords, unsigned short *apTriIndices, NiGeometryData::TPtrAllocation<NiColorA> aVertColors, NiGeometryData::TPtrAllocation<NiPoint3> aNormals, bool abTangentSpace);
    unsigned short QNumVerts() const { return usNumVerts; }
    unsigned short QNumTris() const { return usNumTris; }
    const NiGeometryData::TPtrAllocation<NiPoint3> & QVerts() const { return Verts; }
    const NiGeometryData::TPtrAllocation<NiPoint2> & QTexCoords() const { return TexCoords; }
    unsigned short * QTriIndices() const { return pTriIndices; }
    const NiGeometryData::TPtrAllocation<NiColorA> & QVertColors() const { return VertColors; }
    const NiGeometryData::TPtrAllocation<NiPoint3> QNormals() const { return Normals; }
    const NiBound & QBound() const { return Bound; }
    bool QTangentSpace() const { return bTangentSpace; }
    void SetBound(const NiBound &aBound) {
        float fRadius = aBound.m_fRadius;
        Bound.m_kCenter = aBound.m_kCenter;
        Bound.m_fRadius = fRadius;
    }
    void SetFreeResources(bool abFreeResources) { bFreeResources = abFreeResources; }
private:
    unsigned short usNumVerts;
    unsigned short usNumTris;
    NiGeometryData::TPtrAllocation<NiPoint3> Verts;
    NiGeometryData::TPtrAllocation<NiPoint2> TexCoords;
    unsigned short *pTriIndices;
    NiGeometryData::TPtrAllocation<NiColorA> VertColors;
    NiGeometryData::TPtrAllocation<NiPoint3> Normals;
    NiBound Bound;
    bool bFreeResources;
    bool bTangentSpace;
};

namespace BendableSpline {

struct GenerationParams {
    GenerationParams();
    NiPoint3 StartPos;
    NiPoint3 EndPos;
    float fThickness;
    float fSegmentLength;
    float fSegmentLengthMult;
    float fSlack;
    float fFlexibility;
    float fWindSensibility;
    bool bEndDetached;
    float fNumTiles;
    NiColor Color;
    unsigned short usNumSlices;
    unsigned char ucBendAxis;
    bool bScaleTextureCoords;
};

}  // namespace BendableSpline

namespace Lightning {

class Instance {
public:
    struct BranchInfo {
        BranchInfo() : iParentIndex(-1), uiVertOffset(0), usSubdivisions(0), usNumBranches(0), usDepth(0) {}
        int iParentIndex;
        unsigned short uiVertOffset;
        unsigned short usSubdivisions;
        unsigned short usNumBranches;
        unsigned short usDepth;
    };
    BSProceduralGeometry::Lightning::Instance & operator=(const BSProceduralGeometry::Lightning::Instance & arRHS);
    BSProceduralGeometry::Geometry & QGeometry() { return Resources; }
    BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator> &QBranches() { return Branches; }
protected:
    BSProceduralGeometry::Geometry Resources;
    BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator> Branches;
};

struct GenerationParams {
    GenerationParams() : usSubdivisions(0), usNumBranches(0), usNumBranchesVar(0) {}
    void SaveBinary(NiStream &arStream);
    void LoadBinary(NiStream &arStream);
    unsigned short usSubdivisions;
    unsigned short usNumBranches;
    unsigned short usNumBranchesVar;
};

struct ProcessParams {
    ProcessParams() :
        fLength(0.0f),
        fLengthVar(0.0f),
        fWidth(0.0f),
        fChildWidthMultiplier(1.0f),
        fArcOffset(0.0f),
        fAnimatedArcScale(1.0f),
        bFadeMainBolt(false),
        bFadeChildBolts(false),
        bAnimateArcOffset(false),
        bGenerateRandomArcs(true) {
    }
    void SaveBinary(NiStream &arStream);
    void LoadBinary(NiStream &arStream);
    float fLength;
    float fLengthVar;
    float fWidth;
    float fChildWidthMultiplier;
    float fArcOffset;
    float fAnimatedArcScale;
    bool bFadeMainBolt;
    bool bFadeChildBolts;
    bool bAnimateArcOffset;
    bool bGenerateRandomArcs;
};

}  // namespace Lightning

}  // namespace BSProceduralGeometry
