#pragma once
#include "bsmain/iomanagerdef.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

class Actor;
class ActorValueInfo;
class BGSArtObject;
class BGSDebris;
class BGSExplosion;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSTextureSet;
class NiAVObject;
class NiPoint3;
class QueuedFile;
class TESFile;
class TESForm;
template <class T> class BSAutoQueuedResourceCollection;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BSStreamer { class ScrapStreamer; }

struct PART_DATA {
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    float fDamageMult;
    BGSDebris *pExplosionGenericDebris;
    BGSExplosion *pExplosion;
    float fExplosionGenericDebrisScale;
    BGSDebris *pDismemberGenericDebris;
    BGSExplosion *pDismemberExplosion;
    float fDismemberGenericDebrisScale;
    BGSDebris *pOnCrippleGenericDebris;
    BGSExplosion *pOnCrippleExplosion;
    float fOnCrippleGenericDebrisScale;
    NiPoint3 kGoreTranslate;
    NiPoint3 kGoreRotate;
    BGSImpactDataSet *pDismemberImpactDataSet;
    BGSImpactDataSet *pExplosionImpactDataSet;
    BGSImpactDataSet *pOnCrippleImpactDataSet;
    ActorValueInfo *pActorValue;
    BGSArtObject *pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags;
    unsigned char cType;
    unsigned char cHealthPercent;
    unsigned char cToHitChance;
    unsigned char cExplosionChance;
    unsigned char ucNonLethalDismembermentChance;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cOnCrippleGenericDebrisCount;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    unsigned char cOnCrippleDecalCount;
    unsigned char cExplosionDecalCount;
    unsigned char cGeometrySegmentIndex;
};

class BGSBodyPart {
public:
    BGSBodyPart();
    ~BGSBodyPart();
    void InitializeData();
    void ClearData();
    bool Load(TESFile *apFile);
    void InitItem(TESForm *apParentForm);
    bool IsSeverablePart() const { return (Data.cFlags & 1) ? true : false; }
    bool IsExplodablePart() const { return (Data.cFlags & 0x8) ? true : false; }
    bool IsOnCripplePart() const { return (Data.cFlags & 0x20) ? true : false; }
    bool IsShowCrippleGeometryPart() const { return Data.cFlags >> 7; }
    bool IsExplodeChanceAbsolute() const { return (Data.cFlags & 0x40) ? true : false; }
    bool IsHitReactionEnabled() const { return (Data.cFlags & 0x2) ? true : false; }
    bool IsHitReactionDefault() const { return (Data.cFlags & 0x4) ? true : false; }
    bool IsMeatCapSeverPart() const { return (Data.cFlags & 0x10) ? true : false; }
    bool IsDamageable() const;
    BGSBodyPartDefs::LIMB_ENUM GetPartType() const { return static_cast<BGSBodyPartDefs::LIMB_ENUM>(Data.cType); }
    float GetDamageMult() const { return Data.fDamageMult; }
    unsigned char GetHealthPercent() const { return Data.cHealthPercent; }
    unsigned char GetToHitChance() const { return Data.cToHitChance; }
    const ActorValueInfo *QActorValue() const { return Data.pActorValue; }
    const char *GetNodeName() const { return NodeName.QString(); }
    const BSFixedString &QNodeName() const { return NodeName; }
    const char *GetTargetName() const;
    const BSFixedString &QTargetName() const { return TargetName; }
    const BGSLocalizedString &QPartString() const { return PartName; }
    const char *GetPartName() const { return PartName.QString(); }
    void SetPartName(char *);
    const BGSBodyPartDefs::HitReactionData &QHitReactionData() const { return RuntimeHitReactionData; }
    const char *GetGoreObjectName() const;
    const BSFixedString &QGoreObjectName() const { return GoreObjectName; }
    unsigned char GetExplosionChance() const { return Data.cExplosionChance; }
    BGSExplosion *GetExplosion() const { return Data.pExplosion; }
    TESModel *GetExplosionSpecialDebris() { return &ExplosionSpecialDebris; }
    const BGSDebris *GetExplosionGenericDebris() { return Data.pExplosionGenericDebris; }
    unsigned char GetExplosionGenericDebrisCount() const { return Data.cExplosionGenericDebrisCount; }
    float GetExplosionGenericDebrisScale() const { return Data.fExplosionGenericDebrisScale; }
    float GetExplosionSpecialDebrisScale() const { return Data.fExplosionSpecialDebrisScale; }
    BGSImpactDataSet *GetExplosionImpactDataSet() { return Data.pExplosionImpactDataSet; }
    unsigned char GetExplosionDecalCount() const { return Data.cExplosionDecalCount; }
    unsigned char GetNonLethalDismembermentChance() const { return Data.ucNonLethalDismembermentChance; }
    BGSExplosion *GetDismemberExplosion() { return Data.pDismemberExplosion; }
    const BGSDebris *GetDismemberGenericDebris() { return Data.pDismemberGenericDebris; }
    unsigned char GetDismemberGenericDebrisCount() const { return Data.cDismemberGenericDebrisCount; }
    float GetDismemberGenericDebrisScale() const { return Data.fDismemberGenericDebrisScale; }
    BGSImpactDataSet *GetDismemberImpactDataSet() { return Data.pDismemberImpactDataSet; }
    unsigned char GetDismemberDecalCount() const { return Data.cDismemberDecalCount; }
    unsigned char GetGeometrySegmentIndex() const { return Data.cGeometrySegmentIndex; }
    BGSExplosion *GetOnCrippleExplosion() { return Data.pOnCrippleExplosion; }
    const BGSDebris *GetOnCrippleGenericDebris() { return Data.pOnCrippleGenericDebris; }
    unsigned char GetOnCrippleGenericDebrisCount() const { return Data.cOnCrippleGenericDebrisCount; }
    float GetOnCrippleGenericDebrisScale() const { return Data.fOnCrippleGenericDebrisScale; }
    BGSImpactDataSet *GetOnCrippleImpactDataSet() { return Data.pOnCrippleImpactDataSet; }
    unsigned char GetOnCrippleDecalCount() const { return Data.cOnCrippleDecalCount; }
    BGSArtObject *GetArtObject() const { return Data.pArtObject; }
    void SetExplosion(BGSExplosion *);
    void SetExplosionGenericDebris(BGSDebris *);
    void SetExplosionImpactDataSet(BGSImpactDataSet *apObject) { Data.pExplosionImpactDataSet = apObject; }
    void SetDismemberExplosion(BGSExplosion *);
    void SetDismemberGenericDebris(BGSDebris *);
    void SetDismemberImpactDataSet(BGSImpactDataSet *apObject) { Data.pDismemberImpactDataSet = apObject; }
    void SetOnCrippleGenericDebris(BGSDebris *);
    void SetOnCrippleImpactDataSet(BGSImpactDataSet *apObject) { Data.pOnCrippleImpactDataSet = apObject; }
    void SetArtObject(BGSArtObject *);
    void SetGoreTranslate(NiPoint3);
    NiPoint3 GetGoreTranslate() const;
    float QMinCutOffset() const { return Data.kGoreTranslate.x; }
    float QMaxCutOffset() const { return Data.kGoreTranslate.y; }
    float QCutRadius() const { return Data.kGoreTranslate.z; }
    void SetGoreRotate(NiPoint3);
    NiPoint3 GetGoreRotate() const;
    float QTessellationFactor() const { return Data.kGoreRotate.z; }
    BGSArtObject *QDismemberBloodArt() const { return pDismemberBlood; }
    void SetDismemberBloodArt(BGSArtObject *);
    BGSMaterialType *QBloodImpactMaterial() const { return pBloodImpactMaterial; }
    void SetBloodImpactMaterial(BGSMaterialType *);
    BGSMaterialType *QOnCrippleBloodImpactMaterial() const { return pOnCrippleBloodImpactMaterial; }
    void SetOnCrippleBloodImpactMaterial(BGSMaterialType *);
    const BGSTextureSet *QMeatCapTextureSet() const { return pMeatCapTextureSet; }
    void SetMeatCapTextureSet(BGSTextureSet *);
    const BGSTextureSet *QMeatCollarTextureSet() const { return pMeatCollarTextureSet; }
    void SetMeatCollarTextureSet(BGSTextureSet *);
    static void HideLimb(unsigned char auIndex, NiAVObject *apObj);
    static void HideOnCrippleGeometry(unsigned int auIndex, NiAVObject *apObj);
    static void ShowLimb(unsigned char auIndex, NiAVObject *apObj);
    static void HideShowMeatcap(NiAVObject *apObj, unsigned int aiShowIndex, unsigned int aiShowSubindex, bool abDisableOthers,
                                bool abRecurse);
    void RemoveOnCrippleArtObject(Actor *apActor);
    void QueueModels(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueued,
                     IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    void TestHavokLayer();
protected:
    BSFixedString NodeName;
    BSFixedString TargetName;
    BSFixedString HitReactionVariablePrefix;
    BGSBodyPartDefs::HitReactionData RuntimeHitReactionData;
    BGSLocalizedString PartName;
    BSFixedString GoreObjectName;
    TESModel ExplosionSpecialDebris;
    PART_DATA Data;
    BGSArtObject *pDismemberBlood;
    BGSMaterialType *pBloodImpactMaterial;
    BGSMaterialType *pOnCrippleBloodImpactMaterial;
    BGSTextureSet *pMeatCapTextureSet;
    BGSTextureSet *pMeatCollarTextureSet;
};
