#pragma once
#include "bsmain/iomanagerdef.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/baseformcomponent.h"

class ActorValueInfo;
class BGSDamageType;
class BGSDebris;
class BGSDestructibleObjectForm;
class BGSExplosion;
class BGSModelMaterialSwap;
class BSTArrayHeapAllocator;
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
    DestructibleObjectStage();
    ~DestructibleObjectStage();
    void CreateReplacementModel();
    void Copy(DestructibleObjectStage * apCopy);
    void CheckReplacementModel();
    bool GetCapDamage();
    void SetCapDamage(bool);
    bool GetDisableObject();
    void SetDisableObject(bool);
    bool GetDestroyObject();
    void SetDestroyObject(bool);
    bool GetIgnoreExternalDamage();
    void SetIgnoreExternalDamage(bool);
    bool GetBecomesDynamic();
    void SetBecomesDynamic(bool);
    unsigned int GetSequenceNameLength() const;
    const char * QSequenceName() const;
    void SetSequenceName(const char *);
    unsigned char cModelDamageStage;  // 0x0
    unsigned char cHealthPercentage;  // 0x1
    unsigned char cFlags;  // 0x2
    unsigned int iSelfDamagePerSecond;  // 0x4
    BGSExplosion * pExplosion;  // 0x8
    BGSDebris * pDebris;  // 0x10
    unsigned int iDebrisCount;  // 0x18
    BGSModelMaterialSwap * pReplacementModel;  // 0x20
    BSFixedString cSequenceName;  // 0x28
};

struct SAVE_DESTRUCTIBLE_OBJECT_STAGE {
    unsigned char cHealthPercentage;  // 0x0
    unsigned char cStageNum;  // 0x1
    unsigned char cModelDamageStage;  // 0x2
    unsigned char cFlags;  // 0x3
    unsigned int iSelfDamagePerSecond;  // 0x4
    unsigned int iExplosionID;  // 0x8
    unsigned int iDebrisID;  // 0xc
    unsigned int iDebrisCount;  // 0x10
};

class DestructibleObjectData {
public:
    DestructibleObjectData();
    ~DestructibleObjectData();
    unsigned int iHealth;  // 0x0
    unsigned char cNumStages;  // 0x4
    unsigned char cFlags;  // 0x5
    DestructibleObjectStage ** pStagesArray;  // 0x8
    BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pDamageTypesA;  // 0x10
    volatile int iReplacementModelRefCount;  // 0x18
    NiPointer<QueuedFile> spPreloadedReplacementModels;  // 0x20
};

struct SAVE_DESTRUCTIBLE_OBJECT_DATA {
    SAVE_DESTRUCTIBLE_OBJECT_DATA();
    unsigned int iHealth;  // 0x0
    unsigned char cNumStages;  // 0x4
    unsigned char cFlags;  // 0x5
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
    static void LoadChunk(BGSDestructibleObjectForm * apDestruct, TESFile * apFile);
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    void InitHealthFromOwner(TESForm * apOwner);
    DestructibleObjectData * GetData();
    DestructibleObjectStage * GetStageByIndex(unsigned int aiIndex);
    const DestructibleObjectStage * GetStageByIndexC(unsigned int) const;
    unsigned char GetStageCount() const;
    DestructibleObjectStage ** AllocateStages(unsigned char acStagesCount);
    void SortStages();
    void AddStage(DestructibleObjectStage * apNewStage);
    void RemoveStage(unsigned int aiIndex);
    static bool IsDestructible(TESForm * apForm);
    static unsigned int GetObjectHealth(TESForm * apForm);
    static BGSDestructibleObjectForm * GetDestructionForm(TESForm * apForm);
    static int GetModelSwapIndex(TESForm * apForm, TESModel * apModelSwap);
    static TESModel * GetModelSwap(TESForm * apForm, int aiModelSwapIndex);
    bool HasValidStages();
    bool GetTargetableInVATS();
    void SetTargetableInVATS(bool);
    bool GetLargeActorDestroys();
    void SetLargeActorDestroys(bool);
    bool GetHasExplosion();
    void SetHasExplosion(bool abValue);
    unsigned int GetMaxHealth(TESObjectREFR * apRef);
    void DamageObject(TESObjectREFR * apRef, const ActorValueInfo * arDamageType, float afDamage, bool abSelfDamage);
    void DamageObject(TESObjectREFR * apRef, const BGSDamageType & arDamageType, float afDamage, bool abSelfDamage);
    void DamageObject(TESObjectREFR * apRef, float afDamage, bool abSelfDamage);
    unsigned int SpawnExplosionsAtBlastNodes(NiAVObject * apRoot, BGSExplosion * apExplosion, unsigned int aiStageIndex, TESObjectREFR * apRef);
    void FindBlastNodes(NiAVObject * apRoot, unsigned int aiStageIndex, BSTArray<NiNode *, BSTArrayHeapAllocator> & arNodeArray);
    unsigned int SpawnDebrisAtDebrisNodes(NiAVObject * apRoot, BGSDebris * apDebris, unsigned int aiStageIndex, TESObjectREFR * apRef, unsigned int aiNumParticles);
    void FindDebrisNodes(NiAVObject * apRoot, unsigned int aiStageIndex, BSTArray<NiNode *, BSTArrayHeapAllocator> & arNodeArray);
    static void UpdateDamageStageNodes(NiAVObject * apRoot, unsigned int aiStageIndex);
    void FindDamageStageNodes(NiAVObject * apRoot, unsigned int aiStageIndex, BSTArray<NiNode *, BSTArrayHeapAllocator> & arNodeArray);
    bool UpdateCurrentDamageStage(TESObjectREFR * apRef, bool abForceUpdate);
    void ApplyTerminalDamage(TESObjectREFR * apRef);
    void FindModelSwapNodes(NiAVObject * apRoot, BSTArray<NiNode *, BSTArrayHeapAllocator> & arNodeArray);
    static void UpdateDestructibleObjects();
    static void RemoveDestructibleObject(TESObjectREFR * apRef);
    static int CalcDestructionStage(TESObjectREFR * apRef);
    static bool HideSmallDebris(NiAVObject * ap3D);
    void QueueFiles(TESBoundObject * apObject, IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    void PreloadReplacementModels(TESBoundObject * apObject);
    void UnloadReplacementModels();
    static bool IsDangerousObject(TESForm * apForm);
    float CalculateDangerousExplosionDamage(unsigned char apRef, float afRequiredRadius, float afRequiredDamage, BGSExplosion ** apOutExplosion);
    static float CalculateDangerousExplosionDamage(TESObjectREFR * apRef, float afRequiredRadius, float afRequiredDamage, BGSExplosion ** apOutExplosion);
    float CalculateDangerousExplosionTerminalTime(unsigned char acCurrentHealthPercentage, float afRequiredRadius, float afRequiredDamage, BGSExplosion ** apOutExplosion, bool * apOutIsObjectBeingDestroyed);
    static bool CalculateDangerousExplosionResults(TESObjectREFR & arRef, float afDPS, float afTime, BSScrapArray<BSTTuple<BGSExplosion *, float> > & arExplosionArray);
    void DisplayDebugText(IDebugText * apDebugText, TESObjectREFR * apRef);
    void DisplayNodeDebugText(IDebugText * apDebugText, TESObjectREFR * apRef);
    static unsigned int GetSelfDamage(TESObjectREFR * apRef, float afHealth);
    static void SetSelfDamage(TESObjectREFR * apRef, unsigned int aiSelfDamage);
    static void ClearDestruction(TESObjectREFR * apRef);
    static float GetLastUpdateTime();
    static void SetLastUpdateTime(float afTime);
protected:
    void ClearStages();
    void CreateData();
    void RemoveData();
public:
    static const unsigned int uiComponentType;
protected:
    static float fLastTime;
    DestructibleObjectData * pData;  // 0x8
};
