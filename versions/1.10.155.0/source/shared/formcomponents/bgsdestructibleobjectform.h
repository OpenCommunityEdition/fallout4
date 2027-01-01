#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/baseformcomponent.h"

class ActorValueInfo;
class BGSDamageType;
class BGSDebris;
class BGSDestructibleObjectForm;
class BGSExplosion;
class BGSModelMaterialSwap;
class DestructibleObjectData;
class DestructibleObjectStage;
class IDebugText;
class NiAVObject;
class NiNode;
class QueuedFile;
class TESBoundObject;
class TESFile;
class TESForm;
class TESModel;
class TESObjectREFR;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace BGSTypedFormValuePair { union SharedVal; }

class DestructibleObjectStage {
public:
    enum DESTRUCTIBLE_OBJECT_STAGE_FLAGS {
        FLAG_CAP_DAMAGE = 1,
        FLAG_DISABLE_OBJECT,
        FLAG_DESTROY_OBJECT = 4,
        FLAG_IGNORE_EXTERNAL_DAMAGE = 8,
        FLAG_BECOMES_DYNAMIC = 16,
    };
    DestructibleObjectStage() :
        cModelDamageStage(0),
        cHealthPercentage(0),
        cFlags(0),
        iSelfDamagePerSecond(0),
        pExplosion(0),
        pDebris(0),
        iDebrisCount(0),
        pReplacementModel(0) {
    }
    ~DestructibleObjectStage();
    void CreateReplacementModel();
    void Copy(DestructibleObjectStage *apCopy);
    void CheckReplacementModel();
    bool GetCapDamage() { return (cFlags & FLAG_CAP_DAMAGE) ? true : false; }
    void SetCapDamage(bool);
    bool GetDisableObject() { return (cFlags & FLAG_DISABLE_OBJECT) ? true : false; }
    void SetDisableObject(bool);
    bool GetDestroyObject() { return (cFlags & FLAG_DESTROY_OBJECT) ? true : false; }
    void SetDestroyObject(bool);
    bool GetIgnoreExternalDamage() { return (cFlags & FLAG_IGNORE_EXTERNAL_DAMAGE) ? true : false; }
    void SetIgnoreExternalDamage(bool);
    bool GetBecomesDynamic() { return (cFlags & FLAG_BECOMES_DYNAMIC) ? true : false; }
    void SetBecomesDynamic(bool);
    unsigned int GetSequenceNameLength() const;
    const char *QSequenceName() const;
    void SetSequenceName(const char *);
    unsigned char cModelDamageStage;
    unsigned char cHealthPercentage;
    unsigned char cFlags;
    unsigned int iSelfDamagePerSecond;
    BGSExplosion *pExplosion;
    BGSDebris *pDebris;
    unsigned int iDebrisCount;
    BGSModelMaterialSwap *pReplacementModel;
    BSFixedString cSequenceName;
};

struct SAVE_DESTRUCTIBLE_OBJECT_STAGE {
    unsigned char cHealthPercentage;
    unsigned char cStageNum;
    unsigned char cModelDamageStage;
    unsigned char cFlags;
    unsigned int iSelfDamagePerSecond;
    unsigned int iExplosionID;
    unsigned int iDebrisID;
    unsigned int iDebrisCount;
};

class DestructibleObjectData {
public:
    DestructibleObjectData()
        : iHealth(0), cNumStages(0), cFlags(0), pStagesArray(0), pDamageTypesA(0), iReplacementModelRefCount(0) {}
    ~DestructibleObjectData();
    unsigned int iHealth;
    unsigned char cNumStages;
    unsigned char cFlags;
    DestructibleObjectStage **pStagesArray;
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *pDamageTypesA;
    volatile int iReplacementModelRefCount;
    NiPointer<QueuedFile> spPreloadedReplacementModels;
};

struct SAVE_DESTRUCTIBLE_OBJECT_DATA {
    SAVE_DESTRUCTIBLE_OBJECT_DATA() : iHealth(0), cNumStages(0), cFlags(0) {}
    unsigned int iHealth;
    unsigned char cNumStages;
    unsigned char cFlags;
};

struct DestructibleObjectMapManager {
    static void KillSDM();
};

enum DESTRUCTIBLE_OBJECT_FLAGS {
    DOB_TARGETABLEINVATS = 1,
    DOB_LARGE_ACTOR_DESTROYS,
    DOB_HAS_EXPLOSION = 128,
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    static void KillSDM();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    static void LoadChunk(BGSDestructibleObjectForm *apDestruct, TESFile *apFile);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    void InitHealthFromOwner(TESForm *apOwner);
    DestructibleObjectData *GetData() { return pData; }
    DestructibleObjectStage *GetStageByIndex(unsigned int aiIndex) {
        return pData ? aiIndex < pData->cNumStages ? pData->pStagesArray[aiIndex] : 0 : 0;
    }
    const DestructibleObjectStage *GetStageByIndexC(unsigned int) const;
    unsigned char GetStageCount() const { return pData ? pData->cNumStages : 0; }
    DestructibleObjectStage **AllocateStages(unsigned char acStagesCount);
    void SortStages();
    void AddStage(DestructibleObjectStage *apNewStage);
    void RemoveStage(unsigned int aiIndex);
    static bool IsDestructible(TESForm *apForm);
    static unsigned int GetObjectHealth(TESForm *apForm);
    static BGSDestructibleObjectForm *GetDestructionForm(TESForm *apForm);
    static int GetModelSwapIndex(TESForm *apForm, TESModel *apModelSwap);
    static TESModel *GetModelSwap(TESForm *apForm, int aiModelSwapIndex);
    bool HasValidStages();
    bool GetTargetableInVATS() { return pData && (pData->cFlags & DOB_TARGETABLEINVATS) > 0; }
    void SetTargetableInVATS(bool);
    bool GetLargeActorDestroys() { return pData && (pData->cFlags & DOB_LARGE_ACTOR_DESTROYS) > 0; }
    void SetLargeActorDestroys(bool);
    bool GetHasExplosion() { return pData && (pData->cFlags & DOB_HAS_EXPLOSION) > 0; }
    void SetHasExplosion(bool abValue) {
        if (pData) {
            if (abValue)
                pData->cFlags |= DOB_HAS_EXPLOSION;
            else
                pData->cFlags &= ~DOB_HAS_EXPLOSION;
        }
    }
    unsigned int GetMaxHealth(TESObjectREFR *apRef);
    void DamageObject(TESObjectREFR *apRef, const ActorValueInfo *arDamageType, float afDamage, bool abSelfDamage);
    void DamageObject(TESObjectREFR *apRef, const BGSDamageType &arDamageType, float afDamage, bool abSelfDamage);
    void DamageObject(TESObjectREFR *apRef, float afDamage, bool abSelfDamage);
    unsigned int SpawnExplosionsAtBlastNodes(NiAVObject *apRoot, BGSExplosion *apExplosion, unsigned int aiStageIndex,
                                             TESObjectREFR *apRef);
    void FindBlastNodes(NiAVObject *apRoot, unsigned int aiStageIndex, BSTArray<NiNode *> &arNodeArray);
    unsigned int SpawnDebrisAtDebrisNodes(NiAVObject *apRoot, BGSDebris *apDebris, unsigned int aiStageIndex, TESObjectREFR *apRef,
                                          unsigned int aiNumParticles);
    void FindDebrisNodes(NiAVObject *apRoot, unsigned int aiStageIndex, BSTArray<NiNode *> &arNodeArray);
    static void UpdateDamageStageNodes(NiAVObject *apRoot, unsigned int aiStageIndex);
    void FindDamageStageNodes(NiAVObject *apRoot, unsigned int aiStageIndex, BSTArray<NiNode *> &arNodeArray);
    bool UpdateCurrentDamageStage(TESObjectREFR *apRef, bool abForceUpdate);
    void ApplyTerminalDamage(TESObjectREFR *apRef);
    void FindModelSwapNodes(NiAVObject *apRoot, BSTArray<NiNode *> &arNodeArray);
    static void UpdateDestructibleObjects();
    static void RemoveDestructibleObject(TESObjectREFR *apRef);
    static int CalcDestructionStage(TESObjectREFR *apRef);
    static bool HideSmallDebris(NiAVObject *ap3D);
    void QueueFiles(TESBoundObject *apObject, IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    void PreloadReplacementModels(TESBoundObject *apObject);
    void UnloadReplacementModels();
    static bool IsDangerousObject(TESForm *apForm);
    float CalculateDangerousExplosionDamage(unsigned char apRef, float afRequiredRadius, float afRequiredDamage,
                                            BGSExplosion **apOutExplosion);
    static float CalculateDangerousExplosionDamage(TESObjectREFR *apRef, float afRequiredRadius, float afRequiredDamage,
                                                   BGSExplosion **apOutExplosion);
    float CalculateDangerousExplosionTerminalTime(unsigned char acCurrentHealthPercentage, float afRequiredRadius, float afRequiredDamage,
                                                  BGSExplosion **apOutExplosion, bool *apOutIsObjectBeingDestroyed);
    static bool CalculateDangerousExplosionResults(TESObjectREFR &arRef, float afDPS, float afTime,
                                                   BSScrapArray<BSTTuple<BGSExplosion *, float> > &arExplosionArray);
    void DisplayDebugText(IDebugText *apDebugText, TESObjectREFR *apRef);
    void DisplayNodeDebugText(IDebugText *apDebugText, TESObjectREFR *apRef);
    static unsigned int GetSelfDamage(TESObjectREFR *apRef, float afHealth);
    static void SetSelfDamage(TESObjectREFR *apRef, unsigned int aiSelfDamage);
    static void ClearDestruction(TESObjectREFR *apRef);
    static float GetLastUpdateTime();
    static void SetLastUpdateTime(float afTime) { fLastTime = afTime; }
protected:
    void ClearStages();
    void CreateData() {
        if (!pData)
            pData = new DestructibleObjectData;
    }
    void RemoveData() {
        delete pData;
        pData = 0;
    }
public:
    template <class Functor>
    void ForEachDamageType(const Functor &arFunc) const {
        if (pData)
            BGSTypedFormValuePair::ForEachPair(arFunc, pData->pDamageTypesA);
    }
public:
    static const unsigned int uiComponentType = 'FODC';
protected:
    static float fLastTime;
    DestructibleObjectData *pData;
};
