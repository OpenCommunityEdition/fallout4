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

// @f4 0x140aa9e60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aa9e70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aa9e70

// @f4 0x140aa9eb0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aa9ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140aa9ec0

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

// @f4 0x140aab830
// <lambda_780b43f6a549c0b83480f5c32eb5b4b9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aab840 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_780b43f6_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aab840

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

// @f4 0x140aabac0
// <lambda_9407f8ff27b054967ebb657d4d90743f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aabad0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140aabad0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140aabad0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140aabad0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140aabad0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_9407f8ff_op_call(void* context, Entry140aabad0** item)
{
    EntryManager140aabad0* manager = DAT_1438ccfd0;
    Entry140aabad0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140aabad0

// @f4 0x140aabb10
// <lambda_9407f8ff27b054967ebb657d4d90743f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aabb20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9407f8ff(ManagedObject* const& object)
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
}   // namespace f4m_140aabb20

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

// @f4 0x140aabc30
// <lambda_82d5110bc2e9d0c2ee394c6a6b923d3d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aabc40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_82d5110b(ManagedObject* const& object)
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
}   // namespace f4m_140aabc40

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

// @f4 0x140aabd50
// ArrayPartitionRecursive<float,ArrayQuickSortFunctor<float>,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:49
namespace f4m_140aabd60 {
// src: PC_PDB_2019 0x140aabd60

// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char inlineData[N];
	} data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex)
	{
		T* pData = Allocator::local ? reinterpret_cast<T*>(Allocator::data.inlineData) : static_cast<T*>(Allocator::data.heap);
		return pData[aiIndex];
	}
};

template <class T>
struct ArrayQuickSortFunctor {
	int operator()(const T& arLeft, const T& arRight) const
	{
		if (arRight >= arLeft)
			return 0;
		return 1;
	}
};

namespace BSTArrayInternal {
	inline void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize)
	{
		memcpy(apTemp, apFirst, aiSize);
		memcpy(apFirst, apSecond, aiSize);
		memcpy(apSecond, apTemp, aiSize);
	}
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
		}
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104> >(BSTArray<float, BSTSmallArrayHeapAllocator<104> >&, const ArrayQuickSortFunctor<float>&, unsigned int, unsigned int);
}   // namespace f4m_140aabd60

// @f4 0x140aabef0
// ArrayQuickSortRecursive<float,ArrayQuickSortFunctor<float>,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:75
namespace f4m_140aabf00 {
class SortCompareA;

// src: reasoned name. A sorted array whose 32-bit count is at +0x70.
struct SortedArray70 {
    char unk00[0x70];
    uint32_t count;  // 70
};

uint32_t ArrayPartitionRecursive_f(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_f(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = ArrayPartitionRecursive_f(array, compare, low, high);
        if (pivot > 0) {
            ArrayQuickSortRecursive_f(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_140aabf00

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

// @f4 0x140aac150
// ConditionalSetValue<BSTValueEventSource<CurrentRadiationSourceCount> >   bstoptional.h:48
namespace f4m_140aac160 {
void BSTValueEventSource_SetValue(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_SetValueIfDifferent(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab0930 and succeeds; other modes go to 0x140ab0b00.
bool ConditionalSetValue_f(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        BSTValueEventSource_SetValue(first, second, mode);
        return true;
    }
    return BSTValueEventSource_SetValueIfDifferent(first, second, mode);
}
}   // namespace f4m_140aac160

// @f4 0x140aac170
// ConditionalSetValue<BSTValueEventSource<CurrentRadsDisplayMagnitude> >   bstoptional.h:48
namespace f4m_140aac180 {
void BSTValueEventSource_SetValue_2(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_SetValueIfDifferent_2(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab09b0 and succeeds; other modes go to 0x140ab0bb0.
bool ConditionalSetValue_2(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        BSTValueEventSource_SetValue_2(first, second, mode);
        return true;
    }
    return BSTValueEventSource_SetValueIfDifferent_2(first, second, mode);
}
}   // namespace f4m_140aac180

// @f4 0x140aac190
// ConditionalSetValue<BSTValueEventSource<CurrentRadsPercentOfLethal> >   bstoptional.h:48
namespace f4m_140aac1a0 {
void BSTValueEventSource_SetValue_3(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_SetValueIfDifferent_3(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140ab0a30 and succeeds; other modes go to 0x140ab0c60.
bool ConditionalSetValue_3(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        BSTValueEventSource_SetValue_3(first, second, mode);
        return true;
    }
    return BSTValueEventSource_SetValueIfDifferent_3(first, second, mode);
}
}   // namespace f4m_140aac1a0

// @f4 0x140aac3f0
// Find<BSTEventSink<CurrentRadiationSourceCount> *,ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount> *,BSTEventSink<CurrentRadiationSourceCount> *>,BSTArrayHeapAllocator,BSTEventSink<CurrentRa   bstarrayalg.h:197
namespace f4m_140aac400 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aac400

// @f4 0x140aac440
// Find<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator,BSTEventSink<CurrentRadiationSourceCount> *>   bstarrayalg.h:220
namespace f4m_140aac450 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aac450

// @f4 0x140aac490
// Find<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTEventSink<BSTValueRequestEvent<CurrentRa   bstarrayalg.h:197
namespace f4m_140aac4a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aac4a0

// @f4 0x140aac4e0
// Find<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *>   bstarrayalg.h:220
namespace f4m_140aac4f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140aac4f0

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

// @f4 0x140aac5f0
// FindFirstGreaterEqualSorted<float,ArrayQuickSortFunctor<float>,BSTSmallArrayHeapAllocator<104>,float>   bstarrayalg.inl:210
namespace f4m_140aac600 {
// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    const void* QBuffer() const { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x140aac600
template <>
unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104>, float>(const BSTArray<float, BSTSmallArrayHeapAllocator<104>>& arArray, const float& arKey, const ArrayQuickSortFunctor<float>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_140aac600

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

// @f4 0x140aac7e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140aac7f0 {
extern unsigned char DAT_145a66080[];
extern void* DAT_145a66008;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a66008 == 0)
    {
        DAT_145a66008 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a66080, apArg1);
    }
}
}   // namespace f4m_140aac7f0

// @f4 0x140aac810
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140aac820 {
extern unsigned char DAT_145a66010[];
extern void* DAT_145a66000;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a66000 == 0)
    {
        DAT_145a66000 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a66010, apArg1);
    }
}
}   // namespace f4m_140aac820

// @f4 0x140aac840
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount> > > >::InitSDM<BSTGloba   bstsingleton.h:111
namespace f4m_140aac850 {
extern unsigned char DAT_145a66080[];
extern void* DAT_145a66008;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a66008 == 0)
    {
        DAT_145a66008 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a66080, apArg1);
    }
}
}   // namespace f4m_140aac850

// @f4 0x140aac870
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentR   bstsingleton.h:111
namespace f4m_140aac880 {
extern unsigned char DAT_145a66010[];
extern void* DAT_145a66000;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145a66000 == 0)
    {
        DAT_145a66000 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a66010, apArg1);
    }
}
}   // namespace f4m_140aac880

// @f4 0x140aac8a0
// IsInArray<BSTEventSink<CurrentRadiationSourceCount> *,ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount> *,BSTEventSink<CurrentRadiationSourceCount> *>,BSTArrayHeapAllocator,BSTEventSink<Curr   bstarrayalg.h:305
namespace f4m_140aac8b0 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadiationSourceCount>*, BSTEventSink<CurrentRadiationSourceCount>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadiationSourceCountEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadiationSourceCount* a, const BSTEventSinkCurrentRadiationSourceCount* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadiationSourceCountPtrArray& array, BSTEventSinkCurrentRadiationSourceCount*& key, BSTEventSinkCurrentRadiationSourceCountEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCurrentRadiationSourceCount**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aac8b0

// @f4 0x140aac900
// IsInArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator,BSTEventSink<CurrentRadiationSourceCount> *>   bstarrayalg.h:310
namespace f4m_140aac910 {
// IsInArray<BSTEventSink<CurrentRadiationSourceCount>*>  // src: PDB 1.10.155
struct A_140aac910 {
    void** data;
    unsigned long long pad;
    unsigned int count;
};

bool IsInArray_f(A_140aac910* a1, void** a2)
{
    unsigned int n = a1->count;
    int idx = -1;
    unsigned int i = 0;
    for (; i < n && idx == -1; ++i) {
        if (a1->data[i] == *a2)
            idx = (int)i;
    }
    return idx != -1;
}
}   // namespace f4m_140aac910

// @f4 0x140aac960
// IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTEventSink<BSTValueRequestEvent<Curr   bstarrayalg.h:305
namespace f4m_140aac970 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount* a, const BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*& key, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aac970

// @f4 0x140aac9c0
// IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *>   bstarrayalg.h:310
namespace f4m_140aac9d0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140aac9d0

// @f4 0x140aaca20
// BSTGlobalEvent::Notify<CurrentRadiationSourceCount>   bstglobalevent.h:86
namespace f4m_140aaca30 {
// Creates the shared registry on first use, then forwards the item to its +0x10 member.
// src: reasoned name unknown; kept as the placeholder.

struct Registry140aaca30 {
    uint8_t unk00[0x10];
    uint8_t member10[8];
};

extern Registry140aaca30* DAT_145a66008;   // the registry
extern uint8_t DAT_145a66080[];            // its storage
extern uint8_t* DAT_1458cec18;

Registry140aaca30* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify(void* member, void* item);

void BSTGlobalEvent_Notify(void* item)
{
    Registry140aaca30* registry = DAT_145a66008;
    if (!registry) {
        registry = BSTGlobalEvent_EventSource_ctor_2(DAT_145a66080, DAT_1458cec18 + 0x10);
        DAT_145a66008 = registry;
    }
    BSTEventSource_Notify(registry->member10, item);
}
}   // namespace f4m_140aaca30

// @f4 0x140aaca70
// BSTGlobalEvent::Notify<CurrentRadsDisplayMagnitude>   bstglobalevent.h:86
namespace f4m_140aaca80 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65ed8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65f50;
Owner* BSTGlobalEvent_EventSource_ctor_4(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a65ed8)
        DAT_145a65ed8 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a65f50, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a65ed8->part, item);
}
}   // namespace f4m_140aaca80

// @f4 0x140aacac0
// BSTGlobalEvent::Notify<CurrentRadsPercentOfLethal>   bstglobalevent.h:86
namespace f4m_140aacad0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65618;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65690;
Owner* BSTGlobalEvent_EventSource_ctor_5(Pool* pool, Part* part);
void BSTEventSource_Notify_3(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_3(Item* item)
{
    if (!DAT_145a65618)
        DAT_145a65618 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a65690, &DAT_1458cec18->part);
    BSTEventSource_Notify_3(&DAT_145a65618->part, item);
}
}   // namespace f4m_140aacad0

// @f4 0x140aacb10
// QuickSort<float,ArrayQuickSortFunctor<float>,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:99
namespace f4m_140aacb20 {
// Sorts the whole array with a_compare: partitions it once, then sorts the parts on either side of the pivot.

struct SortableArray
{
	uint32_t ArrayPartitionRecursive_f(void* a_compare, uint32_t a_low, uint32_t a_high);
	void ArrayQuickSortRecursive_f(void* a_compare, uint32_t a_low, uint32_t a_high);
	void QuickSort_2(void* a_compare);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint32_t size;   // 70
};

void SortableArray::QuickSort_2(void* a_compare)
{
	if (size > 1) {
		uint32_t high = size - 1;
		if (high) {
			uint32_t pivot = ArrayPartitionRecursive_f(a_compare, 0, high);
			if (pivot)
				ArrayQuickSortRecursive_f(a_compare, 0, pivot - 1);
			if (pivot < size - 1)
				ArrayQuickSortRecursive_f(a_compare, pivot + 1, high);
		}
	}
}
}   // namespace f4m_140aacb20

// @f4 0x140aacb90
// QuickSort<float,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:107
namespace f4m_140aacba0 {
struct Tag {};
struct Functor
{
  uint8_t value; // +0x0
};

uint32_t ArrayPartitionRecursive_f(uint32_t *array, uint64_t functor, uint32_t start, uint32_t end);
void ArrayQuickSortRecursive_f(int64_t array, uint64_t functor, uint32_t start, uint32_t end);

void QuickSort_f(int64_t arArray, Tag)
{
  Functor functor = {};
  uint32_t pivot;
  int last;

  if ((1 < *(uint32_t *)(arArray + 0x70)) && (last = *(uint32_t *)(arArray + 0x70) - 1, last != 0)) {
    pivot = ArrayPartitionRecursive_f((uint32_t *)(arArray), (uint64_t)&functor, 0, (uint32_t)last);
    if (pivot != 0) {
      ArrayQuickSortRecursive_f(arArray, (uint64_t)&functor, 0, pivot - 1);
    }
    if (pivot < *(int *)(arArray + 0x70) - 1U) {
      ArrayQuickSortRecursive_f(arArray, (uint64_t)&functor, pivot + 1, (uint32_t)last);
    }
  }
  return;
}
}   // namespace f4m_140aacba0

// @f4 0x140aacd80
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::BSTArray<float,BSTSmallArrayHeapAllocator<104> >   bstarray.inl:43
namespace f4m_140aacd90 {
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
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray68* BSTArray_ctor(SmallArray68* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_140aacd90

// @f4 0x140aacdb0
// BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140aacdc0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140aacdc0

// @f4 0x140aacdd0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140aacde0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140aacde0

// @f4 0x140aacdf0
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:43
namespace f4m_140aace00 {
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

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* BSTArray_ctor_4(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_140aace00

// @f4 0x140aad000
// BSTEventSource<CurrentRadiationSourceCount>::BSTEventSource<CurrentRadiationSourceCount>   bstevent.h:126
namespace f4m_140aad010 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AAD010 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AAD010();
};

// Starts unlocked with empty lists.
LockedLists140AAD010::LockedLists140AAD010() : flag(false)
{
}
}   // namespace f4m_140aad010

// @f4 0x140aad070
// BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >   bstevent.h:126
namespace f4m_140aad080 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AAD080 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AAD080();
};

// Starts unlocked with empty lists.
LockedLists140AAD080::LockedLists140AAD080() : flag(false)
{
}
}   // namespace f4m_140aad080

// @f4 0x140aad1e0
// BSTSmallArray<float,26>::BSTSmallArray<float,26>   bstsmallarray.inl:129
namespace f4m_140aad1f0 {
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
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray68* BSTSmallArray_ctor(SmallArray68* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_140aad1f0

// @f4 0x140aad210
// BSTSmallArray<PlayerRadiationDamageData,16>::BSTSmallArray<PlayerRadiationDamageData,16>   bstsmallarray.inl:129
namespace f4m_140aad220 {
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

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* BSTSmallArray_ctor_2(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_140aad220

// @f4 0x140aad290
// BSTValueEventSource<CurrentRadiationSourceCount>::BSTValueEventSource<CurrentRadiationSourceCount>   bstvalueevent.h:323
namespace f4m_140aad2a0 {
extern const void* const DAT_142d19080[];

struct RadiationSourceCountEventSource
{
    const void* const* dispatch;
    uint32_t eventState;
    volatile bool hasValue;
    struct Counts { uint32_t active; uint32_t pending; };
    union { volatile Counts counts; volatile uint64_t countState; };

    RadiationSourceCountEventSource* BSTValueEventSource_ctor();
    void Initialize()
    {
        dispatch = DAT_142d19080;
        hasValue = false;
        counts.active = 0;
        counts.pending = 0;
        // Read back the shared counters after resetting both halves.
        countState;
    }
};

struct EventSinks;
struct RadiationSourceRegistry { void* dispatch; void* owner; EventSinks* sinkStorage; };
struct RegistryStorage;
struct RegistryOwner { void* dispatch; void* state; void* sinkContext; };
extern RadiationSourceRegistry* DAT_145a66000;
extern RegistryStorage DAT_145a66010;
extern RegistryOwner* DAT_1458cec18;

RadiationSourceRegistry* BSTGlobalEvent_EventSource_ctor_3(RegistryStorage*, void*);
void BSTEventSource_RegisterSink(void*, RadiationSourceCountEventSource*);
void BSTValueEventSource_BroadcastEvent(RadiationSourceCountEventSource*);

RadiationSourceCountEventSource* RadiationSourceCountEventSource::BSTValueEventSource_ctor()
{
    Initialize();
    RadiationSourceRegistry* registry = DAT_145a66000;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a66010,
            &DAT_1458cec18->sinkContext);
        DAT_145a66000 = registry;
    }
    BSTEventSource_RegisterSink(&registry->sinkStorage, this);
    BSTValueEventSource_BroadcastEvent(this);
    return this;
}
}   // namespace f4m_140aad2a0

// @f4 0x140aad300
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::BSTValueEventSource<CurrentRadsDisplayMagnitude>   bstvalueevent.h:323
namespace f4m_140aad310 {
// BSTValueEventSource<CurrentRadsDisplayMagnitude> constructor: registers the new source with its event manager.

// Value event for the displayed rads magnitude.  src: RTTI
struct CurrentRadsDisplayMagnitude {
    float magnitude;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Source of a value event; listens for requests to resend its value.  src: RTTI
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<T>& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65ed0;
extern char DAT_145a65ee0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_6(void* buffer, void* manager);
void BSTEventSource_RegisterSink_2(void* source, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >* sink);
void BSTValueEventSource_BroadcastEvent_2(BSTValueEventSource<CurrentRadsDisplayMagnitude>* source);

template <>
BSTValueEventSource<CurrentRadsDisplayMagnitude>::BSTValueEventSource()
{
    GlobalEventSourceHolder* holder = DAT_145a65ed0;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_6(DAT_145a65ee0, DAT_1458cec18 + 0x10);
        DAT_145a65ed0 = holder;
    }
    BSTEventSource_RegisterSink_2(holder->source, this);
    BSTValueEventSource_BroadcastEvent_2(this);
}
}   // namespace f4m_140aad310

// @f4 0x140aad610
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::~BSTArray<float,BSTSmallArrayHeapAllocator<104> >   bstarray.inl:155
namespace f4m_140aad620 {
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
void BSTArray_dtor(SmallArrayNoDtor68* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_140aad620

// @f4 0x140aad650
// BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140aad660 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadiationSourceCountPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140aad660

// @f4 0x140aad690
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140aad6a0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140aad6a0

// @f4 0x140aad6d0
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::~BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:155
namespace f4m_140aad6e0 {
struct ReleaseObject_140aad6e0
{
    virtual void unk00(int flags) = 0;

    long refCount;                          
};

struct SubArray_140aad6e0
{
    uint32_t size;                          
};

struct Owner_140aad6e0
{
    uint32_t flags;                         
    ReleaseObject_140aad6e0** items;        
    uint8_t unk10[0x78];                    
    SubArray_140aad6e0 subArray;            
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Owner_140aad6e0* owner);
void BSTArrayBase_dtor(SubArray_140aad6e0* array);

void BSTArray_dtor_4(Owner_140aad6e0* owner)
{
    const uint32_t flags = owner->flags;
    const uint32_t inlineStorage = flags >> 31;

    ReleaseObject_140aad6e0** data = inlineStorage ? (ReleaseObject_140aad6e0**)&owner->items : owner->items;
    if (data != 0)
    {
        uint32_t count = owner->subArray.size;
        ReleaseObject_140aad6e0** slot = inlineStorage ? (ReleaseObject_140aad6e0**)&owner->items : owner->items;
        for (uint32_t i = 0; i < count; ++i)
        {
            ReleaseObject_140aad6e0* element = *slot;
            if (element != 0 && _InterlockedDecrement(&element->refCount) == 0)
                element->unk00(1);
            ++slot;
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(owner);
        owner->subArray.size = 0;
    }
    BSTArrayBase_dtor(&owner->subArray);
}
}   // namespace f4m_140aad6e0

// @f4 0x140aad8d0
// BSTEventSource<CurrentRadiationSourceCount>::~BSTEventSource<CurrentRadiationSourceCount>
namespace f4m_140aad8e0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140aad8e0

// @f4 0x140aad970
// BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::~BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >
namespace f4m_140aad980 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140aad980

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

// @f4 0x140aadae0
// BSTValueEventSource<CurrentRadiationSourceCount>::~BSTValueEventSource<CurrentRadiationSourceCount>   bstvalueevent.h:343
namespace f4m_140aadaf0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CurrentRadiationSourceCount): the event; its value is 4 bytes.
struct CurrentRadiationSourceCount {
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CurrentRadiationSourceCount>>* DAT_145a66000;  // where requests come from

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<CurrentRadiationSourceCount>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CurrentRadiationSourceCount>::~BSTValueEventSource()
{
    if (DAT_145a66000) {
        BSTEventSource_UnregisterSink(DAT_145a66000->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<CurrentRadiationSourceCount>'s destructor, written out as a free function).
void BSTValueEventSource_dtor(BSTValueEventSource<CurrentRadiationSourceCount>* source)
{
    source->BSTValueEventSource<CurrentRadiationSourceCount>::~BSTValueEventSource();
}
}   // namespace f4m_140aadaf0

// @f4 0x140aadb70
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::~BSTValueEventSource<CurrentRadsDisplayMagnitude>   bstvalueevent.h:343
namespace f4m_140aadb80 {
extern "C" void* DAT_142d19020[];
extern "C" void* DAT_142d19008[];
extern "C" uint8_t* DAT_145a65ed0;
extern "C" void BSTEventSource_UnregisterSink_2(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent_2(void* self);

struct AutoSpinLock_140aadb80 {
    BSSpinLock* lock;
    AutoSpinLock_140aadb80(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_140aadb80() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140aadb80 {
    uint8_t val;
    ~FlagWrap_140aadb80() {
        if (val) val = 0;
    }
};

struct EventSink_140aadb80 {
    void* vtbl;
    ~EventSink_140aadb80() {
        vtbl = DAT_142d19008;
    }
};

struct EventSource_140aadb80 : EventSink_140aadb80 {
    uint8_t pad08[0x4];
    FlagWrap_140aadb80 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_140aadb80();
};

// Unregisters and clears the UCurrentRadsDisplayMagnitude value event source under spin-lock.
// src: reasoned name
EventSource_140aadb80::~EventSource_140aadb80()
{
    vtbl = DAT_142d19020;
    if (DAT_145a65ed0) {
        BSTEventSource_UnregisterSink_2(DAT_145a65ed0 + 0x10, this);
    }
    {
        AutoSpinLock_140aadb80 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent_2(this);
    }
}
}   // namespace f4m_140aadb80

// @f4 0x140aadc00
// BSTValueEventSource<CurrentRadsPercentOfLethal>::~BSTValueEventSource<CurrentRadsPercentOfLethal>   bstvalueevent.h:343
namespace f4m_140aadc10 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is 4 bytes.
struct CurrentRadsPercentOfLethal {
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>* DAT_145a65610;  // where requests come from

void BSTEventSource_UnregisterSink_3(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent_3(BSTValueEventSource<CurrentRadsPercentOfLethal>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CurrentRadsPercentOfLethal>::~BSTValueEventSource()
{
    if (DAT_145a65610) {
        BSTEventSource_UnregisterSink_3(DAT_145a65610->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent_3(this);
    }
}

// src: RTTI (BSTValueEventSource<CurrentRadsPercentOfLethal>'s destructor, written out as a free function).
void BSTValueEventSource_dtor_2(BSTValueEventSource<CurrentRadsPercentOfLethal>* source)
{
    source->BSTValueEventSource<CurrentRadsPercentOfLethal>::~BSTValueEventSource();
}
}   // namespace f4m_140aadc10

// @f4 0x140aadc90
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::~EventSource<CurrentRadiationSourceCount>
namespace f4m_140aadca0 {
struct RegisteredObject140aadca0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66008;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140aadca0* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66008 = nullptr;
}
}   // namespace f4m_140aadca0

// @f4 0x140aadcc0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::~EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >
namespace f4m_140aadcd0 {
struct RegisteredObject140aadcd0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66000;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140aadcd0* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66000 = nullptr;
}
}   // namespace f4m_140aadcd0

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

// @f4 0x140aae180
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >::`scalar deleting destructor'
namespace f4m_140aae190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae190

// @f4 0x140aae1d0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> >::`scalar deleting destructor'
namespace f4m_140aae1e0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c496c8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140aae1e0 {
    const void* const* vftable;

    EventSink140aae1e0* BSTArrayAllocatorFunctor_scalar_deleting_destructor_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140aae1e0* EventSink140aae1e0::BSTArrayAllocatorFunctor_scalar_deleting_destructor_2(uint32_t flags)
{
    vftable = DAT_142c496c8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140aae1e0

// @f4 0x140aae220
// BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> >::`scalar deleting destructor'
namespace f4m_140aae230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d19068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae230

// @f4 0x140aae270
// BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::`scalar deleting destructor'
namespace f4m_140aae280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19008[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d19008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae280

// @f4 0x140aae2c0
// BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::`scalar deleting destructor'
namespace f4m_140aae2d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19038[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142d19038;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae2d0

// @f4 0x140aae310
// BSTValueEventSource<CurrentRadiationSourceCount>::`scalar deleting destructor'
namespace f4m_140aae320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140aae320

// @f4 0x140aae370
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::`scalar deleting destructor'
namespace f4m_140aae380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_140aae380

// @f4 0x140aae3d0
// BSTValueEventSource<CurrentRadsPercentOfLethal>::`scalar deleting destructor'
namespace f4m_140aae3e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_140aae3e0

// @f4 0x140aae430
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::`scalar deleting destructor'
namespace f4m_140aae440 {
extern void* DAT_145a66008;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCurrentRadiationSourceCount; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCurrentRadiationSourceCount(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66008 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aae440

// @f4 0x140aae4a0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::`scalar deleting destructor'
namespace f4m_140aae4b0 {
extern void* DAT_145a66000;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadiationSourceCount; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadiationSourceCount(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66000 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aae4b0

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

// @f4 0x140aae570
// PlayerRadiationDamageData::`scalar deleting destructor'
namespace f4m_140aae580 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* PlayerRadiationDamageData_scalar_deleting_destructor(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140aae580

// @f4 0x140aae5e0
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::Add   bstarray.inl:584
namespace f4m_140aae5f0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140aae5f0 {
    BSTSmallArrayHeapAllocator<0x68> allocator;  // 00
    BSTArrayBase base;                        // 70

    uint32_t BSTArray_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140aae5f0::BSTArray_Add(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140aae5f0

// @f4 0x140aae660
// BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aae670 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aae670

// @f4 0x140aae6c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aae6d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aae6d0

// @f4 0x140aae720
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::Add   bstarray.inl:584
namespace f4m_140aae730 {
extern void* DAT_142d19240;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor_140aae730 {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_Add_4(void* pThis, void** a2) {
    Functor_140aae730 functor;
    functor.m_o0 = &DAT_142d19240;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)pThis + 0x88, &functor, cap, 8);
    if (idx != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[idx];
        if (slot) {
            *slot = *a2;
            void* obj = *a2;
            if (obj) {
                _InterlockedIncrement((long*)((char*)obj + 8));
            }
        }
    }
    return idx;
}
}   // namespace f4m_140aae730

// @f4 0x140aae7b0
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::AddUninitialized   bstarray.inl:731
namespace f4m_140aae7c0 {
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
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x4-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(SmallArray68* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x4);
}
}   // namespace f4m_140aae7c0

// @f4 0x140aae7f0
// BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aae800 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadiationSourceCountPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadiationSourceCount*));
}
}   // namespace f4m_140aae800

// @f4 0x140aae830
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aae840 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*));
}
}   // namespace f4m_140aae840

// @f4 0x140aae870
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::AddUninitialized   bstarray.inl:731
namespace f4m_140aae880 {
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

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(SmallArray80* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace f4m_140aae880

// @f4 0x140aae8b0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >::Allocate   bstarray.h:838
namespace f4m_140aae8c0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 104); }
}   // namespace f4m_140aae8c0

// @f4 0x140aae8c0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> >::Allocate   bstarray.h:838
namespace f4m_140aae8d0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate_2(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 128); }
}   // namespace f4m_140aae8d0

// @f4 0x140aae8d0
// BSTSmallArrayHeapAllocator<104>::Allocate   bstsmallarray.inl:36
namespace f4m_140aae8e0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x68);
}
}   // namespace f4m_140aae8e0

// @f4 0x140aae8e0
// BSTSmallArrayHeapAllocator<128>::Allocate   bstsmallarray.inl:36
namespace f4m_140aae8f0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x80);
}
}   // namespace f4m_140aae8f0

// @f4 0x140aae8f0
// FixedLengthMemoryManagementPol<char,22>::Allocate   bsstring.h:933
namespace f4m_140aae900 {
// src: reasoned name. Hands the value back and returns 0x16.
uint32_t FixedLengthMemoryManagementPol_Allocate(void* value, void* unused, void** result)
{
    *result = value;
    return 0x16;
}
}   // namespace f4m_140aae900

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

// @f4 0x140aaeab0
// BSTValueEventSource<CurrentRadsPercentOfLethal>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140aaeac0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140aaeac0
{
    explicit BSAutoLock_140aaeac0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140aaeac0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Optional_140aaeac0
{
    Optional_140aaeac0() : has(false) {}
    explicit Optional_140aaeac0(float v) : value(v), has(true) {}
    float value;
    bool has;
};

struct Manager_140aaeac0
{
    char pad0[0x10];
    char sub[1];   // 0x10
};

extern Manager_140aaeac0* DAT_145a65618;
extern char DAT_145a65690;
extern char* DAT_1458cec18;

Manager_140aaeac0* BSTGlobalEvent_EventSource_ctor_5(void* a, void* b) throw();
void BSTEventSource_Notify_3(void* sub, Optional_140aaeac0* opt) throw();

struct Owner_140aaeac0
{
    void BSTValueEventSource_BroadcastEvent_3() throw();

    char pad0[8];
    float value;                // 0x08
    bool hasValue;              // 0x0c
    char pad0d[3];
    BSSpinLock lock;            // 0x10
};

void Owner_140aaeac0::BSTValueEventSource_BroadcastEvent_3() throw()
{
    BSAutoLock_140aaeac0 guard(&lock);
    if (hasValue)
    {
        Optional_140aaeac0 opt(value);
        if (!DAT_145a65618)
            DAT_145a65618 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a65690, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_3(DAT_145a65618->sub, &opt);
    }
    else
    {
        Optional_140aaeac0 opt;
        if (!DAT_145a65618)
            DAT_145a65618 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a65690, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_3(DAT_145a65618->sub, &opt);
    }
}
}   // namespace f4m_140aaeac0

// @f4 0x140aaeb80
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::Clear   bstarray.inl:1188
namespace f4m_140aaeb90 {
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
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear(SmallArray68* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_140aaeb90

// @f4 0x140aaebc0
// BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aaebd0 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadiationSourceCountPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aaebd0

// @f4 0x140aaebf0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aaec00 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aaec00

// @f4 0x140aaec20
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::Clear   bstarray.inl:1188
namespace f4m_140aaec30 {
// src: PC_PDB_2019 0x140aaec30
// void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDRadiationModel.cpp): destroys the entries and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// The damage source an entry holds (reduced: reference count at +8).
class RadiationSource140aaec30
{
public:
    virtual ~RadiationSource140aaec30();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerRadiationDamageData, reduced)
struct PlayerRadiationDamageData
{
    BSTSmartPointer<RadiationSource140aaec30, BSTSmartPointerIntrusiveRefCount> spSource;   // 00
};

template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::Clear(bool abFreeMemory);
}   // namespace f4m_140aaec30

// @f4 0x140aaecc0
// BSTValueEventSource<CurrentRadiationSourceCount>::ClearValue   bstvalueevent.h:392
namespace f4m_140aaecd0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_2(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140aaecd0

// @f4 0x140aaed20
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::ClearValue   bstvalueevent.h:392
namespace f4m_140aaed30 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void BSTValueEventSource_BroadcastEvent_2(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent_2(source);
}
}   // namespace f4m_140aaed30

// @f4 0x140aaed80
// BSTValueEventSource<CurrentRadsPercentOfLethal>::ClearValue   bstvalueevent.h:392
namespace f4m_140aaed90 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void BSTValueEventSource_BroadcastEvent_3(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_3(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent_3(source);
}
}   // namespace f4m_140aaed90

// @f4 0x140aaee20
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >::Deallocate   bstarray.h:847
namespace f4m_140aaee30 {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace f4m_140aaee30

// @f4 0x140aaee30
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> >::Deallocate   bstarray.h:847
namespace f4m_140aaee40 {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_Deallocate_2(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace f4m_140aaee40

// @f4 0x140aaee40
// BSTSmallArrayHeapAllocator<104>::Deallocate   bstsmallarray.inl:59
namespace f4m_140aaee50 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140aaee50

// @f4 0x140aaee50
// FixedLengthMemoryManagementPol<char,22>::Deallocate   bsstring.h:939
namespace f4m_140aaee60 {
// mov qword ptr [rdx], 0. // src: reasoned name

void FixedLengthMemoryManagementPol_Deallocate(void* self, void* a2, void* a3, void* a4)
{
    *(unsigned long long*)((char*)a2 + 0) = 0;
}
}   // namespace f4m_140aaee60

// @f4 0x140aaee60
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount> >::Destroy   bstsingleton.h:225
namespace f4m_140aaee70 {
// BSTSingletonSDMOpStaticBuffer_Destroy: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aaee70 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy();
};

void Object_140aaee70::BSTSingletonSDMOpStaticBuffer_Destroy()
{
    Unk00(0);
}
}   // namespace f4m_140aaee70

// @f4 0x140aaee70
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> > >::Destroy   bstsingleton.h:225
namespace f4m_140aaee80 {
// BSTSingletonSDMOpStaticBuffer_Destroy_2: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aaee80 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_2();
};

void Object_140aaee80::BSTSingletonSDMOpStaticBuffer_Destroy_2()
{
    Unk00(0);
}
}   // namespace f4m_140aaee80

// @f4 0x140aaee80
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::DestructItems   bstarray.inl:1452
namespace f4m_140aaee90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140aaee90

// @f4 0x140aaee90
// BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aaeea0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140aaeea0

// @f4 0x140aaeea0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aaeeb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140aaeeb0

// @f4 0x140aaeeb0
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::DestructItems   bstarray.inl:1452
namespace f4m_140aaeec0 {
struct RefObj_140aaeec0 {
    virtual ~RefObj_140aaeec0();
    volatile long refCount;
};

struct SmartPtr_140aaeec0 {
    RefObj_140aaeec0* ptr;
    ~SmartPtr_140aaeec0() {
        RefObj_140aaeec0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct InlineArr_140aaeec0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        SmartPtr_140aaeec0* ptr;
        uint8_t inlineBuf[8];
    };
};

void BSTArray_DestructItems_4(InlineArr_140aaeec0* self, uint32_t startIdx, uint32_t count) {
    SmartPtr_140aaeec0* base = (self->flags & 0x80000000u) ? (SmartPtr_140aaeec0*)self->inlineBuf : self->ptr;
    SmartPtr_140aaeec0* it = base + startIdx;
    if (count) {
        uint64_t n = count;
        do {
            it->~SmartPtr_140aaeec0();
            ++it;
        } while (--n);
    }
}
}   // namespace f4m_140aaeec0

// @f4 0x140aaefa0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aaefb0 {
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceCurrentRadiationSourceCount* g_145a66008;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDM::KillSDM()
{
    if (g_145a66008) {
        g_145a66008->~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
        g_145a66008 = nullptr;
    }
}
}   // namespace f4m_140aaefb0

// @f4 0x140aaefd0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aaefe0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount* g_145a66000;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDM::KillSDM()
{
    if (g_145a66000) {
        g_145a66000->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
        g_145a66000 = nullptr;
    }
}
}   // namespace f4m_140aaefe0

// @f4 0x140aaf000
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140aaf010 {
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceCurrentRadiationSourceCount* g_145a66008;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>>>>
struct BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDMBase::KillSDM()
{
    if (g_145a66008) {
        g_145a66008->~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
        g_145a66008 = nullptr;
    }
}
}   // namespace f4m_140aaf010

// @f4 0x140aaf030
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentR   bstsingleton.h:128
namespace f4m_140aaf040 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount* g_145a66000;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDMBase::KillSDM()
{
    if (g_145a66000) {
        g_145a66000->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
        g_145a66000 = nullptr;
    }
}
}   // namespace f4m_140aaf040

// @f4 0x140aaf060
// BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aaf070 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCurrentRadiationSourceCountPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCurrentRadiationSourceCount*));
}
}   // namespace f4m_140aaf070

// @f4 0x140aaf090
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aaf0a0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*));
}
}   // namespace f4m_140aaf0a0

// @f4 0x140aaf0c0
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::MoveItems   bstarray.inl:1478
namespace f4m_140aaf0d0 {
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

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x8-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems(SmallArray80* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0x8);
}
}   // namespace f4m_140aaf0d0

// @f4 0x140aaf100
// BSTEventSource<CurrentRadiationSourceCount>::Notify   bstevent.h:207
namespace f4m_140aaf110 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aaf110Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aaf110Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aaf110;
class Unknown140aaf110;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aaf110 {
public:
    virtual ~UnknownSink140aaf110();
    virtual int ProcessEvent(const UnknownEvent140aaf110* event, Unknown140aaf110* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aaf110 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aaf110*> sinks;
    BSTArray<UnknownSink140aaf110*> pendingRegisters;
    BSTArray<UnknownSink140aaf110*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140aaf110* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aaf110::BSTEventSource_Notify(const UnknownEvent140aaf110* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aaf110

// @f4 0x140aaf400
// BSTEventSource<CurrentRadsDisplayMagnitude>::Notify   bstevent.h:207
namespace f4m_140aaf410 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aaf410Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aaf410Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aaf410;
class Unknown140aaf410;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aaf410 {
public:
    virtual ~UnknownSink140aaf410();
    virtual int ProcessEvent(const UnknownEvent140aaf410* event, Unknown140aaf410* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aaf410 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aaf410*> sinks;
    BSTArray<UnknownSink140aaf410*> pendingRegisters;
    BSTArray<UnknownSink140aaf410*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140aaf410* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aaf410::BSTEventSource_Notify_2(const UnknownEvent140aaf410* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aaf410

// @f4 0x140aaf700
// BSTEventSource<CurrentRadsPercentOfLethal>::Notify   bstevent.h:207
namespace f4m_140aaf710 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aaf710Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aaf710Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aaf710;
class Unknown140aaf710;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aaf710 {
public:
    virtual ~UnknownSink140aaf710();
    virtual int ProcessEvent(const UnknownEvent140aaf710* event, Unknown140aaf710* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aaf710 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aaf710*> sinks;
    BSTArray<UnknownSink140aaf710*> pendingRegisters;
    BSTArray<UnknownSink140aaf710*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140aaf710* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aaf710::BSTEventSource_Notify_3(const UnknownEvent140aaf710* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aaf710

// @f4 0x140aafaa0
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140aafab0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// (This handler belongs to BSTValueEventSource<CurrentRadsDisplayMagnitude>, whose value is one float; it is written on float itself
// because the RTTI event type is declared elsewhere in this unit with a word-sized stand-in.)

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: reasoned name. BSTValueEventSource<Event> seen as its fields when the value is followed directly by its
// flag and the lock (four-byte aligned values).
template <class Event>
struct PackedValueSourceFields {
    void* vtable;      // 00
    Event value;       // 08
    bool present;      // after the value
    BSSpinLock lock;   // next four-byte boundary
};

// src: RTTI (slot 1 of BSTValueEventSource<CurrentRadsDisplayMagnitude>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent(PackedValueSourceFields<float>* source, const BSTValueRequestEvent<float>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<float>* requester = static_cast<ValueEventReceiver<float>*>(request->requester);
    if (source->present) {
        ValueEventReceiver<float>::Send(requester, BSTValueEvent<float>(source->value), 0);
    } else {
        ValueEventReceiver<float>::Send(requester, BSTValueEvent<float>(), 0);
    }
    return 0;
}
}   // namespace f4m_140aafab0

// @f4 0x140aafb40
// BSTValueEventSource<CurrentRadsPercentOfLethal>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140aafb50 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// (This handler belongs to BSTValueEventSource<CurrentRadsPercentOfLethal>, whose value is one float; it is written on float itself
// because the RTTI event type is declared elsewhere in this unit with a word-sized stand-in.)

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: reasoned name. BSTValueEventSource<Event> seen as its fields when the value is followed directly by its
// flag and the lock (four-byte aligned values).
template <class Event>
struct PackedValueSourceFields {
    void* vtable;      // 00
    Event value;       // 08
    bool present;      // after the value
    BSSpinLock lock;   // next four-byte boundary
};

// src: RTTI (slot 1 of BSTValueEventSource<CurrentRadsPercentOfLethal>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent_2(PackedValueSourceFields<float>* source, const BSTValueRequestEvent<float>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<float>* requester = static_cast<ValueEventReceiver<float>*>(request->requester);
    if (source->present) {
        ValueEventReceiver<float>::Send(requester, BSTValueEvent<float>(source->value), 0);
    } else {
        ValueEventReceiver<float>::Send(requester, BSTValueEvent<float>(), 0);
    }
    return 0;
}
}   // namespace f4m_140aafb50

// @f4 0x140aafbe0
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aafbf0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct CurrentRadiationSourceCount;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_4(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<CurrentRadiationSourceCount >* g_145a66008;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<CurrentRadiationSourceCount >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_4(this);
    if (g_145a66008) {
        g_145a66008->~EventSource();
        g_145a66008 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aafbf0

// @f4 0x140aafc20
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aafc30 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
struct CurrentRadiationSourceCount;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_4(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount > >* g_145a66000;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_4(this);
    if (g_145a66000) {
        g_145a66000->~EventSource();
        g_145a66000 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aafc30

// @f4 0x140aafce0
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::QHasValue   bstvalueevent.h:385
namespace f4m_140aafcf0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0xc guarded by the lock at +0x10.
struct LockedFlagFcL10 {
    char unk00[0xc];
    bool flag;            // c
    char pad[0x3];
    BSSpinLock lock;      // 10
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue(LockedFlagFcL10* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140aafcf0

// @f4 0x140aafe00
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >::Reallocate   bstarray.h:844
namespace f4m_140aafe10 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x68-byte elements.
void BSTArrayAllocatorFunctor_Reallocate(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, first, second, third, fourth, fifth, 0x68);
}
}   // namespace f4m_140aafe10

// @f4 0x140aafe30
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> >::Reallocate   bstarray.h:844
namespace f4m_140aafe40 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x80-byte elements.
void BSTArrayAllocatorFunctor_Reallocate_2(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, first, second, third, fourth, fifth, 0x80);
}
}   // namespace f4m_140aafe40

// @f4 0x140aafe60
// BSTSmallArrayHeapAllocator<104>::Reallocate   bstsmallarray.inl:50
namespace f4m_140aafe70 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x68-byte elements.
void BSTSmallArrayHeapAllocator_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, first, second, third, fourth, fifth, 0x68);
}
}   // namespace f4m_140aafe70

// @f4 0x140aafe90
// BSTSmallArrayHeapAllocator<128>::Reallocate   bstsmallarray.inl:50
namespace f4m_140aafea0 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x80-byte elements.
void BSTSmallArrayHeapAllocator_Reallocate_2(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, first, second, third, fourth, fifth, 0x80);
}
}   // namespace f4m_140aafea0

// @f4 0x140aafec0
// BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::RegisterSink   bstevent.h:131
namespace f4m_140aafed0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140aafed0

// @f4 0x140ab0070
// BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::RegisterSink   bstevent.h:131
namespace f4m_140ab0080 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140ab0080

// @f4 0x140ab0220
// BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::RegisterSink   bstevent.h:131
namespace f4m_140ab0230 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_3(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140ab0230

// @f4 0x140ab03d0
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::Remove   bstarray.inl:1040
namespace f4m_140ab03e0 {
struct Ref_140ab03e0 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct Arr_140ab03e0 {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        Ref_140ab03e0** ptr;
        Ref_140ab03e0* inlineBuf[16];
    } data;
    BSTArrayBase base;

    Ref_140ab03e0** GetData() {
        return (capacityAndFlags >> 31) ? data.inlineBuf : data.ptr;
    }
};

// src: PC_PDB_2019 0x140ab03e0
void BSTArray_Remove(Arr_140ab03e0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        if (arr->GetData()) {
            Ref_140ab03e0** it = arr->GetData();
            if (size) {
                size_t i = size;
                do {
                    Ref_140ab03e0* p = *it;
                    if (p && _InterlockedDecrement(&p->refCount) == 0) {
                        p->Destroy(1);
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Ref_140ab03e0** it = arr->GetData() + index;
    if (count) {
        size_t i = count;
        do {
            Ref_140ab03e0* p = *it;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->GetData(), index, index + count, moveCount, sizeof(Ref_140ab03e0*));
    arr->base.size -= count;
}
}   // namespace f4m_140ab03e0

// @f4 0x140ab0500
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::RemoveAt   bstarray.inl:1076
namespace f4m_140ab0510 {
struct Listener;
struct ListenerIterator
{
    Listener** entry;

    ListenerIterator(Listener** value) : entry(value) {}
    ListenerIterator(const ListenerIterator& other) : entry(other.entry) {}
};

struct ListenerArray
{
    uint32_t capacityAndFlags;
    union
    {
        Listener** allocated;
        Listener* inlineEntries[16];
    } storage;
    uint32_t count;

    Listener** Entries()
    {
        return (capacityAndFlags & 0x80000000) ? storage.inlineEntries : storage.allocated;
    }

    uint32_t IndexOf(ListenerIterator position)
    {
        return static_cast<uint32_t>(position.entry - Entries());
    }

    ListenerIterator BSTArray_RemoveAt(const ListenerIterator& position);
};

void BSTArray_Remove(ListenerArray* array, uint32_t index, uint32_t count);

ListenerIterator ListenerArray::BSTArray_RemoveAt(const ListenerIterator& position)
{
    uint32_t index = IndexOf(position);
    BSTArray_Remove(this, index, 1);
    if (!count)
        return ListenerIterator(0);
    return ListenerIterator(Entries() + index);
}
}   // namespace f4m_140ab0510

// @f4 0x140ab0590
// BSTArray<BSTEventSink<CurrentRadiationSourceCount> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ab05a0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ab05a0

// @f4 0x140ab05f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ab0600 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ab0600

// @f4 0x140ab0650
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::RemoveFast   bstarray.inl:1121
namespace f4m_140ab0660 {
// Removes the element an iterator points at from a small array without keeping the order, and answers the iterator to
// the same place (an empty iterator when the array became empty). The removal itself is the index overload.
// Names from the PDB (src: PDB 1.10.155): BSTArray::RemoveFast and GetIndex, BSTArrayIterator and its base with pCurrent,
// BSTSmallArrayHeapAllocator with its core fields and QBuffer, PlayerRadiationDamageData. The array, iterator and
// allocator are private stand-ins over include/ BSTArray.h until the BSTArray template arrives.

// src: PDB 1.10.155 (size)
struct PlayerRadiationDamageData
{
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (the iterator types declare their own copy constructors)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}

    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
};

// src: PDB 1.10.155 (members and QBuffer)
struct BSTSmallArrayHeapAllocatorCore
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void*         pExternal;
    };
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return Core.uiUsingInternalBuffer ? Core.InternalA : Core.pExternal; }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char                  BufferSpaceExtension[BufferSize + 8];
    };
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
    uint32_t GetIndex(BSTArrayIterator<T> where) { return static_cast<uint32_t>(where.pCurrent - QBuffer()); }

    void BSTArray_RemoveFast(uint32_t index, uint32_t count);   // RemoveFast (src: PDB 1.10.155)
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> where);
};

template <>
BSTArrayIterator<PlayerRadiationDamageData>
BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::RemoveFast(
    BSTArrayIterator<PlayerRadiationDamageData> where)
{
    uint32_t index = GetIndex(where);
    BSTArray_RemoveFast(index, 1);
    if (size == 0)
        return BSTArrayIterator<PlayerRadiationDamageData>(0);
    return BSTArrayIterator<PlayerRadiationDamageData>(QBuffer() + index);
}
}   // namespace f4m_140ab0660

// @f4 0x140ab06e0
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::RemoveFast   bstarray.inl:1146
namespace f4m_140ab06f0 {
struct RefObj_140ab06f0 {
    virtual ~RefObj_140ab06f0();
    volatile long refCount;
};

struct SmallArr_140ab06f0 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        RefObj_140ab06f0** heap;
        RefObj_140ab06f0* local[16];
    };
    BSTArrayBase base;
};

void BSTArray_RemoveFast(SmallArr_140ab06f0* arr, uint32_t index, uint32_t count) {
    uint32_t rem = arr->base.size - index - count;
    uint32_t moveCount = count;
    if (rem < count) {
        moveCount = rem;
    }
    RefObj_140ab06f0** d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
    RefObj_140ab06f0** it = d + index;
    if (count) {
        size_t i = count;
        do {
            RefObj_140ab06f0* p = *it;
            if (p) {
                if (_InterlockedDecrement(&p->refCount) == 0) {
                    delete p;
                }
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t src = arr->base.size - moveCount;
    RefObj_140ab06f0** d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
    arr->base.MoveItems(d2, index, src, moveCount, sizeof(RefObj_140ab06f0*));
    arr->base.size -= count;
}
}   // namespace f4m_140ab06f0

// @f4 0x140ab07b0
// BSStringT<char,22,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140ab07c0 {
void BSStringT_VSPrintF(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140ab1220.
void BSStringT_SPrintF(void* target, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    BSStringT_VSPrintF(target, format, arguments);
}
}   // namespace f4m_140ab07c0

// @f4 0x140ab07e0
// BSStringT<char,22,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140ab07f0 {
struct _140ab07f0_StaticString {
    char buf[0x16];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140ab07f0(const char* src, size_t maxLen);
};


bool _140ab07f0_StaticString::Set_140ab07f0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x16;
        if (maxLen > 0x16) {
            maxLen = 0x16;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140ab07f0

// @f4 0x140ab0920
// BSTValueEventSource<CurrentRadiationSourceCount>::SetValue   bstvalueevent.h:367
namespace f4m_140ab0930 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct LockedWordSource_10_c {
    char unk000[0x8];
    uint32_t value;  // 8
    bool present;  // C
    char unk00D[0x3];
    BSSpinLock lock;  // 10
};

void BSTValueEventSource_BroadcastEvent(LockedWordSource_10_c* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void BSTValueEventSource_SetValue(LockedWordSource_10_c* source, const uint32_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140ab0930

// @f4 0x140ab09a0
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::SetValue   bstvalueevent.h:367
namespace f4m_140ab09b0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct LockedWordSource_10_c {
    char unk000[0x8];
    uint32_t value;  // 8
    bool present;  // C
    char unk00D[0x3];
    BSSpinLock lock;  // 10
};

void BSTValueEventSource_BroadcastEvent_2(LockedWordSource_10_c* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void BSTValueEventSource_SetValue_2(LockedWordSource_10_c* source, const uint32_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    BSTValueEventSource_BroadcastEvent_2(source);
}
}   // namespace f4m_140ab09b0

// @f4 0x140ab0a20
// BSTValueEventSource<CurrentRadsPercentOfLethal>::SetValue   bstvalueevent.h:367
namespace f4m_140ab0a30 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct LockedWordSource_10_c {
    char unk000[0x8];
    uint32_t value;  // 8
    bool present;  // C
    char unk00D[0x3];
    BSSpinLock lock;  // 10
};

void BSTValueEventSource_BroadcastEvent_3(LockedWordSource_10_c* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void BSTValueEventSource_SetValue_3(LockedWordSource_10_c* source, const uint32_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    BSTValueEventSource_BroadcastEvent_3(source);
}
}   // namespace f4m_140ab0a30

// @f4 0x140ab0d30
// BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::UnregisterSink   bstevent.h:166
namespace f4m_140ab0d40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_3(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_3(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140ab0d40

// @f4 0x140ab0ed0
// BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::UnregisterSink   bstevent.h:166
namespace f4m_140ab0ee0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_4(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_4(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140ab0ee0

// @f4 0x140ab1070
// BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >::UnregisterSink   bstevent.h:166
namespace f4m_140ab1080 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_5(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_5(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140ab1080

// @f4 0x140ab1210
// BSStringT<char,22,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_140ab1220 {
struct FixedString_140ab1220 {
    uint64_t b000;
    uint64_t b008;
    uint32_t b010;
    uint8_t b014;
    uint8_t b015;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_140ab1220::BSStringT_VSPrintF(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 22;
        if (needed > 22) {
            needed = 22;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_140ab1220

// @f4 0x142a81080
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a81090 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a81090

// @f4 0x142a810a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a810b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a810b0

// @f4 0x142a810c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a810d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a810d0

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

// @f4 0x142bcad30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcad40 {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142bcad40
