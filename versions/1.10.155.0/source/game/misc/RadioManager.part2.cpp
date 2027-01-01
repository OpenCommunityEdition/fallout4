#include "f4_common.h"
#include <math.h>
#include "BSPointerHandle.h"
#include <xmmintrin.h>
#include <cmath>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <new>

// @f4 0x140cc0ec0
// RadioManager::LoadGame   radiomanager.cpp:1940
namespace f4m_140cc0ed0 {
// One slot of the float set: the key and the next slot of its chain (null while the slot is free).
struct FloatSetEntry {
    float key;
    uint32_t pad04;
    FloatSetEntry* next;

    void Set(float newKey, FloatSetEntry* newNext)
    {
        key = newKey;
        next = newNext;
    }
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t data, uint32_t seed);

// A scatter-table set of floats.
struct FloatSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    FloatSetEntry* sentinel;
    uint64_t unk18;
    FloatSetEntry* entries;

    void BSTScatterTableBase_Rehash();

    // CRC32 of a key's bits.
    static uint32_t Hash(const float& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, reinterpret_cast<const uint32_t&>(key), 0);
        return hash;
    }

    // Adds value unless it is already present, growing the table when it has no free slot.
    void Insert(const float& value)
    {
        size_t hash = Hash(value);
        for (;;) {
            FloatSetEntry* table = entries;
            if (table) {
                uint32_t mask = capacity - 1;
                FloatSetEntry* bucket = &table[mask & hash];
                if (!bucket->next) {
                    bucket->Set(value, sentinel);
                    --freeCount;
                    return;
                }
                FloatSetEntry* end = sentinel;
                FloatSetEntry* entry = bucket;
                do {
                    if (value == entry->key) {
                        return;
                    }
                    entry = entry->next;
                } while (entry != end);
                FloatSetEntry* freeEntry = 0;
                if (freeCount) {
                    do {
                        lastFree = (lastFree - 1) & mask;
                        FloatSetEntry* candidate = &table[lastFree];
                        if (!candidate->next) {
                            freeEntry = candidate;
                        }
                    } while (!freeEntry);
                    --freeCount;
                    FloatSetEntry* home = &table[Hash(bucket->key) & (capacity - 1)];
                    if (bucket == home) {
                        FloatSetEntry* next = bucket->next;
                        float key = value;
                        freeEntry->next = next;
                        freeEntry->key = key;
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(FloatSetEntry), bucket, sizeof(FloatSetEntry));
                        home->next = freeEntry;
                        bucket->Set(value, sentinel);
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash();
        }
    }
};

extern FloatSet DAT_143789698;

struct LoadStream;

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(LoadStream* stream);
void BGSLoadGameBuffer_LoadDataEndian(LoadStream* stream, void* buffer, uint32_t size, uint32_t count);

// Reads a count and that many floats from the stream into the global float set.
void RadioManager_LoadGame(LoadStream* stream)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    for (uint32_t i = 0; i < count; ++i) {
        float value;
        BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
        DAT_143789698.Insert(value);
    }
}
}   // namespace f4m_140cc0ed0

// @f4 0x140cc1b10
// RadioManager::IsPlayerListening   radiomanager.cpp:2208
namespace f4m_140cc1b20 {
struct Tracker_140cc1b20
{
    char pad00[0x48];
    float value;                // 0x48
    char pad4C[0x10];
    bool active;                // 0x5C
};

extern char DAT_145a6d678;      // lock
extern Tracker_140cc1b20* DAT_145a6be30;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

// Under the lock: true when the active tracker holds a non-zero value within 0.01 of the given one.
bool RadioManager_IsPlayerListening(float value)
{
    bool result = false;
    BSReadWriteLock_LockForRead(&DAT_145a6d678);
    Tracker_140cc1b20* tracker = DAT_145a6be30;
    if (tracker && tracker->active && tracker->value != 0.0f)
        result = fabsf(tracker->value - value) <= 0.01f;
    BSReadWriteLock_UnlockRead(&DAT_145a6d678);
    return result;
}
}   // namespace f4m_140cc1b20

// @f4 0x140cc38b0
// `anonymous namespace'::ReceiverData::SetTunedFreq   radiomanager.cpp:1176
namespace f4m_140cc38c0 {
class TESObjectREFR;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace
{
    struct RangeInfo;
    struct TransmitterData;
    struct ReceiverData;
}

// A radio transmitter's reference, as the scatter tables key it
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RadioHandle;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key and Value)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int Count>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: uiSize, uiFree, uiLastFree, pTerminator)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType Entry;

protected:
    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0c
    Entry* pTerminator;       // 10
    void* unk18;              // 18
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: pTable, ForEachImpl)
template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename BSTScatterTableKernel<TTraits>::Entry Entry;

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const;

protected:
    Entry* pTable;  // 20
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, Count> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the table as a base, ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::TableType
{
public:
    typedef typename TTraits::TableType TableType;

    template <class TFunctor>
    void ForEach(const TFunctor& aFunctor) const
    {
        this->ForEachImpl(aFunctor);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BGSAudio
{
    // src: PC_PDB_2019 0x14082fa70
    float QDefaultSpeedOfSound();
}

namespace
{
    // src: PDB 1.10.155 (class BSSoundHandle: members)
    class BSSoundHandle
    {
    public:
        unsigned int iSoundID;  // 00
        bool bAssumeSuccess;    // 04
        unsigned char eState;   // 05
    };

    class BGSSoundOutput;

    // src: PDB 1.10.155 (struct ReceiverData: members and SetTunedFreq)
    struct ReceiverData
    {
        void SetTunedFreq(float afFreq);

        BSTHashMap<RadioHandle, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;                                                  // 30
        RadioHandle hRcvrRef;                                                   // 38
        const BGSSoundOutput* pOutputModel;                                     // 40
        float fTunedFreq;                                                       // 48
        float fCurrFreq;                                                        // 4c
        float fVolume;                                                          // 50
        float fLastTotalStatic;                                                 // 54
        float fFreqStatic;                                                      // 58
        bool bEnabled;                                                          // 5c
        bool NoStatic;                                                          // 5d
    };

    // src: PC_PDB_2019 0x140cc4b40
    void StopHandlesForReceiver(ReceiverData& arRcvrData, bool abStaticToo);

    // src: PC_PDB_2019 0x140cc4f00
    bool SyncToTransmitter(ReceiverData& arRcvrData, TransmitterData& arTransData);

    typedef BSTScatterTableTraits<RadioHandle, TransmitterData*, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<RadioHandle>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<RadioHandle, TransmitterData*,
                                                                                 BSTScatterTableDefaultKVStorage> >, 8>
        TransmitterTableTraits;
    typedef BSTHashMap<RadioHandle, TransmitterData*, BSTDefaultScatterTable> TransmitterMap;

    // src: PC_PDB_2019 0x140cca530
    // BSTScatterTableBase<TransmitterTableTraits>::ForEachImpl(const TFunctor&) const, the body of ForEach: the
    // functor's call operator cannot be named here, so the call goes to its address.
    extern "C" void BSTScatterTableBase_ForEachImpl(const BSTScatterTableBase<TransmitterTableTraits>& aTable, const void* aFunctor);

    // TransmitterMap: every radio transmitter, keyed by its reference's handle
    extern TransmitterMap DAT_1437895d0;

    // src: PDB 1.10.155
    inline float CalcFreqStaticPct(float afFreqDist, float afMaxFreqDist)
    {
        static const float kMinFreqDist = 0.0f;

        float fPct = 1.0f;
        if (afFreqDist < afMaxFreqDist && afMaxFreqDist > kMinFreqDist)
            fPct = afFreqDist / afMaxFreqDist;
        return fPct;
    }

    // src: PC_PDB_2019 0x140cc5540
    inline bool TrySyncPlayback(ReceiverData& arNewRcvr)
    {
        bool bsynced = false;
        auto fnSync = [&](RadioHandle aTransmitter, TransmitterData* apTransData) -> BSContainer::ForEachResult
        {
            if (SyncToTransmitter(arNewRcvr, *apTransData))
            {
                bsynced = true;
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        };
        BSTScatterTableBase_ForEachImpl(DAT_1437895d0, &fnSync);
        return bsynced;
    }

    // src: PC_PDB_2019 0x140cc38c0
    void ReceiverData::SetTunedFreq(float afFreq)
    {
        if (afFreq == fTunedFreq)
            return;
        StopHandlesForReceiver(*this, false);
        fTunedFreq = afFreq;
        if (afFreq == 0.0f)
        {
            fFreqStatic = 1.0f;
            return;
        }
        fFreqStatic = CalcFreqStaticPct(fabsf(fCurrFreq - afFreq), BGSAudio::QDefaultSpeedOfSound());
        TrySyncPlayback(*this);
    }
}
}   // namespace f4m_140cc38c0

// @f4 0x140cc3970
// `anonymous namespace'::ReceiverData::SetCurrFreq   radiomanager.cpp:1201
namespace f4m_140cc3980 {
extern float DAT_142c48d60;
extern unsigned char DAT_142c48f30[16];

struct ReceiverData
{
    uint8_t pad0[0x48];
    float prevFreq; // +0x48
    float currFreq; // +0x4c
    uint8_t pad50[0x8];
    float freqRatio; // +0x58
};

float BGSAudio_QRadioFuzzyRange();

void ReceiverData_SetCurrFreq(ReceiverData* self, float afFreq)
{
    self->currFreq = afFreq;
    if (self->prevFreq == 0.0f)
    {
        self->freqRatio = DAT_142c48d60;
        return;
    }
    float delta = fabsf(afFreq - self->prevFreq);
    float speed = BGSAudio_QRadioFuzzyRange();
    float ratio = DAT_142c48d60;
    if (delta < speed)
    {
        float zero = _mm_cvtss_f32(_mm_setzero_ps());
        if (speed > zero)
            ratio = delta / speed;
    }
    self->freqRatio = ratio;
}
}   // namespace f4m_140cc3980

// @f4 0x140cc3a60
// `anonymous namespace'::ReceiverData::ActivelyReceives   radiomanager.cpp:1567
namespace f4m_140cc3a70 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

namespace {

// src: PC_PDB_2019
struct TransmitterData {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint32_t transmitterHandle;
    uint32_t unknown34;
    float frequency;
    bool active;
};

// src: reasoned names for the receiver's transmitter lookup table.
struct TransmitterTable {
    struct Entry {
        uint32_t transmitterHandle;
        TransmitterData* transmitter;
        Entry* next;
    };

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint64_t unknown10;
    Entry* endOfChain;
    uint64_t unknown20;
    Entry* buckets;

    bool GetAt(const uint32_t& transmitterHandle, TransmitterData*& transmitter) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, transmitterHandle, 0);
        Entry* found = nullptr;
        if (buckets) {
            const size_t index = size_t(capacity - 1) & size_t(crc);
            Entry* entry = buckets + index;
            if (entry && entry->next) {
                do {
                    if (entry->transmitterHandle == transmitterHandle) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        const bool present = found != nullptr;
        if (present)
            transmitter = found->transmitter;
        return present;
    }
};

// src: PC_PDB_2019
struct ReceiverData {
    TransmitterTable transmitters;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    float frequency;
    uint32_t unknown4C;
    uint64_t unknown50;
    uint32_t unknown58;
    bool enabled;

    bool ActivelyReceives(TransmitterData& arTransData);
};

// src: PC_PDB_2019 0x140cc3a70
bool ReceiverData::ActivelyReceives(TransmitterData& arTransData)
{
    // Q14: The order of the equality operands affects instruction selection.
    if (enabled && frequency == arTransData.frequency) {
        TransmitterData* transmitter;
        if (transmitters.GetAt(arTransData.transmitterHandle, transmitter) && transmitter->active)
            return true;
    }
    return false;
}

}
}   // namespace f4m_140cc3a70

// @f4 0x140cc44c0
// `anonymous namespace'::CanPipboyDetect   radiomanager.cpp:769
namespace f4m_140cc44d0 {
float BGSAudio_QPipboyRadioMinFrequency(); // minimum
float BGSAudio_QPipboyRadioMaxFrequency(); // maximum

// True when the value lies within [minimum, maximum].
bool CanPipboyDetect_f(float value)
{
    return value >= BGSAudio_QPipboyRadioMinFrequency() && value <= BGSAudio_QPipboyRadioMaxFrequency();
}
}   // namespace f4m_140cc44d0

// @f4 0x140cc5dc0
// `anonymous namespace'::CalcSignalLevel   radiomanager.cpp:755
namespace f4m_140cc5dd0 {
extern float DAT_142c48d60;
extern float DAT_143789590;

float CalcSignalLevel_f(float x, float x2, float x3)
{
    float f;
    float result;
    float f2;
    f = (x - x3) / (x2 - x3);
    if (!(f <= (float)0)) {
        result = DAT_142c48d60;
        if (f < result) goto done;
        goto done2;
    }
    f = (float)0;
    done:
    result = f;
    done2:
    if (!(x > x3)) {
        f2 = DAT_143789590;
        if (!(result >= f2)) {
            result = f2;
        }
    }
    return result;
}
}   // namespace f4m_140cc5dd0

// @f4 0x140cc7990
// <lambda_5df70e840502a2f2058f94d7a9b24da0>::operator()   radiomanager.cpp:1731
namespace f4m_140cc79a0 {
// src: PDB 1.10.155  anonymous namespace ReceiverData (RadioManager.cpp)
struct ReceiverData
{
    unsigned char gap00[0x48];
    float fTunedFreq;          // 0x48
    float fCurrFreq;           // 0x4c
    unsigned char gap50[0x0c];
    bool bEnabled;             // 0x5c
};

// src: PDB 1.10.155  RangeInfo
struct RangeInfo
{
    unsigned char gap00[0x3c];
    bool BestInOuterRadius;    // 0x3c
};

struct RADIO_DATA;

// BSPointerHandle / BSUntypedPointerHandle<21,5> storage (one 32-bit bit field)
// src: PDB 1.10.155
struct TransmitterHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155  RegisterRadioTransmitterImpl::__l58 lambda captures
struct RadioRegisterContext
{
    const float* fnewTransFreq;
    TransmitterHandle* hnewTransRef;
    RADIO_DATA* radioData;
    TransmitterHandle* hsourceTransRef;
};

float BGSAudio_QRadioFuzzyRange();
RangeInfo* ReceiverData_UpdateRangeInfo(ReceiverData* receiver, TransmitterHandle* transRef, RADIO_DATA* radioData, TransmitterHandle* sourceRef, void* unused);
void ReceiverData_SetTunedFreq(ReceiverData* receiver, float freq);

extern const float DAT_142c48d68;       // FLT_MAX in the low dword
extern const unsigned char DAT_142c48f30;  // 0x7fffffff sign mask

// src: PDB 1.10.155  <lambda_5df70e840502a2f2058f94d7a9b24da0>::operator()
// Tests one receiver against a newly registered transmitter: retunes the
// receiver when the new frequency is closer than the tuned one, then keeps
// the scatter-table walk going.
int lambda_5df70e84_op_call(RadioRegisterContext* context, ReceiverData* unused, ReceiverData* receiver)
{
    if (receiver->bEnabled)
    {
        float freqDist = fabsf(receiver->fCurrFreq - *context->fnewTransFreq);
        float fuzzyRange = BGSAudio_QRadioFuzzyRange();
        if (freqDist <= fuzzyRange)
        {
            float tunedFreq = receiver->fTunedFreq;
            float tunedDist;
            if (tunedFreq == 0.0f)
                tunedDist = DAT_142c48d68;
            else
                tunedDist = fabsf(receiver->fCurrFreq - tunedFreq);

            if (freqDist < tunedDist)
            {
                TransmitterHandle sourceRef;
                sourceRef = *context->hsourceTransRef;

                TransmitterHandle transRef;
                transRef = *context->hnewTransRef;

                if (ReceiverData_UpdateRangeInfo(receiver, &transRef, context->radioData, &sourceRef, nullptr)->BestInOuterRadius)
                    ReceiverData_SetTunedFreq(receiver, *context->fnewTransFreq);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140cc79a0

// @f4 0x140cc7b60
// <lambda_57ffba7b1f2b78721e9b0e4ab9059e38>::operator()   radiomanager.cpp:1818
namespace f4m_140cc7b70 {
extern "C" void ReceiverData_RecalcTunedFreq(void* other);

// src: reasoned name
struct Other
{
    uint8_t m_auGap00[0x48];
    float   m_fField48;  // 0x48
    uint8_t m_auGap4c[0x10];
    uint8_t m_byte5c;    // 0x5c
};

// src: reasoned name
int lambda_57ffba7b_op_call(void** a, uint32_t b, Other* other)
{
    if (other->m_byte5c && other->m_fField48 == *(float*)*a)
        ReceiverData_RecalcTunedFreq(other);

    return 1;
}
}   // namespace f4m_140cc7b70

// @f4 0x140cc7e30
// <lambda_a8793249a99f5f58b350499f5b379546>::operator()   radiomanager.cpp:2190
namespace f4m_140cc7e40 {
// src: PC_PDB_2019 0x140cc7e40
// RadioManager.cpp lambda (ahTransRef, apTransData): for a transmitter on the receiver's frequency, copies whether the
// Pip-Boy receiver has it in range into the captured flag; stops the visit once that flag is set.

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

// src: PC_PDB_2019 (ObjectRefHandle, reduced)
struct ObjectRefHandle
{
    unsigned int handle;
};

// src: PC_PDB_2019 (TransmitterData, reduced)
struct TransmitterData
{
    char unk00[0x38];
    float fFrequency;       // 38
};

// src: PC_PDB_2019 (ReceiverData::TransmitterInfo, reduced)
struct TransmitterInfo
{
    char unk00[0x3c];
    bool bInRange;          // 3c
};

// src: PC_PDB_2019 (BSTScatterTableEntry<ObjectRefHandle, TransmitterInfo*>)
struct TransmitterMapEntry
{
    ObjectRefHandle key;            // 00
    TransmitterInfo* value;         // 08
    TransmitterMapEntry* next;      // 10
};

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, TransmitterInfo*>, reduced)
struct TransmitterMap
{
    __forceinline bool GetAt(const ObjectRefHandle& key, TransmitterInfo*& aValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        TransmitterMapEntry* pResult = 0;
        if (entries) {
            TransmitterMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key.handle == key.handle) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool bFound = pResult != 0;
        if (bFound)
            aValue = pResult->value;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;              // 0c
    char unk10[0x8];
    TransmitterMapEntry* sentinel;      // 18
    char unk20[0x8];
    TransmitterMapEntry* entries;       // 28
};

// src: PC_PDB_2019 (`anonymous-namespace'::ReceiverData, reduced)
struct ReceiverData
{
    TransmitterMap Transmitters;
};

extern ReceiverData* DAT_145a6be30;   // pPipboyReceiver

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda's captures (both by reference).
struct FrequencyCaptures
{
    const float* pfFrequency;
    bool* pbInRange;
};

BSContainer::ForEachResult lambda_a8793249_op_call(const FrequencyCaptures* self, const ObjectRefHandle& ahTransRef, TransmitterData* apTransData)
{
    if (fabsf(apTransData->fFrequency - *self->pfFrequency) <= 0.01f) {
        TransmitterInfo* pInfo;
        if (DAT_145a6be30->Transmitters.GetAt(ahTransRef, pInfo))
            *self->pbInRange = pInfo->bInRange;
    }
    return *self->pbInRange ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140cc7e40

// @f4 0x140cc7f20
// <lambda_d5b93287acb593bc9c952549ef45446f>::operator()   radiomanager.cpp:2238
namespace f4m_140cc7f30 {
class TESObjectREFR;
class BGSSoundOutput;
class BSActorPathingMessageQueue;
class lambda_b575ef25277f41d5d3191f2b66e7ca30;

// src: PDB 1.10.155, radio data and receiver range map layouts
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BSSoundHandle
{
public:
    unsigned int iSoundID;     // 00
    bool bAssumeSuccess;       // 04
    unsigned char eState;      // 05
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

private:
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{

};

template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int Count>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType Entry;

    static bool IsEmpty(Entry* aCur, const Entry* aEnd)
    {
        return aCur < aEnd && aCur->pNext == 0;
    }

    static Entry* GetOccupied(Entry* aEntry, const Entry* aEnd)
    {
        while (IsEmpty(aEntry, aEnd))
            ++aEntry;
        return aEntry;
    }

protected:
    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0c
    Entry* pTerminator;       // 10
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename BSTScatterTableKernel<TTraits>::Entry Entry;

    struct ConstIterator
    {
        ConstIterator(Entry* aCurr, const Entry* aEnd) : pCurr(aCurr), pEnd(aEnd) {}

    bool operator!=(const ConstIterator& aRhs) const { return pCurr != aRhs.pCurr; }
        void operator++()
        {
            do
                ++pCurr;
            while (pCurr < pEnd && !pCurr->pNext);
        }

        Entry* pCurr;
        const Entry* pEnd;
    };

    ConstIterator BeginImpl() const
    {
        Entry* aEntry = 0;
        Entry* aEnd = 0;
        if (pTable)
        {
            aEnd = pTable + this->uiSize;
            aEntry = BSTScatterTableKernel<TTraits>::GetOccupied(pTable, aEnd);
        }
        return ConstIterator(aEntry, aEnd);
    }

    ConstIterator EndImpl() const
    {
        Entry* aEnd = pTable ? pTable + this->uiSize : 0;
        return ConstIterator(aEnd, aEnd);
    }

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const
    {
        for (ConstIterator iter = BeginImpl(), iterEnd = EndImpl(); iter != iterEnd; ++iter)
            aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
    }


protected:
    Entry* pTable;  // 20
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, Count> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType TableType;
    typedef typename TableType::ConstIterator ConstIterator;

    ConstIterator Begin() const { return this->BeginImpl(); }
    ConstIterator End() const { return this->EndImpl(); }

    template <class TFunctor>
    void ForEach(const TFunctor& aFunctor) const
    {
        this->ForEachImpl(aFunctor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace
{
    struct RangeInfo
    {
        NiPoint3 LastTransLoc;    // 00
        NiPoint3 LastRcvrLoc;     // 0c
        BSActorPathingMessageQueue* pPathMessageQueue;  // 18
        unsigned int LastTransParent;    // 20
        unsigned int LastRcvrParent;     // 24
        float LastRange;                 // 28
        float fSignalLevel;              // 2c
        float fNextCheckCountdown;       // 30
        float BestRange;                 // 34
        float BestSignalLevel;           // 38
        bool BestInOuterRadius;          // 3c
        bool IsSynced;                   // 3d
        bool bInOuterRadius;             // 3e
        bool CurrentInteriorCanReceive;  // 3f
    };

    struct TransmitterData;

    struct ReceiverData
    {
        float RecalcTunedFreq();
        void UpdateStaticHandle(float afStaticLevel);

        BSTHashMap<ObjectRefHandle, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;                                                                     // 30
        ObjectRefHandle hRcvrRef;                                                   // 38
        const BGSSoundOutput* pOutputModel;                                                        // 40
        float fTunedFreq;                                                                          // 48
        float fCurrFreq;                                                                           // 4c
        float fVolume;                                                                             // 50
        float fLastTotalStatic;                                                                    // 54
        float fFreqStatic;                                                                         // 58
        bool bEnabled;                                                                             // 5c
        bool NoStatic;                                                                             // 5d
    };

}

// src: PDB 1.10.155, receiver update captures
class lambda_0eebc84f352b72872c79d82fd690bcef
{
public:
    lambda_0eebc84f352b72872c79d82fd690bcef(ReceiverData*& aRcvrData, float& aDistStatic)
        : apRcvrData(aRcvrData), fdistStatic(aDistStatic)
    {
    }

    ReceiverData*& apRcvrData;
    float& fdistStatic;
};

// src: PDB 1.10.155, transmitter iteration captures
class lambda_b575ef25277f41d5d3191f2b66e7ca30
{
public:
    lambda_b575ef25277f41d5d3191f2b66e7ca30(float& aFreq, BSContainer::ForEachResult& aResult,
                                            const lambda_0eebc84f352b72872c79d82fd690bcef& aFunctor)
        : afFreq(aFreq), eres(aResult), arFunctor(aFunctor)
    {
    }

    float& afFreq;
    BSContainer::ForEachResult& eres;
    const lambda_0eebc84f352b72872c79d82fd690bcef& arFunctor;
};

// src: PDB 1.10.155, scatter table within the transmitter map
struct TransmitterTable;
extern const TransmitterTable DAT_1437895d8;
extern void BSTScatterTableBase_ForEachImpl_2(const TransmitterTable* table, const lambda_b575ef25277f41d5d3191f2b66e7ca30& filter);

namespace
{
    // src: PC_PDB_2019 0x140ccb130
    template <class TFunctor>
    BSContainer::ForEachResult ForEachTransmitterOnFreq(float afFreq, const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        BSTScatterTableBase_ForEachImpl_2(&DAT_1437895d8, lambda_b575ef25277f41d5d3191f2b66e7ca30(afFreq, eres, arFunctor));
        return eres;
    }
}

// src: reasoned name for the range countdown update
struct CountdownFunctor
{
    CountdownFunctor(const float& aFdelta) : fdelta(aFdelta) {}
    const float& fdelta;
    void operator()(ObjectRefHandle, RangeInfo* apInfo) const
    {
        apInfo->fNextCheckCountdown -= fdelta;
    }
};

class lambda_d5b93287acb593bc9c952549ef45446f
{
public:
    BSContainer::ForEachResult operator()(ObjectRefHandle, ReceiverData* apRcvrData) const;

    const float& fdelta;
};

// src: PC_PDB_2019 0x140cc7f30
BSContainer::ForEachResult lambda_d5b93287acb593bc9c952549ef45446f::operator()(
    ObjectRefHandle, ReceiverData* apRcvrData) const
{
    apRcvrData->RangeMap.ForEach(CountdownFunctor(fdelta));
    if (!apRcvrData->bEnabled)
        return BSContainer::Continue;
    // Q14: the tuning test reads a named zero. Written as a literal, the compiler folds it together with the static
    // level's zero below and carries one register across the transmitter search instead of clearing it after the call.
    static const float kUntuned = 0.0f;
    float fdistStatic = 1.0f;

    if (apRcvrData->RecalcTunedFreq() != kUntuned)
        ForEachTransmitterOnFreq(apRcvrData->fTunedFreq, lambda_0eebc84f352b72872c79d82fd690bcef(apRcvrData, fdistStatic));
    float fLevel = 0.0f;
    // Q14: the static floor is the level's starting value; the cap and the floor are tested one after the other.
    if (!apRcvrData->NoStatic)
    {
        float fSum = fdistStatic + apRcvrData->fFreqStatic;
        if (fSum > 1.0f)
            fLevel = 1.0f;
        else if (fSum >= 0.0f)
            fLevel = fSum;
    }
    apRcvrData->UpdateStaticHandle(fLevel * apRcvrData->fVolume);
    return BSContainer::Continue;
}
}   // namespace f4m_140cc7f30

// @f4 0x140cc90d0
// BSTScatterTableKernel<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTabl   bstscattertable.h:606
namespace f4m_140cc90e0 {
// src: PC_PDB_2019 0x140cc90e0

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage {
        K key;
        V value;
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor {
        bool operator()(const entry_type&) {
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor);
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->key == arKey && arFunctor(*pEntry)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator) {
                        if (pPrev) {
                            pPrev->pNext = pTerminator;
                        }
                        pEntry->pNext = 0;
                    } else {
                        pEntry->pNext = 0;
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

typedef BSTScatterTableTraits<
    float,
    int,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<float>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> >,
    8
> RadioTraits;

template bool BSTScatterTableKernel<RadioTraits>::ConditionalRemoveAt<
    BSTScatterTableKernel<RadioTraits>::AlwaysMatchFunctor
>(
    BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    float const&,
    BSTScatterTableKernel<RadioTraits>::AlwaysMatchFunctor&
);
}   // namespace f4m_140cc90e0

// @f4 0x140ccc430
// BSTScatterTableKernel<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy>   bstscattertable.h:438
namespace f4m_140ccc440 {
struct ScatterEntry_140ccc440 {
    union {
        float key;
        uint32_t keyBits;
    };
    uint32_t unk04;
    ScatterEntry_140ccc440* next;

    ScatterEntry_140ccc440(const float& newKey, ScatterEntry_140ccc440* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140ccc440;
extern "C" ScatterEntry_140ccc440* BSTScatterTableKernel_GetNewEntry(ScatterTable_140ccc440* table, ScatterEntry_140ccc440* entries);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140ccc440 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ccc440* sentinel;

    bool SetAt(ScatterEntry_140ccc440* entries, uint32_t hash, const float* key, const float* unusedVal);
};

// src: PC_PDB_2019 0x140ccc440
bool ScatterTable_140ccc440::SetAt(ScatterEntry_140ccc440* entries, uint32_t hash, const float* key, const float* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ccc440* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ccc440(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ccc440* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140ccc440* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->keyBits, 0);
                    ScatterEntry_140ccc440* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ccc440(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ccc440), entry, sizeof(ScatterEntry_140ccc440));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ccc440(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ccc440

// @f4 0x140cccce0
// BSTScatterTableKernel<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy>   bstscattertable.h:527
namespace f4m_140ccccf0 {
struct ScatterEntry_140ccccf0 {
    union {
        float key;
        uint32_t keyBits;
    };
    uint32_t unk04;
    ScatterEntry_140ccccf0* next;

    ScatterEntry_140ccccf0(const float& newKey, ScatterEntry_140ccccf0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140ccccf0;
extern "C" ScatterEntry_140ccccf0* BSTScatterTableKernel_GetNewEntry(ScatterTable_140ccccf0* table, ScatterEntry_140ccccf0* entries);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140ccccf0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ccccf0* sentinel;

    int32_t SetAtIfNotPresent(ScatterEntry_140ccccf0* entries, uint32_t hash, const float* key, const float* unusedVal);
};

// src: PC_PDB_2019 0x140ccccf0
int32_t ScatterTable_140ccccf0::SetAtIfNotPresent(ScatterEntry_140ccccf0* entries, uint32_t hash, const float* key, const float* unusedVal) {
    int32_t result = 0;
    if (entries) {
        ScatterEntry_140ccccf0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ccccf0(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140ccccf0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140ccccf0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->keyBits, 0);
                    ScatterEntry_140ccccf0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ccccf0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ccccf0), entry, sizeof(ScatterEntry_140ccccf0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ccccf0(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ccccf0

// @f4 0x140cd1b20
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:1133
namespace f4m_140cd1b30 {
// src: PC_PDB_2019 0x140cd1b30

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    float key;                  // +0x00
    int value;                  // +0x04
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(float const& aKey, int& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, float const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(float const& aKey, int& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned int const&>(aKey), 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->value;
    return result;
}
}   // namespace f4m_140cd1b30

// @f4 0x140cd2200
// `anonymous namespace'::ReceiverData::GetTunedFreqDist   radiomanager.cpp:311
namespace f4m_140cd2210 {
extern float DAT_142c48d68;

struct Object
{
    uint8_t unknown000[0x48];
    float unknown048;
    float unknown04c;
};

float ReceiverData_GetTunedFreqDist(Object* object)
{
    float value = object->unknown048;
    if (value == 0.0f)
        return DAT_142c48d68;
    return fabsf(object->unknown04c - value);
}
}   // namespace f4m_140cd2210

// @f4 0x140cd26c0
// `anonymous namespace'::RangeInfo::LocationChanged   radiomanager.cpp:262
namespace f4m_140cd26d0 {
namespace {

class RangeInfo {
public:
    bool LocationChanged(const NiPoint3& arTransLoc, const NiPoint3& arRecLoc,
                         unsigned int auiTransParent, unsigned int auiRecParent) const;

    NiPoint3 m_kTransLoc;         // +0x00
    NiPoint3 m_kRecLoc;           // +0x0C
    unsigned char pad_18[0x8];    // +0x18
    unsigned int m_uiTransParent; // +0x20
    unsigned int m_uiRecParent;   // +0x24
};

// src: PC_PDB_2019 0x140cd26d0
bool RangeInfo::LocationChanged(const NiPoint3& arTransLoc, const NiPoint3& arRecLoc,
                                unsigned int auiTransParent, unsigned int auiRecParent) const
{
    if (auiTransParent != m_uiTransParent)
        return true;
    if (auiRecParent != m_uiRecParent)
        return true;
    if (arTransLoc.x != m_kTransLoc.x || arTransLoc.y != m_kTransLoc.y || arTransLoc.z != m_kTransLoc.z)
        return true;
    if (arRecLoc.x != m_kRecLoc.x || arRecLoc.y != m_kRecLoc.y || arRecLoc.z != m_kRecLoc.z)
        return true;
    return false;
}

}  // namespace
}   // namespace f4m_140cd26d0
