#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/gamebryoenums.h"

class BSGeometry;
class BSOStream;
class DoSetProjectedUVColor;
class DoSetProjectedUVData;
class DoSetProjectedUVParams;
class NiAVObject;
class NiColorA;

class DoAddKeyToStream {
public:
    BSContainer::ForEachResult operator()(const unsigned int &, const unsigned int &);
    BSOStream * pout;  // 0x0
};

namespace `anonymous-namespace' {

class RetrieveShadowFlagFunctor {
public:
    RetrieveShadowFlagFunctor();
    BSVisit::BSVisitControl operator()(BSGeometry *);
    bool QReceiverFound() const;
    bool QCasterFound() const;
private:
    bool bShadowReceiverFound;  // 0x0
    bool bShadowCasterFound;  // 0x1
};

}  // namespace `anonymous-namespace'

class DoEnableWeaponBlood {
public:
    DoEnableWeaponBlood(unsigned int auiFlag, bool abEnabled);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    unsigned int uiFlag;  // 0x0
    bool bEnabled;  // 0x4
};

class FindBloodDecalGeometryVisitor {
public:
    FindBloodDecalGeometryVisitor();
    NiAVObject * QResult() const;
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    NiAVObject * pResult;  // 0x0
};

class DoSetAlphaTestRef {
public:
    typedef bool (*GeometryTest)(BSGeometry &);
    DoSetAlphaTestRef(unsigned int auiRef, bool (*afpGeomTest)(BSGeometry &), bool aBlendedGeomOnly);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    bool (*fpGeometryTest)(BSGeometry &);  // 0x0
    unsigned int uiRef;  // 0x8
    bool BlendedGeomOnly;  // 0xc
};

class DoGetEditorAlphaTestRef {
public:
    DoGetEditorAlphaTestRef();
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
    short QAlphaTestRef();
private:
    short sAlphaTestRef;  // 0x0
};

class DoSetProjectedUVParams {
public:
    DoSetProjectedUVParams(const NiColorA & arParams);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    DoSetProjectedUVParams & operator=(const DoSetProjectedUVParams &);
    const NiColorA & rParams;  // 0x0
};

class DoSetProjectedUVColor {
public:
    DoSetProjectedUVColor(const NiColorA & arColor);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    DoSetProjectedUVColor & operator=(const DoSetProjectedUVColor &);
    const NiColorA & rColor;  // 0x0
};

class DoSetProjectedUVData {
public:
    DoSetProjectedUVData(const NiColorA & arParams, const NiColorA & arColor);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    DoSetProjectedUVData & operator=(const DoSetProjectedUVData &);
    const NiColorA & rParams;  // 0x0
    const NiColorA & rColor;  // 0x8
};

struct CanMergeStruct {
    unsigned int uiWidth[5];  // 0x0
    unsigned int uiHeight[5];  // 0x14
    unsigned int uiFormat[5];  // 0x28
    bool bDecal;  // 0x3c
    bool bTwoSided;  // 0x3d
    bool bGlowMap;  // 0x3e
    bool bEnvMap;  // 0x3f
    bool bVertexColor;  // 0x40
    bool bLookUpTexture;  // 0x41
    unsigned __int64 uiVertexDecl;  // 0x48
};
