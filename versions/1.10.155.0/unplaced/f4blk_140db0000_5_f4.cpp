#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"


// 1.10.163: 0x140db5250
namespace f4m_140db5250 {
class Actor;
class BGSKeyword;
class NiAVObject;
class TESObjectREFR;
class TESWorldSpace;
class TBO_InstanceData;

enum MEM_CONTEXT { kClearPathMemory = 0x4a, kActorPackageMemory = 0x6d };
class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class ActorMover {
public:
    void ClearPath();
    bool IsPathingComplete() const;
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(object); }

private:
    T* object;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
protected:
    unsigned int value;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Storage {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

enum PTYPE { kMount = 0x29 };
enum PACKAGE_PROCEDURE_TYPE { kMountProcedure = 0x15 };
enum PACK_TARG_TYPE { kReferenceTarget };

class PackageLocation {
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR*);

private:
    char locationData[0x18];
};

class PackageTarget {
public:
    PackageTarget();
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);

private:
    uint64_t targetData[3];
};

class TESPackage {
public:
    enum { kMustReachLocation = 2, kMustComplete = 4 };

    static TESPackage* CreatePackage(PTYPE);
    void SetPackageLocation(const PackageLocation*);
    void SetPackageTarget(PackageTarget*);
    void CopyAllFlags(TESPackage*);

    char formFields[0x20];
    uint32_t packFlags;
    char beforeTarget[0x40 - 0x24];
    PackageTarget* target;
    char beforeProcedure[0xc0 - 0x48];
    PACKAGE_PROCEDURE_TYPE procedureType;
};

struct ActorPackage {
    char beforePackage[8];
    TESPackage* pPackage;
};

enum SIT_SLEEP_STATE { kNotSittingOrSleeping };
enum PROCESS_LEVEL { kNoProcess = -1, kHighProcess, kMiddleHighProcess };

class AIProcess {
public:
    void SetFurniture(Actor&, ObjectRefHandle);
    bool CalculateMountPosition(Actor&, Actor&, float, float, float);
    void ComputeLastTimeProcessed();
    void StartMountDismountTimer();
    void ClearFurniture(Actor&, SIT_SLEEP_STATE);
    void LoadFurnitureSubGraph(const Actor&, TESObjectREFR&, bool);

    char beforeCurrentPackage[0x18];
    ActorPackage CurrentPackage;
    char beforeProcessLevel[0xdf - 0x28];
    unsigned char processLevel;
};

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword*, bool) const;
};

class IKeywordFormBase {
public:
    bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const
    {
        return methods->HasKeyword(this, keyword, instanceData);
    }

private:
    struct VTable {
        void* destructor;
        bool (*HasKeyword)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
    };
    const VTable* methods;
};

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return methods->GetSitSleepState(this); }
    bool IsFlying() const { return (stateFlags & (7u << 14)) != 0; }

private:
    struct VTable {
        void* beforeSitSleepState[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*GetSitSleepState)(const ActorState*);
    };
    const VTable* methods;
    uint32_t stateFlags;
    uint32_t otherFlags;
};

class TESObjectREFR {
public:
    enum FormType : unsigned char { kActorReference = 0x41 };

    ObjectRefHandle GetHandle();
    void SetLocationOnReference(const NiPoint3&);
    TESWorldSpace* GetWorldspace();
    void DisableInputForPlayer(const char*, unsigned int);
    NiAVObject* Get3D() const { return methods->Get3D(this); }

    FormType GetFormType() const { return formType; }
    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }

protected:
    struct VTable {
        void* beforeGet3D[0x460 / sizeof(void*)];
        NiAVObject* (*Get3D)(const TESObjectREFR*);
        void* beforeGetUpPackage[(0x7c8 - 0x468) / sizeof(void*)];
        void (*InitiateGetUpPackage)(Actor*);
        void (*PutCreatedPackage)(Actor*, TESPackage*, bool, bool, bool);
    };
    const VTable* methods;
    char beforeFormType[0x1a - sizeof(void*)];
    FormType formType;
    char afterFormType[0x20 - 0x1b];
    BSHandleRefObject handleRef;
    char beforeKeywordForm[0x50 - 0x30];
    IKeywordFormBase keywordForm;
    char beforeLocation[0xd0 - 0x58];
    NiPoint3 location;
    char beforeExtraList[0x100 - 0xdc];
    ExtraDataList* extraList;
    uint16_t usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class TESWorldSpace {
public:
    void AddToSky(TESObjectREFR*);
};

class Actor : public TESObjectREFR {
public:
    bool InitiateMountPackage(Actor* mount);
    ActorMover* GetCurrentActorMover() const;
    void ClearPath();
    bool IsMountable(const Actor*, bool);
    bool Mount(Actor*, bool);
    void CreateAndAssignInteraction(Actor&, BSTSmartPointer<RefrInteraction>&);

private:
    PROCESS_LEVEL GetProcessLevel() const
    {
        return pCurrentProcess ? static_cast<PROCESS_LEVEL>(pCurrentProcess->processLevel) : kNoProcess;
    }

    char beforeActorState[0x128 - sizeof(TESObjectREFR)];
    ActorState actorState;
    char beforeCurrentProcess[0x300 - 0x138];
    AIProcess* pCurrentProcess;
    char beforeMountFlags[0x43c - 0x308];
    enum { kMountDismountInProgress = 8 };
    uint32_t uiFlags;
};

class PlayerCharacter : public Actor {
public:
    void SetAIControlledToPosition(bool);
};

class PlayerCamera {
public:
    void StartFurnitureMode(const TESObjectREFR*);
};

class FindHorsetoRideFunctor {
public:
    explicit FindHorsetoRideFunctor(Actor* actor) : rider(actor), horse(nullptr), allowUnowned(false) {}
    TESObjectREFR* const& GetHorse() const { return horse; }

private:
    Actor* rider;
    TESObjectREFR* horse;
    bool allowUnowned;
};

class ProcessLists {
public:
    template <class Functor> void ForHighProcessArray(Functor&) const;
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(nullptr) {}
    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& result);
unsigned int* CopyExtraData7BValue(void* list, unsigned int* handle);

namespace InteractionUtils {
BGSKeyword* GetVehicleLinkedRefKeyword();
const BGSKeyword* GetPassengerSeatKeyword();
}

extern "C" Actor* DAT_1459d6fd0;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" PlayerCamera* DAT_1458ceb28;
extern "C" ProcessLists* DAT_1458cee98;

// src: PC_PDB_2019 0x140db5250
bool Actor::InitiateMountPackage(Actor* requestedMount)
{
    Actor* mount = requestedMount;
    bool initiated = false;
    {
        AutoMemContext context(kClearPathMemory);
        GetCurrentActorMover()->ClearPath();
    }
    if (!requestedMount) {
        unsigned int savedMountHandle;
        const unsigned int* handle = CopyExtraData7BValue(extraList, &savedMountHandle);
        SmartPtr_14000ac90 reference;
        ResolveHandle_14000ac90(handle, reference);
        TESObjectREFR* resolved = reference.object;
        if (!resolved) {
            ExtraDataList* data = extraList;
            resolved = data->GetLinkedRef(InteractionUtils::GetVehicleLinkedRefKeyword(), true);
            if (resolved) {
                resolved->IncRefCount();
            } else {
                if (!Get3D())
                    goto checkMount;
                FindHorsetoRideFunctor findHorse(this);
                DAT_1458cee98->ForHighProcessArray(findHorse);
                if (!findHorse.GetHorse())
                    goto checkMount;
                findHorse.GetHorse()->IncRefCount();
                resolved = findHorse.GetHorse();
            }
            reference.object = resolved;
        }
        mount = resolved->GetFormType() == kActorReference ? static_cast<Actor*>(resolved) : nullptr;
        resolved->DecRefCount();
    checkMount:
        if (!mount)
            goto done;
    }
    {
        const PROCESS_LEVEL level = GetProcessLevel();
        if (!mount->Get3D() && mount->eModelState == 1) {
            initiated = true;
        } else if (IsMountable(mount, level > kMiddleHighProcess) && mount->Get3D()) {
            if (level <= kMiddleHighProcess) {
                if (actorState.GetSitSleepState() == kNotSittingOrSleeping) {
                    AIProcess* process = pCurrentProcess;
                    process->SetFurniture(*this, mount->GetHandle());
                    if (level == kMiddleHighProcess) {
                        BSTSmartPointer<RefrInteraction> interaction;
                        CreateAndAssignInteraction(*mount, interaction);
                        Mount(mount, true);
                        if (mount->keywordForm.HasKeyword(InteractionUtils::GetPassengerSeatKeyword(), nullptr))
                            initiated = true;
                    } else if (pCurrentProcess->CalculateMountPosition(*this, *mount, 0.0f, 0.0f, 0.0f)) {
                        if (this == DAT_1459d6fd0) {
                            if (mount->keywordForm.HasKeyword(InteractionUtils::GetPassengerSeatKeyword(), nullptr))
                                DAT_1458ceb28->StartFurnitureMode(mount);
                            DAT_145aa4388->GetCurrentActorMover()->IsPathingComplete();
                            DAT_145aa4388->SetAIControlledToPosition(true);
                            mount->DisableInputForPlayer("BeginMountState", 0x964);
                        }
                        AutoMemContext context(kActorPackageMemory);
                        TESPackage* package = TESPackage::CreatePackage(kMount);
                        package->packFlags &= ~(TESPackage::kMustReachLocation | TESPackage::kMustComplete);
                        PackageLocation packageLocation;
                        packageLocation.SetLocReference(mount);
                        package->SetPackageLocation(&packageLocation);
                        PackageTarget target;
                        package->SetPackageTarget(&target);
                        package->procedureType = kMountProcedure;
                        package->target->SetTargType(kReferenceTarget);
                        package->target->SetTargReference(mount);
                        if (TESPackage* currentPackage = pCurrentProcess->CurrentPackage.pPackage)
                            package->CopyAllFlags(currentPackage);
                        pCurrentProcess->ComputeLastTimeProcessed();
                        methods->PutCreatedPackage(this, package, true, true, false);
                        mount->ClearPath();
                        AIProcess* mountProcess = mount->pCurrentProcess;
                        mount->uiFlags |= kMountDismountInProgress;
                        if (mountProcess && mount->GetProcessLevel() <= kMiddleHighProcess &&
                            mount->GetProcessLevel() >= kHighProcess)
                            mountProcess->StartMountDismountTimer();
                        AIProcess* riderProcess = pCurrentProcess;
                        uiFlags |= kMountDismountInProgress;
                        if (riderProcess && GetProcessLevel() <= kMiddleHighProcess &&
                            GetProcessLevel() >= kHighProcess)
                            riderProcess->StartMountDismountTimer();
                        pCurrentProcess->LoadFurnitureSubGraph(*this, *mount, true);
                        initiated = true;
                    } else {
                        pCurrentProcess->ClearFurniture(*this, kNotSittingOrSleeping);
                    }
                } else {
                    methods->InitiateGetUpPackage(this);
                    initiated = true;
                }
            } else if (mount->actorState.IsFlying()) {
                SetLocationOnReference(mount->location);
                if (TESWorldSpace* world = GetWorldspace())
                    world->AddToSky(this);
                initiated = true;
            } else {
                BSTSmartPointer<RefrInteraction> interaction;
                CreateAndAssignInteraction(*mount, interaction);
            }
        }
    }
done:
    return initiated;
}
}   // namespace f4m_140db5250
