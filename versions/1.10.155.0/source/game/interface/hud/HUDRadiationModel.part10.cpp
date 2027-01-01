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
