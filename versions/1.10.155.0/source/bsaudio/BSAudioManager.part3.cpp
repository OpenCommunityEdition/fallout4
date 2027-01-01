#include "f4_common.h"
#include <math.h>
#include <intrin.h>

// @f4 0x141accf00
// BSAudioManager::GetListenerDistance   bsaudiomanager.cpp:2450
namespace f4m_141accf10 {
// A three-component vector.  src: reasoned name
struct Vector3
{
    float m_fX;  // +0x00
    float m_fY;  // +0x04
    float m_fZ;  // +0x08
};

// The object the reference position comes from.  src: reasoned name
struct PositionHolder
{
    char pad0[0x08];
    void* m_pNode;  // +0x08
};

// The global position holder.  src: reasoned name
extern "C" PositionHolder* DAT_145b0d210;

// Returns the 3-float position the distance is measured from.  src: reasoned name
extern "C" Vector3* BSAudio_GetListenerPosition(PositionHolder* aHolder);

// Returns the distance between the point and the holder's position.
// src: reasoned name
float BSAudioManager_GetListenerDistance(void* self, const Vector3* aPoint)
{
    Vector3* origin = BSAudio_GetListenerPosition(DAT_145b0d210);

    float dx = aPoint->m_fX - origin->m_fX;
    float dy = aPoint->m_fY - origin->m_fY;
    float dz = aPoint->m_fZ - origin->m_fZ;

    float distanceSquared = dx * dx;
    distanceSquared += dy * dy;
    distanceSquared += dz * dz;
    return sqrtf(distanceSquared);
}
}   // namespace f4m_141accf10

// @f4 0x141ad43d0
// <lambda_003f823b4fc942f348998045f55fae9f>::operator()   bsaudiomanager.cpp:2212
namespace f4m_141ad43e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    bool IsValid(const Entry* entry) const { return entry && entry != sentinel; }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (IsValid(entry));
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSGameSound;

template <class K>
struct BSTScrapSet {
    struct Entry {
        K key;
    };
};

struct BSTObjectArenaScrapAlloc {
    void* heap;
};

template <class K, class V, class E, class Alloc, unsigned int NodeBytes, unsigned int Flags>
class BSTBTreePolicy : private Alloc {
public:
    bool SetAtImpl(const K& key, const V& value);
};

class BSAudioManager {
public:
    uint64_t unk00[5];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> soundMap;
};

struct CrossfadeDesc {
    uint64_t unk00[3];
    float elapsed;
    float limit;
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
};

struct Lambda_141ad43e0 {
    const uint64_t* pDeltaTicks;
    BSAudioManager* pManager;
    BSTBTreePolicy<BSGameSound*, BSGameSound*, BSTScrapSet<BSGameSound*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>* pRemoveSet;
};

// src: PC_PDB_2019 0x141ad43e0
int lambda_003f823b_op_call(const Lambda_141ad43e0* self, unsigned int auiSoundID, BSTSmartPointer<CrossfadeDesc>& arspCrossfade, bool& arbRemove)
{
    CrossfadeDesc* cf = arspCrossfade.ptr;
    cf->elapsed += static_cast<float>(*self->pDeltaTicks);
    BSGameSound* psound = 0;
    if (self->pManager->soundMap.GetAt(auiSoundID, psound))
        self->pRemoveSet->SetAtImpl(psound, psound);
    arbRemove = !psound || arspCrossfade.ptr->elapsed >= arspCrossfade.ptr->limit;
    return 1;
}
}   // namespace f4m_141ad43e0

// @f4 0x141ad4570
// <lambda_0d8edc282ad7da2c2ab644180dd1afc2>::operator()   bsaudiomanager.cpp:2167
namespace f4m_141ad4580 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

struct AudioFade {
  long references;
  float start, target, elapsed, duration;
  unsigned type;
  bool volume() const { return type == 1 || type == 4; }
  bool frequency() const { return type == 2 || type == 5; }
  void release() {
    if (!_InterlockedDecrement(&references)) {
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
      MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
  }
};
struct Voice;
struct VoiceMethods {
  void *operations[7];
  void (*setValue)(Voice *, unsigned, unsigned);
  void *update;
  void (*setVolumeState)(Voice *, bool, bool);
  void *pause;
  void (*setFrequencyState)(Voice *, bool, bool);
};
struct Voice {
  VoiceMethods *methods;
};
struct FadeVisit {
  Voice **voice;
  bool *immediate, *starting;
  void *output;
  bool *ending;
};
struct AudioManager {
  char audioState[0x30];
  char voices;
};
extern void BSTScatterTableBase_ForEachImpl(void *, FadeVisit *);
struct AudioUpdate {
  size_t *delta;
  Voice **voice;
  AudioManager **manager;
  void *output;
};
int lambda_0d8edc28_op_call(AudioUpdate *update, unsigned index, AudioFade *&fade,
                  bool &finished) {
  bool immediate = index <= 2;
  AudioFade *active = fade;
  bool startVolume =
      active->elapsed == 0 && active->target == 0 && active->volume();
  bool startFrequency =
      active->elapsed == 0 && active->target == 0 && active->frequency();
  fade->elapsed += static_cast<float>(*update->delta);
  bool endVolume = active->elapsed >= active->duration && active->target != 0 &&
                   active->volume();
  bool endFrequency = active->elapsed >= active->duration &&
                      active->target != 0 && active->frequency();
  if (startVolume)
    (*update->voice)->methods->setVolumeState(*update->voice, false, immediate);
  else if (startFrequency)
    (*update->voice)
        ->methods->setFrequencyState(*update->voice, false, immediate);
  else if (endVolume)
    (*update->voice)->methods->setVolumeState(*update->voice, true, immediate);
  else if (endFrequency)
    (*update->voice)
        ->methods->setFrequencyState(*update->voice, true, immediate);
  unsigned value = fade->elapsed < fade->duration
                       ? static_cast<unsigned>(
                             fade->start + (fade->target - fade->start) *
                                               (fade->elapsed / fade->duration))
                       : static_cast<unsigned>(fade->target);
  (*update->voice)->methods->setValue(*update->voice, fade->type, value);
  FadeVisit visit = {update->voice, &immediate, &startVolume, update->output,
                     &endVolume};
  BSTScatterTableBase_ForEachImpl(&(*update->manager)->voices, &visit);
  finished = fade->elapsed >= fade->duration;
  if (fade)
    fade->release();
  return 1;
}
}   // namespace f4m_141ad4580

// @f4 0x141ae1e90
// `anonymous namespace'::CategoryFadeDesc::CalcCurrentAtten   bsaudiomanager.cpp:487
namespace f4m_141ae1ea0 {
struct Range_141ae1ea0
{
    float unk00;
    float low;
    float high;
    float current;
    float max;
};

int64_t CategoryFadeDesc_CalcCurrentAtten(Range_141ae1ea0* range)
{
    if (range->current < range->max)
    {
        float t = range->current / range->max;
        float v = (range->high - range->low) * t + range->low;
        return (int64_t)v;
    }
    return (int64_t)range->high;
}
}   // namespace f4m_141ae1ea0

// @f4 0x141ae41c0
// `anonymous namespace'::FadeMessageInterface::GetAttenuationAt   bsaudiomanager.cpp:643
namespace f4m_141ae41d0 {
struct Segment_141ae41d0 {
    uint16_t low;       // 0x00
    uint16_t high;      // 0x02
    uint8_t pad04[0x0c];
    uint64_t start;     // 0x10
    uint64_t end;       // 0x18
};

struct Interpolator_141ae41d0 {
    Segment_141ae41d0* segment;

    int64_t FadeMessageInterface_GetAttenuationAt(uint64_t time);
};

int64_t Interpolator_141ae41d0::FadeMessageInterface_GetAttenuationAt(uint64_t time)
{
    Segment_141ae41d0* s = segment;
    float start = (float)s->start;
    float end = (float)s->end;
    if (end == start)
        return s->high;
    float low = (float)s->low;
    float t = ((float)time - start) / (end - start);
    return (int64_t)(t * ((float)s->high - low) + low);
}
}   // namespace f4m_141ae41d0

// @f4 0x141aeaa00
// BSGameSound::SetFrequency   bsgamesound.h:375
namespace f4m_141aeaa10 {
extern float DAT_142c49180;
extern float DAT_142c5442c;
extern float DAT_142c4b7a8;
void BSGameSound_CalcInitialFrequency(void* self);

struct Obj_141aeaa10 {
    char pad[0x98];
    uint32_t flags;
    char pad2[0x20];
    uint8_t value;
    bool IsBit7() const { return (flags >> 7) & 1; }
    void BSGameSound_SetFrequency(float x);
};
void Obj_141aeaa10::BSGameSound_SetFrequency(float x)
{
    float scale = DAT_142c4b7a8;
    float v = x > DAT_142c49180 ? DAT_142c49180 : (x < DAT_142c5442c ? DAT_142c5442c : x);
    value = (uint8_t)(int64_t)(v * scale);
    if (IsBit7()) {
        BSGameSound_CalcInitialFrequency(this);
        flags |= 0x8000;
    }
}
}   // namespace f4m_141aeaa10
