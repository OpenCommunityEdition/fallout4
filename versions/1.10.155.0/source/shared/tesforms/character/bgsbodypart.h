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
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    float fDamageMult;  // 0x0
    BGSDebris * pExplosionGenericDebris;  // 0x8
    BGSExplosion * pExplosion;  // 0x10
    float fExplosionGenericDebrisScale;  // 0x18
    BGSDebris * pDismemberGenericDebris;  // 0x20
    BGSExplosion * pDismemberExplosion;  // 0x28
    float fDismemberGenericDebrisScale;  // 0x30
    BGSDebris * pOnCrippleGenericDebris;  // 0x38
    BGSExplosion * pOnCrippleExplosion;  // 0x40
    float fOnCrippleGenericDebrisScale;  // 0x48
    NiPoint3 kGoreTranslate;  // 0x4c
    NiPoint3 kGoreRotate;  // 0x58
    BGSImpactDataSet * pDismemberImpactDataSet;  // 0x68
    BGSImpactDataSet * pExplosionImpactDataSet;  // 0x70
    BGSImpactDataSet * pOnCrippleImpactDataSet;  // 0x78
    ActorValueInfo * pActorValue;  // 0x80
    BGSArtObject * pArtObject;  // 0x88
    float fExplosionSpecialDebrisScale;  // 0x90
    unsigned char cFlags;  // 0x94
    unsigned char cType;  // 0x95
    unsigned char cHealthPercent;  // 0x96
    unsigned char cToHitChance;  // 0x97
    unsigned char cExplosionChance;  // 0x98
    unsigned char ucNonLethalDismembermentChance;  // 0x99
    unsigned char cDismemberGenericDebrisCount;  // 0x9a
    unsigned char cOnCrippleGenericDebrisCount;  // 0x9b
    unsigned char cExplosionGenericDebrisCount;  // 0x9c
    unsigned char cDismemberDecalCount;  // 0x9d
    unsigned char cOnCrippleDecalCount;  // 0x9e
    unsigned char cExplosionDecalCount;  // 0x9f
    unsigned char cGeometrySegmentIndex;  // 0xa0
};

class BGSBodyPart {
public:
    BGSBodyPart();
    ~BGSBodyPart();
    void InitializeData();
    void ClearData();
    bool Load(TESFile * apFile);
    void InitItem(TESForm * apParentForm);
    bool IsSeverablePart() const;
    bool IsExplodablePart() const;
    bool IsOnCripplePart() const;
    bool IsShowCrippleGeometryPart() const;
    bool IsExplodeChanceAbsolute() const;
    bool IsHitReactionEnabled() const;
    bool IsHitReactionDefault() const;
    bool IsMeatCapSeverPart() const;
    bool IsDamageable() const;
    BGSBodyPartDefs::LIMB_ENUM GetPartType() const;
    float GetDamageMult() const;
    unsigned char GetHealthPercent() const;
    unsigned char GetToHitChance() const;
    const ActorValueInfo * QActorValue() const;
    const char * GetNodeName() const;
    const BSFixedString & QNodeName() const;
    const char * GetTargetName() const;
    const BSFixedString & QTargetName() const;
    const BGSLocalizedString & QPartString() const;
    const char * GetPartName() const;
    void SetPartName(char *);
    const BGSBodyPartDefs::HitReactionData & QHitReactionData() const;
    const char * GetGoreObjectName() const;
    const BSFixedString & QGoreObjectName() const;
    unsigned char GetExplosionChance() const;
    BGSExplosion * GetExplosion() const;
    TESModel * GetExplosionSpecialDebris();
    const BGSDebris * GetExplosionGenericDebris();
    unsigned char GetExplosionGenericDebrisCount() const;
    float GetExplosionGenericDebrisScale() const;
    float GetExplosionSpecialDebrisScale() const;
    BGSImpactDataSet * GetExplosionImpactDataSet();
    unsigned char GetExplosionDecalCount() const;
    unsigned char GetNonLethalDismembermentChance() const;
    BGSExplosion * GetDismemberExplosion();
    const BGSDebris * GetDismemberGenericDebris();
    unsigned char GetDismemberGenericDebrisCount() const;
    float GetDismemberGenericDebrisScale() const;
    BGSImpactDataSet * GetDismemberImpactDataSet();
    unsigned char GetDismemberDecalCount() const;
    unsigned char GetGeometrySegmentIndex() const;
    BGSExplosion * GetOnCrippleExplosion();
    const BGSDebris * GetOnCrippleGenericDebris();
    unsigned char GetOnCrippleGenericDebrisCount() const;
    float GetOnCrippleGenericDebrisScale() const;
    BGSImpactDataSet * GetOnCrippleImpactDataSet();
    unsigned char GetOnCrippleDecalCount() const;
    BGSArtObject * GetArtObject() const;
    void SetExplosion(BGSExplosion *);
    void SetExplosionGenericDebris(BGSDebris *);
    void SetExplosionImpactDataSet(BGSImpactDataSet * apObject);
    void SetDismemberExplosion(BGSExplosion *);
    void SetDismemberGenericDebris(BGSDebris *);
    void SetDismemberImpactDataSet(BGSImpactDataSet * apObject);
    void SetOnCrippleGenericDebris(BGSDebris *);
    void SetOnCrippleImpactDataSet(BGSImpactDataSet * apObject);
    void SetArtObject(BGSArtObject *);
    void SetGoreTranslate(NiPoint3);
    NiPoint3 GetGoreTranslate() const;
    float QMinCutOffset() const;
    float QMaxCutOffset() const;
    float QCutRadius() const;
    void SetGoreRotate(NiPoint3);
    NiPoint3 GetGoreRotate() const;
    float QTessellationFactor() const;
    BGSArtObject * QDismemberBloodArt() const;
    void SetDismemberBloodArt(BGSArtObject *);
    BGSMaterialType * QBloodImpactMaterial() const;
    void SetBloodImpactMaterial(BGSMaterialType *);
    BGSMaterialType * QOnCrippleBloodImpactMaterial() const;
    void SetOnCrippleBloodImpactMaterial(BGSMaterialType *);
    const BGSTextureSet * QMeatCapTextureSet() const;
    void SetMeatCapTextureSet(BGSTextureSet *);
    const BGSTextureSet * QMeatCollarTextureSet() const;
    void SetMeatCollarTextureSet(BGSTextureSet *);
    static void HideLimb(unsigned char auIndex, NiAVObject * apObj);
    static void HideOnCrippleGeometry(unsigned int auIndex, NiAVObject * apObj);
    static void ShowLimb(unsigned char auIndex, NiAVObject * apObj);
    static void HideShowMeatcap(NiAVObject * apObj, unsigned int aiShowIndex, unsigned int aiShowSubindex, bool abDisableOthers, bool abRecurse);
    void RemoveOnCrippleArtObject(Actor * apActor);
    void QueueModels(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> & arQueued, IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    void TestHavokLayer();
protected:
    BSFixedString NodeName;  // 0x0
    BSFixedString TargetName;  // 0x8
    BSFixedString HitReactionVariablePrefix;  // 0x10
    BGSBodyPartDefs::HitReactionData RuntimeHitReactionData;  // 0x18
    BGSLocalizedString PartName;  // 0x40
    BSFixedString GoreObjectName;  // 0x48
    TESModel ExplosionSpecialDebris;  // 0x50
    PART_DATA Data;  // 0x80
    BGSArtObject * pDismemberBlood;  // 0x128
    BGSMaterialType * pBloodImpactMaterial;  // 0x130
    BGSMaterialType * pOnCrippleBloodImpactMaterial;  // 0x138
    BGSTextureSet * pMeatCapTextureSet;  // 0x140
    BGSTextureSet * pMeatCollarTextureSet;  // 0x148
};
