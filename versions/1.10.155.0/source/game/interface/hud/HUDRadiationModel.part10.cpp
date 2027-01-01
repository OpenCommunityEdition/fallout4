#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <cstdint>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140aa9f60
// PlayerRadiationDamageData::IsRadsEffect   hudradiationmodel.cpp:85
namespace f4m_140aa9f70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
    uint8_t pade0[0x18];
    void* mf8; // +0xf8
};

struct Object3
{
    uint8_t pad0[0x1d0];
    void* m1d0; // +0x1d0
};

Object3* BSTSingletonImplicit_QInstance();
Object2* ActiveEffect_QEffectSetting(void*);

bool PlayerRadiationDamageData_IsRadsEffect(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Object2* result = ActiveEffect_QEffectSetting(apArg1->m0);
        void* value2 = result->md8;
        Object3* result2 = BSTSingletonImplicit_QInstance();
        void* value6 = value2;
        if (result2->m1d0 != value2)
        {
            void* value4 = result->mf8;
            Object3* result3 = BSTSingletonImplicit_QInstance();
            if (result3->m1d0 != value4)
            {
                return false;
            }
            value6 = value4;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140aa9f70

// @f4 0x140aa9fe0
// PlayerRadiationDamageData::IsIngestionDamage   hudradiationmodel.cpp:99
namespace f4m_140aa9ff0 {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* EffectSetting_GetResistanceVariable(void* self);

extern "C" bool PlayerRadiationDamageData_IsIngestionDamage(void** self)
{
    void* p = *self;
    if (p != nullptr) {
        void* a = ActiveEffect_QEffectSetting(p);
        void* b = BSTSingletonImplicit_QInstance();
        void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x300);
        void* d = EffectSetting_GetResistanceVariable(a);
        return c == d;
    }
    return false;
}
}   // namespace f4m_140aa9ff0

// @f4 0x140aaa040
// PlayerRadiationDamageData::GetDamageAmount   hudradiationmodel.cpp:114
namespace f4m_140aaa050 {
// src: PC_PDB_2019 0x140aaa050
// PlayerRadiationDamageData::GetDamageAmount (Game/Interface/HUD/HUDRadiationModel.cpp): how much radiation the
// effect deals, from its magnitude on the primary value and its weighted magnitude on the secondary value.

class ActorValueInfo;

class EffectSetting
{
public:
    char pad000[0xcc];
    float fSecondaryAVWeight;           // cc
    char pad0d0[0xd8 - 0xd0];
    ActorValueInfo* pPrimaryAV;         // d8
    char pad0e0[0xf8 - 0xe0];
    ActorValueInfo* pSecondaryAV;       // f8

    float GetSecondaryAVWeight() const { return pSecondaryAV ? fSecondaryAVWeight : 0.0f; }
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
};

class ActorValue
{
public:
    char pad000[0x1d0];
    ActorValueInfo* pRads;              // 1d0
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// True if the value is the player's radiation.
static bool IsRadiationValue(const ActorValueInfo* apInfo)
{
    return BSTSingletonImplicit<ActorValue>::QInstance().pRads == apInfo;
}

struct PlayerRadiationDamageData
{
    ActiveEffect* spEffect;             // 00 BSTSmartPointer<ActiveEffect>

    float GetDamageAmount() const;
};

float PlayerRadiationDamageData::GetDamageAmount() const
{
    float fDamage = 0.0f;
    if (spEffect) {
        EffectSetting* pSetting = spEffect->QEffectSetting();
        float fMagnitude = spEffect->GetMagnitude();
        if (IsRadiationValue(pSetting->pPrimaryAV)) {
            fDamage = fMagnitude;
        }
        if (IsRadiationValue(pSetting->pSecondaryAV)) {
            fDamage += pSetting->GetSecondaryAVWeight() * fMagnitude;
        }
    }
    return fDamage;
}
}   // namespace f4m_140aaa050

// @f4 0x140aaa110
// HUDRadiationModel::HUDRadiationModel   hudradiationmodel.cpp:142
namespace f4m_140aaa120 {
// src: PC_PDB_2019 0x141b10d00
void BSTArrayBase_ctor(BSTArrayBase* array);

// src: RTTI
enum BSEventNotifyControl { kContinue, kStop };
struct EndLoadGameEvent;
struct PlayerActiveEffectChanged {
    struct Event;
};

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned names for the live and deferred sink arrays
template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);

private:
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 0x140a0ba50
class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    typedef BSTEventSource<KillSDMEvent> KillSDMEventSource;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(void* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent& event, KillSDMEventSource* source);

    private:
        KillSDMEventSource* shutdownSource;

    public:
        BSTEventSource<Event> source;
    };

private:
    BSSpinLock eventSourceLock;
    void* eventSources;

public:
    KillSDMEventSource shutdownSource;
};

BSTGlobalEvent::EventSource<EndLoadGameEvent>* BSTGlobalEvent_EventSource_ctor(
    void* storage, BSTGlobalEvent::KillSDMEventSource* shutdownSource);
extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<EndLoadGameEvent>* DAT_145a60490;
extern char DAT_145a604a0[];

// src: PC_PDB_2019 0x140e96ec0
void PlayerActiveEffectChanged_RegisterSink(BSTEventSink<PlayerActiveEffectChanged::Event>* sink);

// src: RTTI and reasoned member names
struct CurrentRadsDisplayMagnitude { float magnitude; };
struct CurrentRadsPercentOfLethal { float percent; };
struct CurrentRadiationSourceCount { uint32_t count; };

template <class Event>
class BSTValueRequestEvent;

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    BSTValueEventSource();
    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event,
                                     BSTEventSource<BSTValueRequestEvent<Event>>* source);

private:
    BSTEventSource<Event>* broadcastSource;
    Event value;
    bool hasValue;
};

// src: PC_PDB_2019 0x140aaa120 for the member types
template <int Capacity>
class BSStaticStringT {
public:
    BSStaticStringT() : heapString(0), length(0) {}

private:
    char buffer[Capacity];
    char* heapString;
    uint32_t length;
};

template <class T, int Capacity>
class BSTSmallArray {
public:
    BSTSmallArray() : capacity(kInlineStorage) { BSTArrayBase_ctor(&count); }

private:
    static const uint32_t kInlineStorage = 0x80000000u;
    uint32_t capacity;
    union {
        T* heap;
        T elements[Capacity];
    };
    BSTArrayBase count;
};


struct PlayerRadiationDamageData {
    uint32_t effectID;
    float damage;
};

class CountdownTimer {
public:
    CountdownTimer() : start(0), duration(0), running(false) {}

private:
    uint64_t start;
    uint64_t duration;
    bool running;
};

// src: modding community
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffffu), assumeSuccess(false), state(0) {}

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

namespace nsUIDebug {
class UIDebugLogger_NoOp {
protected:
    // src: reasoned name for observing state when UI diagnostics are disabled
    template <class State>
    void LogState(const char*, State) {}
};
}

// src: PC_PDB_2019 0x140aaa120
class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>,
                          public BSTEventSink<EndLoadGameEvent>,
                          public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDRadiationModel();

private:
    BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& event,
                                     BSTEventSource<PlayerActiveEffectChanged::Event>* source);
    BSEventNotifyControl ProcessEvent(const EndLoadGameEvent& event, BSTEventSource<EndLoadGameEvent>* source);
    void AcquireActiveRadiationEffects();
    void InitializeRadSoundTierThreshholds();

    BSStaticStringT<22> CurrentRadiationSoundString;
    BSTSmallArray<float, 26> RadSoundTierThresholds;
    BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;
    BSTValueEventSource<CurrentRadsPercentOfLethal> CurrentPlayerRadsPercent;
    BSTValueEventSource<CurrentRadiationSourceCount> EnvironmentalRadiationSourceCount;
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;
    CountdownTimer RadsSoundTimer;
    CountdownTimer RadWarningDisplayTimer;
    CountdownTimer IngestionRadiationTimer;
    BSSoundHandle RadsSoundHndl;
    uint32_t CurrSoundTier;
    BSSpinLock RadiationDamageArrayLock;
};

// src: PC_PDB_2019 0x140aaa120
HUDRadiationModel::HUDRadiationModel() : CurrSoundTier(0) {
    RadiationDamageArrayLock.owningThread = 0;
    RadiationDamageArrayLock.lockCount = 0;
    LogState("RadiationDamageArrayLock", RadiationDamageArrayLock);
    PlayerActiveEffectChanged_RegisterSink(this);
    if (!DAT_145a60490) {
        DAT_145a60490 =
            BSTGlobalEvent_EventSource_ctor(DAT_145a604a0, &DAT_1458cec18->shutdownSource);
    }
    DAT_145a60490->source.RegisterSink(this);
    AcquireActiveRadiationEffects();
    InitializeRadSoundTierThreshholds();
}
}   // namespace f4m_140aaa120

// @f4 0x140aaa7d0
// HUDRadiationModel::ProcessEvent   hudradiationmodel.cpp:378
namespace f4m_140aaa7e0 {
// HUDRadiationModel_ProcessEvent: 20 bytes.
// Adjustor forwarder on HUDRadiationModel (src: RTTI): the incoming pointer
// addresses a subobject 8 bytes into the object, so it is stepped back to
// the object start before the call. Always returns 0.

struct HUDRadiationModel;

void HUDRadiationModel_AcquireActiveRadiationEffects(HUDRadiationModel* object);

int HUDRadiationModel_ProcessEvent(HUDRadiationModel* object)
{
    HUDRadiationModel_AcquireActiveRadiationEffects(reinterpret_cast<HUDRadiationModel*>(reinterpret_cast<char*>(object) - 8));
    return 0;
}
}   // namespace f4m_140aaa7e0

// @f4 0x140aaaab0
// HUDRadiationModel::RemoveActiveEffect   hudradiationmodel.cpp:411
namespace f4m_140aaaac0 {
class TESObjectREFR;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();

// Holds a BSSpinLock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

// A BSTSmallArray<TESObjectREFR*, 16>: capacity word (top bit = items stored inline), the items or a heap
// pointer, then the size.
struct ReferenceSmallArray {
    uint32_t capacity;
    union {
        TESObjectREFR** heapItems;
        TESObjectREFR* localItems[16];
    };
    uint32_t size;

};

void BSTArray_RemoveFast(ReferenceSmallArray* array, uint32_t index, uint32_t count) throw();

// Reasoned names: the caller handles reference add/remove events and calls this one for removals (its sibling
// 0x140aaa960 for additions), keyed by an NiPointer to the reference.
class ReferenceTracker {
public:
    void RemoveReference(TESObjectREFR* const& ref);

    uint8_t unk00[0xf8];
    ReferenceSmallArray references;  // 0xf8
    uint8_t unk188[0x26c - 0x188];
    BSSpinLock lock;                 // 0x26c
};

void ReferenceTracker::RemoveReference(TESObjectREFR* const& ref)
{
    BSAutoLock locker(&lock);
    ReferenceSmallArray& refs = references;
    int32_t index = -1;
    for (uint32_t i = 0; i < refs.size; ++i) {
        if (index != -1)
            break;
        TESObjectREFR** items = (refs.capacity & 0x80000000) ? refs.localItems : refs.heapItems;
        if (items[i] == ref)
            index = i;
    }
    if (index != -1)
        BSTArray_RemoveFast(&refs, index, 1);
}
}   // namespace f4m_140aaaac0

// @f4 0x140aaab80
// HUDRadiationModel::InitializeRadSoundTierThreshholds   hudradiationmodel.cpp:475
namespace f4m_140aaab90 {
extern "C" const unsigned char DAT_142c496c8[];  // base IAllocatorFunctor vtable
extern "C" const unsigned char DAT_142c5aa80[];  // ","
extern "C" const unsigned char DAT_142d19218[];  // BSTArrayAllocatorFunctor vtable
extern "C" unsigned __int64 DAT_143730010;       // setting string pointer

extern "C" void MemoryManager_AutoScrapBuffer_ctor(void* buffer, size_t byteCount, size_t alignment);
extern "C" void MemoryManager_AutoScrapBuffer_dtor(void* buffer);
extern "C" void QuickSort_f(void* array);

// Scratch buffer handed out by the memory manager.
struct AutoScrapBuffer {
    void* pPtr;
};

// HUDRadiationModel  // src: PDB 1.10.155
struct RadModel {
    char pad0[0x38];
    struct Thresholds {
        unsigned int uiAllocSize : 31;
        unsigned int uiUsingInternalBuffer : 1;
        union {
            unsigned char InternalA[8];
            float* pExternal;
        } Buffer;
        unsigned char InternalTail[0x60];
        BSTArrayBase base;
    } thresholds;
};

typedef RadModel::Thresholds Thresholds;

// Stand-in for the allocator functor built on the stack for one insertion.
struct ThresholdFunctor {
    const unsigned char* vtable;
    RadModel::Thresholds* allocator;
};

// Initializes the rad-sound tier thresholds from the comma-separated setting.
// HUDRadiationModel::InitializeRadSoundTierThreshholds  // src: PDB 1.10.155
void InitializeRadSoundTierThreshholds(RadModel* self)
{
    const char* setting = (const char*)DAT_143730010;
    if (setting == nullptr)
        return;

    size_t bufferSize = strlen(setting) + 1;
    if (bufferSize <= 1u)
        return;

    AutoScrapBuffer buf;
    MemoryManager_AutoScrapBuffer_ctor(&buf, bufferSize, 8);
    char* text = (char*)buf.pPtr;
    strcpy_s(text, bufferSize, setting);

    char* context = nullptr;
    char* token = strtok_s(text, (const char*)DAT_142c5aa80, &context);
    if (token != nullptr) {
        while (token != nullptr) {
            if (self->thresholds.base.size >= 0x1Au)
                break;

            char* stopChar = nullptr;
            float value = (float)strtod(token, &stopChar);
            if (value > 0.0f || token != stopChar) {
                unsigned int capacity = self->thresholds.uiAllocSize;
                Thresholds* array = &self->thresholds;
                ThresholdFunctor functor;
                functor.vtable = DAT_142d19218;
                functor.allocator = array;
                unsigned int index = array->base.AddUninitialized(
                    *(BSTArrayBase::IAllocatorFunctor*)&functor, capacity, 4u);
                functor.vtable = DAT_142c496c8;

                if (index != 0xFFFFFFFFu) {
                    float* values;
                    if (array->uiUsingInternalBuffer)
                        values = (float*)array->Buffer.InternalA;
                    else
                        values = array->Buffer.pExternal;
                    float* slot = values + index;
                    if (slot != nullptr)
                        *slot = value;
                }
            } else {
                break;
            }

            token = strtok_s(nullptr, (const char*)DAT_142c5aa80, &context);
        }
    }

    QuickSort_f(&self->thresholds);
    MemoryManager_AutoScrapBuffer_dtor(&buf);
}
}   // namespace f4m_140aaab90

// @f4 0x140aaad40
// HUDRadiationModel::UpdateRadsSound   hudradiationmodel.cpp:446
namespace f4m_140aaad50 {
extern const char DAT_142c4bb83[];
extern uint64_t DAT_145b5b6d8;
extern uint16_t DAT_1437765f8;
extern uint32_t DAT_143776628;

class FixedLengthMemoryManagementPol;

template <class Char, int Capacity, class MemoryPolicy>
class BSStringT {
public:
    int SPrintF(const char* format, ...);
    const Char* c_str() const { return text ? text : DAT_142c4bb83; }

private:
    Char buffer[Capacity];
    Char* text;
    uint16_t length;
    uint16_t capacity;
};

class BSSoundHandle {
public:
    bool FadeOutAndRelease(uint16_t duration);
    bool IsPaused() const;
    bool Play();

private:
    uint32_t soundID;
    bool assumeSuccess;
    unsigned char state;
};

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};

class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle& sound, const char* name, float startTime,
                              unsigned int flags, BSISoundDescriptor::ExtraResolutionData* extra);
};

extern "C" BSAudioManager* BSAudioManager_QInstance();

class HUDRadiationModel {
    unsigned int GetTierForRads() const;
    void UpdateRadsSound();

    char modelPrefix[0x10];
    BSStringT<char, 22, FixedLengthMemoryManagementPol> soundName;
    char modelData[0x218 - 0x38];
    uint64_t soundTimerStart;
    uint64_t soundTimerEnd;
    bool soundTimerActive;
    char soundData[0x260 - 0x229];
    BSSoundHandle radsSound;
    unsigned int soundTier;
};

// src: PC_PDB_2019 0x140aaad50
void HUDRadiationModel::UpdateRadsSound()
{
    const unsigned int tier = GetTierForRads();
    if (tier != soundTier) {
        radsSound.FadeOutAndRelease(DAT_1437765f8);
        if (!tier)
            soundTimerActive = false;
    }

    if (tier != soundTier || (soundTimerActive && DAT_145b5b6d8 >= soundTimerEnd)) {
        soundTier = tier;
        if (tier && !radsSound.IsPaused()) {
            soundName.SPrintF("UIPipboyRadiation%cSD", static_cast<char>('A' + soundTier - 1));
            const char* name = soundName.c_str();
            BSAudioManager_QInstance()->GetSoundHandleByName(radsSound, name, 0.0f, 0x10, nullptr);
            radsSound.Play();
            const uint32_t duration = DAT_143776628;
            soundTimerStart = DAT_145b5b6d8;
            soundTimerEnd = DAT_145b5b6d8 + duration;
            soundTimerActive = true;
        }
    }
}
}   // namespace f4m_140aaad50

// @f4 0x140aaae70
// HUDRadiationModel::GetTierForRads   hudradiationmodel.cpp:424
namespace f4m_140aaae80 {
template <class T, unsigned int N> class BSTSmallArray;

// BSTSmallArray<float,26>: 26 local slots; the top bit of the capacity word marks local storage.
template <> class BSTSmallArray<float, 26>
{
public:
    unsigned int uiCapacityFlags;  // 0x00
    unsigned int uiPad;            // 0x04
    union
    {
        float* pHeap;
        float afLocal[26];
    };                             // 0x08
    unsigned int uiSize;           // 0x70

    const float* QBuffer() const { return (uiCapacityFlags & 0x80000000) ? afLocal : pHeap; }
    const float& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }
};

struct CurrentRadsDisplayMagnitude;
template <class T> class BSTValueEventSource;

// BSTValueEventSource<CurrentRadsDisplayMagnitude>: the published value, a flag saying whether it was ever set.
template <> class BSTValueEventSource<CurrentRadsDisplayMagnitude>
{
public:
    void* pVtbl;        // 0x00
    float fValue;       // 0x08
    bool bHasValue;     // 0x0C
    BSSpinLock kLock;   // 0x10

    bool HasValue()
    {
        BSAutoLock<BSSpinLock> kAutoLock(kLock);
        return bHasValue;
    }
};

class HUDRadiationModel
{
public:
    unsigned int GetTierForRads() const;

    unsigned char ucPad[0x38];                        // 0x00
    BSTSmallArray<float, 26> RadSoundTierThresholds;   // 0x38
    mutable BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;  // 0xB0
};

inline void FindTierIndex(const BSTSmallArray<float, 26>& arThresholds, float afValue, int& iFound)
{
    iFound = -1;
    if (arThresholds.uiSize == 0)
    {
        iFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = (int)arThresholds.uiSize - 1;
        while (iLow <= iHigh && iFound == -1)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const float fThreshold = arThresholds[iMid];
            if (!(afValue > fThreshold))
            {
                if (fThreshold > afValue)
                    iHigh = iMid - 1;
                else
                    iFound = iMid;
            }
            else
                iLow = iMid + 1;
        }
        if (iFound == -1)
            iFound = iLow;
    }
}

// src: PC_PDB_2019 0x140aaae80
unsigned int HUDRadiationModel::GetTierForRads() const
{
    unsigned int uiTier = 0;
    if (PerFrameRadsDosage.HasValue())
    {
        int iFound;
        FindTierIndex(RadSoundTierThresholds, PerFrameRadsDosage.fValue, iFound);
        if (iFound == -1)
            uiTier = RadSoundTierThresholds.uiSize + 1;
        else
            uiTier = iFound + 1;
    }
    return uiTier;
}
}   // namespace f4m_140aaae80

// @f4 0x140aab3c0
// <lambda_30cf08687af9a38432707e85944dab9e>::operator()   hudradiationmodel.cpp:187
namespace f4m_140aab3d0 {
extern void* DAT_1459d9dd0;
extern void* pPlayer;

extern bool PipboyManager_QPipboyActive(void* pointer);
extern bool PowerArmor_QActorInPowerArmor(void* pointer);

bool lambda_30cf0868_op_call()
{
    if (PipboyManager_QPipboyActive(DAT_1459d9dd0))
    {
        if (!PowerArmor_QActorInPowerArmor(pPlayer))
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140aab3d0

// @f4 0x140aab400
// <lambda_30cf08687af9a38432707e85944dab9e>::<helper_func_cdecl>   hudradiationmodel.cpp:187
namespace f4m_140aab410 {
// src: reasoned name. The first system the check asks: whether it is in the needed state.
class CheckedSystem {
public:
    bool PipboyManager_QPipboyActive();
};

// src: reasoned name. The second system: whether it blocks the action.
class BlockingSystem {
public:
    bool PowerArmor_QActorInPowerArmor();
};

extern CheckedSystem* DAT_1459d9dd0;
extern BlockingSystem* pPlayer;

// src: reasoned name. True when the first system is ready and the second does not block.
bool lambda_30cf0868()
{
    return DAT_1459d9dd0->PipboyManager_QPipboyActive() && !pPlayer->PowerArmor_QActorInPowerArmor();
}
}   // namespace f4m_140aab410

// @f4 0x140aab4a0
// <lambda_96e7210c7f41e1c5837e7c8a343bafaa>::operator()   hudradiationmodel.cpp:189
namespace f4m_140aab4b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x180];
    int m180; // +0x180
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

extern void* DAT_1459d9dd0;
extern void* pPlayer;
unsigned char PowerArmor_QActorInPowerArmor(void*);
unsigned char PipboyManager_QPipboyActive(void*, void*);

bool lambda_96e7210c_op_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->m180 != 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 != 0)
    {
        Object4* value6 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4* value4 = apArg1->m8;
            unsigned char value5;
            if ((PipboyManager_QPipboyActive(DAT_1459d9dd0, value3)) != 0 && PowerArmor_QActorInPowerArmor(pPlayer) == 0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            value4->m0 = value5;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value6 = value4;
        }
        if (value6->m0 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140aab4b0

// @f4 0x140aab550
// <lambda_1d8ce31afd853a8742ffd64458c4a4a6>::operator()   hudradiationmodel.cpp:190
namespace f4m_140aab560 {
extern "C" bool lambda_96e7210c_op_call(void* self);

struct Cls_140aab560 {
    uint8_t unk00;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[0x178];
    uint32_t field180;
};

extern "C" uint32_t lambda_1d8ce31a_op_call(void* self)
{
    Cls_140aab560* obj = *reinterpret_cast<Cls_140aab560**>(self);
    if (obj->flag1 == 0) {
        obj->unk00 = lambda_96e7210c_op_call(&obj->unk08);
        if (obj->flag1 == 0) {
            obj->flag1 = 1;
        }
    }
    if (obj->unk00 != 0) {
        Cls_140aab560* other = *reinterpret_cast<Cls_140aab560**>(reinterpret_cast<uint8_t*>(self) + 8);
        return other->field180;
    }
    return 0;
}
}   // namespace f4m_140aab560

// @f4 0x140aab5f0
// <lambda_39c2a02e22b579d15aad08e4d2547cd0>::operator()   hudradiationmodel.cpp:200
namespace f4m_140aab600 {
struct Object_140aab600;
struct Object2_140aab600;
struct Object3_140aab600;
struct Object4_140aab600;

struct Object_140aab600
{
    Object2_140aab600* m0; // +0x0
    Object4_140aab600* m8; // +0x8
};

struct Object2_140aab600
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3_140aab600* m8; // +0x8
};

struct Object3_140aab600
{
    uint8_t pad0[0x210];
    int m210; // +0x210
};

struct Object4_140aab600
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char lambda_96e7210c_op_call(void*, void*);

bool lambda_39c2a02e_op_call(Object_140aab600* apArg1)
{
    Object2_140aab600* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140aab600* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->m210 != 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 == 0)
    {
        Object4_140aab600* value5 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4_140aab600* value4 = apArg1->m8;
            value4->m0 = lambda_96e7210c_op_call(&apArg1->m8->m8, value3);
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value5 = value4;
        }
        if (value5->m0 == 0)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140aab600

// @f4 0x140aab680
// <lambda_caf0750823db5d0bd0e8a846fef06bda>::operator()   hudradiationmodel.cpp:204
namespace f4m_140aab690 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object5* m10;
    Object6* m18;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object3* m8;
};

struct Object3
{
    uint8_t pad0[0x210];
    int m210;
};

struct Object4
{
    float m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

struct Object6
{
    float m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

float HUDRadiationModel_CalculateIngestionDamage(void*, void*);
float HUDRadiationModel_CalculateEnvironmentalDamage(void*);
unsigned char lambda_96e7210c_op_call(void*);

float lambda_caf07508_op_call(Object* apArg1)
{
    float value6 = 0.0f;
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->m210 != 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 != 0)
    {
        Object4* value5 = apArg1->m8;
        if (apArg1->m8->m4 == 0)
        {
            Object4* value4 = apArg1->m8;
            value4->m0 = HUDRadiationModel_CalculateIngestionDamage(apArg1->m8->m8, value3);
            if (value4->m4 == 0)
            {
                value4->m4 = 1;
            }
            value5 = value4;
        }
        value6 = value5->m0;
    }
    Object5* value8 = apArg1->m10;
    if (apArg1->m10->m1 == 0)
    {
        Object5* value7 = apArg1->m10;
        value7->m0 = lambda_96e7210c_op_call(&apArg1->m10->m8);
        if (value7->m1 == 0)
        {
            value7->m1 = 1;
        }
        value8 = value7;
    }
    float value11 = value6;
    void* value12 = value8;
    if (value8->m0 != 0)
    {
        Object6* value10 = apArg1->m18;
        if (apArg1->m18->m4 == 0)
        {
            Object6* value9 = apArg1->m18;
            value9->m0 = HUDRadiationModel_CalculateEnvironmentalDamage(apArg1->m18->m8);
            if (value9->m4 == 0)
            {
                value9->m4 = 1;
            }
            value10 = value9;
        }
        value11 = value6 + value10->m0;
        value12 = value10;
    }
    return value11;
}
}   // namespace f4m_140aab690

// @f4 0x140aab7b0
// <lambda_dccd904088c8ebc7c1a4bf7f55f5db88>::operator()   hudradiationmodel.cpp:263
namespace f4m_140aab7c0 {
extern "C" float PlayerRadiationDamageData_GetDamageAmount(void* self);

struct Cls_140aab7c0 {
    void* unk00;
};

struct Cls_140aab7c0_arg2 {
    void* vtable;
};

struct Cls_140aab7c0_arg2_inner {
    uint8_t unk00[0x84];
    uint32_t flags;
};

extern "C" int lambda_dccd9040_op_call(Cls_140aab7c0* self, Cls_140aab7c0_arg2* arg2, uint8_t* out)
{
    float xmm0 = PlayerRadiationDamageData_GetDamageAmount(arg2);
    Cls_140aab7c0_arg2_inner* inner = static_cast<Cls_140aab7c0_arg2_inner*>(arg2->vtable);
    uint32_t edx = inner->flags;
    edx >>= 0xf;
    uint8_t dl = static_cast<uint8_t>(~edx);
    int eax;
    if ((dl & 1) != 0 && xmm0 > 0.0f) {
        eax = 0;
    } else {
        eax = 1;
    }
    *out = static_cast<uint8_t>(eax);
    if (static_cast<uint8_t>(eax) == 0) {
        float* rcx = static_cast<float*>(self->unk00);
        *rcx = *rcx + xmm0;
    }
    return 1;
}
}   // namespace f4m_140aab7c0

// @f4 0x140aab8b0
// <lambda_e24a93826ae2482357b2df9a922d8db1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aab8c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e24a9382_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aab8c0

// @f4 0x140aab930
// <lambda_ed003c11ef015b712f910cdaa0347a71>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aab940 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ed003c11_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aab940

// @f4 0x140aab9b0
// <lambda_c45697cc5875e2c11082d5f2fa7757ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aab9c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c45697cc_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aab9c0

// @f4 0x140aaba30
// <lambda_34350a85ce6ed2c1cfa0229d62ed01bf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aaba40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_34350a85_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aaba40

// @f4 0x140aabb90
// <lambda_1ebc7521bbb7b31a83f3ed9a49c54c39>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aabba0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1ebc7521_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140aabba0

// @f4 0x140aabbb0
// <lambda_1ebc7521bbb7b31a83f3ed9a49c54c39>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aabbc0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_1ebc7521(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140aabbc0

// @f4 0x140aabbe0
// <lambda_82d5110bc2e9d0c2ee394c6a6b923d3d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aabbf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_82d5110b_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140aabbf0

// @f4 0x140aabc90
// <lambda_845e3efa42da29b882fefc2f51ddbd3c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aabca0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_845e3efa_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140aabca0

// @f4 0x140aabcb0
// <lambda_845e3efa42da29b882fefc2f51ddbd3c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aabcc0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_845e3efa(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140aabcc0

// @f4 0x140aabce0
// <lambda_a2ad89c6674367ebd9f0fabc949238d8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aabcf0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_a2ad89c6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140aabcf0

// @f4 0x140aabd00
// <lambda_a2ad89c6674367ebd9f0fabc949238d8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aabd10 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_a2ad89c6(void* object) {
    BSResource_EntryDB_Force_3(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140aabd10

// @f4 0x140aabf80
// ConditionalClearValue<BSTValueEventSource<CurrentRadsDisplayMagnitude> >   bstoptional.h:106
namespace f4m_140aabf90 {
struct RefCountedOwner {
    char pad0[0xc];
    bool flag;              // 0xc
    BSSpinLock lock;        // 0x10
};

extern "C" {
    void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
    void BSTValueEventSource_ClearValue(RefCountedOwner* owner);
}

// ConditionalClearValue_f: real name unknown.
bool ConditionalClearValue_f(RefCountedOwner* owner, uint32_t condition)
{
    bool release;
    if (!condition) {
        release = true;
    } else {
        BSSpinLock* lock = &owner->lock;
        BSSpinLock_Lock(lock, 0);
        release = owner->flag;
        if (lock) {
            lock->Unlock();
        }
    }
    if (release) {
        BSTValueEventSource_ClearValue(owner);
        return true;
    }
    return false;
}
}   // namespace f4m_140aabf90

// @f4 0x140aac530
// Find<PlayerRadiationDamageData,ArrayEqualFunctor<PlayerRadiationDamageData,PlayerRadiationDamageData>,BSTSmallArrayHeapAllocator<128>,PlayerRadiationDamageData>   bstarrayalg.h:197
namespace f4m_140aac540 {
uint32_t Find_5(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 136);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140aac540

// @f4 0x140aac590
// Find<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128>,PlayerRadiationDamageData>   bstarrayalg.h:220
namespace f4m_140aac5a0 {
struct ListenerArray_140aac5a0 {
    uint32_t unk00;          
    uint32_t unk04;          
    void** unk08;            
    uint32_t unk10;          
    uint32_t unk14;          
    uint32_t unk18;          
    uint32_t unk1c;          
    uint32_t unk20;          
    uint32_t unk24;          
    uint32_t unk28;          
    uint32_t unk2c;          
    uint32_t unk30;          
    uint32_t unk34;          
    uint32_t unk38;          
    uint32_t unk3c;          
    uint32_t unk40;          
    uint32_t unk44;          
    uint32_t unk48;          
    uint32_t unk4c;          
    uint32_t unk50;          
    uint32_t unk54;          
    uint32_t unk58;          
    uint32_t unk5c;          
    uint32_t unk60;          
    uint32_t unk64;          
    uint32_t unk68;          
    uint32_t unk6c;          
    uint32_t unk70;          
    uint32_t unk74;          
    uint32_t unk78;          
    uint32_t unk7c;          
    uint32_t unk80;          
    uint32_t unk84;          
    uint32_t count;          
};

uint32_t Find_6(ListenerArray_140aac5a0* array, void** item)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i) {
        void** storage = (array->unk00 & 0x80000000) ? (void**)&array->unk08 : array->unk08;
        if (storage[i] == *item)
            found = i;
    }
    return found;
}
}   // namespace f4m_140aac5a0

// @f4 0x140aac710
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_5cc831d302680f033c86e7fb6d038099> >   bstarray.h:676
namespace f4m_140aac720 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_5cc831d3_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_5cc831d3_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140aac720

// @f4 0x140aac780
// ActiveEffectList::ForEach<<lambda_5cc831d302680f033c86e7fb6d038099> >   magictarget.h:62
namespace f4m_140aac790 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140aac790

// @f4 0x140aac7a0
// MagicTarget::ForEachActiveEffect<<lambda_5cc831d302680f033c86e7fb6d038099> >   magictarget.h:258
namespace f4m_140aac7b0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140aac7b0

// @f4 0x140aada70
// BSTSmallArray<float,26>::~BSTSmallArray<float,26>
namespace f4m_140aada80 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArrayNoDtor68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_dtor(SmallArrayNoDtor68* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_140aada80

// @f4 0x140aadee0
// BSTCachedCalculation<<lambda_1b5d5656ebd5d421c75791c219569366> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aadef0 {
class LazySource;

float HUDRadiationModel_CalculateIngestionDamage(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_ptr8* BSTCachedCalculation_op_call(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRadiationModel_CalculateIngestionDamage(cache->source));
    }
    return cache;
}
}   // namespace f4m_140aadef0

// @f4 0x140aadf20
// BSTCachedCalculation<<lambda_1d8ce31afd853a8742ffd64458c4a4a6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aadf30 {
template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& aValue)
    {
        if (bHasValue)
            Value = aValue;
        else
        {
            new (&Value) T(aValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct Lambda_140aab4b0
{
    bool lambda_96e7210c_op_call() const;
    char pad00[8];
};

template <class F>
struct BSTCachedCalculation_Bool
{
    BSTOptional<bool> Cache;    // 0x00
    char pad02[6];
    F Calculation;              // 0x08

    bool& operator()()
    {
        if (!Cache.bHasValue)
        {
            bool value = Calculation.lambda_96e7210c_op_call();
            Cache = value;
        }
        return Cache.Value;
    }
};

struct Target_140aadf30
{
    char pad000[0x180];
    unsigned int uiAmount;      // 0x180
};

struct Lambda_140aadf30
{
    BSTCachedCalculation_Bool<Lambda_140aab4b0>* pFlag;   // 0x08
    Target_140aadf30* pTarget;                              // 0x10

    unsigned int operator()() const { return (*pFlag)() ? pTarget->uiAmount : 0; }
};

struct BSTCachedCalculation_140aadf30
{
    BSTOptional<unsigned int> Cache;    // 0x00
    Lambda_140aadf30 Calculation;       // 0x08

    unsigned int& BSTCachedCalculation_op_call_2();
};

// src: PC_PDB_2019 0x140aadf30 (BSTCachedCalculation<lambda>::operator())
unsigned int& BSTCachedCalculation_140aadf30::BSTCachedCalculation_op_call_2()
{
    if (!Cache.bHasValue)
    {
        unsigned int value = Calculation();
        Cache = value;
    }
    return Cache.Value;
}
}   // namespace f4m_140aadf30

// @f4 0x140aadf90
// BSTCachedCalculation<<lambda_30cf08687af9a38432707e85944dab9e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aadfa0 {
// src: reasoned
struct PipboyManager { bool QPipboyActive() const; };
class Actor;
namespace PowerArmor { bool QActorInPowerArmor(const Actor& a); }
extern PipboyManager* DAT_1459d9dd0;
extern Actor* pPlayer;
struct Cached_140aadfa0 {
    bool value;
    bool computed;
};
bool& BSTCachedCalculation_op_call_3(Cached_140aadfa0* self)
{
    if (!self->computed) {
        bool result;
        if (DAT_1459d9dd0->QPipboyActive() && !PowerArmor::QActorInPowerArmor(*pPlayer))
            result = true;
        else
            result = false;
        self->value = result;
        if (!self->computed)
            self->computed = true;
    }
    return self->value;
}
}   // namespace f4m_140aadfa0

// @f4 0x140aadff0
// BSTCachedCalculation<<lambda_39c2a02e22b579d15aad08e4d2547cd0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aae000 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_4();
};

uint8_t lambda_39c2a02e_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_4()
{
    if (!ready) {
        value = lambda_39c2a02e_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140aae000

// @f4 0x140aae030
// BSTCachedCalculation<<lambda_521f819689e03745016431c442ce0b31> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aae040 {
struct CachedFloat_140aae040
{
    float value;        // 0x00
    bool valid;         // 0x04
};

float nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal(CachedFloat_140aae040* self);

CachedFloat_140aae040* BSTCachedCalculation_op_call_5(CachedFloat_140aae040* self)
{
    if (!self->valid)
    {
        self->value = nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal(self);
        if (!self->valid)
            self->valid = true;
    }
    return self;
}
}   // namespace f4m_140aae040

// @f4 0x140aae070
// BSTCachedCalculation<<lambda_67d953aa6bf69cd9caf2f5a3c4a2db32> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aae080 {
class LazySource;

float HUDRadiationModel_CalculateEnvironmentalDamage(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_ptr8* BSTCachedCalculation_op_call_6(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRadiationModel_CalculateEnvironmentalDamage(cache->source));
    }
    return cache;
}
}   // namespace f4m_140aae080

// @f4 0x140aae0b0
// BSTCachedCalculation<<lambda_96e7210c7f41e1c5837e7c8a343bafaa> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aae0c0 {
// _lambda_96e7210c7f41e1c5837e7c8a343bafaa_: computes the value (its type has no name in C++).
struct Calculation96e7210c7f41e1c5837e7c8a343bafaa {
    void* owner;  // the captured object

    // _lambda_96e7210c7f41e1c5837e7c8a343bafaa_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_96e7210c_op_call();
};

// BSTCachedCalculation<_lambda_96e7210c7f41e1c5837e7c8a343bafaa_>: a value computed on first use.
struct CachedCalculation96e7210c7f41e1c5837e7c8a343bafaa {
    bool value;
    bool cached;
    Calculation96e7210c7f41e1c5837e7c8a343bafaa calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_7();
};

// Computes the value the first time and returns it.
bool& CachedCalculation96e7210c7f41e1c5837e7c8a343bafaa::BSTCachedCalculation_op_call_7()
{
    if (!cached) {
        value = calculation.lambda_96e7210c_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140aae0c0

// @f4 0x140aae110
// BSTCachedCalculation<<lambda_a6bc90c39cb796ddf7c772e325d11885> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aae120 {
class LazySource;

float lambda_caf07508_op_call(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_ptr8* BSTCachedCalculation_op_call_8(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_caf07508_op_call(cache->source));
    }
    return cache;
}
}   // namespace f4m_140aae120

// @f4 0x140aae510
// HUDRadiationModel::`scalar deleting destructor'
namespace f4m_140aae520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDRadiationModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRadiationModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDRadiationModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140aae520

// @f4 0x140aae900
// BSstrtod   bsstring.h:344
namespace f4m_140aae910 {
extern void (*imp_strtod)(void);

void BSstrtod_f(void)
{
    imp_strtod();
    return;
}
}   // namespace f4m_140aae910

// @f4 0x142a81130
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a81140 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a81140

// @f4 0x142a81150
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a81160 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a81160

// @f4 0x142a811e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a811f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a811f0

// @f4 0x142a81200
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a81210 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a81210

// @f4 0x142a813a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a813b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a65ff4;
extern float DAT_145a65ff8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a65ff4 = fBS2HkScaleSC_f;
    DAT_145a65ff8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a813b0

// @f4 0x142a813d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a813e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a65fe4;
extern float DAT_145a65fe8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a65fe4 = fHk2BSScaleSC;
    DAT_145a65fe8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a813e0
