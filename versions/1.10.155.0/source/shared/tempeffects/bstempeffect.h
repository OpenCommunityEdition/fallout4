#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTempEffect;
class BSTriShape;
class ITempEffectFactory;
class NiAVObject;
class NiGeometry;
class NiLight;
class NiNode;
class NiParticleSystem;
class NiParticles;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class TESObjectCELL;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

enum TEMP_EFFECT_TYPE {
    TEMP_EFFECT_TERRAIN,
    TEMP_EFFECT_WEAPON_BLOOD,
    TEMP_EFFECT_DECAL,
    TEMP_EFFECT_GEOMETRY_DECAL,
    TEMP_EFFECT_PARTICLE,
    TEMP_EFFECT_DEBRIS,
    TEMP_EFFECT_SPG,
    TEMP_EFFECT_DEFAULT,
    REFERENCE_EFFECT_DEFAULT,
    REFERENCE_EFFECT_MODEL,
    REFERENCE_EFFECT_SHADER,
    MAGIC_SUMMON_EFFECT,
    TEMP_EFFECT_TYPE_COUNT,
};

class ITempEffectFactory {
public:
    virtual ~ITempEffectFactory() {}
    virtual BSTempEffect * Create() = 0;
    ITempEffectFactory() {}
    static ITempEffectFactory * GetFactory(unsigned char aucType);
    static void RegisterFactory(unsigned char aucType, ITempEffectFactory * apFactory);
    static void UnregisterFactory(unsigned char aucType);
};

// Makes the temporary effects of a type. A static object of this class registers itself.
template <class T, int iType>
class ConcreteTempEffectFactory : public ITempEffectFactory {
    ConcreteTempEffectFactory(const ConcreteTempEffectFactory<T, iType> &);
public:
    ConcreteTempEffectFactory() { RegisterFactory(iType, this); }
    virtual ~ConcreteTempEffectFactory() { UnregisterFactory(iType); }
    virtual BSTempEffect *Create() { return new T; }
private:
    ConcreteTempEffectFactory<T, iType> &operator=(const ConcreteTempEffectFactory<T, iType> &);
};

class BSTempEffect : public NiObject {
public:
    virtual void Initialize() { bInitialized = true; }
    virtual void Attach() {}
    virtual void Detach() {}
    virtual bool Update(float afTimeDelta);
    virtual NiAVObject * Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const { return true; }
    virtual bool GetClearWhenCellIsUnloaded() const { return true; }
    virtual TEMP_EFFECT_TYPE GetType() const { return TEMP_EFFECT_DEFAULT; }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual bool IsInterfaceEffect() const;
    virtual void SetInterfaceEffect(bool) {}
    virtual bool GetStackable() const;
    virtual bool GetStackableMatch(BSTempEffect *) const;
    virtual void Push();
    virtual void Pop();
protected:
    virtual void HandleDeferredDeleteImpl() {}
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }

    bool IsExactKindOf(const NiRTTI *pkRTTI) const { return GetRTTI() == pkRTTI; }

    static bool IsExactKindOf(const NiRTTI *pkRTTI, const BSTempEffect *pkObject) {
        if (!pkObject)
            return false;
        return pkObject->IsExactKindOf(pkRTTI);
    }

    bool IsKindOf(const NiRTTI *pkRTTI) const {
        const NiRTTI *pkTmp = GetRTTI();
        while (pkTmp) {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }

    static bool IsKindOf(const NiRTTI *pkRTTI, const BSTempEffect *pkObject) {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }

    virtual const NiNode * IsNode() const { return 0; }
    virtual NiNode * IsNode() { return 0; }
    virtual NiSwitchNode * IsSwitchNode() { return 0; }
    virtual BSFadeNode * IsFadeNode() { return 0; }
    virtual BSMultiBoundNode * IsMultiBoundNode() { return 0; }
    virtual BSGeometry * IsGeometry() { return 0; }
    virtual NiTriStrips * IsTriStrips() { return 0; }
    virtual BSTriShape * IsTriShape() { return 0; }
    virtual BSDynamicTriShape * IsDynamicTriShape() { return 0; }
    virtual BSSegmentedTriShape * IsSegmentedTriShape() { return 0; }
    virtual BSSubIndexTriShape * IsSubIndexTriShape() { return 0; }
    virtual NiGeometry * IsNiGeometry() { return 0; }
    virtual NiTriBasedGeom * IsNiTriBasedGeom() { return 0; }
    virtual NiTriShape * IsNiTriShape() { return 0; }
    virtual NiParticles * IsParticlesGeom() { return 0; }
    virtual NiParticleSystem * IsParticleSystem() { return 0; }
    virtual BSLines * IsLinesGeom() { return 0; }
    virtual NiLight * IsLight() { return 0; }
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject() { return 0; }
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject() { return 0; }
    virtual bhkRigidBody * IsBhkRigidBody() const { return 0; }
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint() { return 0; }
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject() { return 0; }
    bool IsFinalKindOf(const NiRTTI *) const;
    static bool IsFinalKindOf(const NiRTTI *, const BSTempEffect *);
    BSTempEffect * DynamicCast(const NiRTTI *) const;
    static BSTempEffect * DynamicCast(const NiRTTI *, const BSTempEffect *);
    BSTempEffect * DynamicCastFinal(const NiRTTI *) const;
    static BSTempEffect * DynamicCastFinal(const NiRTTI *, const BSTempEffect *);
private:
    BSTempEffect(const BSTempEffect &);
public:
    BSTempEffect(TESObjectCELL * apCell, float afLifetime);
    BSTempEffect();
    virtual ~BSTempEffect();
    float GetLifetime() const { return fLifetime; }
    float GetAge() const { return fAge; }
    TESObjectCELL * GetCell() const { return pCell; }
    unsigned int QEffectID() const { return uiEffectID; }
    static unsigned int GetNextID() { return uiNextID; }
    static void SetNextID(unsigned int auiNextID) { uiNextID = auiNextID; }
    void SetCell(TESObjectCELL * apCell) { pCell = apCell; }
    static BSTempEffect * CreateEffectForLoadGame(TEMP_EFFECT_TYPE aeType);
    void HandleDeferredDelete();
private:
    const BSTempEffect & operator=(const BSTempEffect &);
public:
    static const NiRTTI ms_RTTI;
private:
    static unsigned int uiNextID;
protected:
    float fLifetime;  // 0x10
    TESObjectCELL * pCell;  // 0x18
    float fAge;  // 0x20
    bool bInitialized;  // 0x24
    unsigned int uiEffectID;  // 0x28
};
