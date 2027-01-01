#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x140aaa280
// HUDRadiationModel::~HUDRadiationModel   hudradiationmodel.cpp:169
namespace f4m_140aaa290 {
// src: PC_PDB_2019 0x140aaa290 (Game/Interface/HUD/HUDRadiationModel.cpp)
// HUDRadiationModel::~HUDRadiationModel: unregisters from the end-load-game and active-effect events, then destroys the
// damage arrays, the value event sources and the sound threshold array.

// BSTArrayBase::~BSTArrayBase (not declared in BSTArray.h yet)
void BSTArrayBase_dtor(BSTArrayBase* apArray);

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
    ~BSTArray()
    {
        if (this->GetBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (8-byte damage record)
struct PlayerRadiationDamageData
{
    float fAmount;     // 00
    float fTime;       // 04
};

template <>
BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::~BSTArray();

// src: PC_PDB_2019 (BSTEventSink<T>)
template <class T>
class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& aEvent, BSTEventSource<T>* apSource) = 0;
};

// src: PC_PDB_2019 (BSTEventSource<T>, reduced)
template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

struct EndLoadGameEvent;

// src: PC_PDB_2019 (BSTGlobalEvent::EventSource<T>: the global event's source after its vtable and lock)
class EndLoadGameEventSource
{
public:
    void* pVtable;                               // 00
    char unk08[0x10 - 0x08];
    BSTEventSource<EndLoadGameEvent> kSource;    // 10
};

// BSTGlobalEvent::EventSource<EndLoadGameEvent>::pInstance
extern EndLoadGameEventSource* DAT_145a60490;

// src: PC_PDB_2019
struct PlayerActiveEffectChanged
{
    struct Event;
};

// PlayerActiveEffectChanged::UnregisterSink (not bound yet)
void PlayerActiveEffectChanged_UnregisterSink(BSTEventSink<PlayerActiveEffectChanged::Event>* apSink);

// src: PC_PDB_2019 (BSTValueEventSource<T>)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    char unk08[0x18 - 0x08];
};

struct CurrentRadsDisplayMagnitude;
struct CurrentRadsPercentOfLethal;
struct CurrentRadiationSourceCount;

// src: PC_PDB_2019 (BSStaticStringT<N>)
template <int N>
class BSStaticStringT
{
public:
    ~BSStaticStringT()
    {
        if (pString)
            pString = 0;
    }

    char cBuffer[0x18];       // 00
    const char* pString;      // 18
    unsigned int uiLength;    // 20
};

// src: PC_PDB_2019 (CountdownTimer)
struct CountdownTimer
{
    float fStart;       // 00
    float fRemaining;   // 04
    char unk08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSSoundHandle)
struct BSSoundHandle
{
    unsigned int uiID;       // 00
    bool bAssumeSuccess;     // 04
    unsigned char eState;    // 05
};

// src: PC_PDB_2019
class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>
{
public:
    virtual ~HUDRadiationModel();
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& aEvent,
                                              BSTEventSource<PlayerActiveEffectChanged::Event>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const EndLoadGameEvent& aEvent, BSTEventSource<EndLoadGameEvent>* apSource);

    BSStaticStringT<22> CurrentRadiationSoundString;                                     // 010
    BSTSmallArray<float, 26> RadSoundTierThresholds;                                     // 038
    BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;                 // 0b0
    BSTValueEventSource<CurrentRadsPercentOfLethal> CurrentPlayerRadsPercent;            // 0c8
    BSTValueEventSource<CurrentRadiationSourceCount> EnvironmentalRadiationSourceCount;  // 0e0
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;                   // 0f8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;                       // 188
    CountdownTimer RadsSoundTimer;                                                       // 218
    CountdownTimer RadWarningDisplayTimer;                                               // 230
    CountdownTimer IngestionRadiationTimer;                                              // 248
    BSSoundHandle RadsSoundHndl;                                                         // 260
    unsigned int CurrSoundTier;                                                          // 268
    BSSpinLock RadiationDamageArrayLock;                                                 // 26c
};

HUDRadiationModel::~HUDRadiationModel()
{
    if (DAT_145a60490)
        DAT_145a60490->kSource.UnregisterSink(this);
    PlayerActiveEffectChanged_UnregisterSink(this);
}
}   // namespace f4m_140aaa290

// @f4 0x140aaa950
// HUDRadiationModel::AddActiveEffect   hudradiationmodel.cpp:387
namespace f4m_140aaa960 {
class ActorValueInfo;
class ActorValue {
public:
    void* precedingValues[0x300 / sizeof(void*)];
    ActorValueInfo* ingestionResistance;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class EffectSetting {
public:
    const ActorValueInfo* GetResistanceVariable() const;

    bool UsesResistanceVariable(const ActorValueInfo* resistance) const {
        return resistance == GetResistanceVariable();
    }
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
};

struct PlayerRadiationDamageData {
    ActiveEffect* effect;

    bool IsIngestionEffect() const {
        bool isIngestion = false;
        if (effect) {
            const EffectSetting* setting = effect->QEffectSetting();
            isIngestion = setting->UsesResistanceVariable(
                BSTSingletonImplicit<ActorValue>::QInstance().ingestionResistance);
        }
        return isIngestion;
    }

    bool operator==(const PlayerRadiationDamageData& other) const { return effect == other.effect; }
};

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
protected:
    enum { kInlineStorage = 0x80000000u };
    uint32_t capacityAndFlags;
    union {
        unsigned char inlineStorage[InlineBytes];
        void* heapStorage;
    };

    const void* GetData() const {
        return capacityAndFlags & kInlineStorage ? static_cast<const void*>(inlineStorage) : heapStorage;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T&);
    void Clear(bool);

    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->GetData())[index]; }
};

template <class T, class Allocator>
uint32_t FindEffect(const BSTArray<T, Allocator>& effects, const T& effect)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < effects.size && found == uint32_t(-1); ++index) {
        if (effects[index] == effect) {
            found = index;
        }
    }
    return found;
}

extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;
extern uint64_t DAT_145b5b6d8;

struct RadiationDisplayTimer {
    uint64_t start;
    uint64_t expiry;
    bool active;

    void Start(uint32_t duration) {
        start = DAT_145b5b6d8;
        expiry = DAT_145b5b6d8 + duration;
        active = true;
    }
};

class HUDRadiationModel {
    void AddActiveEffect(const PlayerRadiationDamageData&);

    void* modelStorage[0xf8 / sizeof(void*)];
    BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> > activeEffects;
    BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> > ingestionEffects;
    RadiationDisplayTimer otherTimers[2];
    RadiationDisplayTimer ingestionTimer;
    uint32_t soundState;
    uint32_t displayState;
    uint32_t pendingState;
    BSSpinLock effectsLock;
};

// src: PC_PDB_2019 0x140aaa960
void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData& data)
{
    BSAutoLock<BSSpinLock> lock(effectsLock);
    if (data.IsIngestionEffect()) {
        if (!bAccumulateInstantDamage.uValue.b) {
            ingestionEffects.Clear(true);
        }
        ingestionEffects.Add(data);
        ingestionTimer.Start(uInstantRadiationDisplayDurationMS.uValue.u);
        return;
    }
    if (FindEffect(activeEffects, data) == uint32_t(-1)) {
        activeEffects.Add(data);
    }
}
}   // namespace f4m_140aaa960

// @f4 0x140aaaf80
// HUDRadiationModel::CalculateIngestionDamage   hudradiationmodel.cpp:243
namespace f4m_140aaaf90 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class PlayerRadiationDamageData
{
public:
    float GetDamageAmount() const;

    float fAmount;
    uint32_t uiStartTime;
};

class RadiationDamageArray : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const PlayerRadiationDamageData* apEntry) : pEntry(apEntry) {}
        const PlayerRadiationDamageData& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        const PlayerRadiationDamageData* pEntry;
    };

    const PlayerRadiationDamageData* GetData() const
    {
        return static_cast<const PlayerRadiationDamageData*>((capacity & 0x80000000) ? static_cast<const void*>(local) : heap);
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }
};

class HUDRadiationModel
{
public:
    uint8_t unk000[0x188];
    RadiationDamageArray IngestionDamageA;
    uint8_t unk218[0x54];
    BSSpinLock RadiationDamageArrayLock;

private:
    float CalculateIngestionDamage();
};

// src: PC_PDB_2019 0x140aaaf90
float HUDRadiationModel::CalculateIngestionDamage()
{
    BSAutoLock<BSSpinLock> locker(RadiationDamageArrayLock);
    float total = 0.0f;
    RadiationDamageArray::const_iterator it = IngestionDamageA.begin();
    const RadiationDamageArray::const_iterator& current = it;
    RadiationDamageArray::const_iterator last = IngestionDamageA.end();
    for (; current != last; ++it)
    {
        total += (*current).GetDamageAmount();
    }
    return total;
}
}   // namespace f4m_140aaaf90

// @f4 0x140aab070
// HUDRadiationModel::CalculateEnvironmentalDamage   hudradiationmodel.cpp:258
namespace f4m_140aab080 {
class Actor;
class PlayerCharacter;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

extern PlayerCharacter* pPlayer;
extern const float DAT_143776640;

class ActiveEffect
{
public:
    char pad00[0x84];
    unsigned int uiFlags;
};

struct PlayerRadiationDamageData
{
    float GetDamageAmount() const;

    ActiveEffect* pEffect;
};

template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndLocal;
    void* pBuffer;
    char LocalBuffer[SIZE - sizeof(void*)];

    void* GetBuffer() throw() { return (uiCapacityAndLocal & 0x80000000) ? &pBuffer : pBuffer; }
};

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() throw() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    explicit BSTArrayIterator(T* apCurrent) throw() : pCurrent(apCurrent) {}
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex) throw()
    {
        if (!arArray.size)
            pCurrent = 0;
        else
            pCurrent = arArray.GetData() + auiIndex;
    }

    T& operator*() const throw() { return *pCurrent; }
    T* operator->() const throw() { return pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    __forceinline T* GetData() throw() { return static_cast<T*>(this->GetBuffer()); }
    __forceinline iterator begin() throw()
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = GetData();
        return iterator(pFirst);
    }
    __forceinline iterator end() throw()
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = GetData() + size;
        return iterator(pLast);
    }

    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany);

    __forceinline iterator RemoveFast(iterator aWhere) throw()
    {
        uint32_t uiIndex = (uint32_t)(aWhere.pCurrent - GetData());
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
    void RemoveAt(uint32_t aiIndex, uint32_t aiHowMany);
    __forceinline iterator RemoveAt(iterator aWhere) throw()
    {
        uint32_t uiIndex = (uint32_t)(aWhere.pCurrent - GetData());
        RemoveAt(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    template <class F>
    __forceinline void ConditionalRemove(const F& aFunctor, bool abRemoveFast) throw()
    {
        iterator curr = begin();
        while (true && curr != end())
        {
            if (aFunctor(*curr))
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

class HUDRadiationModel
{
public:
    float CalculateEnvironmentalDamage();

    char pad00[0xf8];
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;
    char pad218[0x54];
    BSSpinLock RadiationDamageArrayLock;
};

// stands in for the lambda that sums the active damage and asks for the rest to be removed
struct SumEnvironmentalDamage
{
    explicit SumEnvironmentalDamage(float& arTotal) throw() : rTotal(arTotal) {}

    bool operator()(const PlayerRadiationDamageData& arData) const throw()
    {
        float fDamage = arData.GetDamageAmount();
        if (((unsigned char)~(arData.pEffect->uiFlags >> 15) & 1) && fDamage > 0.0f)
        {
            rTotal += fDamage;
            return false;
        }
        return true;
    }

    float& rTotal;
};

// src: PC_PDB_2019 0x140aab080
float HUDRadiationModel::CalculateEnvironmentalDamage()
{
    BSAutoLock<BSSpinLock> locker(RadiationDamageArrayLock);
    float environmentalDamage = 0.0f;
    EnvironmentalDamageA.ConditionalRemove(SumEnvironmentalDamage(environmentalDamage), true);
    if (PowerArmor::QActorInPowerArmor(*(Actor*)pPlayer))
        environmentalDamage *= DAT_143776640;
    return environmentalDamage;
}
}   // namespace f4m_140aab080

// @f4 0x140aabff0
// BSTArray<PlayerRadiationDamageData,BSTSmallArrayHeapAllocator<128> >::ConditionalRemove<<lambda_dccd904088c8ebc7c1a4bf7f55f5db88> >   bstarray.h:648
namespace f4m_140aac000 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it.  src: PC_PDB_2019 (size N + 8)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return uiLocal ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        RemoveFast(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

// The effect a radiation entry comes from (class name and layout reasoned: only its flags word is read here).
class ActiveEffect
{
public:
    bool IsActive() const { return !((uiFlags >> 15) & 1); }

    char cPad00[0x84];
    unsigned int uiFlags;   // 0x84
};

// src: PC_PDB_2019 (PlayerRadiationDamageData, 8 bytes; field name reasoned)
struct PlayerRadiationDamageData
{
    float GetDamageAmount() const;

    ActiveEffect* pEffect;
};

// The lambda HUDRadiationModel.cpp hands to ConditionalRemove (the map names its type
// lambda_dccd904088c8ebc7c1a4bf7f55f5db88): adds up the damage of the active entries and drops the rest.
struct lambda_dccd904088c8ebc7c1a4bf7f55f5db88
{
    BSContainer::ForEachResult operator()(PlayerRadiationDamageData& arData, bool& arbShouldDelete) const
    {
        const float fDamage = arData.GetDamageAmount();
        if (arData.pEffect->IsActive() && fDamage > 0.0f)
            rfTotalDamage += fDamage;
        else
            arbShouldDelete = true;
        return BSContainer::kContinue;
    }

    float& rfTotalDamage;
};

// src: PC_PDB_2019 0x140aac000
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::ConditionalRemove<lambda_dccd904088c8ebc7c1a4bf7f55f5db88>(
    lambda_dccd904088c8ebc7c1a4bf7f55f5db88& aFunctor, bool abRemoveFast);
}   // namespace f4m_140aac000

// @f4 0x140aad370
// BSTValueEventSource<CurrentRadsPercentOfLethal>::BSTValueEventSource<CurrentRadsPercentOfLethal>   bstvalueevent.h:323
namespace f4m_140aad380 {
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

template <class E>
class BSTValueRequestEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& a_event, void* a_source) = 0;
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* a_sink);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

struct CurrentRadsPercentOfLethal;

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >* DAT_145a65610;
extern uint8_t DAT_145a65620[];
extern uint8_t* DAT_1458cec18;

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<float> OptionalValue;   // +0x08
    BSSpinLock DataLock;                // +0x10
};

// src: PC_PDB_2019 0x140aad380
// Starts with no value, registers itself for value requests with the global event source, then broadcasts.
template <>
BSTValueEventSource<CurrentRadsPercentOfLethal>::BSTValueEventSource()
{
    DataLock.owningThread = 0;
    DataLock.lockCount = 0;
    DataLock;   // the game reads the new lock back once (its count is volatile)
    if (!DAT_145a65610) {
        DAT_145a65610 = new (DAT_145a65620) BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >(DAT_1458cec18 + 0x10);
    }
    DAT_145a65610->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace f4m_140aad380

// @f4 0x140aad3e0
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::EventSource<CurrentRadiationSourceCount>   bstglobalevent.h:112
namespace f4m_140aad3f0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadiationSourceCount;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>* DAT_145a66008;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<CurrentRadiationSourceCount> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CurrentRadiationSourceCount> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66008 = static_cast<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140aad3f0

// @f4 0x140aad490
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >   bstglobalevent.h:112
namespace f4m_140aad4a0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadiationSourceCount;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >* DAT_145a66000;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66000 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140aad4a0

// @f4 0x140aae910
// BSTValueEventSource<CurrentRadiationSourceCount>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140aae920 {
// BSTValueEventSource_BroadcastEvent: under the object's spin lock, sends an event to the event source (created on first use): the value
// and true when the object's flag is set, otherwise just false. The object, the event and the event source are
// private stand-ins in own words; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Event
{
    Event() : active(false) {}
    Event(uint32_t value, bool active) : value(value), active(active) {}

    uint32_t value;
    bool active;
};

struct EventDispatcher
{
    void BSTEventSource_Notify(const Event* event);   // sends the event
};

struct EventSource
{
    uint8_t unknown000[0x10];
    EventDispatcher dispatcher;
};

struct Owner;

struct OwnerHolder
{
    uint8_t unknown000[0x10];
    Owner* owner;
};

extern OwnerHolder* DAT_1458cec18;
extern uint8_t DAT_145a66080[];          // the event source's storage
extern EventSource* DAT_145a66008;       // the event source, once created
EventSource* BSTGlobalEvent_EventSource_ctor(void* storage, Owner** owner);

static inline EventSource* GetEventSource()
{
    if (!DAT_145a66008)
        DAT_145a66008 = BSTGlobalEvent_EventSource_ctor(DAT_145a66080, &DAT_1458cec18->owner);
    return DAT_145a66008;
}

struct Notifier
{
    void BSTValueEventSource_BroadcastEvent();

    uint8_t unknown000[0x8];
    uint32_t value;
    bool enabled;
    BSSpinLock lock;
};

void Notifier::BSTValueEventSource_BroadcastEvent()
{
    AutoLock guard(lock);
    if (enabled)
    {
        Event event(value, true);
        GetEventSource()->dispatcher.BSTEventSource_Notify(&event);
    }
    else
    {
        Event event;
        GetEventSource()->dispatcher.BSTEventSource_Notify(&event);
    }
}
}   // namespace f4m_140aae920

// @f4 0x140aae9e0
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140aae9f0 {
struct CurrentRadsDisplayMagnitude {
    CurrentRadsDisplayMagnitude() : hasValue(false) {}
    explicit CurrentRadsDisplayMagnitude(const float& a_magnitude) : magnitude(a_magnitude), hasValue(true) {}

    float magnitude;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>* DAT_145a65ed8;
extern uint8_t DAT_145a65f50[];
extern uint8_t* DAT_1458cec18;

inline BSTEventSource<CurrentRadsDisplayMagnitude>* GetEventSource_140aae9f0()
{
    if (!DAT_145a65ed8) {
        DAT_145a65ed8 = new (DAT_145a65f50) BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>(DAT_1458cec18 + 0x10);
    }
    return &DAT_145a65ed8->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    float value;                 // +0x08
    bool hasValue;               // +0x0c
    uint8_t pad0d[3];
    BSSpinLock lock;             // +0x10
};

// src: PC_PDB_2019 0x140aae9f0
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<CurrentRadsDisplayMagnitude>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource_140aae9f0()->Notify(CurrentRadsDisplayMagnitude(value));
    } else {
        GetEventSource_140aae9f0()->Notify(CurrentRadsDisplayMagnitude());
    }
}
}   // namespace f4m_140aae9f0

// @f4 0x140aafa00
// BSTValueEventSource<CurrentRadiationSourceCount>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140aafa10 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class CurrentRadiationSourceCount;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<CurrentRadiationSourceCount> {
    typedef uint32_t Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<CurrentRadiationSourceCount>::ProcessEvent(const BSTValueRequestEvent<CurrentRadiationSourceCount>& event, BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<CurrentRadiationSourceCount> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<CurrentRadiationSourceCount>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<CurrentRadiationSourceCount>(), 0);
    }
    return kContinue;
}
}   // namespace f4m_140aafa10

// @f4 0x140ab0af0
// BSTValueEventSource<CurrentRadiationSourceCount>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140ab0b00 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class CurrentRadiationSourceCount;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<CurrentRadiationSourceCount> {
    typedef uint32_t Type;
};

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<CurrentRadiationSourceCount>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<CurrentRadiationSourceCount>::SetValueIfDifferent(const ValueType& value)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == value);
    if (changed) {
        optionalValue = value;
        BSTValueEventSource_BroadcastEvent();
    }
    return changed;
}
}   // namespace f4m_140ab0b00

// @f4 0x142a810d0
// `dynamic initializer for 'bAccumulateInstantDamage''   hudradiationmodel.cpp:34
namespace f4m_142a810e0 {
// src: PC_PDB_2019 0x142a810e0: bAccumulateInstantDamage. One definition, two functions: its dynamic initializer 0x142a810e0 and its atexit
// destructor 0x142bcae00.
SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
}   // namespace f4m_142a810e0

// @f4 0x142a81220
// `dynamic initializer for 'uInstantRadiationDisplayDurationMS''   hudradiationmodel.cpp:35
namespace f4m_142a81230 {
// src: PC_PDB_2019 0x142a81230: uInstantRadiationDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a81230 and its atexit
// destructor 0x142bcae80.
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);
}   // namespace f4m_142a81230

// @f4 0x142a81280
// `dynamic initializer for 'uRadRadiationSoundFadeMS''   hudradiationmodel.cpp:36
namespace f4m_142a81290 {
// src: PC_PDB_2019 0x142a81290: uRadRadiationSoundFadeMS. One definition, two functions: its dynamic initializer 0x142a81290 and its atexit
// destructor 0x142bcaec0.
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
}   // namespace f4m_142a81290

// @f4 0x142a812e0
// `dynamic initializer for 'uRadWarningDisplayTimeMS''   hudradiationmodel.cpp:37
namespace f4m_142a812f0 {
// src: PC_PDB_2019 0x142a812f0: uRadWarningDisplayTimeMS. One definition, two functions: its dynamic initializer 0x142a812f0 and its atexit
// destructor 0x142bcaf00.
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);
}   // namespace f4m_142a812f0

// @f4 0x142a81340
// `dynamic initializer for 'uRadiationSoundDurationMS''   hudradiationmodel.cpp:38
namespace f4m_142a81350 {
// src: PC_PDB_2019 0x142a81350: uRadiationSoundDurationMS. One definition, two functions: its dynamic initializer 0x142a81350 and its atexit
// destructor 0x142bcaf40.
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
}   // namespace f4m_142a81350

// @f4 0x142bcadf0
// `dynamic atexit destructor for 'bAccumulateInstantDamage''
namespace f4m_142bcae00 {
// src: PC_PDB_2019 0x142a810e0: bAccumulateInstantDamage. One definition, two functions: its dynamic initializer 0x142a810e0 and its atexit
// destructor 0x142bcae00.
SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
}   // namespace f4m_142bcae00

// @f4 0x142bcae30
// `dynamic atexit destructor for 'fPowerArmorEnvironmentalRadsMultiplier''
namespace f4m_142bcae40 {
// src: PC_PDB_2019 0x142a81180: fPowerArmorEnvironmentalRadsMultiplier. One definition, two functions: its dynamic initializer 0x142a81180 and its atexit
// destructor 0x142bcae40.
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);
}   // namespace f4m_142bcae40

// @f4 0x142bcae70
// `dynamic atexit destructor for 'uInstantRadiationDisplayDurationMS''
namespace f4m_142bcae80 {
// src: PC_PDB_2019 0x142a81230: uInstantRadiationDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a81230 and its atexit
// destructor 0x142bcae80.
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);
}   // namespace f4m_142bcae80

// @f4 0x142bcaeb0
// `dynamic atexit destructor for 'uRadRadiationSoundFadeMS''
namespace f4m_142bcaec0 {
// src: PC_PDB_2019 0x142a81290: uRadRadiationSoundFadeMS. One definition, two functions: its dynamic initializer 0x142a81290 and its atexit
// destructor 0x142bcaec0.
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
}   // namespace f4m_142bcaec0

// @f4 0x142bcaef0
// `dynamic atexit destructor for 'uRadWarningDisplayTimeMS''
namespace f4m_142bcaf00 {
// src: PC_PDB_2019 0x142a812f0: uRadWarningDisplayTimeMS. One definition, two functions: its dynamic initializer 0x142a812f0 and its atexit
// destructor 0x142bcaf00.
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);
}   // namespace f4m_142bcaf00

// @f4 0x142bcaf30
// `dynamic atexit destructor for 'uRadiationSoundDurationMS''
namespace f4m_142bcaf40 {
// src: PC_PDB_2019 0x142a81350: uRadiationSoundDurationMS. One definition, two functions: its dynamic initializer 0x142a81350 and its atexit
// destructor 0x142bcaf40.
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
}   // namespace f4m_142bcaf40
