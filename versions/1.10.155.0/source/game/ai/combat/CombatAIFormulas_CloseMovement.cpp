#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14123bfd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123bfe0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123bfe0

// @f4 0x14123c020
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123c030 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123c030 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123c030 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123c030* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14123c030* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry14123c030** item)
{
    EntryManager14123c030* manager = DAT_1458cd0a0;
    Entry14123c030* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123c030

// @f4 0x14123c070
// CombatAIFormulas::CalcAdvanceRanges   combataiformulas_closemovement.cpp:73
namespace f4m_14123c080 {
class BSHandleRefObject : public NiRefObject {};
class TESFile;
class CombatController;
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool cNotifying;
};
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                  // +30
    unsigned uiRegisteredEvents;                                      // +38
    unsigned uiModifiedCount;                                         // +3C
};

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
};

// Member types inferred from the inventory and equipment constructors and their save routines.
class CombatInventoryItem;
template<class T> class NiPointer { T* m_pObject; };
class CombatEquipment
{
    BSTArray<NiPointer<CombatInventoryItem> > items; // name inferred
    float fUnknown18; // meaning unknown
    float fUnknown1C; // meaning unknown
    float fUnknown20; // meaning unknown
    float fUnknown24; // meaning unknown
    uint16_t uiUnknown28; // meaning unknown
};

class BGSObjectInstance;
class CombatInventory
{
public:
    CombatController* pController; // name inferred
    BSTArray<NiPointer<CombatInventoryItem> > itemsByCategory[7]; // constructor initializes seven arrays
    BSTArray<BGSObjectInstance> uiUnknownB0; // meaning unknown
    BSTArray<TESForm*> uiUnknownC8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    BSTHashMap<BGSObjectInstance, unsigned> uiUnknownE8; // meaning unknown
    BSTArray<BGSObjectInstance> uiUnknown118; // meaning unknown
    CombatEquipment uiUnknown130; // meaning unknown
    CombatEquipment uiUnknown160; // meaning unknown
    BSTArray<class TimedItem> uiUnknown190; // meaning unknown
    AITimer uiUnknown1A8; // meaning unknown
    float fUnknown1B0; // meaning unknown
    float fUnknown1B4; // meaning unknown
    float fUnknown1B8; // meaning unknown
    float fUnknown1BC; // meaning unknown
    float fUnknown1C0; // meaning unknown
    float fUnknown1C4; // meaning unknown
    float fUnknown1C8; // meaning unknown
    float fUnknown1CC; // meaning unknown
    float fUnknown1D0; // meaning unknown
    float fUnknown1D4; // meaning unknown
    float fUnknown1D8; // meaning unknown
    float fUnknown1DC; // meaning unknown
};

class AITimeStamp
{
public:
    AITimeStamp(float afTime) : fTimeStamp(afTime) {}
    float fTimeStamp;
};

class CombatState
{
public:
    uint64_t uiUnknown0;    // meaning unknown
    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint32_t uiUnknown58;   // meaning unknown
    AITimeStamp kLastAttackedTimestamp;  // +5C (name from the local this function reads it into)
};

class CombatRange
{
public:
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
    CombatRange& operator=(const CombatRange& arRange)
    {
        fMinRange = arRange.fMinRange;
        fMaxRange = arRange.fMaxRange;
        return *this;
    }
    float fMinRange;
    float fMaxRange;
};

class CombatUtilities
{
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

class CombatAIFormulas
{
public:
    static void CalcAdvanceRanges(Actor* apActor, Actor* apTarget, CombatRange& arRange);
    static float CalcModifiedOffensiveMult(Actor* apActor);
    static float Interpolate(float afValue, float afMin, float afMid, float afMax);
};

extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMin;
extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMid;
extern SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMax;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMin;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMid;
extern SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMax;
extern SettingT<GameSettingCollection> fCombatAdvanceRadiusStaggerMult;
extern SettingT<GameSettingCollection> fCombatAdvanceLastAttackedThreshold;
extern float DAT_142c4b1f4;  // default time stamp when there is no combat controller
extern float AITimer_fTimer;  // current AI time

// Not bound in the symbol map: CombatAIFormulas::CalcDefensiveMult and
// CombatUtilities::CalculateAttackRange.
float CombatAIFormulas_CalcDefensiveMult(Actor* apActor);
float CombatUtilities_CalculateAttackRange(Actor* apTarget, Actor* apActor);

// src: PC_PDB_2019 0x14123c080
void CombatAIFormulas::CalcAdvanceRanges(Actor* apActor, Actor* apTarget, CombatRange& arRange)
{
    float fOffensiveMult = CalcModifiedOffensiveMult(apActor);
    float fDefensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor);
    if (CombatUtilities::IsTargetIncapacitated(apTarget))
        fDefensiveMult *= fCombatAdvanceRadiusStaggerMult.uValue.f;
    float fMult = fDefensiveMult - fOffensiveMult;

    float fMinRange = Interpolate(fMult, fCombatAdvanceInnerRadiusMin.uValue.f,
        fCombatAdvanceInnerRadiusMid.uValue.f, fCombatAdvanceInnerRadiusMax.uValue.f);
    float fMaxRange = Interpolate(fMult, fCombatAdvanceOuterRadiusMin.uValue.f,
        fCombatAdvanceOuterRadiusMid.uValue.f, fCombatAdvanceOuterRadiusMax.uValue.f);
    arRange.fMinRange = fMinRange;
    arRange.fMaxRange = fMaxRange;

    if (fMult > 0.0f)
    {
        float fRangeOffset = 0.0f;
        if (apActor->pCombatController)
            fRangeOffset = apActor->pCombatController->pCombatInventory->fUnknown1B4;

        float fAttackRange = CombatUtilities_CalculateAttackRange(apTarget, apActor);
        AITimeStamp flastAttackedTimestamp = apActor->pCombatController
            ? apActor->pCombatController->pCombatState->kLastAttackedTimestamp
            : AITimeStamp(DAT_142c4b1f4);

        if (fAttackRange > arRange.fMinRange + fRangeOffset
            || fRangeOffset > arRange.fMinRange + fAttackRange
            || AITimer_fTimer - flastAttackedTimestamp.fTimeStamp > fCombatAdvanceLastAttackedThreshold.uValue.f)
        {
            arRange = CombatRange(fCombatAdvanceInnerRadiusMid.uValue.f, fCombatAdvanceOuterRadiusMid.uValue.f);
        }
    }
}
}   // namespace f4m_14123c080

// @f4 0x14123c1e0
// CombatAIFormulas::CalcFallbackChance   combataiformulas_closemovement.cpp:104
namespace f4m_14123c1f0 {
extern "C" {
    extern float DAT_14371e818;
    extern float DAT_14371e800;
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    void* Actor_GetCombatStyle();
}

struct FUN_140dfcb30_Result {
    uint64_t unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    float unk80;
};

void CombatAIFormulas_CalcFallbackChance(float a, float b, float c, float d) {
    FUN_140dfcb30_Result* result = static_cast<FUN_140dfcb30_Result*>(Actor_GetCombatStyle());
    float factor_05 = DAT_14371e818;
    float factor_unknown = DAT_14371e800;
    float val_from_rax = result->unk80;

    CombatAIFormulas_Interpolate(val_from_rax, factor_unknown, factor_05);
}
}   // namespace f4m_14123c1f0

// @f4 0x14123c210
// CombatAIFormulas::CalcFallbackDistance   combataiformulas_closemovement.cpp:115
namespace f4m_14123c220 {
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" float Actor_GetRadius(void* self);
extern "C" float DAT_14371e848;
extern "C" float DAT_14371e830;
extern "C" float DAT_142c49180;

extern "C" float CombatAIFormulas_CalcFallbackDistance(void* self)
{
    void* obj = Actor_GetCombatStyle(self);
    float xmm6 = CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0x80), DAT_14371e830, DAT_14371e848);
    float xmm0 = Actor_GetRadius(self) * DAT_142c49180;
    if (xmm6 > xmm0) {
        xmm0 = xmm6;
    }
    return xmm0;
}
}   // namespace f4m_14123c220

// @f4 0x14123c270
// CombatAIFormulas::CalcFallbackWaitTime   combataiformulas_closemovement.cpp:127
namespace f4m_14123c280 {
extern "C" {
    extern float DAT_14371e8a8;
    extern float DAT_14371e890;
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    void* Actor_GetCombatStyle();
}

struct FUN_140dfcb30_Result {
    uint64_t unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    float unk80;
};

void CombatAIFormulas_CalcFallbackWaitTime(float a, float b, float c, float d) {
    FUN_140dfcb30_Result* result = static_cast<FUN_140dfcb30_Result*>(Actor_GetCombatStyle());
    float factor_05 = DAT_14371e8a8;
    float factor_unknown = DAT_14371e890;
    float val_from_rax = result->unk80;

    CombatAIFormulas_Interpolate(val_from_rax, factor_unknown, factor_05);
}
}   // namespace f4m_14123c280

// @f4 0x14123c2a0
// CombatAIFormulas::CalcCircleChance   combataiformulas_closemovement.cpp:140
namespace f4m_14123c2b0 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371e8c0;
extern float DAT_14371e8d8;

// src: reasoned name (passes the float at offset 0x7C of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371e8c0 and DAT_14371e8d8, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcCircleChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x7C), DAT_14371e8c0, DAT_14371e8d8);
}
}   // namespace f4m_14123c2b0

// @f4 0x14123c3f0
// CombatAIFormulas::CalcBackoffChance   combataiformulas_closemovement.cpp:177
namespace f4m_14123c400 {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float DAT_14371e9f8;

float CombatAIFormulas_CalcBackoffChance()
{
    return DAT_14371e9f8;
}
}   // namespace f4m_14123c400

// @f4 0x14123c400
// CombatAIFormulas::CalcCircleDistantChance   combataiformulas_closemovement.cpp:185
namespace f4m_14123c410 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371e9c8;
extern float DAT_14371e9e0;

// src: reasoned name (passes the float at offset 0x7C of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371e9c8 and DAT_14371e9e0, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcCircleDistantChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x7C), DAT_14371e9c8, DAT_14371e9e0);
}
}   // namespace f4m_14123c410

// @f4 0x14123c430
// CombatAIFormulas::CalcFlankDistance   combataiformulas_closemovement.cpp:198
namespace f4m_14123c440 {
extern float DAT_14371f460;
extern float DAT_14371f448;
extern float DAT_14371f490;
extern float DAT_14371f478;
extern float DAT_142c48d60;

struct Settings_14123c440
{
    char pad00[0x84];
    float first;            // 0x84
    char pad88[0x1c];
    float second;           // 0xa4
};

Settings_14123c440* Actor_GetCombatStyle();
float CombatAIFormulas_Interpolate(float a, float b, float c);
float BSRandom_Float(float a, float b);

float CombatAIFormulas_CalcFlankDistance()
{
    Settings_14123c440* settings = Actor_GetCombatStyle();
    float a = CombatAIFormulas_Interpolate(settings->first, DAT_14371f448, DAT_14371f460);
    float b = CombatAIFormulas_Interpolate(settings->second, DAT_14371f478, DAT_14371f490);
    return (BSRandom_Float(-b, b) + DAT_142c48d60) * a;
}
}   // namespace f4m_14123c440

// @f4 0x14123c4c0
// CombatAIFormulas::CalcDistractChance   combataiformulas_closemovement.cpp:212
namespace f4m_14123c4d0 {
extern "C" const float DAT_14371f898;
extern "C" const float DAT_14371f880;
extern "C" const float DAT_14371f8c8;
extern "C" const float DAT_14371f8b0;

struct ValueSource {
    virtual void Slot0();
    virtual float GetValue(void* context);
};

struct Target {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    ValueSource source;
};

struct Context {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* current;
};

struct Scaler {
    float CombatAIFormulas_CalcDistractChance(Target* target);
};

float Actor_GetDamagePerSecond(Scaler* self, Target* target);
Context* BSTSingletonImplicit_QInstance();
float MapRangeClamped(float value, float a, float b, float c, float d);

float Scaler::CombatAIFormulas_CalcDistractChance(Target* target)
{
    float scale = Actor_GetDamagePerSecond(this, target);
    Context* ctx = BSTSingletonImplicit_QInstance();
    float value = target->source.GetValue(ctx->current);
    return MapRangeClamped(value / scale, DAT_14371f8b0, DAT_14371f8c8, DAT_14371f880, DAT_14371f898);
}
}   // namespace f4m_14123c4d0

// @f4 0x14123c530
// CombatAIFormulas::CalcDistractDistance   combataiformulas_closemovement.cpp:225
namespace f4m_14123c540 {
class TESCombatStyle
{
public:
    char pad00[0x84];
    float fDistractMin;
    char pad88[0x1c];
    float fDistractVariance;
};

class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;
    float GetRadius() const;
};

class CombatAIFormulas
{
public:
    static float CalcDistractDistance(Actor* apActor, Actor* apTarget);
};

float LerpByFactor(float value, float min, float max);
extern "C" float BSRandom_Float(float min, float max);

extern const float DAT_14371f8f8;
extern const float DAT_14371f8e0;
extern const float DAT_14371f490;
extern const float DAT_14371f478;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x14123c540
float CombatAIFormulas::CalcDistractDistance(Actor* apActor, Actor* apTarget)
{
    TESCombatStyle* style = apActor->GetCombatStyle();
    float base = LerpByFactor(style->fDistractMin, DAT_14371f8e0, DAT_14371f8f8);
    float spread = LerpByFactor(style->fDistractVariance, DAT_14371f478, DAT_14371f490);
    base *= BSRandom_Float(-spread, spread) + DAT_142c48d60;
    return apTarget->GetRadius() + base;
}
}   // namespace f4m_14123c540

// @f4 0x14123c5d0
// CombatAIFormulas::CalcStalkTime   combataiformulas_closemovement.cpp:240
namespace f4m_14123c5e0 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371f850;
extern float DAT_14371f868;

// src: reasoned name (passes the float at offset 0x88 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371f850 and DAT_14371f868, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcStalkTime(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x88), DAT_14371f850, DAT_14371f868);
}
}   // namespace f4m_14123c5e0

// @f4 0x14123c600
// CombatAIFormulas::CalcChargeDistance   combataiformulas_closemovement.cpp:252
namespace f4m_14123c610 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371f970;
extern float DAT_14371f988;

// src: reasoned name (passes the float at offset 0x8C of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371f970 and DAT_14371f988, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcChargeDistance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x8C), DAT_14371f970, DAT_14371f988);
}
}   // namespace f4m_14123c610

// @f4 0x14123c630
// CombatAIFormulas::CalcFlipThrowProbability   combataiformulas_closemovement.cpp:263
namespace f4m_14123c640 {
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcFlipThrowProbability(void* p0)
{
    char* r1 = Actor_GetCombatStyle(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x90));
    return v2;
}
}   // namespace f4m_14123c640

// @f4 0x14123c650
// CombatAIFormulas::CalcSprintChargeProbability   combataiformulas_closemovement.cpp:271
namespace f4m_14123c660 {
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcSprintChargeProbability(void* p0)
{
    char* r1 = Actor_GetCombatStyle(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x94));
    return v2;
}
}   // namespace f4m_14123c660

// @f4 0x14123c670
// CombatAIFormulas::CalcSideswipeProbability   combataiformulas_closemovement.cpp:279
namespace f4m_14123c680 {
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcSideswipeProbability(void* p0)
{
    char* r1 = Actor_GetCombatStyle(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x98));
    return v2;
}
}   // namespace f4m_14123c680

// @f4 0x14123c690
// CombatAIFormulas::CalcDisengageProbability   combataiformulas_closemovement.cpp:288
namespace f4m_14123c6a0 {
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcDisengageProbability(void* p0)
{
    char* r1 = Actor_GetCombatStyle(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x9C));
    return v2;
}
}   // namespace f4m_14123c6a0

// @f4 0x14123c6b0
// CombatAIFormulas::CalcThrowMaxTargets   combataiformulas_closemovement.cpp:296
namespace f4m_14123c6c0 {
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t CombatAIFormulas_CalcThrowMaxTargets(void* p0)
{
    char* r1 = Actor_GetCombatStyle(p0);
    uint32_t v2 = *reinterpret_cast<uint32_t*>((r1 + 0xA0));
    return v2;
}
}   // namespace f4m_14123c6c0

// @f4 0x14123c6d0
// CombatAIFormulas::CalcRelentDistance   combataiformulas_closemovement.cpp:305
namespace f4m_14123c6e0 {
extern float DAT_14371fda8;  // src: reasoned

class Actor;  // src: PC_PDB_2019 0x14123c6e0

// src: PC_PDB_2019 0x14123c6e0 (Actor::GetActorWidthOrRefDiameter, address-bound)
float Actor_GetWidth(Actor* apActor);

// src: PC_PDB_2019 0x14123c6e0
class CombatAIFormulas {
public:
    static float CalcRelentDistance(Actor* apActor, Actor* apTarget);
};

// src: PC_PDB_2019 0x14123c6e0
float CombatAIFormulas::CalcRelentDistance(Actor* apActor, Actor* apTarget) {
    float base = DAT_14371fda8;
    float width = Actor_GetWidth(apActor) + Actor_GetWidth(apTarget);
    return width * 1.4142135f + base;
}
}   // namespace f4m_14123c6e0

// @f4 0x14123c730
// CombatAIFormulas::CalcGoCloseIfNotHittingDistance   combataiformulas_closemovement.cpp:315
namespace f4m_14123c740 {
struct Actor;

extern float DAT_14371fdf0;
float Actor_GetWidth(const Actor* actor);

float CombatAIFormulas_CalcGoCloseIfNotHittingDistance(const Actor* first, const Actor* second)
{
    const float separationMargin = DAT_14371fdf0;
    return (Actor_GetWidth(first) + Actor_GetWidth(second)) + separationMargin;
}
}   // namespace f4m_14123c740

// @f4 0x14123c790
// <lambda_93c9931cd4aab9a5c15a03fb8ed3223f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123c7a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_93c9931c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123c7a0

// @f4 0x14123c810
// <lambda_cc0522a1212627d72c376aa87cae9c0d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123c820 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cc0522a1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123c820

// @f4 0x14123c8a0
// <lambda_c151f26798f3d3b955cb57c9d52fb20b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123c8b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c151f267_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123c8b0

// @f4 0x14123c8c0
// <lambda_c151f26798f3d3b955cb57c9d52fb20b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123c8d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_c151f267(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123c8d0

// @f4 0x14123c910
// <lambda_15b5d4af691dd84d215eea2e86074aac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123c920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_15b5d4af_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123c920

// @f4 0x14123c960
// <lambda_15b5d4af691dd84d215eea2e86074aac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123c970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_15b5d4af(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123c970

// @f4 0x142ac18f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac1900 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac1900

// @f4 0x142ac1920
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac1930 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac1930

// @f4 0x142ac1930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac1940 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac1940

// @f4 0x142ac1940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac1950 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac1950

// @f4 0x142ac1950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac1960 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac1960

// @f4 0x142ac1960
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac1970 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac1970

// @f4 0x142ac1980
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac1990 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac1990

// @f4 0x142ac19a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac19b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac19b0

// @f4 0x142ac19b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac19c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac19c0

// @f4 0x142ac19d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac19e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac19e0

// @f4 0x142ac19f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac1a00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac1a00

// @f4 0x142ac1a10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac1a20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac1a20

// @f4 0x142ac1a30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac1a40 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adac74;
extern float DAT_145adac78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adac74 = fBS2HkScaleSC_f;
	DAT_145adac78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac1a40

// @f4 0x142ac1a60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac1a70 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adac64;
extern float DAT_145adac68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adac64 = fHk2BSScaleSC;
	DAT_145adac68 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac1a70

// @f4 0x142bedfb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bedfc0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bedfc0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bedfc0

// @f4 0x142bee010
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee020

// @f4 0x142bee020
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee030

// @f4 0x142bee030
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee040
