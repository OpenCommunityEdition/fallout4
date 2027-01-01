#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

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
class NiRTTI;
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
template <class T, int U> class ConcreteTempEffectFactory;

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
    virtual ~ITempEffectFactory();
    virtual BSTempEffect * Create() = 0;
    ITempEffectFactory();
    static ITempEffectFactory * GetFactory(unsigned char aucType);
    static void RegisterFactory(unsigned char aucType, ITempEffectFactory * apFactory);
    static void UnregisterFactory(unsigned char aucType);
};

template <class T, int U>
class ConcreteTempEffectFactory : public ITempEffectFactory {
    ConcreteTempEffectFactory(const ConcreteTempEffectFactory<T, U> &);
public:
    ConcreteTempEffectFactory();
    virtual ~ConcreteTempEffectFactory();
    virtual BSTempEffect * Create();
private:
    ConcreteTempEffectFactory<T, U> & operator=(const ConcreteTempEffectFactory<T, U> &);
};

class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    virtual NiAVObject * Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual bool IsInterfaceEffect() const;
    virtual void SetInterfaceEffect(bool);
    virtual bool GetStackable() const;
    virtual bool GetStackableMatch(BSTempEffect *) const;
    virtual void Push();
    virtual void Pop();
protected:
    virtual void HandleDeferredDeleteImpl();
public:
    virtual const NiRTTI * GetRTTI() const;
    bool IsExactKindOf(const NiRTTI * pkRTTI) const;
    static bool IsExactKindOf(const NiRTTI * pkRTTI, const BSTempEffect * pkObject);
    bool IsKindOf(const NiRTTI * pkRTTI) const;
    static bool IsKindOf(const NiRTTI * pkRTTI, const BSTempEffect * pkObject);
    virtual const NiNode * IsNode() const;
    virtual NiNode * IsNode();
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
    float GetLifetime() const;
    float GetAge() const;
    TESObjectCELL * GetCell() const;
    unsigned int QEffectID() const;
    static unsigned int GetNextID();
    static void SetNextID(unsigned int auiNextID);
    void SetCell(TESObjectCELL * apCell);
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
