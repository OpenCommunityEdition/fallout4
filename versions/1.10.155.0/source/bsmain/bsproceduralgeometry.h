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
    ~Geometry();
    void Clear();
    void Initialize(unsigned short ausNumVerts, unsigned short ausNumTris, NiGeometryData::TPtrAllocation<NiPoint3> aVerts, NiGeometryData::TPtrAllocation<NiPoint2> aTexCoords, unsigned short * apTriIndices, NiGeometryData::TPtrAllocation<NiColorA> aVertColors, NiGeometryData::TPtrAllocation<NiPoint3> aNormals, bool abTangentSpace);
    unsigned short QNumVerts() const { return usNumVerts; }
    unsigned short QNumTris() const { return usNumTris; }
    const NiGeometryData::TPtrAllocation<NiPoint3> & QVerts() const { return Verts; }
    const NiGeometryData::TPtrAllocation<NiPoint2> & QTexCoords() const { return TexCoords; }
    unsigned short * QTriIndices() const { return pTriIndices; }
    const NiGeometryData::TPtrAllocation<NiColorA> & QVertColors() const { return VertColors; }
    const NiGeometryData::TPtrAllocation<NiPoint3> QNormals() const;
    const NiBound & QBound() const { return Bound; }
    bool QTangentSpace() const { return bTangentSpace; }
    void SetBound(const NiBound & aBound);
    void SetFreeResources(bool abFreeResources) { bFreeResources = abFreeResources; }
private:
    unsigned short usNumVerts;  // 0x0
    unsigned short usNumTris;  // 0x2
    NiGeometryData::TPtrAllocation<NiPoint3> Verts;  // 0x8
    NiGeometryData::TPtrAllocation<NiPoint2> TexCoords;  // 0x10
    unsigned short * pTriIndices;  // 0x18
    NiGeometryData::TPtrAllocation<NiColorA> VertColors;  // 0x20
    NiGeometryData::TPtrAllocation<NiPoint3> Normals;  // 0x28
    NiBound Bound;  // 0x30
    bool bFreeResources;  // 0x40
    bool bTangentSpace;  // 0x41
};

namespace BendableSpline {

struct GenerationParams {
    GenerationParams();
    NiPoint3 StartPos;  // 0x0
    NiPoint3 EndPos;  // 0xc
    float fThickness;  // 0x18
    float fSegmentLength;  // 0x1c
    float fSegmentLengthMult;  // 0x20
    float fSlack;  // 0x24
    float fFlexibility;  // 0x28
    float fWindSensibility;  // 0x2c
    bool bEndDetached;  // 0x30
    float fNumTiles;  // 0x34
    NiColor Color;  // 0x38
    unsigned short usNumSlices;  // 0x44
    unsigned char ucBendAxis;  // 0x46
    bool bScaleTextureCoords;  // 0x47
};

}  // namespace BendableSpline

namespace Lightning {

class Instance {
public:
    struct BranchInfo {
        BranchInfo();
        int iParentIndex;  // 0x0
        unsigned short uiVertOffset;  // 0x4
        unsigned short usSubdivisions;  // 0x6
        unsigned short usNumBranches;  // 0x8
        unsigned short usDepth;  // 0xa
    };
    BSProceduralGeometry::Lightning::Instance & operator=(const BSProceduralGeometry::Lightning::Instance & arRHS);
    BSProceduralGeometry::Geometry & QGeometry() { return Resources; }
    BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator> & QBranches();
protected:
    BSProceduralGeometry::Geometry Resources;  // 0x0
    BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator> Branches;  // 0x50
};

struct GenerationParams {
    GenerationParams();
    void SaveBinary(NiStream & arStream);
    void LoadBinary(NiStream & arStream);
    unsigned short usSubdivisions;  // 0x0
    unsigned short usNumBranches;  // 0x2
    unsigned short usNumBranchesVar;  // 0x4
};

struct ProcessParams {
    ProcessParams();
    void SaveBinary(NiStream & arStream);
    void LoadBinary(NiStream & arStream);
    float fLength;  // 0x0
    float fLengthVar;  // 0x4
    float fWidth;  // 0x8
    float fChildWidthMultiplier;  // 0xc
    float fArcOffset;  // 0x10
    float fAnimatedArcScale;  // 0x14
    bool bFadeMainBolt;  // 0x18
    bool bFadeChildBolts;  // 0x19
    bool bAnimateArcOffset;  // 0x1a
    bool bGenerateRandomArcs;  // 0x1b
};

}  // namespace Lightning

}  // namespace BSProceduralGeometry
