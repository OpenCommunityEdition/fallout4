#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <math.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <intrin.h>

// @f4 0x1402e1af0
// BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds   bgsaddonnode.cpp:346
namespace f4m_1402e1b00 {
class BSSoundHandle {};
class NiAVObject;
class BSISoundDescriptor {};
class SoundForm {
  char form[32];

public:
  BSISoundDescriptor descriptor;
};
class BGSAddonNodeSoundHandleExtra {
public:
  char extraData[24];
  BSSoundHandle SoundHandle;
  static void UpdateLoopingSounds();
};
struct SoundEntry {
  void *owner;
  NiAVObject *node;
  BGSAddonNodeSoundHandleExtra *extra;
  SoundForm *sound;
  float range;
  bool playing;
};
struct ScoredEntry {
  SoundEntry *entry;
  float distanceSq;
};
struct MapSlot {
  void *key;
  SoundEntry *value;
  MapSlot *next;
};
struct MapIterator {
  MapSlot *current, *end;
  MapIterator(MapSlot *p = 0, MapSlot *e = 0) : current(p), end(e) {}
  MapIterator(const MapIterator &o) : current(o.current), end(o.end) {}
  static bool occupiedOrEnd(MapSlot *entry, MapSlot *limit) {
    return entry >= limit || entry->next != 0;
  }
  void skipEmpty() {
    while (!occupiedOrEnd(current, end))
      ++current;
  }
  void advance() {
    do {
      ++current;
    } while (current < end && !current->next);
  }
};
struct SoundMap {
  unsigned flags, capacity, freeCount, lastFree;
  MapSlot *sentinel;
  void *allocator;
  MapSlot *entries;
  MapSlot *end() const { return entries ? entries + capacity : 0; }
  MapIterator begin() const {
    MapIterator it;
    if (entries) {
      it.current = entries;
      it.end = entries + capacity;
      it.skipEmpty();
    }
    return MapIterator(it);
  }
};
extern SoundMap DAT_1436e12f8;
extern BSSpinLock DAT_1458e2e90;
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern char DAT_142c49db8[];
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct ArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  ArrayIterator(T *p) throw() : ptr(p) {}
  ArrayIterator(const ArrayIterator &rhs) throw() : ptr(rhs.ptr) {}
  T &operator*() const { return *ptr; }
  void operator++() { ++ptr; }
  bool operator!=(const ArrayIterator &rhs) const { return ptr != rhs.ptr; }
};
template <class T> struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  ScrapArray(unsigned count) {
    BSTArrayBase_ctor(this);
    struct ReserveFunctor {
      void *table;
      BSScrapArrayAllocator *owner;
    } functor = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, &functor, count, sizeof(T));
  }
  ~ScrapArray() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T *items() throw() { return static_cast<T *>(data); }
};
struct ScoreVisitor {
  ScrapArray<ScoredEntry> &inRange;
  ScrapArray<SoundEntry *> &outOfRange;
};
extern int lambda_a2bb76b9_op_call(ScoreVisitor *, void *, SoundEntry **) throw();
extern int f_2_ScoredEntry_SortFunctor(const ScoredEntry &, const ScoredEntry &) throw();
typedef int CompareScores(const ScoredEntry &, const ScoredEntry &);
extern unsigned ArrayPartitionRecursive(void *, CompareScores *, unsigned,
                              unsigned) throw();
extern void ArrayQuickSortRecursive(void *, CompareScores *, unsigned, unsigned) throw();
class BSAudioManager;
extern BSAudioManager &BSAudioManager_QInstance() throw();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *, BSSoundHandle &,
                          const BSISoundDescriptor *, float, unsigned,
                          void *) throw();
extern void BSSoundHandle_SetObjectToFollow(BSSoundHandle *, NiAVObject *) throw();
extern bool BSSoundHandle_Play(BSSoundHandle *) throw();
extern bool BSSoundHandle_Stop(BSSoundHandle *) throw();
// src: PC_PDB_2019 0x1402e1b00
void BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds() {
  BSAutoLock<BSSpinLock> guard(DAT_1458e2e90);
  ScrapArray<ScoredEntry> inRange(DAT_1436e12f8.capacity -
                                  DAT_1436e12f8.freeCount);
  ScrapArray<SoundEntry *> outOfRange(DAT_1436e12f8.capacity -
                                      DAT_1436e12f8.freeCount);
  ScoreVisitor visitor = {inRange, outOfRange};
  MapIterator it = DAT_1436e12f8.begin();
  MapSlot *end = DAT_1436e12f8.end();
  int action = 1;
  while (it.current != end && action == 1) {
    action = lambda_a2bb76b9_op_call(&visitor, it.current->key, &it.current->value);
    it.advance();
  }
  if (inRange.size > 1) {
    unsigned hi = inRange.size - 1;
    if (hi) {
      unsigned pivot = ArrayPartitionRecursive(&inRange, f_2_ScoredEntry_SortFunctor, 0, hi);
      if (pivot)
        ArrayQuickSortRecursive(&inRange, f_2_ScoredEntry_SortFunctor, 0, pivot - 1);
      if (pivot < inRange.size - 1)
        ArrayQuickSortRecursive(&inRange, f_2_ScoredEntry_SortFunctor, pivot + 1, hi);
    }
  }
  for (unsigned i = 0; i < inRange.size; ++i) {
    ScoredEntry &score = inRange.items()[i];
    SoundEntry *entry = score.entry;
    if (!entry->playing && i < 20) {
      float distance = sqrtf(score.distanceSq);
      BSSoundHandle &handle = entry->extra->SoundHandle;
      NiAVObject *node = entry->node;
      const BSISoundDescriptor *descriptor =
          entry->sound ? &entry->sound->descriptor : 0;

      BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), handle, descriptor, distance, 16, 0);
      BSSoundHandle_SetObjectToFollow(&handle, node);
      BSSoundHandle_Play(&handle);
      score.entry->playing = true;
    } else if (i >= 20 && entry->playing) {
      BSSoundHandle_Stop(&entry->extra->SoundHandle);
      score.entry->playing = false;
    }
  }
  for (ArrayIterator<SoundEntry *>
           first(!outOfRange.size ? 0 : outOfRange.items()),
       last(!outOfRange.size ? 0 : outOfRange.items() + outOfRange.size);
       first != last; ++first) {
    SoundEntry *entry = *first;
    if (entry->playing) {
      BSSoundHandle_Stop(&entry->extra->SoundHandle);
      entry->playing = false;
    }
  }
}
}   // namespace f4m_1402e1b00

// @f4 0x1402e2010
// `anonymous namespace'::InitAddonLoopingSound   bgsaddonnode.cpp:309
namespace f4m_1402e2020 {
// @f4-second-body 0x140003110
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
// __forceinline: measured need; without it the function differs on both unit flag sets
__forceinline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}


// src: PC_PDB_2019 0x1402e2020
// Shared/TESForms/Objects/BGSAddonNode.cpp

// src: PDB 1.10.155 (class BSSoundHandle: its three fields; the size, 0x8)
struct BSSoundHandle {
    unsigned int iSoundID;      // 00
    bool bAssumeSuccess;        // 04
    unsigned char eState;       // 05
    unsigned char unknown006[0x2];
};

class NiAVObject;

// src: PC_PDB_2019 0x1404bf060 (GetMaxAudibleDistance); src: PDB 1.10.155 (class; the size, 0x30)
class BGSSoundDescriptorForm
{
public:
    float GetMaxAudibleDistance() const;
    // BGSSoundDescriptorForm::GetIsLoop: the shared map has no name at its address, so it is called through its placeholder.
    bool BGSSoundDescriptorForm_GetIsLoop() const;

    unsigned char unknown000[0x30];
};

// src: PC_PDB_2019 0x141accf70 (GetListenerDistanceSq); src: PDB 1.10.155 (class; the size, 0x238)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance: the shared map has no name at its address, so it is called through its placeholder.
    static BSAudioManager& BSAudioManager_QInstance();
    float GetListenerDistanceSq(const NiPoint3&) const;

    unsigned char unknown000[0x238];
};

// src: PDB 1.10.155 (class BGSAddonNodeSoundHandleExtra: the sound handle after its NiExtraData base; the size, 0x20)
struct BGSAddonNodeSoundHandleExtra {
    unsigned char unknown000[0x18];
    BSSoundHandle SoundHandle;          // 0x18
};

// src: PDB 1.10.155 (class NiAVObject: the parent, the local and world transforms; the size, 0x120)
class NiAVObject {
public:
    virtual ~NiAVObject(); // slot 0 (+0x000)
    virtual void DeleteThis();                     // slot 1 (+0x008)
    unsigned int m_uiRefCount;          // 0x08
    unsigned int unknown00c;            // 0x0c
    unsigned char unknown010[0x18];     // 0x10
    NiAVObject* m_pkParent;             // 0x28
    NiTransform m_kLocal;               // 0x30
    NiTransform m_kWorld;               // 0x70
    unsigned char unknown0b0[0x70];     // 0xb0
};

// src: PDB 1.10.155 (the entry of the looping-sound table: the root it follows, the extra that owns it, its
// sound, the squared audible distance and whether the listener is in range; the size, 0x28; the field names
// are ours, the shared map names no layout for it)
struct AddonLoopingSoundEntry {
    volatile long uiRefCount;                      // 0x00
    NiAVObject* spRoot;                            // 0x08
    BGSAddonNodeSoundHandleExtra* pOwningExtra;    // 0x10
    const BGSSoundDescriptorForm* pSound;          // 0x18
    float MaxDistSq;                               // 0x20
    bool Active;                                   // 0x24
    unsigned char aucGap25[3];                     // 0x25
};

// src: PDB 1.10.155 (class template BSTSmartPointer over the entry and the intrusive ref-count policy,
// modelled here as its stored pointer)
struct __declspec(align(16)) AddonSoundEntryPointer {
    AddonLoopingSoundEntry* pPtr;   // 0x00
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the stored key and value and the chain link,
// modelled here with the entry pointer for the value; the chain link lives at 0x10)
struct ScatterTableEntry {
    BGSAddonNodeSoundHandleExtra* Key;   // 0x00
    AddonLoopingSoundEntry* pValue;      // 0x08
    ScatterTableEntry* pNext;            // 0x10
};

struct NoOpPreviousValueFunctor {
};

// src: PC_PDB_2019 0x141b10830 (GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
}

extern const float DAT_142c5a81c;
extern unsigned __int64 DAT_1436e12f8;
extern unsigned int DAT_1436e12fc;
extern ScatterTableEntry* DAT_1436e1308;
extern ScatterTableEntry* DAT_1436e1318;

extern BSSpinLock DAT_1458e2e90;

namespace {

// BSTScatterTableKernel::SetAt over the no-op previous-value functor and BSTScatterTableBase::Rehash and
// PlayAddonLoopingSound in this namespace: the shared map has no name at their addresses that this file can
// spell, so they are called through their placeholders.
bool BSTScatterTableKernel_SetAt(void* pMap, ScatterTableEntry* pTable, unsigned int uiHash,
                   BGSAddonNodeSoundHandleExtra* const& arKey, AddonSoundEntryPointer& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash(void* pMap);
void PlayAddonLoopingSound_f(BSSoundHandle& arHandle, const BGSSoundDescriptorForm& arSound, float fDistance, NiAVObject& arRoot);

inline unsigned int GetAddonHash(BGSAddonNodeSoundHandleExtra* pKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)pKey, 0);
    return uiHash;
}

// src: PC_PDB_2019 0x1402e2020
void InitAddonLoopingSound(BGSAddonNodeSoundHandleExtra& arNodeExtra, NiAVObject& arRoot, const BGSSoundDescriptorForm& arSound)
{
    BGSAddonNodeSoundHandleExtra* pExtra = &arNodeExtra;  // Q14: the extra as a pointer, kept for the bytes (the PDB lists no such local); 756 B with it (the game's size), 768 B without
    float maxDist = arSound.GetMaxAudibleDistance() * DAT_142c5a81c;
    float maxDistSq = maxDist * maxDist;

    DAT_1458e2e90.Lock(0);

    AddonSoundEntryPointer newEntry;

    unsigned int uiLookupHash = GetAddonHash(pExtra);

    bool bFound = false;
    if (DAT_1436e1318 != 0) {
        ScatterTableEntry* pEntry = &DAT_1436e1318[uiLookupHash & (DAT_1436e12fc - 1)];
        if (pEntry != 0 && pEntry->pNext != 0) {
            do {
                if (pEntry->Key == pExtra) {
                    bFound = true;
                    break;
                }
                pEntry = pEntry->pNext;
                if (pEntry == 0)
                    break;
            } while (pEntry != DAT_1436e1308);
        }
    }

    if (!bFound && maxDist > 0.0f) {
        float listenerDistanceSq = BSAudioManager::BSAudioManager_QInstance().GetListenerDistanceSq(arRoot.m_kWorld.m_Translate);
        bool withinRange = maxDistSq >= listenerDistanceSq;

        if (arSound.BGSSoundDescriptorForm_GetIsLoop()) {
            AddonLoopingSoundEntry* pAlloc = (AddonLoopingSoundEntry*)MemoryManager::Instance().Allocate(0x28, 0, false);
            AddonLoopingSoundEntry* pNew = pAlloc;
            if (pAlloc != 0) {
                pAlloc->uiRefCount = 0;
                pAlloc->spRoot = &arRoot;
                if (&arRoot != 0) {
                    // NiRefObject.h:35
                    _InterlockedIncrement(reinterpret_cast<long*>(&arRoot.m_uiRefCount));
                    pExtra = &arNodeExtra;
                }
                pAlloc->MaxDistSq = maxDistSq;
                pAlloc->pOwningExtra = pExtra;
                pAlloc->pSound = &arSound;
                pAlloc->Active = withinRange;
            } else {
                pNew = 0;
            }

            newEntry.pPtr = pNew;
            if (pNew != 0) {
                _InterlockedIncrement(&pNew->uiRefCount);
                pExtra = &arNodeExtra;
            }

            unsigned int uiHash = GetAddonHash(pExtra);

            NoOpPreviousValueFunctor functor;
            while (!BSTScatterTableKernel_SetAt(&DAT_1436e12f8, DAT_1436e1318, uiHash, &arNodeExtra, newEntry, functor))
                BSTScatterTableBase_Rehash(&DAT_1436e12f8);

            if (pNew != 0 && _InterlockedDecrement(&pNew->uiRefCount) == 0) {
                NiAVObject* pRoot = pNew->spRoot;
                if (pRoot != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&pRoot->m_uiRefCount)) == 0) // NiRefObject.h:36
                    pRoot->DeleteThis();
                ::operator delete(pNew);
            }
            if (pNew != 0)
                pExtra = &arNodeExtra;
        }

        if (withinRange)
            PlayAddonLoopingSound_f(pExtra->SoundHandle, arSound, sqrtf(listenerDistanceSq), arRoot);
    }

    DAT_1458e2e90.Unlock();
}

} // namespace
}   // namespace f4m_1402e2020
