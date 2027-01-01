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
