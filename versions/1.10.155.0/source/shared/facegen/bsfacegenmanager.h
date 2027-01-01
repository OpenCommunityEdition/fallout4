#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenutils.h"
#ifdef BETAVERSION
#include "shared/tesforms/character/bgscharactertintdef.h"
#endif

class BGSHeadPart;
class BGSTextureSet;
class BSFaceGenManager;
class BSFaceGenModel;
class BSFaceGenModelMeshData;
class BSFaceGenNiNode;
class BSFaceGenPendingHeadData;
class BSFixedString;
class BSLightingShaderProperty;
class BSTArrayHeapAllocator;
class BSTriShape;
class INISettingCollection;
class NiAVObject;
class NiCamera;
class NiNode;
class NiPoint3;
class QueuedFile;
class TESNPC;
class TESObjectREFR;
struct BSTObjectArenaHeapAlloc;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class SettingT;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class BSFaceGenModelMap {
public:
    class Entry : public NiRefObject {
        Entry(const BSFaceGenModelMap::Entry &);
        Entry();
    public:
        Entry(BSFaceGenModel * apModel, unsigned __int64 auiTime);
        void SetTime(unsigned __int64 auiTime);
    private:
        const BSFaceGenModelMap::Entry & operator=(const BSFaceGenModelMap::Entry &);
    public:
        NiPointer<BSFaceGenModel> spModel;  // 0x10
        unsigned __int64 uiTime;  // 0x18
    };
    typedef NiPointer<BSFaceGenModelMap::Entry> EntryPtr;
    typedef BSTHashMap<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>, BSTDefaultScatterTable> EntryMap;
    BSFaceGenModelMap();
    ~BSFaceGenModelMap();
private:
    bool SetAt(const BSFixedString & apcKey, const NiPointer<BSFaceGenModelMap::Entry> & apModel);
public:
    void SetAt(const char * apcKey, BSFaceGenModel * apModel);
private:
    bool GetAt(const BSFixedString & apcKey, NiPointer<BSFaceGenModelMap::Entry> & aspModel) const;
public:
    bool GetAt(const char * apcKey, NiPointer<BSFaceGenModel> & aspModel, BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> & aspModelMeshData) const;
    bool GetAt(const char * apcKey, NiPointer<BSFaceGenModel> & aspModel);
    void RemoveAllUnusedModels();
    void UnloadAllMeshData();
private:
    bool Remove(const BSFixedString & arKey);
    BSTHashMap<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>, BSTDefaultScatterTable> Map;  // 0x0
    BSReadWriteLock Lock;  // 0x30
    bool bHasFaceGenData;  // 0x38
};

class BSFaceGenManager : public BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum PendingTextureState {
        PTS_IDLE,
        PTS_LOADING,
        PTS_RENDERED,
        PTS_LOADING_PRESET,
    };
    struct PendingCustomizationData {
        PendingCustomizationData(const BSFaceGenManager::PendingCustomizationData & arRhs);
        PendingCustomizationData(TESNPC * apNPC, NiAVObject * apGeom, bool abUpdateBodyTint, bool abInitialize, bool abBlocking, BSFaceGenPendingHeadData * apPendingHeadData, void (*apOnFinish)(void *), void * apOnFinishData, const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> & aspFaceGenData);
        PendingCustomizationData();
        ~PendingCustomizationData();
        const BSFaceGenManager::PendingCustomizationData & operator=(const BSFaceGenManager::PendingCustomizationData & arRhs);
        TESNPC * pNPC;  // 0x0
        NiPointer<NiAVObject> spGeom;  // 0x8
        NiPointer<BSFaceGenPendingHeadData> spPendingHeadData;  // 0x10
        void (*pOnFinish)(void *);  // 0x18
        void * pOnFinishData;  // 0x20
        bool bUpdateBodyTint;  // 0x28
        bool bInitialize;  // 0x29
        bool bBlocking;  // 0x2a
        BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spFaceGenData;  // 0x30
    };
    typedef BSScrapArray<BGSHeadPart *> ScrapHeadPartArray;
    typedef void (*pCustomizationCallbackFn)(void *);
    BSFaceGenManager();
    ~BSFaceGenManager();
    bool QUseFaceGenPreprocessedHeads() const { return bUseFaceGenPreprocessedHeads.Bool(); }
    bool QUseEmotions() const { return bEmotions; }
    void SetUseEmotions(bool abUseEmotions) { bEmotions = abUseEmotions; }
    float QLodDistance() const { return 5e+02f; }
    float QTalkingLodDistance() const { return 2e+03f; }
    bool GetUseMultiThreading() const;
    bool GetUseEyeEnvMapping() const;
    void SetUseProceduralEyeBlinking(bool abUse) { bUseProceduralEyeBlinking = abUse; }
    bool QUseProceduralEyeBlinking() const { return bUseProceduralEyeBlinking; }
    bool QUseRaceMorphs() const { return bUseRaceMorph.Bool(); }
    bool QUseCustomizationMorphs() const { return bUseCustomizationMorphs.Bool(); }
    bool QApplyWrinkles() const { return bApplyWrinkles.Bool(); }
    void SetNumActorsToMorph(unsigned int);
    unsigned int QNumActorsToMorph() const;
    bool QCustomFaceGenerationDisabled() const { return bCustomFaceGenerationDisabled; }
    void SetCustomFaceGenerationDisabled(bool);
    void GetFaceGenModel(const char * apNIFFilename, const char * apTRIFilename, NiPointer<BSFaceGenModel> & aspModel, bool abAllowCreate, bool abHair, bool abHasWrinkleData, const char * apWrinkleMapPath);
    void ClearModelCache();
    void UnloadAllCachedFaceGenData();
    void UnloadAllCachedModelMeshData();
    void PreLoadPresetsTextures(const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> & aspFaceGenData, TESNPC * apNPC, const BSTArray<TESNPC *, BSTArrayHeapAllocator> * pCharacterPresetsA, unsigned int uiPivotIndex);
    void UnloadPresetsTextures();
    void SetRequestedPreset(unsigned int uiPresetIndex) { uiPresetPreloadingPivot = uiPresetIndex; }
    void RefreshMeshFromBaseMorphExtraData(BSTriShape * apGeom);
    void ApplyHairMorph(BSTriShape * apGeom, float afModifierValue);
    void ApplyCharGenMorphToHead(const BSScrapArray<BGSHeadPart *> & arHeadPartA, BSFaceGenNiNode * apHeadNode, const TESNPC * apNPC, const BSFixedString & arsMorphName, float afModifierValue);
    void ApplyCharGenMorphToHead(BSFaceGenNiNode * apHeadNode, const TESNPC * apNPC, const BSFixedString & arsMorphName, float afModifierValue);
    void ApplyCharGenMorphToHeadPart(BSFaceGenNiNode * apHeadNode, BGSHeadPart * apHeadPart, const BSFixedString & arsMorphName, float afModifierValue);
    void SetCamera(NiCamera *apCamera) { pWorldCamera = apCamera; }
    const NiPoint3 & GetCameraPosition() const;
    void ReplaceFaceMeshLOD(BSFaceGenNiNode *, int);
    void OverrideHeadPartTextures(BGSTextureSet * apTexSet, BSLightingShaderProperty * apLightingShaderProp, unsigned int auiWhich, bool abForceDefault);
    void QueueHeadParts(TESNPC * apNPC, IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    static bool CheckNPCUsesPreCalcFace(TESNPC * apNPC);
    void UpdatePendingCustomizationTextures();
private:
    void QueueCustomizationTexturesForNPC(TESNPC * apNPC, NiAVObject * ap3D, bool abUpdateBodyTint, bool abInitialize, BSFaceGenPendingHeadData * apPendingHeadData, void (*apOnQueued)(void *), void (*apOnFinish)(void *), void * apData, const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> & aspFaceGenData);
public:
    void QueueCustomizationTexturesForNPC(TESNPC * apNPC, NiAVObject * ap3D, bool abUpdateBodyTint, bool abInitialize, void (*apOnQueued)(void *), void (*apOnFinish)(void *), void * apData, const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> & aspFaceGenData);
    void QueueCustomizationTexturesForNPC(TESNPC * apNPC, NiAVObject * ap3D, bool abUpdateBodyTint, bool abInitialize, const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> & aspFaceGenData);
    void QueueCustomizationTexturesForNPC(TESNPC * apNPC, NiAVObject * ap3D, bool abUpdateBodyTint, bool abInitialize, BSFaceGenPendingHeadData * apPendingHeadData, const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> & aspFaceGenData);
    void UpdateCustomizationTexturesForNPC(TESNPC * apNPC, NiAVObject * ap3D, bool abUpdateBodyTint, bool abInitialize);
    void LockPendingCustomizationTextureUpdate() { PendingCustomizationTextureUpdateLock.Lock(0); }
    void UnlockPendingCustomizationTextureUpdate() { PendingCustomizationTextureUpdateLock.Unlock(); }
    static bool SetQueuedCustomizationTextureUpdateIsBlocking(bool abBlocking);
    bool QPlayerIsGeneratingFaceTextures() const;
private:
    bool HasNextPendingCustomization();
    void OnFinishUpdateCustomization(const BSFaceGenManager::PendingCustomizationData & arData);
    void SignalFinishUpdateCustomization(const BSFaceGenManager::PendingCustomizationData & arData);
    unsigned int GetNextPreloadingIndex(unsigned int aCurrent);
    static SettingT<INISettingCollection> bUseFaceGenPreprocessedHeads;
    static SettingT<INISettingCollection> bDisableCustomFaceGeneration;
    static SettingT<INISettingCollection> fLodDistance;
    static SettingT<INISettingCollection> fTalkingDistance;
    static SettingT<INISettingCollection> bUseMultiThreadedFaceGen;
    static SettingT<INISettingCollection> bUseEyeEnvMapping;
    static SettingT<INISettingCollection> bLoadBackgroundFaceGen;
    static SettingT<INISettingCollection> bUseRaceMorph;
    static SettingT<INISettingCollection> bUseCustomizationMorphs;
    static SettingT<INISettingCollection> bApplyWrinkles;
    static SettingT<INISettingCollection> uiNumActorsAllowedToMorph;
    static bool bForceCustomizationIsBlocking;
#ifdef BETAVERSION
public:
    BSTHashMap<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable> BlendOpOverideMap;  // 0x8
private:
#endif
    bool bCustomFaceGenerationDisabled;  // 0x1
    unsigned int uiNumActorsToMorph;  // 0x4
    BSNonReentrantSpinLock PendingCustomizationOverflowLock;  // 0x8
    BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128> PendingCustomizationQueue;  // 0x80
    BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128> PendingCustomizationOverflowA;  // 0x3180
    BSFaceGenManager::PendingCustomizationData CurrentPendingCustomization;  // 0x31b8
    BSFaceGenManager::PendingCustomizationData NextPendingCustomization;  // 0x31f0
    BSSpinLock PendingCustomizationTextureUpdateLock;  // 0x3228
    void * pCustomizationBuffer;  // 0x3230
    BSFaceGenUtils::FaceGenData OwnCustomizationData;  // 0x3238
    TESNPC * pCachedNPC;  // 0x3470
    BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spCachedFaceGenData;  // 0x3478
    BSTArray<TESNPC *, BSTArrayHeapAllocator> CachedNPCsA;  // 0x3480
    unsigned int uiCurrentPresetPreloading;  // 0x3498
    unsigned int uiPresetPreloadingPivot;  // 0x349c
    BSFaceGenManager::PendingTextureState ePendingState;  // 0x34a0
    bool bEmotions;  // 0x34a4
    NiCamera * pWorldCamera;  // 0x34a8
    BSFaceGenModelMap ModelMap;  // 0x34b0
    bool bUseProceduralEyeBlinking;  // 0x34f0
    unsigned int iCycleCtrlID;  // 0x34f4
    bool bCyclePositive;  // 0x34f8
    bool bPlayerIsGeneratingTextures;  // 0x34f9
};

class BSFaceGenPendingHeadData : public QueuedFile {
    BSFaceGenPendingHeadData(const BSFaceGenPendingHeadData &);
public:
    BSFaceGenPendingHeadData(TESNPC * apNPC, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    virtual bool GetDescription(char * apDescription, unsigned int auiBufferSize) const;
    void Attach(TESObjectREFR * apRef);
    void Attach();
    void SetCustomizationPending(bool abPending) { bCustomizationPending = abPending; }
    virtual void PostProcess();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QActorHandle() const { return hActor; }
    BSFaceGenNiNode *QFaceGenNode() const { return spFaceNode; }
protected:
    void SetForceBake() { bForceBake = true; }
    bool UpdateLoadState();
    TESNPC *QNPC() const { return pNPC; }
    bool QCustomizationPending() const { return bCustomizationPending; }
private:
    BSFaceGenPendingHeadData & operator=(const BSFaceGenPendingHeadData &);
    virtual bool TryCompleteTask();
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    TESNPC * pNPC;  // 0x60
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x68
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hFaceGenGeom;  // 0x70
    NiPointer<BSFaceGenNiNode> spFaceNode;  // 0x78
    bool bChargen;  // 0x80
    bool bPrepareForShaders;  // 0x81
    bool bCreated;  // 0x82
    bool bCustomizationPending;  // 0x83
    bool bForceBake;  // 0x84
    bool bUpdateBodyTint;  // 0x85
};
