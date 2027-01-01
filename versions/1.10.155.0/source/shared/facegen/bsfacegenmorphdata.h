#pragma once
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BSDynamicTriShape;
class BSFaceGenMorphData;
class BSFaceGenMorphDataHair;
class BSFaceGenMorphDataHead;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiGeometry;
class NiLight;
class NiNode;
class NiParticleSystem;
class NiParticles;
class NiPoint3;
class NiRTTI;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
struct BSTObjectArenaScrapAlloc;
struct FffTriFileDataS;
struct FffTriMorphS;
struct WrinkleWeightData;
template <class T, class U, int V> class BSTObjectArena;
namespace CompactingStore { class Accessor; }

class BSFaceGenMorphData : public NiRefObject {
public:
    struct BS_MORPH_DATA {
        BSFixedString pName;  // 0x0
        bool bBlendIn;  // 0x8
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiNode * IsNode();
    virtual const NiNode * IsNode() const;
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    bool IsExactKindOf(const NiRTTI * pkRTTI) const;
    static bool IsExactKindOf(const NiRTTI * pkRTTI, const BSFaceGenMorphData * pkObject);
    bool IsKindOf(const NiRTTI *) const;
    static bool IsKindOf(const NiRTTI *, const BSFaceGenMorphData *);
    bool IsFinalKindOf(const NiRTTI *) const;
    static bool IsFinalKindOf(const NiRTTI *, const BSFaceGenMorphData *);
    BSFaceGenMorphData * DynamicCast(const NiRTTI *) const;
    static BSFaceGenMorphData * DynamicCast(const NiRTTI *, const BSFaceGenMorphData *);
    BSFaceGenMorphData * DynamicCastFinal(const NiRTTI *) const;
    static BSFaceGenMorphData * DynamicCastFinal(const NiRTTI *, const BSFaceGenMorphData *);
private:
    BSFaceGenMorphData(const BSFaceGenMorphData & arFaceGenTri);
public:
    BSFaceGenMorphData(const FffTriFileDataS & arFaceGenTri);
    virtual ~BSFaceGenMorphData();
protected:
    const FffTriMorphS * GetMorph(CompactingStore::Accessor & arAccessor, unsigned int auiValue) const;
private:
    BSFaceGenMorphData & operator=(const BSFaceGenMorphData &);
public:
    static const NiRTTI ms_RTTI;
    static BSFaceGenMorphData::BS_MORPH_DATA Morphs[54];
protected:
    const FffTriFileDataS & rTri;  // 0x10
};

struct WrinkleWeightData {
    WrinkleWeightData();
    ~WrinkleWeightData();
    unsigned int uiStartVertex;  // 0x0
    unsigned int uiNumVerts;  // 0x4
    float * pfData;  // 0x8
};

class BSFaceGenMorphDataHead : public BSFaceGenMorphData {
public:
    virtual const NiRTTI * GetRTTI() const;
private:
    BSFaceGenMorphDataHead(const BSFaceGenMorphDataHead & arFaceGenTri);
    BSFaceGenMorphDataHead();
public:
    BSFaceGenMorphDataHead(const FffTriFileDataS & arFaceGenTri);
    virtual ~BSFaceGenMorphDataHead();
    void LoadMorphWrinkleData(const char * apPath, const char * apWrinkleMapPath);
    bool ApplyDynamicMorph(const BSFixedString & arMorphName, BSTriShape * apGeom, float afModifier, bool abApplyToBase) const;
    void ApplyMorphs(unsigned int auiNumMorphs, unsigned int * apMorphIndices, float * apModifierValues, BSTriShape * apGeom);
    bool MorphExists(unsigned char aeIndex) const;
    void GetDiffMorphNames(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arMorphNamesA) const;
private:
    BSFaceGenMorphDataHead & operator=(const BSFaceGenMorphDataHead &);
    const FffTriMorphS * GetMorphByIndex(CompactingStore::Accessor & arAccessor, unsigned char aeMatchingIndex) const;
    const FffTriMorphS * GetDynamicMorph(CompactingStore::Accessor & arAccessor, const BSFixedString & arMorphName) const;
public:
    static const NiRTTI ms_RTTI;
private:
    unsigned char MorphMapping[108];  // 0x18
    WrinkleWeightData ** pWrinkleWeightData;  // 0x88
    BSTSmallArray<unsigned char, 4> DynamicMorphA;  // 0x90
};

class BSFaceGenMorphDataHair : public BSFaceGenMorphData {
public:
    virtual const NiRTTI * GetRTTI() const;
private:
    BSFaceGenMorphDataHair(const BSFaceGenMorphDataHair & arFaceGenTri);
public:
    BSFaceGenMorphDataHair(const FffTriFileDataS & arFaceGenTri);
    virtual ~BSFaceGenMorphDataHair();
    void ApplyMorph(BSTriShape * apGeom, float afModifierValue);
private:
    const BSFaceGenMorphDataHair & operator=(const BSFaceGenMorphDataHair &);
public:
    static const NiRTTI ms_RTTI;
protected:
    unsigned int uiHairMorphIndex;  // 0x18
};

class BSFaceGenBaseMorphExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
protected:
    void AllocateBaseVerts();
    void FreeBaseVerts();
public:
    BSFaceGenBaseMorphExtraData(BSGeometry * apMesh);
    BSFaceGenBaseMorphExtraData(BSGeometry * apMesh, const FffTriFileDataS & arData);
    virtual ~BSFaceGenBaseMorphExtraData();
    NiPoint3 * AccessBaseVerts(CompactingStore::Accessor & arAccessor) const;
    unsigned int GetVertexCount(bool abMeshOnly) const;
    void ResetAllBaseVertices(BSTriShape * apGeom);
    static const BSFixedString & Tag();
    static void InitSDM();
    static void KillSDM();
    static const NiRTTI ms_RTTI;
    static BSFixedString sTag;
protected:
    NiPoint3 * pBaseVerts;  // 0x18
    unsigned int iVertsCount;  // 0x20
    unsigned int iVertsModelCount;  // 0x24
};
