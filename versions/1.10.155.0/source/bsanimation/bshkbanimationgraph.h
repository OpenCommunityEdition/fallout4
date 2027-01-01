#pragma once
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bsiragdolldriver.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class BSAnimationDBData;
class BSAnimationGraphChannel;
class BSFlattenedBoneRef;
class BSTArrayHeapAllocator;
class BSTransformDeltaEvent;
class BShkNonTransformController;
class BShkbGlobalTransitionData;
class IAnimationStreamRead;
class IAnimationStreamWrite;
class NiAVObject;
class NiPoint3;
class NiQuaternion;
class NiTransform;
class bhkWorld;
class hkAabb;
class hkQuaternionf;
class hkVector4f;
class hkbBehaviorGraph;
class hkbContext;
class hkbEventPayload;
class hkbGeneratorOutput;
class hkbProjectData;
class hkbStateMachine;
class hkbVariableValue;
class hknpBSWorld;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
struct BSBoneLODSetting;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTObjectArenaScrapAlloc;
struct BShkbAnimationGraphSwapData;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, template <class> class HashPolicy> class BSTSet;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerHavokRefCount;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationGraphData { struct WeightedClipData; }
namespace BSAnimGraphVisit { class BShkbVisitor; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BShkbHkxDB { class ProjectDBData; struct DBTraits; }

class BShkbAnimationGraph : public BSIntrusiveRefCounted, public BSIRagdollDriver, public BSTEventSource<BSActiveGraphIfInactiveEvent>, public BSTEventSource<BSAnimationGraphEvent>, public BSTEventSource<BSMovementDataChangedEvent>, public BSTEventSource<BSSubGraphActivationUpdate>, public BSTEventSource<BSTransformDeltaEvent> {
public:
    struct DeferredMove {
        hkQsTransformf WorldFromModel;  // 0x0
    };
    struct PushediStateInfo {
        const hkbStateMachine * pStateMachine;  // 0x0
        int iStateNum;  // 0x8
    };
    struct PushedSpeedContourInfo {
        PushedSpeedContourInfo() : bInUse(true) {}
        PushedSpeedContourInfo(const PushedSpeedContourInfo &arCopy)
            : Identifier(arCopy.Identifier), BehaviorPrependedStateMachineName(arCopy.BehaviorPrependedStateMachineName), bInUse(arCopy.bInUse) {}

        bool operator==(const BShkbAnimationGraph::PushedSpeedContourInfo & arPushedInfoC) const {
            return Identifier == arPushedInfoC.Identifier && BehaviorPrependedStateMachineName == arPushedInfoC.BehaviorPrependedStateMachineName;
        }

        bool operator!=(const BShkbAnimationGraph::PushedSpeedContourInfo & arPushedInfoC) const { return !(*this == arPushedInfoC); }
        bool QIsValid() const { return Identifier.QIsValid() && BehaviorPrependedStateMachineName.QLength(); }
        SubgraphIdentifier Identifier;  // 0x0
        BSFixedString BehaviorPrependedStateMachineName;  // 0x8
        bool bInUse;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    BShkbAnimationGraph(unsigned __int64 auiHolderID, bool abSetupBoneLOD);
    virtual ~BShkbAnimationGraph();
    bool Init(const char * apFilename) { return InitImpl(apFilename); }
    bool Activate() { return ActivateImpl(); }
    const BSFixedString & GetProjectName() const { return GetProjectNameImpl(); }
    void Update(const BSAnimationUpdateData & arUpdateData) { UpdateImpl(arUpdateData); }
    bool ShouldBroadcastEvents();

    void BroadcastQueuedEvents(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > & arEvents) {
        BroadcastQueuedEventsImpl(arEvents);
    }

    void Generate(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue) { GenerateImpl(apEventQueue); }

    void ReceiveChannels(const BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arChannelA) {
        ReceiveChannelsImpl(arChannelA);
    }

    bool ReceiveRequest(const BSFixedString & arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue) {
        return ReceiveRequestImpl(arRequest, apEventQueue);
    }

    bool ClearCachedEvent(const BSFixedString & arg0) { return ClearCachedEventImpl(arg0); }
    void PublishChannels(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arChannels) { PublishChannelsImpl(arChannels); }

    bool QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> & arAnimationsA) const {
        return QueryAnimationsImpl(afDeltaTime, arAnimationsA);
    }

    void SetTarget(NiAVObject & arRoot, const bool abMapBonesC) { SetTargetImpl(arRoot, abMapBonesC); }
    NiAVObject * GetTarget() const { return GetTargetImpl(); }
    bool GetState(BSFixedString & arState) const { return GetStateImpl(arState); }
    bool Save(IAnimationStreamWrite & arWriteTo, bool abSaveClipInfo) const { return SaveImpl(arWriteTo, abSaveClipInfo); }
    bool Load(IAnimationStreamRead & arReadFrom) { return LoadImpl(arReadFrom); }
    bool Deactivate(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue) { return DeactivateImpl(apEventQueue); }
    const BSFixedString & GetGraphType() const { return GetGraphTypeImpl(); }
    void SceneGraphChanged() { SceneGraphChangedImpl(); }
    bool GetRootTransform(NiTransform & arTransf) const { return GetRootTransformImpl(arTransf); }
    void SyncFromTarget() { SyncFromTargetImpl(); }
    unsigned __int64 GetHolderID() const { return GetHolderIDImpl(); }

    template <class T>
    bool SetVariable(const BSFixedString &arVarName, const T &arVal) { return SetVariableImpl(arVarName, arVal); }

    template <class T>
    bool GetVariable(const BSFixedString &arVarName, T &arVal) const { return GetVariableImpl(arVarName, arVal); }

    hkbVariableValue * GetVariableSlot(const BSFixedString & arVarName) const;
    hkbCharacter & QCharacter() const { return const_cast<hkbCharacter &>(CharacterInstance); }
    const hkbProjectData * QProjectData() const;

    const SubgraphIdentifier & QIdentifier() const {
        return pProjectDBData ? pProjectDBData->Identifier : SubgraphDataUtils::EmptyIdentifierSC;
    }

    unsigned __int64 QHolderID() const { return uiHolderID; }
    bool QUsesSubgraphs() const { return pSwapData != nullptr; }

    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> * QEventMap() const {
        return pProjectDBData ? &pProjectDBData->mNameToEventID : nullptr;
    }

    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> * QVariableMap() const {
        return pProjectDBData ? &pProjectDBData->mNameToVariableID : nullptr;
    }

    const BSTArray<BSFixedString, BSTArrayHeapAllocator> * QEventNameA() const {
        return pProjectDBData ? &pProjectDBData->EventNamesA : nullptr;
    }

    const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> * QSyncEventSet() const {
        return pProjectDBData ? &pProjectDBData->SyncAnimEvents : nullptr;
    }

    const BSTArray<BSFixedString, BSTArrayHeapAllocator> * QPossibleStates() const {
        return pProjectDBData ? &pProjectDBData->PossibleStatesA : nullptr;
    }

    const BSTHashMap<unsigned short, hkbStateMachine *, BSTDefaultScatterTable> * QStateMachineTemplateMap() const {
        return pProjectDBData ? &pProjectDBData->StateMachineTemplateMap : nullptr;
    }

    const BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> * QRootGlobalTransitionData() const {
        return pProjectDBData ? &pProjectDBData->spGlobalTransitionData : nullptr;
    }

    void VisitGraph(BSAnimGraphVisit::BShkbVisitor & arVisitor) const;
    void PushiState(int aiiStateToSet, int aiPriority, const hkbStateMachine & arStateMachine);
    void PopiState(int aiiStateToSet, int aiPriority, const hkbStateMachine & arStateMachine);
    void PushSpeedContour(const hkbContext & arContextC, const hkbStateMachine & arStateMachineC);
    void PopSpeedContour(const hkbContext & arContextC, const hkbStateMachine & arStateMachineC);
    bool GetCurrentSpeedContourData(SubgraphIdentifier & arIdentifier, BSFixedString & arContourName) const;
    void BeforeWholePhysicsUpdate(void * apWorkingMemory);
    void AfterWholePhysicsUpdate(void * apWorkingMemory, BShkbAnimationGraph::DeferredMove * apDeferredMove);
    void PerformDeferredMove(const BShkbAnimationGraph::DeferredMove & arDeferredMove);
    void SetControlsGamebryoSequence() { bControlsGamebryoAnimation = true; }
    bool QFootIKEnabled() const { return bFootIKEnabled; }
    bool QIsInLoad() const { return bIsInLoad; }
    void QueueRelinkGlobalTransitions() { bQueuedRelinkGlobalTransitions = true; }
    bool QHasUserControlledClipGenerators() { return pProjectDBData && pProjectDBData->bHasUserControlledClipGenerators; }
protected:
    BShkbAnimationGraphSwapData *& QSwapData() { return pSwapData; }
private:
    void UpdateHavokState(float afDeltaTime);
    void GenerateHavokBones();
    void PostGenerate(const hkbContext * apResults);
    void MoveCharacter(const hkQsTransformf & arWorldFromModel);
    void GenerateNonTransControllers();
    void KillNonTransControllers();
    unsigned short OutputToGamebryo(unsigned short auiNumBones, const hkQsTransformf * apWorldFromModel);
    void SyncNonTransControllers(hkbGeneratorOutput & arOutput);
    void RescanNonTransTargets();
    unsigned short GetBoneLOD(const NiPoint3 * apOptionalEyePosition, bool abVisible, bool & abFootIKEnabled, unsigned short ausMinBones);
    void SetupGeneratorOutputs();
    bool IsGraphUpdatable() const;
    bool IsGraphValid() const;
    bool IsCharacterValid() const;
    void InterpPose(unsigned short auiNumBones, BShkbAnimationGraph::DeferredMove * apDeferredMove);
    unsigned short BlendPoses(float afPercent, hkbGeneratorOutput & arBlendedOutput, unsigned short ausNumBones) const;
    void UseContextEventQueue(const hkbContext & arContext, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue);
    void ResetGeneratingInternals();
    bool RemoveStateMachineFromContourQueue(const hkbContext & arContextC, const hkbStateMachine & arStateMachineC, BShkbAnimationGraph::PushedSpeedContourInfo & arContourInfo);
    bool InitImpl(const char * apHavokProjectDataFilename);
    bool ActivateImpl();
    const BSFixedString & GetProjectNameImpl() const;
    void UpdateImpl(const BSAnimationUpdateData & arUpdateData);
    void BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > & arEvents);
    void GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue);
    void ReceiveChannelsImpl(const BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arChannelA);
    bool ReceiveRequestImpl(const BSFixedString & arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue);
    bool ClearCachedEventImpl(const BSFixedString & arEvent);
    void PublishChannelsImpl(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arChannelsA);
    bool QueryAnimationsImpl(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> & arAnimationsA) const;
    void SetTargetImpl(NiAVObject & arRoot, const bool abMapBonesC);
    NiAVObject * GetTargetImpl() const;
    void SyncFromTargetImpl();
    bool GetStateImpl(BSFixedString & arState) const;
    bool SaveImpl(IAnimationStreamWrite & arWriteTo, bool abSaveClipInfo) const;
    bool LoadImpl(IAnimationStreamRead & arReadFrom);
    bool DeactivateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue);
    const BSFixedString & GetGraphTypeImpl() const;
    bool GetRootTransformImpl(NiTransform & arTransf) const;
    void SceneGraphChangedImpl();
    unsigned __int64 GetHolderIDImpl() const;
    template <class T> bool SetWordVariableImplHelper(const BSFixedString &arVarName, T arVal);
    template <class T> bool SetQuadVariableImplHelper(const BSFixedString &arVarName, const T &arVal);
    template <class T> bool GetWordVariableImplHelper(const BSFixedString &arVarName, T &arVal) const;
    template <class T> bool GetQuadVariableImplHelper(const BSFixedString &arVarName, T &arVal) const;
    bool SetVariableImpl(const BSFixedString & arVarName, const hkQuaternionf & arVal);
    bool SetVariableImpl(const BSFixedString & arVarName, const hkVector4f & arVal);
    bool SetVariableImpl(const BSFixedString & arVarName, const NiQuaternion & arVal);
    bool SetVariableImpl(const BSFixedString & arVarName, const NiPoint3 & arVal);
    bool SetVariableImpl(const BSFixedString & arVarName, int arVal);
    bool SetVariableImpl(const BSFixedString & arVarName, float arVal);
    bool SetVariableImpl(const BSFixedString & arVarName, bool arVal);
    bool GetVariableImpl(const BSFixedString & arVarName, hkQuaternionf & arVal) const;
    bool GetVariableImpl(const BSFixedString & arVarName, hkVector4f & arVal) const;
    bool GetVariableImpl(const BSFixedString & arVarName, NiQuaternion & arVal) const;
    bool GetVariableImpl(const BSFixedString & arVarName, NiPoint3 & arVal) const;
    bool GetVariableImpl(const BSFixedString & arVarName, int & arVal) const;
    bool GetVariableImpl(const BSFixedString & arVarName, float & arVal) const;
    bool GetVariableImpl(const BSFixedString & arVarName, bool & arVal) const;
    virtual bool HasRagdollImpl() const;
    virtual bool GetWroteTransformToCharacterImpl() const;
    virtual bool AddRagdollToPhysicsWorldImpl();
    virtual bool RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl(bhkWorld *apPhysicsWorld);
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl(hknpMotionPropertiesId::Preset aeType);
    virtual void RemoveAttachmentsFromWorldImpl();
    virtual void RestoreOriginalMassInRagdollImpl();
    virtual void SetRagdollTargetSyncImpl(bool abGraphSync);
    virtual void EaseInConstraintsImpl(float afDuration);
    virtual void SetConstraintsEnabledForUnlockedBonesImpl(bool);
    virtual void UpdateRagdollConstraintStateImpl();
    virtual void GetRagdollPoseAABBImpl(hkAabb & arPoseAABBOut) const;
    virtual void GetRagdollPhysicsWorldImpl(hknpBSWorld *& arpWorld, bhkWorld *& arpbhkWorld);
    virtual void RagdollInstanceCreatedImpl(hknpBSWorld *);
    virtual bool IsPhysicsDrivenImpl() const;
    virtual void ReleaseRagdollImpl();
    virtual void SetRagdollInWorldCacheValueImpl(bool aInWorld);
public:
    static const BSFixedString GraphTypeName;
private:
    hkbCharacter CharacterInstance;  // 0x1c8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;  // 0x2a0
    BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator> NonTransControllerA;  // 0x2b8
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;  // 0x2d0
    BSTSmallArray<hkRefPtr<hkbEventPayload>, 1> LoadedEventPayloadA;  // 0x2e8
    BSTSmallArray<BSTTuple<int, BShkbAnimationGraph::PushediStateInfo>, 1> iStateQueueA;  // 0x300
    BSTSmallArray<BShkbAnimationGraph::PushedSpeedContourInfo, 1> SpeedContourQueueA;  // 0x328
    float fInterpolationTimeOffsetA[2];  // 0x350
    BSSpinLock SwapDataLock;  // 0x358
    BSFixedString ProjectName;  // 0x360
    BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > ProjectHandle;  // 0x368
    BShkbHkxDB::ProjectDBData * pProjectDBData;  // 0x370
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;  // 0x378
    unsigned __int64 uiHolderID;  // 0x380
    NiPointer<NiAVObject> spSkeletonRoot;  // 0x388
    hkbGeneratorOutput * pOutput;  // 0x390
    hkbGeneratorOutput * pLastOutput;  // 0x398
    BShkbAnimationGraphSwapData * pSwapData;  // 0x3a0
    float fTimestep;  // 0x3a8
    float fCurrentOutputWeight;  // 0x3ac
    float fPreviousOutputWeight;  // 0x3b0
    bhkWorld * pPhysicsWorld;  // 0x3b8
    unsigned short usNumBones;  // 0x3c0
    bool bDirtyNonTransTargets;  // 0x3c2
    bool bIsInLoad;  // 0x3c3
    bool bIsInActivate;  // 0x3c4
    bool bUpdate;  // 0x3c5
    bool bGenerate;  // 0x3c6
    bool bUseBoneLOD;  // 0x3c7
    bool bControlsGamebryoAnimation;  // 0x3c8
    bool bFootIKEnabled;  // 0x3c9
    bool bQueuedRelinkGlobalTransitions;  // 0x3ca
};
