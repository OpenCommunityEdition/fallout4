#include "f4_common.h"
#define NIPOINT3A_SPECIAL_MEMBERS
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "Setting.h"
#include <emmintrin.h>
#include <DirectXMath.h>
#include <math.h>
#include <new>
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140fe23d0
// VATS::Update   vats.cpp:1840
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140fe23e0 {
#define NIPOINT3A_SPECIAL_MEMBERS

struct VATS;
struct TESObjectREFR;
struct Actor;
struct Projectile;
struct VATSCommand;
struct BGSAction;
struct BGSCameraPath;
struct BGSCameraShot;
struct BGSCameraPathManager;
struct VATSCameraContext;
struct BGSSoundDescriptorForm;
struct BGSSoundCategorySnapshot;
struct BSInputEnableManager;
struct BSTimer;
struct UI;
struct UIMessageQueue;
struct NiAVObject;
struct TESActionData;
struct FixedString;
struct WeaponInstance;
struct ProjectileImpact;
struct TESAmmo;
struct PlayerCamera;
struct TaskQueueInterface;
struct ImageSpaceModifierInstance;

struct RefHandle {
    unsigned value;
    RefHandle() : value(0) {}
    RefHandle& operator=(const RefHandle& o) { value = o.value; return *this; }
};

struct ActionInputData {
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
    ActionInputData(float f = 0.0f) : fData(f) {}
    ActionInputData(unsigned int u) : uiData(u) {}
    ActionInputData(int i) : iData(i) {}
    ActionInputData(bool b) : iData(b) {}
};

// src: PDB 1.10.155
struct __declspec(align(16)) VATSCommand {
    enum Action {
        AttackSighted = 4,
        Reload = 5,
        ToggleWeaponDrawn = 7,
        Action9 = 9,
        SightedEnter = 11,
        ActionCount = 12
    };

    long refs;
    Action action;
    RefHandle target;
    unsigned limb;
    NiAVObject* aimAt;
    unsigned char hitData[0xe8];
    void* meleeImpactEffect;
    float actionPointCost;
    float minActionTime;
    float actionExecuteDelay;
    float fakeShotFrequency;
    float damageMult;
    unsigned loadedAmmoCount;
    unsigned char fireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};
static_assert(offsetof(VATSCommand, fireShots) == 0x120, "VATS command layout");

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(VATSCommand*);

// src: reasoned
struct CommandPtr {
    CommandPtr() : ptr(0) {}
    explicit CommandPtr(VATSCommand* command) : ptr(command) { if (ptr) _InterlockedIncrement(&ptr->refs); }
    CommandPtr(const CommandPtr& other) { VATSCommand* p = other.ptr; ptr = p; if (p) _InterlockedIncrement(&p->refs); }
    CommandPtr(CommandPtr&& other) : ptr(other.ptr) { other.ptr = 0; }
    ~CommandPtr() { BSTSmartPointerIntrusiveRefCount_Release(ptr); }

    const CommandPtr& operator=(const CommandPtr& other) {
        if (other.ptr != ptr) {
            VATSCommand* previous = ptr;
            CommandPtr tmp(other);
            ptr = tmp.ptr;
            tmp.ptr = previous;
        }
        return *this;
    }

    VATSCommand* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }

    VATSCommand* ptr;
};

struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
    CommandPtr* Entries() const { return static_cast<CommandPtr*>(data); }
    unsigned Find(const CommandPtr& arValue) const {
        CommandPtr* entries = Entries();
        for (unsigned i = 0; i < size; ++i) {
            if (entries[i].ptr == arValue.ptr)
                return i;
        }
        return static_cast<unsigned>(-1);
    }
    void Add(const CommandPtr& command) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(CommandPtr));
        if (index != static_cast<unsigned>(-1)) {
            CommandPtr* entry = Entries() + index;
            if (entry)
                new (entry) CommandPtr(command);
        }
    }
};

struct NiAVObject {
    struct Methods {
        void (*destroy)(NiAVObject*, unsigned);
        void (*deleteThis)(NiAVObject*);
    };
    const Methods* methods;
    volatile long refs;
    unsigned char avObjectPad[0x94];
    NiPoint3 worldTranslate;

    void IncRefCount() { _InterlockedIncrement(&refs); }
    void DecRefCount() {
        if (_InterlockedDecrement(&refs) == 0)
            methods->deleteThis(this);
    }
};
static_assert(offsetof(NiAVObject, worldTranslate) == 0xa0, "NiAVObject layout");

struct ImageSpaceModifierInstance {
    const void* methods;
    volatile long refs;
    unsigned refPad;
    float strength;
    NiPointer<NiAVObject> target;
    float age;
    unsigned flags;
};
static_assert(offsetof(ImageSpaceModifierInstance, target) == 0x18, "ImageSpaceModifierInstance layout");

// src: PDB 1.10.155
struct SceneFlags {
    unsigned char avObjectBase[0x108];
    uint64_t flags;
    bool QFlag(uint64_t f) const { return (flags & f) != 0; }
    float fade;
    float lastUpdatedFade;
    float alpha;
};

struct ReferenceMethods {
    void (*beforeGet3DFirst[0x458 / 8])();
    NiAVObject* (*get3DFirst)(TESObjectREFR*, bool);
    SceneFlags* (*get3D)(TESObjectREFR*);
    void (*beforeIsDead[(0x600 - 0x468) / 8])();
    bool (*isDead)(TESObjectREFR*, bool);
    void (*beforeIsBeam[(0x648 - 0x608) / 8])();
    bool (*isBeamProjectile)(Projectile*);
    void (*beforeUpdateImpl[(0x678 - 0x650) / 8])();
    void (*updateImpl)(Projectile*, float);
};

struct HandleRefObject {
    struct Methods {
        void (*destroy)(HandleRefObject*, unsigned);
        void (*deleteThis)(HandleRefObject*);
    };
    Methods* methods;
    volatile long refsAndHandle;

    void IncRefCount() {
        _InterlockedIncrement(&refsAndHandle);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&refsAndHandle) & 0x3ff) == 0)
            methods->deleteThis(this);
    }
};

struct __declspec(align(16)) Point3A : NiPoint3A {
    Point3A() {}
    Point3A(const __m128& v) { _mm_store_ps(&x, v); }
    Point3A(const Point3A& o) { _mm_store_ps(&x, _mm_load_ps(&o.x)); }
    operator __m128() const { return _mm_load_ps(&x); }
    Point3A operator-(const Point3A& pt) const { return Point3A(_mm_sub_ps(*this, pt)); }
    float SqrLength() const {
        return DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(*this));
    }
};

struct TESObjectREFR {
    enum { ActorForm = 65 };
    const ReferenceMethods* methods;
    unsigned char formBase[0x12];
    unsigned char formType;
    HandleRefObject handleRef;
    unsigned char referenceData[0xa0];
    Point3A location;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
    RefHandle TESObjectREFR_GetHandle();
};
static_assert(offsetof(TESObjectREFR, location) == 0xd0, "reference layout");

struct Actor : TESObjectREFR {
    struct Methods {
        void (*beforeSetWeaponDrawn[0x648 / 8])();
        void (*setWeaponDrawn)(Actor*, bool);
        void (*beforeUpdateVisibility[(0x7d8 - 0x650) / 8])();
        void (*updateVisibility)(Actor*);
    };
    unsigned char actorBase[0x50];
    struct {
        unsigned movement : 25;
        unsigned meleeAttackState : 3;
        unsigned behavior : 4;
        unsigned reanimating : 1;
        unsigned weaponState : 3;
        unsigned animationFlags : 10;
        unsigned gunState : 4;
        unsigned interaction : 3;
        unsigned inSyncAnimation : 1;
    } state;

    bool IsInSyncAnim() const { return state.inSyncAnimation != 0; }
    const Methods& ActorMethods() const { return *reinterpret_cast<const Methods*>(methods); }
};

struct ProjectileImpact {
    float location[3];
    float normal[3];
    uint64_t decalQuery;
    unsigned collidee;
    void* collisionObject;
    void* material;
    int limb;
    int collisionLayer;
    void* closestBone;
    int resultOverride;
    float decalSize;
    unsigned collisionShapeKey;
    short worldObjectCount;
    short worldObjectIndex;
    bool processed;
    bool spellCast;
    bool effectSpawned;
    bool backface;
};
static_assert(sizeof(ProjectileImpact) == 0x60, "impact layout");

struct ImpactIterator {
    const ProjectileImpact* entry;
    explicit ImpactIterator(const ProjectileImpact* impact) : entry(impact) {}
    bool operator!=(const ImpactIterator& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
};

struct Projectile : TESObjectREFR {
    unsigned char projectileBase[0x30];
    struct Impacts : BSTArrayHeapAllocator, BSTArrayBase {
        ImpactIterator Begin() const {
            return ImpactIterator(size == 0 ? 0 : static_cast<const ProjectileImpact*>(data));
        }
        ImpactIterator End() const {
            return ImpactIterator(size == 0 ? 0 : static_cast<const ProjectileImpact*>(data) + size);
        }
    } impacts;
    unsigned char projectileData[0x138];
    uint64_t flags;
    bool QFlag(uint64_t f) const { return (flags & f) != 0; }
};

struct BGSCameraShot {
    enum Action { Shoot = 0, Fly = 1, Hit = 2 };
    unsigned char formComponents[0x60];
    Action cameraAction;
    unsigned location;
    unsigned target;
    unsigned flags;
    float playerTimeMult;
    float targetTimeMult;
    float globalTimeMult;
    float maxTime;
    float minTime;
    float targetPercentBetweenActors;
    float nearTargetDistance;
};

struct BGSCameraPath {
    unsigned char formAndCond[0x28];
    BSSimpleList<BGSCameraShot*> shotList;
    unsigned char pathData;
};
static_assert(offsetof(BGSCameraPath, shotList) == 0x28, "BGSCameraPath layout");

struct VATSCameraContext {
    BGSCameraPath* forceCameraPath;
    BGSCameraPath* cameraPath;
    BSSimpleList<BGSCameraShot*>* cameraList;
    BGSCameraShot* camera;
    ImageSpaceModifierInstance* imagespaceMod;
    ImageSpaceModifierInstance* transitionImagespaceMod;
    BGSCameraShot::Action cameraAction;
    CommandPtr cameraCommand;
    CommandPtr previousCommand;
    float cameraTimer;
    float cameraMinTimer;
    float dynamicCamCutTime;
    float dynamicCamShotTimer;
    float dynamicCamActionTime;
    float dynamicCamIntroTime;
    float dynamicCamOutroTime;
    float nextHitFrameSec;
    bool advanceCameraShot;
    bool hasFollowCamera;
    bool hasHitCamera;
    bool dynamicCameraTimes;
    bool calculateHitFrame;
    bool forceFirstPerson;
    bool cameraPathFinished;
    NiPoint3 dollyStartingPos;
    float dollyStartTime;
    float dollyPercentage;
    float dollyTime;
    bool dollyToNewPos;
    bool playCameraZoomSounds;
};
static_assert(offsetof(VATSCameraContext, dollyStartingPos) == 0x70, "VATSCameraContext layout");

struct VATS {
    enum Mode { None, Playback };
    void Update();
    void* weaponFiredSink;
    void* projectileBeginUpdateSink;
    void* hitSink;
    void* deathSink;
    void* singletonStorage;
    CommandArray commands;
    Mode mode;
    VATSCameraContext* cameraContext;
    float castingAfterKillDelay;
    NiPointer<Projectile> firstProjectile;
    NiPointer<Projectile> lastProjectile;
    float fakeShotCounter;
    void* meleeAttack;
    void* light;
    int killCount;
    float magicTimeSlowdown;
    float playerMagicTimeSlowdown;
    NiPointer<TESObjectREFR> target;
    NiPointer<Actor> attacker;
    NiPointer<Actor> stranger;
    Projectile* predictionProjectile;
    CommandPtr reloadCommand;
    CommandPtr sightedCommand;
    float playbackTimer;
    float commandTimer;
    bool projectileNearTarget;
    bool applyCritical;
    bool firstAttackExecuted;
    bool firstAttackFired;
    bool readyForShutdown;
    bool wantsStranger;
    BSSpinLock spinLock;
};

static_assert(sizeof(VATS) == 0xd8, "VATS layout");

struct ImpactVisitor {
    VATS* owner;
};

struct TESAmmo {
    unsigned char ammoBase[0x16c];
    unsigned char flags;
};

struct WeaponData {
    virtual ~WeaponData();
    volatile long refs;
    unsigned char instancePad[0x104];
    unsigned uiFlags;

    void DecRef() {
        if (_InterlockedDecrement(&refs) == 0)
            delete this;
    }
};
static_assert(offsetof(WeaponData, uiFlags) == 0x110, "WeaponData layout");

struct Weapon {
    unsigned char formAndWeaponData[0x2a8];
    unsigned uiFlags;
    unsigned char weaponDataTail[0x23];
    signed char weaponType;
};
static_assert(offsetof(Weapon, weaponType) == 0x2cf, "Weapon layout");

struct WeaponInstance {
    Weapon* object;
    WeaponData* data;

    ~WeaponInstance() {
        WeaponData* p = data;
        if (p && _InterlockedDecrement(&p->refs) == 0)
            delete p;
    }
};

extern "C" {
    extern bool bhkWorld_bVatsReplay, VATSUtils_bWaitingForPath;
    extern int DAT_143726c48;
    extern unsigned BGSEquipIndex_INVALID, BGSEquipIndex_DEFAULT;
    extern float DAT_1437269a8, DAT_1437269f0, DAT_143726a08, DAT_143726a20, DAT_143726a68,
        DAT_143726b10, DAT_143726ba0, DAT_143726bb8, DAT_143726c60, DAT_145b5b6d4;
    extern const unsigned char DAT_142c4a270[], DAT_142c4a2a8[];
    extern const float DAT_142c48d60, DAT_142c49180, DAT_142c4b194, DAT_142c4b1a0, DAT_142c4b1b0;
    extern const float NiPoint3_INFINITY_POINT3, DAT_1438487e4, DAT_1438487e8;
    extern const char DAT_142d58ea8[], DAT_142d58ed0[], DAT_142d58ee8[], DAT_142d58f08[];
    extern Actor* pPlayer;
    extern BSTimer appTimer;
    extern BSInputEnableManager* DAT_1458d0780;
    extern BGSCameraPathManager* pCameraPathManager;
    extern BGSSoundCategorySnapshot* DAT_1459dc590;
    extern PlayerCamera* DAT_1458ceb28;
    extern TaskQueueInterface* TaskQueueInterface_pInstance;
    extern UI* DAT_1458d0898;
    extern UIMessageQueue* DAT_1458d0ac8;

    void* op_new(size_t);
    void BSPointerHandleManagerInterface_GetSmartPointer(const RefHandle*, NiPointer<TESObjectREFR>*);
    void ActionInput_dtor(void*);
    void ActionInput_ctor(void*, int, Actor*, BGSAction*, TESObjectREFR*, ActionInputData);
    void BGSObjectInstance_op_assign(WeaponInstance*, const WeaponInstance*);
    unsigned TESAmmo_GetInventoryAmmoTotal(TESObjectREFR*, TESAmmo*);
    void NiPointer_op_assign(NiPointer<Actor>*, const NiPointer<Actor>*);
    float TESObjectREFR_GetHealth(TESObjectREFR*);
    void TESObjectREFR_SetLinkedRef(TESObjectREFR*, TESObjectREFR*, void*);
    BGSCameraPath* BGSCameraPathManager_GetCameraPathToPlay(BGSCameraPathManager*, Actor*, TESObjectREFR*, float*);
    bool BGSCameraShot_IsInitialized(const BGSCameraShot*);
    void BGSCameraShot_FreeCamera(BGSCameraShot*);
    void BGSCameraShot_SetCameraLocation(BGSCameraShot*, NiAVObject*);
    void BGSCameraShot_SetCameraTarget(BGSCameraShot*, NiAVObject*);
    void BGSCameraShot_Update(BGSCameraShot*, float, const NiPoint3*);
    NiAVObject* BGSCameraShot_GetTargetNode(BGSCameraShot*);
    void BGSCameraShot_ResetPath();
    void BGSCameraShot_SetEnableFOVChange(bool);
    void BGSEntryPoint_HandleEntryPoint(int, Actor*, ...);
    VATSCommand::Action ActionPoints_GetAttackAction(int);
    bool ActionPoints_IsAttackAction(VATSCommand::Action);
    bool ActionPoints_IsMeleeAttackAction(VATSCommand::Action);
    BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset();
    const BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor(const char*);
    void SendHUDMessage_ShowPerkVaultBoyOnHUD(const FixedString*, const BGSSoundDescriptorForm*);
    void TESAudio_PushCategorySnapshot(const BGSSoundCategorySnapshot*, float);
    void TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface*, bool, bool);
    float Actor_GetHealthPercentage(Actor*);
    unsigned Actor_GetCurrentAmmoCount(Actor*, unsigned);
    TESAmmo* Actor_GetCurrentAmmo(Actor*, unsigned);
    void Actor_GetCurrentWeapon(Actor*, WeaponInstance*, unsigned);
    WeaponInstance* Actor_GetUnarmedWeapon(Actor*, WeaponInstance*);
    int Actor_GetAttackState(Actor*, unsigned);
    bool Actor_IsAttacking(Actor*, unsigned);
    void Actor_PerformAction(Actor*, int, void*);
    void Actor_PerformAction_2(Actor*, BGSAction*, void*);
    float Actor_GetAlphaMult(Actor*);
    void Actor_SetAlphaMult(Actor*, float);
    bool BeamProjectile_GetCastResultValid(const Projectile*);
    VATSCommand* VATSCommand_ctor(void*);
    VATSCommand* VATSCommand_ctor_2(void*, const VATSCommand*);
    void VATS_AimActorAtObject(Actor*, NiAVObject* const*, bool);
    void VATS_SetupSightedCommand(const CommandPtr*, const RefHandle*, NiAVObject* const*);
    void VATS_SetupReloadCommand(const CommandPtr*, const RefHandle*, NiAVObject* const*);
    void VATS_SetMode(VATS*, VATS::Mode);
    bool VATS_GetCurrentAction(VATS*, CommandPtr*);
    void VATS_GetConditionFunctionAction(VATS*, CommandPtr*);
    void VATS_SetFirstProjectile(VATS*, const NiPointer<Projectile>*);
    void VATS_ClearCommandList(VATS*);
    void VATS_UpdateVATSLight(VATS*, const Point3A*, const NiPointer<TESObjectREFR>*);
    void VATS_FreeHeadAction(VATS*);
    void VATS_PrepareCommandQueue(VATS*, CommandPtr*);
    void VATS_EvaluateCommand(VATS*, CommandPtr*);
    void VATS_SetupAttackerWarp(VATS*, VATSCommand*);
    void VATS_KillPredictionProjectile(VATS*);
    void VATS_SetNextAttackAsCritical(VATS*);
    void VATS_QueryCommandAction(VATS*, Actor*, VATSCommand*, TESActionData*);
    void VATS_ExecuteCommandAction(VATS*, Actor*, VATSCommand*, TESActionData*);
    bool GetTimeUntilImpactFrameSec(const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*, float*, bool, bool);
    void IncreaseCriticalCharge(float, bool);
    bool VATSUtils_HandleDeferredPath(float);
    void VATSUtils_MoveToPathPosition(const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*);
    void VATSUtils_StopCommandAction(VATSCommand*, Actor*);
    unsigned lambda_bea43af5_op_call(const ImpactVisitor*, const ProjectileImpact*);
    void VATSCameraContext_ClearContext(VATSCameraContext*);
    void VATSCameraContext_InitializeCamera(VATSCameraContext*, const VATSCommand*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        const NiPointer<Projectile>*, const NiPointer<Projectile>*);
    bool BSTArray_Insert(CommandArray*, unsigned, const CommandPtr*);
    void BSTArray_Remove(CommandArray*, unsigned, unsigned);
    void VATSCameraContext_SetCameraTimes(VATSCameraContext*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        const NiPointer<Projectile>*, CommandPtr*);
    void VATSCameraContext_UpdateCamera(VATSCameraContext*, const CommandPtr*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        float, float, const NiPointer<Projectile>*, const NiPointer<Projectile>*, BGSCameraPath*);
    void VATSCameraContext_UpdateCurrentCameraAction(VATSCameraContext*, VATSCommand*, unsigned, const NiPointer<Projectile>*, const NiPointer<Projectile>*);
    bool PlayerCamera_GetCameraPosition(PlayerCamera*, NiPoint3*, bool);
    void PlayerCamera_Force1stPerson(PlayerCamera*);
    void PlayerCamera_ForceVATSMode(PlayerCamera*);
    void PlayerCamera_SetSpecialCameraPosition(PlayerCamera*, const NiPoint3*);
    void UIUtils_PlayMenuSound(const char*);
    void BSTimer_SetGlobalTimeMultiplier(BSTimer*, float, bool);
    bool BSInputEnableManager_UserEventEnabled(BSInputEnableManager*, unsigned);
    bool BSInputEnableManager_OtherEventEnabled(BSInputEnableManager*, unsigned);
    void BSFixedString_ctor(FixedString*);
    FixedString* BSFixedString_ctor_2(FixedString*, const char*);
    void BSFixedString_dtor(FixedString*);
    bool UI_GetMenuOpen(UI*, const FixedString*);
    const FixedString* InterfaceStrings_QScopeMenu();
    const FixedString* InterfaceStrings_QVATSMenu();
    void UIMessageQueue_AddMessage(UIMessageQueue*, const FixedString*, int);
    void BSUIMessageData_SendUIMessage(const FixedString*, int, unsigned);
}

struct FixedString {
    const char* value;
};

struct ActionInput {
    const void* methods;
    TESObjectREFR* source;
    TESObjectREFR* target;
    BGSAction* action;
    int priority;
    unsigned data;

    ActionInput(Actor* actor, TESObjectREFR* target, ActionInputData data) {
        ActionInput_ctor(this, 2, actor, 0, target, data);
    }

    ~ActionInput() { ActionInput_dtor(this); }
};

struct ActionOutput {
    FixedString animEvent;
    FixedString targetAnimEvent;
    int result;
    const void* sequence;
    const void* animIdle;
    unsigned sequenceIndex;

    ActionOutput() {
        BSFixedString_ctor(&animEvent);
        BSFixedString_ctor(&targetAnimEvent);
        result = 0;
        sequence = 0;
        animIdle = 0;
        sequenceIndex = 0;
    }

    ~ActionOutput() {
        BSFixedString_dtor(&targetAnimEvent);
        BSFixedString_dtor(&animEvent);
    }
};

struct __declspec(align(16)) TESActionData {
    ActionInput input;
    ActionOutput output;
    unsigned flags;

    TESActionData(Actor* actor, TESObjectREFR* target, ActionInputData data = 0.0f) : input(actor, target, data), flags(0) {
        input.methods = DAT_142c4a2a8;
    }

    ~TESActionData() {
        input.methods = DAT_142c4a270;
    }
};
static_assert(sizeof(TESActionData) == 0x60, "action data layout");

inline int GetIntSetting(const int& v) { return v; }
inline float GetFloatSetting(const float& v) { return v; }

// src: PC_PDB_2019 0x140fe23e0
void VATS::Update() {
    VATS* vats = this;
    BSAutoLock<BSSpinLock> lock(vats->spinLock);
    bhkWorld_bVatsReplay = vats->mode == VATS::Playback;

    Projectile* prediction = vats->predictionProjectile;
    if (prediction && prediction->methods->isBeamProjectile(prediction)) {
        Projectile* beam = vats->predictionProjectile;
        beam->methods->updateImpl(beam, 0.0f);
        if (!BeamProjectile_GetCastResultValid(beam)) {
            const ImpactVisitor visitor = { vats };
            ImpactIterator first = beam->impacts.Begin();
            const ImpactIterator last = beam->impacts.End();
            for (; first != last; ++first) {
                if (lambda_bea43af5_op_call(&visitor, first.entry) != 1)
                    break;
            }
            VATS_KillPredictionProjectile(vats);
        }
    }

    if (vats->mode != VATS::Playback)
        return;
    NiPointer<Actor>& attacker = vats->attacker;
    if (!attacker)
        return;
    CommandPtr current;
    bool closeMenu = false;
    const bool playbackInput = BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 0x800);
    const float normalTime = DAT_142c48d60;
    if (!playbackInput || !BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 0x10)) {
        {
            BSAutoLock<BSSpinLock> queueLock(vats->spinLock);
            if (vats->mode != VATS::None) {
                CommandPtr active;
                if (pPlayer->IsInSyncAnim() ||
                    (VATS_GetCurrentAction(vats, &active) && active->bStranger)) {
                    CommandPtr head;
                    bool hasHead;
                    {
                        BSAutoLock<BSSpinLock> headLock(vats->spinLock);
                        if (vats->commands.size)
                            head = vats->commands.Entries()[0];
                        hasHead = head.ptr != 0;
                    }
                    if (hasHead && head->fireShots > 1) {
                        head->fireShots = 0;
                        head->fakeShotFrequency = 0.0f;
                    }
                    if (vats->commands.size > 1)
                        BSTArray_Remove(&vats->commands, 1, vats->commands.size - 1);
                } else {
                    VATS_ClearCommandList(vats);
                    BSTimer_SetGlobalTimeMultiplier(&appTimer, normalTime, false);
                }
            }
        }
        VATS_ClearCommandList(vats);
        BSTimer_SetGlobalTimeMultiplier(&appTimer, normalTime, false);
        closeMenu = true;
        vats->readyForShutdown = true;
    }

    if (!vats->commands.size) {
        if (vats->readyForShutdown) {
            VATS_SetMode(vats, VATS::None);
        } else {
            closeMenu = true;
            if (vats->wantsStranger) {
                TESObjectREFR* target = vats->target;
                Actor* strangerTarget = 0;
                if (target && target->formType == TESObjectREFR::ActorForm)
                    strangerTarget = static_cast<Actor*>(target);
                vats->wantsStranger = vats->stranger && vats->firstAttackFired && strangerTarget &&
                    !strangerTarget->methods->isDead(strangerTarget, false) &&
                    (TESObjectREFR_GetHealth(strangerTarget) <= static_cast<float>(GetIntSetting(DAT_143726c48)) ||
                     Actor_GetHealthPercentage(strangerTarget) <= GetFloatSetting(DAT_143726c60));
                if (vats->wantsStranger) {
                    NiPointer_op_assign(&attacker, &vats->stranger);
                    TESObjectREFR_SetLinkedRef(vats->stranger, vats->target, 0);
                    void* storage = op_new(sizeof(VATSCommand));
                    CommandPtr command(storage ? VATSCommand_ctor(storage) : 0);
                    command->bStranger = true;
                    command->bExecuteAction = false;
                    command->bActionExecuteSuccess = true;
                    command->target = vats->target->TESObjectREFR_GetHandle();
                    command->fireShots = 1;
                    Actor* stranger = vats->stranger;
                    WeaponInstance weapon;
                    Actor_GetCurrentWeapon(stranger, &weapon, BGSEquipIndex_DEFAULT);
                    if (!weapon.object) {
                        WeaponInstance unarmed;
                        BGSObjectInstance_op_assign(&weapon, Actor_GetUnarmedWeapon(stranger, &unarmed));
                    }
                    command->action = ActionPoints_GetAttackAction(weapon.object ? weapon.object->weaponType : 12);
                    command->bAllowWarp = true;
                    vats->commands.Add(command);
                    if (DAT_1459dc590)
                        TESAudio_PushCategorySnapshot(DAT_1459dc590, DAT_142c49180);
                    UIUtils_PlayMenuSound(DAT_142d58ed0);
                    const BGSSoundDescriptorForm* sound = BGSAudio_GetSoundDescriptor(DAT_142d58ee8);
                    FixedString perkMovie;
                    SendHUDMessage_ShowPerkVaultBoyOnHUD(BSFixedString_ctor_2(&perkMovie, DAT_142d58f08), sound);
                    BSFixedString_dtor(&perkMovie);
                    float fillCriticalCharge = 0.0f;
                    BGSEntryPoint_HandleEntryPoint(140, pPlayer, &fillCriticalCharge);
                    if (fillCriticalCharge > 0.0f)
                        IncreaseCriticalCharge(0.0f, true);
                }
            }
        }
    }

    if (vats->commands.size) {
        current = vats->commands.Entries()[0];
        if (current && current->bStranger)
            closeMenu = true;

        if (vats->applyCritical) {
            VATS_SetNextAttackAsCritical(vats);
            if (current->bCriticalAttack && ActionPoints_IsMeleeAttackAction(current->action)) {
                vats->cameraContext->calculateHitFrame = true;
                current->bExecuteAction = true;
                current->bActionExecuteSuccess = false;
                current->bShotFired = false;
                Actor* source = attacker;
                Actor_PerformAction_2(source, AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset(), 0);
            }
        }

        bool retire = false;
        vats->playbackTimer += DAT_145b5b6d4;
        vats->commandTimer += DAT_145b5b6d4;
        NiPointer<TESObjectREFR>& target = vats->target;
        BSPointerHandleManagerInterface_GetSmartPointer(&current->target, &target);
        if (current->aimAt && !current->bStranger && !current->bSyncedAnim) {
            Actor* source = attacker;
            VATS_AimActorAtObject(source, &current->aimAt, ActionPoints_IsMeleeAttackAction(current->action));
        }

        if (current->bActionExecuteSuccess && ActionPoints_IsAttackAction(current->action) && current->fireShots) {
            float maxTime = current->bSyncedAnim ? DAT_143726a08 : DAT_1437269f0;
            if (vats->commandTimer > maxTime) {
                if (!current->bShotFired) {
                    retire = true;
                    VATSUtils_StopCommandAction(current.ptr, attacker);
                } else if (!Actor_IsAttacking(attacker, BGSEquipIndex_INVALID)) {
                    Actor_PerformAction(attacker, 39, 0);
                    retire = true;
                }
            }
        }

        BGSCameraShot* camera = vats->cameraContext->camera;
        if (camera && BGSCameraShot_IsInitialized(camera)) {
            const NiPointer<Projectile>& projRef = vats->firstProjectile ? vats->firstProjectile : vats->lastProjectile;
            Projectile* projectile = projRef;
            VATSCameraContext* context = vats->cameraContext;
            if (context->camera->nearTargetDistance > 0.0f &&
                (vats->projectileNearTarget || (projectile && projectile->QFlag(1ULL << 31)))) {
                context->advanceCameraShot = true;
            }
            if (projectile && !projectile->QFlag(1ULL << 25) && target &&
                vats->cameraContext->camera->cameraAction == BGSCameraShot::Fly) {
                if ((projectile->location - attacker->location).SqrLength() -
                    (target->location - attacker->location).SqrLength() > DAT_1437269a8 * DAT_1437269a8) {
                    if (projectile == vats->firstProjectile) {
                        NiPointer<Projectile> empty;
                        VATS_SetFirstProjectile(vats, &empty);
                    } else {
                        NiPointer<Projectile> empty;
                        vats->lastProjectile = empty;
                    }
                    vats->cameraContext->advanceCameraShot = true;
                }
            }
        }

        if (current.ptr != vats->cameraContext->cameraCommand.ptr) {
            VATS_PrepareCommandQueue(vats, &current);
        }

        bool chained = false;
        BGSCameraPath* newPath = 0;
        if (!VATSUtils_bWaitingForPath) {
            CommandPtr next(vats->commands.size > 1 ? CommandPtr(vats->commands.Entries()[1]) : CommandPtr());
            bool chain = next && next->bAttemptChain &&
                Actor_GetAttackState(pPlayer, BGSEquipIndex_DEFAULT) == 4 &&
                target && !target->methods->isDead(target, false) &&
                ActionPoints_IsMeleeAttackAction(current->action) && next->bExecuteAction &&
                ActionPoints_IsMeleeAttackAction(next->action) && !current->bCriticalAttack &&
                !next->bCriticalAttack;

            if (vats->cameraContext->cameraPathFinished || chain) {
                if (chain) {
                    next->bAttemptChain = false;
                    TESActionData chainAction(attacker, target);
                    VATS_EvaluateCommand(vats, &next);
                    VATS_QueryCommandAction(vats, attacker, next.ptr, &chainAction);
                    VATS_ExecuteCommandAction(vats, attacker, next.ptr, &chainAction);
                    chained = next->bActionExecuteSuccess;
                    if (chained) {
                        vats->cameraContext->calculateHitFrame = true;
                        VATS_FreeHeadAction(vats);
                        newPath = vats->cameraContext->forceCameraPath;
                        if (!newPath) {
                            float maxTime;
                            newPath = BGSCameraPathManager_GetCameraPathToPlay(pCameraPathManager, attacker, target, &maxTime);
                        }
                        current = vats->commands.Entries()[0];
                        BSPointerHandleManagerInterface_GetSmartPointer(&current->target, &target);
                    } else {
                        next->bExecuteAction = true;
                    }
                }

                if (vats->cameraContext->cameraPathFinished || chained) {
                    if (!chain) {
                        CommandPtr evaluate;
                        VATS_GetConditionFunctionAction(vats, &evaluate);
                        VATS_EvaluateCommand(vats, &evaluate);
                    }
                    VATS_SetupAttackerWarp(vats, current.ptr);
                }
            }
        }

        if (attacker->methods->get3D(attacker) && VATSUtils_HandleDeferredPath(DAT_145b5b6d4)) {
            if (current->bAllowWarp &&
                (vats->wantsStranger || (ActionPoints_IsMeleeAttackAction(current->action) &&
                    !current->bSyncedAnim &&
                    (vats->cameraContext->cameraPathFinished ||
                        (!current->bAttemptChain && current->bActionExecuteSuccess))))) {
                current->bAllowWarp = false;
                VATSUtils_MoveToPathPosition(&attacker, &target);
                if (vats->wantsStranger && vats->stranger && Actor_GetAlphaMult(vats->stranger) != normalTime) {
                    Actor_SetAlphaMult(vats->stranger, DAT_142c4b1b0);
                    SceneFlags* scene = vats->stranger->methods->get3D(vats->stranger);
                    if (scene) {
                        scene->flags |= 0x8000;
                        scene->alpha = 1.0f;
                    }
                    vats->stranger->ActorMethods().updateVisibility(vats->stranger);
                }
            }

            VATSCameraContext* context = vats->cameraContext;
            if (context->cameraPathFinished && !current->bCriticalAttack &&
                current->bExecuteAction &&
                (!context->cameraCommand || ActionPoints_IsMeleeAttackAction(context->cameraCommand->action))) {
                Actor* source = attacker;
                Actor_PerformAction_2(source, AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset(), 0);
            }

            TESActionData action(attacker, target);
            if (!chained && current->bExecuteAction)
                VATS_QueryCommandAction(vats, attacker, current.ptr, &action);

            VATSCameraContext_UpdateCamera(vats->cameraContext, &current, &attacker, &target,
                vats->commandTimer, vats->playbackTimer, &vats->firstProjectile, &vats->lastProjectile, newPath);

            if (!vats->cameraContext->cameraPathFinished && current->bExecuteAction &&
                vats->commandTimer >= current->actionExecuteDelay) {
                VATS_ExecuteCommandAction(vats, attacker, current.ptr, &action);
                if (current->bActionExecuteSuccess && ActionPoints_IsMeleeAttackAction(current->action))
                    vats->cameraContext->calculateHitFrame = true;
                if (!current->bExecuteAction && !current->bActionExecuteSuccess &&
                    current->action != VATSCommand::SightedEnter) {
                    VATS_FreeHeadAction(vats);
                }
            }

            if (ActionPoints_IsAttackAction(current->action)) {
                if (vats->cameraContext->cameraPathFinished) {
                    retire = true;
                } else if (!vats->cameraContext->dynamicCameraTimes && !current->fireShots &&
                    vats->cameraContext->cameraMinTimer <= 0.0f) {
                    if (ActionPoints_IsMeleeAttackAction(current->action)) {
                        VATSCameraContext_UpdateCurrentCameraAction(vats->cameraContext, current.ptr, attacker->state.meleeAttackState,
                            &vats->firstProjectile, &vats->lastProjectile);
                        retire = true;
                    } else if (vats->cameraContext->cameraPathFinished ||
                        (vats->cameraContext->camera && vats->cameraContext->camera->cameraAction != BGSCameraShot::Fly)) {
                        retire = true;
                    }
                }

                CommandPtr next(vats->commands.size > 1 ? CommandPtr(vats->commands.Entries()[1]) : CommandPtr());
                if (!current->fireShots && next && next->action != VATSCommand::Reload) {
                    VATS_PrepareCommandQueue(vats, &next);
                    if (next->action == VATSCommand::Reload) {
                        TESActionData reloadAction(attacker, target);
                        VATS_QueryCommandAction(vats, attacker, next.ptr, &reloadAction);
                        VATS_ExecuteCommandAction(vats, attacker, next.ptr, &reloadAction);
                    }
                }
            } else {
                switch (current->action) {
                case VATSCommand::Reload:
                    retire = (attacker->state.gunState != 4 &&
                                  Actor_GetCurrentAmmoCount(attacker, BGSEquipIndex_DEFAULT) != 0) ||
                        DAT_143726a20 <= vats->commandTimer;
                    break;
                case VATSCommand::ToggleWeaponDrawn:
                    if (!Actor_IsAttacking(attacker, BGSEquipIndex_INVALID)) {
                        attacker->ActorMethods().setWeaponDrawn(attacker, static_cast<int>(attacker->state.weaponState) < 3);
                        retire = true;
                    }
                    break;
                case VATSCommand::SightedEnter:
                    retire = current->minActionTime <= vats->commandTimer;
                    break;
                case VATSCommand::ActionCount:
                    retire = true;
                    break;
                }
            }
        }

        if (retire)
            VATS_FreeHeadAction(vats);
    }

    if (!vats->commands.size && closeMenu) {
        UI* ui = DAT_1458d0898;
        if (UI_GetMenuOpen(ui, InterfaceStrings_QVATSMenu())) {
            UIMessageQueue* queue = DAT_1458d0ac8;
            UIMessageQueue_AddMessage(queue, InterfaceStrings_QVATSMenu(), 3);
        } else {
            BSTimer_SetGlobalTimeMultiplier(&appTimer, normalTime, false);
        }
        vats->readyForShutdown = true;
    }

    if (vats->target && vats->mode != VATS::None)
        VATS_UpdateVATSLight(vats, &attacker->location, &vats->target);
}

// src: PC_PDB_2019 0x140fe3760 (VATS::SetFirstProjectile)
// @f4-second-body 0x140fe3760
extern "C" void VATS_SetFirstProjectile(VATS* vats, const NiPointer<Projectile>* spProjectile) {
    Projectile* proj = *spProjectile;
    if (proj && proj->QFlag(1ULL << 0))
        return;

    Projectile* currentFirst = vats->firstProjectile;
    if (currentFirst && currentFirst->QFlag(1ULL << 31)) {
        BGSCameraShot* cam = vats->cameraContext->camera;
        if (cam && cam->nearTargetDistance > 0.0f)
            vats->projectileNearTarget = true;
    }

    vats->firstProjectile = *spProjectile;

    BGSCameraShot* cam = vats->cameraContext->camera;
    if (!cam)
        return;

    if (cam->location == 1) {
        Projectile* next = *spProjectile;
        NiAVObject* loc3d = next ? reinterpret_cast<NiAVObject*>(next->methods->get3D(next)) : 0;
        BGSCameraShot_SetCameraLocation(vats->cameraContext->camera, loc3d);
    }
    if (vats->cameraContext->camera->target == 1) {
        Projectile* next = *spProjectile;
        NiAVObject* tgt3d = next ? reinterpret_cast<NiAVObject*>(next->methods->get3D(next)) : 0;
        BGSCameraShot_SetCameraTarget(vats->cameraContext->camera, tgt3d);
    }
    if (vats->commands.size && vats->attacker) {
        VATSCameraContext_UpdateCurrentCameraAction(vats->cameraContext, vats->commands.Entries()[0].ptr,
            vats->attacker->state.meleeAttackState, &vats->firstProjectile, &vats->lastProjectile);
    }
    if (*spProjectile) {
        VATSCameraContext* ctx = vats->cameraContext;
        if (ctx->cameraAction > ctx->camera->cameraAction &&
            (ctx->cameraMinTimer <= 0.0f || ctx->dynamicCameraTimes)) {
            ctx->advanceCameraShot = true;
        }
    }
}

// src: PC_PDB_2019 0x140fe5f50 (VATS::PrepareCommandQueue)
// @f4-second-body 0x140fe5f50
extern "C" void VATS_PrepareCommandQueue(VATS* vats, CommandPtr* spCommand) {
    if (!*spCommand || !ActionPoints_IsAttackAction((*spCommand)->action) ||
        ActionPoints_IsMeleeAttackAction((*spCommand)->action) || (*spCommand)->bStranger) {
        return;
    }

    BSAutoLock<BSSpinLock> lock(vats->spinLock);
    unsigned idx = vats->commands.Find(*spCommand);
    if (idx == static_cast<unsigned>(-1))
        return;

    unsigned loadedAmmo = Actor_GetCurrentAmmoCount(pPlayer, BGSEquipIndex_DEFAULT);
    if (loadedAmmo == 0) {
        RefHandle tgt = (*spCommand)->target;
        VATS_SetupReloadCommand(&vats->reloadCommand, &tgt, &(*spCommand)->aimAt);
        BSTArray_Insert(&vats->commands, idx, &vats->reloadCommand);
        if ((*spCommand)->action == VATSCommand::AttackSighted) {
            RefHandle sightedTgt = (*spCommand)->target;
            VATS_SetupSightedCommand(&vats->sightedCommand, &sightedTgt, &(*spCommand)->aimAt);
            BSTArray_Insert(&vats->commands, idx + 1, &vats->sightedCommand);
        }
        *spCommand = vats->reloadCommand;
        return;
    }

    TESAmmo* ammo = Actor_GetCurrentAmmo(pPlayer, BGSEquipIndex_DEFAULT);
    unsigned totalAmmo = static_cast<unsigned>(-1);
    if (!ammo || !(ammo->flags & 2))
        totalAmmo = TESAmmo_GetInventoryAmmoTotal(pPlayer, ammo);

    unsigned shotsAvailable = ammo ? (totalAmmo < (*spCommand)->fireShots ? totalAmmo : (*spCommand)->fireShots) : 1;
    unsigned char origShots = (*spCommand)->fireShots;
    unsigned char fireNow = static_cast<unsigned char>(loadedAmmo) < origShots
        ? static_cast<unsigned char>(loadedAmmo) : origShots;
    float costPerShot = (*spCommand)->actionPointCost / static_cast<float>(origShots);
    (*spCommand)->fireShots = fireNow;
    (*spCommand)->actionPointCost = static_cast<float>((*spCommand)->fireShots) * costPerShot;

    if (loadedAmmo < shotsAvailable) {
        unsigned char remaining = static_cast<unsigned char>(shotsAvailable - loadedAmmo);
        void* mem = op_new(sizeof(VATSCommand));
        CommandPtr splitCmd(mem ? VATSCommand_ctor_2(mem, spCommand->ptr) : 0);
        splitCmd->fireShots = remaining;
        splitCmd->actionPointCost = static_cast<float>(remaining) * costPerShot;
        BSTArray_Insert(&vats->commands, idx + 1, &splitCmd);
    }
}

// src: PC_PDB_2019 0x140fedea0 (VATSCameraContext::UpdateCamera)
// @f4-second-body 0x140fedea0
extern "C" void VATSCameraContext_UpdateCamera(VATSCameraContext* ctx, const CommandPtr* spCommand,
    const NiPointer<Actor>* spAttacker, const NiPointer<TESObjectREFR>* spTarget,
    float commandTimer, float playbackTimer,
    const NiPointer<Projectile>* spFirstProjectile, const NiPointer<Projectile>* spLastProjectile,
    BGSCameraPath* forcePath) {
    if (ctx->cameraCommand.ptr != spCommand->ptr) {
        ctx->previousCommand = ctx->cameraCommand;
        ctx->cameraCommand = *spCommand;
        if (ctx->previousCommand &&
            (ctx->previousCommand->action == VATSCommand::SightedEnter ||
             ctx->previousCommand->action == VATSCommand::Reload)) {
            CommandPtr cmdCopy(*spCommand);
            VATSCameraContext_SetCameraTimes(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
        } else {
            VATSCameraContext_ClearContext(ctx);
        }
    }

    if (ctx->camera && BGSCameraShot_IsInitialized(ctx->camera) &&
        commandTimer > DAT_143726a68 &&
        (*spCommand)->action != VATSCommand::SightedEnter &&
        (*spCommand)->action != VATSCommand::Reload) {
        ctx->cameraMinTimer -= DAT_145b5b6d4;
        if (ctx->cameraMinTimer < 0.0f)
            ctx->cameraMinTimer = 0.0f;
        ctx->cameraTimer -= DAT_145b5b6d4;
        if (ctx->cameraTimer < 0.0f)
            ctx->cameraTimer = 0.0f;
        ctx->dynamicCamShotTimer += DAT_145b5b6d4;
    }

    if (!ctx->cameraList || forcePath) {
        BGSCameraPath* path = forcePath;
        if (!path) {
            float unusedMaxTime = 0.0f;
            path = ctx->forceCameraPath;
            if (!path)
                path = BGSCameraPathManager_GetCameraPathToPlay(pCameraPathManager, *spAttacker, *spTarget, &unusedMaxTime);
        }
        ctx->cameraPath = path;
        BGSCameraShot_ResetPath();
        ctx->cameraList = ctx->cameraPath ? &ctx->cameraPath->shotList : 0;
        ctx->cameraPathFinished = false;
        if (ctx->cameraPath)
            ctx->dynamicCameraTimes = ((ctx->cameraPath->pathData >> 2) & 1) != 0;
        for (BSSimpleList<BGSCameraShot*>* node = ctx->cameraList; node && node->m_item; node = node->m_pkNext) {
            ctx->hasFollowCamera = ctx->hasFollowCamera || node->m_item->cameraAction == BGSCameraShot::Fly;
            ctx->hasHitCamera = ctx->hasHitCamera || node->m_item->cameraAction == BGSCameraShot::Hit;
        }
        ctx->advanceCameraShot = true;
    }

    VATSCameraContext_UpdateCurrentCameraAction(ctx, spCommand->ptr, (*spAttacker)->state.meleeAttackState, spFirstProjectile, spLastProjectile);

    WeaponInstance playerWeapon;
    Actor_GetCurrentWeapon(pPlayer, &playerWeapon, BGSEquipIndex_DEFAULT);

    if (ctx->camera && ActionPoints_IsMeleeAttackAction(ctx->cameraCommand->action)) {
        if (ctx->camera->cameraAction == BGSCameraShot::Shoot &&
            ctx->cameraCommand->bExecuteAction &&
            ctx->dynamicCamCutTime >= 0.0f) {
            ctx->dynamicCamCutTime = -1.0f;
        }
        if (ctx->calculateHitFrame) {
            ctx->calculateHitFrame = false;
            bool isFlag15 = false;
            if (playerWeapon.object) {
                unsigned flags = playerWeapon.data ? playerWeapon.data->uiFlags : playerWeapon.object->uiFlags;
                isFlag15 = ((flags >> 15) & 1) != 0;
            }
            GetTimeUntilImpactFrameSec(spAttacker, spTarget, &ctx->nextHitFrameSec,
                ctx->cameraCommand->bSyncedAnim, isFlag15);
            CommandPtr cmdCopy(ctx->cameraCommand);
            VATSCameraContext_SetCameraTimes(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
        }
    }

    if (ctx->camera) {
        if (ctx->dynamicCameraTimes) {
            ctx->advanceCameraShot = ctx->advanceCameraShot ||
                (ctx->dynamicCamCutTime >= 0.0f && ctx->dynamicCamCutTime < ctx->dynamicCamShotTimer);
        } else {
            ctx->advanceCameraShot = ctx->advanceCameraShot ||
                (ctx->cameraMinTimer <= 0.0f &&
                 (ctx->cameraAction > ctx->camera->cameraAction || ctx->cameraTimer <= 0.0f));
        }
    }

    bool hasScope = false;
    if (playerWeapon.object) {
        unsigned flags = playerWeapon.data ? playerWeapon.data->uiFlags : playerWeapon.object->uiFlags;
        hasScope = ((flags >> 21) & 1) != 0;
    }

    while (ctx->advanceCameraShot) {
        ctx->advanceCameraShot = false;
        BGSCameraShot* prevCam = ctx->camera;
        BSSimpleList<BGSCameraShot*>* node = ctx->cameraList;
        if (prevCam) {
            while (node) {
                BGSCameraShot* item = node->m_item;
                node = node->m_pkNext;
                if (item == prevCam)
                    break;
            }
        }
        BGSCameraShot* nextCam = node ? node->m_item : 0;
        if (nextCam) {
            if (prevCam)
                BGSCameraShot_FreeCamera(prevCam);
            ctx->camera = nextCam;
            ctx->cameraTimer = 0.0f;
            ctx->cameraMinTimer = 0.0f;
            ctx->dynamicCamCutTime = -1.0f;
            ctx->dynamicCamShotTimer = 0.0f;
            ctx->dynamicCamActionTime = 0.0f;
            ctx->dynamicCamIntroTime = 0.0f;
            ctx->dynamicCamOutroTime = 0.0f;
        }
        ctx->cameraPathFinished = (nextCam == 0);
        if (!ctx->cameraPathFinished) {
            CommandPtr cmdCopy(*spCommand);
            VATSCameraContext_SetCameraTimes(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
            if (ctx->camera && ((ctx->camera->flags & 8) || ctx->forceFirstPerson)) {
                PlayerCamera_Force1stPerson(DAT_1458ceb28);
                if (hasScope) {
                    BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), 1, 2);
                    TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
                }
            } else {
                PlayerCamera_ForceVATSMode(DAT_1458ceb28);
                if (hasScope)
                    BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), 3, 3);
            }
            if (ctx->camera && !BGSCameraShot_IsInitialized(ctx->camera)) {
                VATSCameraContext_InitializeCamera(ctx, spCommand->ptr, spAttacker, spTarget, spFirstProjectile, spLastProjectile);
                if (!BGSCameraShot_IsInitialized(ctx->camera))
                    ctx->advanceCameraShot = true;
            }
        }
    }

    if (ctx->camera) {
        if (BGSCameraShot_IsInitialized(ctx->camera)) {
            if (ctx->dollyToNewPos && ctx->dollyStartTime < 0.0f) {
                ctx->dollyStartTime = playbackTimer;
                PlayerCamera_GetCameraPosition(DAT_1458ceb28, &ctx->dollyStartingPos, true);
            }
            NiPoint3 camPos;
            PlayerCamera_GetCameraPosition(DAT_1458ceb28, &camPos, true);
            NiPointer<NiAVObject> camTarget(BGSCameraShot_GetTargetNode(ctx->camera));
            if (camTarget) {
                float dx = camTarget->worldTranslate.x - camPos.x;
                float dy = camTarget->worldTranslate.y - camPos.y;
                float dz = camTarget->worldTranslate.z - camPos.z;
                if (sqrtf(dy * dy + dx * dx + dz * dz) <= DAT_143726bb8 &&
                    (*spCommand)->action != VATSCommand::Action9 &&
                    ctx->camera->cameraAction != BGSCameraShot::Fly) {
                    BGSCameraShot_SetEnableFOVChange(false);
                    PlayerCamera_Force1stPerson(DAT_1458ceb28);
                    NiPointer<TESObjectREFR> cmdTarget;
                    BSPointerHandleManagerInterface_GetSmartPointer(&ctx->cameraCommand->target, &cmdTarget);
                    if (ctx->imagespaceMod && cmdTarget)
                        ctx->imagespaceMod->target = cmdTarget->methods->get3DFirst(cmdTarget, false);
                    if (hasScope) {
                        unsigned gs = pPlayer->state.gunState;
                        if (gs == 6 || gs == 8) {
                            BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), 1, 2);
                            TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
                        }
                    }
                }
            }
            NiPoint3 invalidPt;
            invalidPt.x = NiPoint3_INFINITY_POINT3;
            invalidPt.y = DAT_1438487e4;
            invalidPt.z = DAT_1438487e8;
            BGSCameraShot_Update(ctx->camera, playbackTimer, &invalidPt);
            if (ctx->dollyToNewPos && ctx->dollyTime > 0.0f) {
                float dx = camPos.x - ctx->dollyStartingPos.x;
                float dy = camPos.y - ctx->dollyStartingPos.y;
                float dz = camPos.z - ctx->dollyStartingPos.z;
                if (sqrtf(dy * dy + dx * dx + dz * dz) > DAT_143726ba0 &&
                    ctx->cameraAction != BGSCameraShot::Shoot) {
                    if (ctx->dollyPercentage == 0.0f && !ctx->playCameraZoomSounds)
                        UIUtils_PlayMenuSound(DAT_142d58ea8);
                    ctx->dollyPercentage = (playbackTimer - ctx->dollyStartTime) / ctx->dollyTime;
                    if (ctx->dollyPercentage < DAT_142c48d60) {
                        NiPoint3 interp;
                        interp.x = dx * ctx->dollyPercentage + ctx->dollyStartingPos.x;
                        interp.y = dy * ctx->dollyPercentage + ctx->dollyStartingPos.y;
                        interp.z = dz * ctx->dollyPercentage + ctx->dollyStartingPos.z;
                        PlayerCamera_SetSpecialCameraPosition(DAT_1458ceb28, &interp);
                    } else {
                        ctx->dollyToNewPos = false;
                    }
                } else {
                    ctx->dollyToNewPos = false;
                }
            }
            float timeMult = ctx->dollyToNewPos ? DAT_142c4b194 : ctx->camera->globalTimeMult;
            BSTimer_SetGlobalTimeMultiplier(&appTimer, timeMult, false);
            if (ctx->transitionImagespaceMod) {
                float pct = ctx->dollyPercentage;
                if (pct > DAT_142c4b1a0)
                    pct = DAT_142c48d60 - pct;
                ctx->transitionImagespaceMod->strength = DAT_143726b10 * pct;
            }
        } else {
            BSTimer_SetGlobalTimeMultiplier(&appTimer, DAT_142c48d60, false);
        }
    }

    if (!ctx->camera && !(*spCommand)->bActionExecuteSuccess)
        (*spCommand)->fireShots = 0;
}
}   // namespace f4m_140fe23e0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x140febdc0
// VATSCameraContext::GetDynamicCameraTimes   vats.cpp:660
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140febdd0 {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;  // Infinity mask for the vector length.
extern BSFixedString FixedStrings_strReloadEnd; // Clip event name.

class BGSEquipIndex {
  public:
    unsigned int uiIndex;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

// VATS camera timing settings.
extern float DAT_143726a80;
extern float DAT_143726a98;
extern float DAT_143726ab0;
extern float DAT_143726ac8;
extern float DAT_143726ae0;
extern float DAT_1437b3288;

// Action codes travel as 32-bit enum values. The two predicates have separate entry points.
extern bool ActionPoints_IsAttackAction(int aeAction);
extern bool ActionPoints_IsMeleeAttackAction(int aeAction);

static inline __m128 Length(__m128 V) {
    __m128 vLengthSq = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x66);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
    __m128 vResult = _mm_sqrt_ps(vLengthSq);
    vResult = _mm_and_ps(vResult, _mm_cmpneq_ps(vResult, DirectX_g_XMInfinity));
    return vResult;
}

class TBO_InstanceData : public BSIntrusiveRefCounted {
  public:
    virtual ~TBO_InstanceData();
};

class BGSProjectile;

class TESObjectWEAP {
  public:
    struct RangedData {
        BGSProjectile* pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
    };
    struct InstanceData : public TBO_InstanceData {
        unsigned char pad_0010[0x98 - 0x10];
        RangedData* pRangedData;
        unsigned char pad_00a0[0xc8 - 0xa0];
        float fSpeed;
        unsigned char pad_00cc[0x110 - 0xcc];
        unsigned int uiFlags;
        bool IsBoltAction() const { return (uiFlags >> 22) & 1; }
    };
    float GetShotsPerSecond(const InstanceData* apInstanceData) const;

    unsigned char pad_0000[0x198];
    InstanceData WeaponData;
};

template <class T> class NiPointer {
  public:
    T* m_pObject;
};
template <class T, template <class> class Mgr> class BSTSmartPointer {
  public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
};

class NiAVObject {
  public:
    unsigned char pad_0000[0x70];
    NiTransform m_kWorld;
};

class Projectile : public TESObjectREFR {
  public:
    float GetSpeed() const;
};

template <class T> class BGSObjectInstanceT {
  public:
    T* pObject;
    BSTSmartPointer<typename T::InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
    ~BGSObjectInstanceT() {
        typename T::InstanceData* p = spInstanceData.pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
};

typedef BGSObjectInstanceT<TESObjectWEAP> CurrentWeapon;
// GetCurrentWeapon passes the actor first and its return storage second.
extern CurrentWeapon* Actor_GetCurrentWeapon(const Actor* self, CurrentWeapon* result, BGSEquipIndex aEquipIndex);

class VATSCommand : public BSIntrusiveRefCounted {
  public:
    int eAction;
    unsigned char pad_0008[8];
    NiPointer<NiAVObject> spAimAtObj;
    unsigned char pad_0018[0x10c - 0x18];
    float fMinActionTime;
    unsigned char pad_0110[0x120 - 0x110];
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
};

class BGSCameraShot {
  public:
    enum CAM_ACTION : unsigned int;
    enum CAM_OBJECT : unsigned int;
    struct CAMERA_SHOT_DATA {
        CAM_ACTION eCameraAction;
        CAM_OBJECT eLocation;
        CAM_OBJECT eTarget;
        unsigned int iFlags;
        float fPlayerTimeMult;
        float fTargetTimeMult;
        float fGlobalTimeMult;
        float fMaxTime;
        float fMinTime;
    };
    unsigned char pad_0000[0x60];
    CAMERA_SHOT_DATA Data;
};

class BGSCameraPath;
class VATSCameraContext {
  public:
    void GetDynamicCameraTimes(float* apfIntroTime, float* apfDynamicTime, float* apfOutroTime,
                               const NiPointer<Actor>& aspVATSAttacker,
                               const NiPointer<TESObjectREFR>& aspVATSTarget,
                               const NiPointer<Projectile>& aspFirstProjectile,
                               const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand);
    static float ScaleByPlayerMult(float afTime, const BGSCameraShot& arCameraShot, bool abUseCurrentPlayerMult);

    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    class ImageSpaceModifierInstanceForm* pImagespaceMod;
    class ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;
    BGSCameraShot::CAM_ACTION eCameraAction;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCameraCommand;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPreviousCommand;
    float fCameraTimer, fCameraMinTimer;
    float fDynamicCamCutTime, fDynamicCamShotTimer, fDynamicCamActionTime;
    float fDynamicCamIntroTime, fDynamicCamOutroTime;
    float fNextHitFrameSec;
};

// The clip lookup takes the actor handle by reference and writes two times.
extern bool GetTimesForClipFromEventOnActor(const NiPointer<Actor>& arActor, const BSFixedString& arEventName, float& arEventTimeSec,
                          float& arCurrentClipTimeSec);

// GetBoltChargeTime receives the object first and instance data second.
// @f4-second-body 0x140359760
float TESObjectWEAP_GetBoltChargeTime(const TESObjectWEAP* self, const TESObjectWEAP::InstanceData* apData) {
    float seconds;
    if (apData && apData->pRangedData)
        seconds = apData->pRangedData->fBoltChargeSeconds;
    else if (self->WeaponData.pRangedData)
        seconds = self->WeaponData.pRangedData->fBoltChargeSeconds;
    else
        seconds = 0.0f;
    return seconds / (apData ? apData->fSpeed : self->WeaponData.fSpeed);
}

extern const float TESObjectWEAP_fDefaultFireSeconds;
// GetFireTime receives the object first and instance data second.
// @f4-second-body 0x140663400
float TESObjectWEAP_GetFireTime(const TESObjectWEAP* self, const TESObjectWEAP::InstanceData* apData) {
    float seconds = TESObjectWEAP_fDefaultFireSeconds;
    const TESObjectWEAP::RangedData* ranged = apData ? apData->pRangedData : 0;
    if (!ranged)
        ranged = self->WeaponData.pRangedData;
    if (ranged)
        seconds = ranged->fFireSeconds;
    return seconds / (apData ? apData->fSpeed : self->WeaponData.fSpeed);
}

class VATS {
  public:
    float GetPlayerUpdateMult() const;
};
extern VATS* DAT_1458e2a30;

// ScaleByInversePlayerMult uses the current multiplier only for synchronized animation.
// @f4-second-body 0x140fed800
float VATSCameraContext_ScaleByInversePlayerMult(float afTime, const BGSCameraShot& arCameraShot, bool abUseCurrentPlayerMult) {
    float playerMult =
        abUseCurrentPlayerMult ? DAT_1458e2a30->GetPlayerUpdateMult() : arCameraShot.Data.fPlayerTimeMult;
    float scale = playerMult * arCameraShot.Data.fGlobalTimeMult;
    if (scale > 0.0f)
        afTime /= scale;
    return afTime;
}

// src: PC_PDB_2019 0x140febdd0
void VATSCameraContext::GetDynamicCameraTimes(
    float* apfIntroTime, float* apfDynamicTime, float* apfOutroTime, const NiPointer<Actor>& aspVATSAttacker,
    const NiPointer<TESObjectREFR>& aspVATSTarget, const NiPointer<Projectile>& aspFirstProjectile,
    const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand) {
    float introTime = 0.0f;
    float dynamicTime = 0.0f;
    float outroTime = 0.0f;
    if (pCamera && spCameraCommand && ActionPoints_IsAttackAction(spCameraCommand->eAction) && aspVATSAttacker.m_pObject &&
        aspCommand.pPtr) {
        if (pCamera->Data.eCameraAction == 0) {
            if (ActionPoints_IsMeleeAttackAction(spCameraCommand->eAction))
                introTime = DAT_143726a98;
            else if (spCameraCommand->bAttackChanceHit)
                introTime = DAT_143726ab0;
            else
                introTime = DAT_143726ac8;
            introTime += pCamera->Data.fMaxTime;
            if (introTime < 0.0f)
                introTime = 0.0f;
            if (spPreviousCommand && spPreviousCommand->eAction == 0xb) {
                introTime -= spPreviousCommand->fMinActionTime;
                if (introTime < 0.0f)
                    introTime = 0.0f;
            }
            CurrentWeapon weapon;
            Actor_GetCurrentWeapon(aspVATSAttacker.m_pObject, &weapon, BGSEquipIndex_DEFAULT);
            if (fNextHitFrameSec != FLT_MAX) {
                BSSimpleList<BGSCameraShot*>* pNode = pCameraList;
                if (pCamera) {
                    while (pNode) {
                        if (pNode->m_item == pCamera) {
                            pNode = pNode->m_pkNext;
                            break;
                        }
                        pNode = pNode->m_pkNext;
                    }
                }
                if (pNode && pNode->m_item) {
                    BGSCameraShot* pNext = pNode->m_item;
                    float shotTime = ScaleByPlayerMult(pNext->Data.fMaxTime, *pNext, aspCommand->bSyncedAnim);
                    shotTime = VATSCameraContext_ScaleByInversePlayerMult(shotTime + fNextHitFrameSec, *pCamera, aspCommand->bSyncedAnim);
                    if (shotTime < 0.0f)
                        shotTime = 0.0f;
                    introTime = shotTime - pNext->Data.fMaxTime;
                }
                fNextHitFrameSec = FLT_MAX;
            } else if (weapon.pObject) {
                TESObjectWEAP* pWeap = weapon.pObject;
                TESObjectWEAP::InstanceData* pInst = weapon.spInstanceData.pPtr;
                if (pInst ? pInst->IsBoltAction() : pWeap->WeaponData.IsBoltAction()) {
                    if (spPreviousCommand && ActionPoints_IsAttackAction(spPreviousCommand->eAction)) {
                        float fcurrentFromClipData = -1.0f;
                        float funused;
                        if (GetTimesForClipFromEventOnActor(aspVATSAttacker, FixedStrings_strReloadEnd, funused, fcurrentFromClipData)) {
                            float shotTime =
                                TESObjectWEAP_GetBoltChargeTime(weapon.pObject, weapon.spInstanceData.pPtr) - fcurrentFromClipData;
                            float maxTime = DAT_143726a80 + introTime;
                            if (shotTime > maxTime)
                                shotTime = maxTime;
                            else if (shotTime < 0.0f)
                                shotTime = 0.0f;
                            shotTime = VATSCameraContext_ScaleByInversePlayerMult(shotTime, *pCamera, false);
                            if (!(introTime > shotTime))
                                introTime = shotTime;
                        }
                    }
                }
                dynamicTime = TESObjectWEAP_GetFireTime(weapon.pObject, weapon.spInstanceData.pPtr);
                if (spCameraCommand->ucFireShots > 1) {
                    float shotsPerSecond = weapon.pObject->GetShotsPerSecond(weapon.spInstanceData.pPtr);
                    float shotInterval = shotsPerSecond > 0.0f ? 1.0f / shotsPerSecond : 0.0f;
                    dynamicTime = (float)(spCameraCommand->ucFireShots - 1) * shotInterval + dynamicTime;
                    dynamicTime += 0.1f;
                }
                dynamicTime = VATSCameraContext_ScaleByInversePlayerMult(dynamicTime, *pCamera, false);
                if (!(dynamicTime > DAT_1437b3288))
                    dynamicTime = DAT_1437b3288;
            }
        } else if (pCamera->Data.eCameraAction == 1) {
            if (aspFirstProjectile.m_pObject && aspVATSTarget.m_pObject && aspCommand->spAimAtObj.m_pObject) {
                float speed = aspFirstProjectile.m_pObject->GetSpeed();
                float timeScale = pCamera->Data.fGlobalTimeMult * pCamera->Data.fPlayerTimeMult;
                if (speed > 0.0f && timeScale > 0.0f) {
                    timeScale *= speed;
                    __declspec(align(16)) NiPoint3A targetPos(
                        aspCommand->spAimAtObj.m_pObject->m_kWorld.m_Translate);
                    __m128 vDelta =
                        _mm_sub_ps(aspFirstProjectile.m_pObject->data.Location, _mm_load_ps(&targetPos.x));
                    introTime = _mm_cvtss_f32(Length(vDelta)) / timeScale;
                }
                float maxTime = pCamera->Data.fMaxTime;
                if (maxTime > 0.0f && !(introTime < maxTime))
                    introTime = maxTime;
            }
        } else if (pCamera->Data.eCameraAction == 2) {
            introTime = DAT_143726ae0;
        }
        float remainingTime = pCamera->Data.fMinTime - introTime - dynamicTime;
        if (remainingTime >= 0.0f)
            outroTime = remainingTime;
    }
    if (apfIntroTime)
        *apfIntroTime = introTime;
    if (apfDynamicTime)
        *apfDynamicTime = dynamicTime;
    if (apfOutroTime)
        *apfOutroTime = outroTime;
}
}   // namespace f4m_140febdd0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
