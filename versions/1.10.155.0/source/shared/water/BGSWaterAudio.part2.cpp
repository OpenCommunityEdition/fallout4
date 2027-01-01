#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x1407d3200
// BGSWaterAudio::~BGSWaterAudio   bgswateraudio.cpp:129
namespace f4m_1407d3210 {
// Shuts the water sounds down: stops the three looping sounds and empties the shared sound table.

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    uint32_t previous;
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

// A handle to a playing sound.  src: PC_PDB_2019 (BSSoundHandle)
class BSSoundHandle
{
public:
    bool Release(bool immediate);

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
    uint16_t unk06;
};

// Visits the entries of the water sound table as it is emptied.
struct Unknown1407d54e0Visitor
{
};

void SoundIDReleaseFunc_op_call(Unknown1407d54e0Visitor* visitor, uint64_t key, uint64_t value);

struct Unknown14374a068Entry
{
    uint64_t key;
    uint64_t value;
    Unknown14374a068Entry* next;
};

class Unknown14374a068Table
{
public:
    // Hands every used entry to the visitor and marks it free.
    void Clear()
    {
        if (entries) {
            Unknown14374a068Entry* entry = entries;
            uint32_t count = capacity;
            while (count) {
                --count;
                if (entry->next) {
                    Unknown1407d54e0Visitor visitor;
                    SoundIDReleaseFunc_op_call(&visitor, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        lastFree = capacity;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown14374a068Entry* entries;
};

extern BSSoundHandle DAT_143749fc8;
extern BSSoundHandle DAT_143749fd0;
extern BSSoundHandle DAT_143749fd8;
extern Unknown14374a068Table DAT_14374a068;
extern void* DAT_145a57a20;

class BGSWaterAudio
{
public:
    ~BGSWaterAudio();
};

// src: PC_PDB_2019 0x1407d3210
BGSWaterAudio::~BGSWaterAudio()
{
    {
        MemoryContextScope scope(47);
        DAT_143749fd0.Release(true);
        DAT_143749fc8.Release(true);
        DAT_143749fd8.Release(true);
        DAT_14374a068.Clear();
    }
    DAT_145a57a20 = 0;
}
}   // namespace f4m_1407d3210

// @f4 0x1407d3c60
// BGSWaterAudio::UnRegisterWaterAudioEmitter   bgswateraudio.cpp:186
namespace f4m_1407d3c70 {
class NiNode;
class BSSoundHandle {
public:
  bool Release(bool);
  unsigned iSoundID;
  unsigned char bAssumeSuccess, eState;
};
extern bool BSSoundHandle_Stop(BSSoundHandle *);

extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void MemoryManager_Deallocate(void *, void *, bool);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern __declspec(thread) unsigned etMemContextS;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern BSSpinLock DAT_145a57a10;
struct SoundArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    BSSoundHandle *cursor;
    Iterator(BSSoundHandle *p) : cursor(p) {}
    BSSoundHandle &operator*() const { return *cursor; }
    bool operator!=(const Iterator &rhs) const { return cursor != rhs.cursor; }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  Iterator begin() {
    BSSoundHandle *p = 0;
    if (size)
      p = static_cast<BSSoundHandle *>(data);
    return Iterator(p);
  }
  Iterator end() {
    BSSoundHandle *p;
    if (!size)
      p = 0;
    else
      p = static_cast<BSSoundHandle *>(data) + size;
    return Iterator(p);
  }
  ~SoundArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, p, false);
  }
};
struct SoundTable {
  struct Entry {
    NiNode *key;
    SoundArray *value;
    Entry *next;
  };
  unsigned state, capacity;
  unsigned freeCount, freeOffset;
  Entry *sentinel;
  void *alloc;
  Entry *entries;
  bool Get(NiNode *apNode, SoundArray *&psndIDA) const {
    unsigned crc;
    BSCRC32_GenerateCRC(crc, reinterpret_cast<size_t>(apNode), 0);
    const SoundTable &table = *this;
    SoundTable::Entry *found = 0;
    if (table.entries) {
      SoundTable::Entry *e = table.entries + (crc & (table.capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == apNode) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != table.sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      psndIDA = found->value;
    return present;
  }
};
extern SoundTable DAT_14374a068;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(etMemContextS) {
    etMemContextS = next;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class BGSWaterAudio {
public:
  void UnRegisterWaterAudioEmitter(NiNode *);
};
// src: PC_PDB_2019 0x1407d3c70
void BGSWaterAudio::UnRegisterWaterAudioEmitter(NiNode *apNode) {
  MemoryContext context(47);
  DAT_145a57a10.Lock();
  SoundArray *handles;
  if (DAT_14374a068.Get(apNode, handles) && handles) {
    for (SoundArray::Iterator it = handles->begin(), end = handles->end();
         it.cursor != end.cursor; ++it.cursor) {
      BSSoundHandle_Stop(it.cursor);
      it.cursor->Release(true);
    }
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<size_t>(apNode), 0);
    SoundTable &table = DAT_14374a068;
    if (table.entries) {
      SoundTable::Entry *entry = table.entries + ((table.capacity - 1) & hash);
      if (entry->next) {
        SoundTable::Entry *previous = 0;
        do {
          if (entry->key == apNode) {

            SoundTable::Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;

            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
    delete handles;
  }
  DAT_145a57a10.Unlock();
}
}   // namespace f4m_1407d3c70

// @f4 0x1407d3f10
// BGSWaterAudio::SetUnderWater   bgswateraudio.cpp:395
namespace f4m_1407d3f20 {
// BGSWaterAudio::SetUnderWater: starts or stops the underwater loop and reverb, and mutes or unmutes
// the sound categories that are muted under water.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context

// Sets the thread's memory context while it lives.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }
    unsigned int uiSaved;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
    virtual ~BSISoundDescriptor();
};

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class BSSoundHandle
{
public:
    bool BSSoundHandle_IsValid() const;                             // IsValid
    bool Play();
    bool FadeOutAndRelease(unsigned short ausMilliseconds);

    unsigned int uiID;
    bool bAssumeSuccess;
    unsigned int eState;
};

class BSAudioManager
{
public:
    static BSAudioManager* BSAudioManager_QInstance();                 // QInstance
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afVolume, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Mute(bool abFade, unsigned short ausMilliseconds);

    BSISoundCategory* pCategory;
};

struct Holder;
void send_holder(Holder* apHolder, bool abFade, unsigned short ausMilliseconds);   // BSSoundCategoryHandle::Unmute (folded)

class BGSReverbParameters;

namespace TESAudio
{
    void SetReverbOverride(BGSReverbParameters* apReverb);
    void ClearReverbOverride();
}

// src: PC_PDB_2019 (BGSSoundDescriptorForm: its descriptor at 0x20)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

class TESFullNameStandIn
{
public:
    virtual ~TESFullNameStandIn();
    void* pName;
};

// src: PC_PDB_2019 (BGSSoundCategory: its sound category at 0x30, flags at 0x60)
class BGSSoundCategory : public TESForm, public TESFullNameStandIn, public BSISoundCategory
{
public:
    enum
    {
        kMuteWhenSubmerged = 1
    };

    bool QDeleted() const { return (iFormFlags >> 5) & 1; }

    char cPad38[0x60 - 0x38];
    unsigned int uiFlags;   // 60
};

// src: PC_PDB_2019 (BGSDefaultObjectManager: the underwater loop and reverb objects)
class BGSDefaultObjectManager
{
public:
    char cPad00[0x650];
    BGSSoundDescriptorForm* pUnderwaterLoop;   // 650
    BGSReverbParameters* pUnderwaterReverb;    // 658
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class TESDataHandler
{
public:
    char cPad00[0xcf8];
    BSTArray<BGSSoundCategory*> kSoundCategories;   // cf8
};

extern TESDataHandler* DAT_1458cf080;   // the data handler
extern BSSoundHandle DAT_143749fd8;     // the underwater loop

class BGSWaterAudio
{
public:
    void SetUnderWater(bool abUnderwater);
};

// The lambda in SetUnderWater: mutes or unmutes one category that is muted under water.
struct MuteSubmergedCategory
{
    MuteSubmergedCategory(bool& arbUnderwater) : rbUnderwater(arbUnderwater) {}
    __forceinline bool operator()(BGSSoundCategory* apCategory) const
    {
        if (!apCategory->QDeleted() && (apCategory->uiFlags & BGSSoundCategory::kMuteWhenSubmerged))
        {
            BSSoundCategoryHandle kHandle(apCategory);
            if (rbUnderwater)
                kHandle.Mute(true, 100);
            else
                send_holder(reinterpret_cast<Holder*>(&kHandle), true, 100);
        }
        return true;
    }
    bool& rbUnderwater;
};

// src: PC_PDB_2019 0x1407d3f20
void BGSWaterAudio::SetUnderWater(bool abUnderwater)
{
    MemoryContextScope kScope(0x2f);
    if (abUnderwater)
    {
        BGSSoundDescriptorForm* pLoop = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pUnderwaterLoop;
        if (pLoop && !DAT_143749fd8.BSSoundHandle_IsValid())
        {
            BSAudioManager::BSAudioManager_QInstance()->GetSoundHandle(DAT_143749fd8, *pLoop, 0.0f, 0x10, 0);
            DAT_143749fd8.Play();
        }
        TESAudio::SetReverbOverride(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pUnderwaterReverb);
    }
    else
    {
        DAT_143749fd8.FadeOutAndRelease(100);
        TESAudio::ClearReverbOverride();
    }
    MuteSubmergedCategory kMute(abUnderwater);
    DAT_1458cf080->kSoundCategories.ForEach(kMute);
}
}   // namespace f4m_1407d3f20

// @f4 0x1407d4680
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<108> >::ConditionalRemove<<lambda_aa0ff58c8be2cc8e97e483cf68e38931> >   bstarray.h:614
namespace f4m_1407d4690 {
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
    // A copy of its own: an iterator passed by value goes out as a copy in memory (the call to RemoveFast shows it).
    BSTArrayIterator(const BSTArrayIterator& arOther) : pEntry(arOther.pEntry) {}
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

    // Removes items, keeping the order.
    void Remove(unsigned int auiIndex, unsigned int auiCount)
    {
        if (auiCount == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            const unsigned int uiMoveCount = size - auiIndex - auiCount;
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, uiMoveCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(const iterator& aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter);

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

// The functor BGSWaterAudio hands to ConditionalRemove: drops the one point it was given and stops.  src: PC_PDB_2019
// (<lambda_aa0ff58c8be2cc8e97e483cf68e38931>; capture name inferred)
struct lambda_aa0ff58c8be2cc8e97e483cf68e38931
{
    BSContainer::ForEachResult operator()(NiPoint3& arPoint, bool& abShouldDelete) const
    {
        abShouldDelete = &arPoint == rpPoint;
        return abShouldDelete ? BSContainer::kStop : BSContainer::kContinue;
    }

    NiPoint3*& rpPoint;
};

// src: PC_PDB_2019 0x1407d4690
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108> >::ConditionalRemove<const lambda_aa0ff58c8be2cc8e97e483cf68e38931>(
    const lambda_aa0ff58c8be2cc8e97e483cf68e38931& aFunctor, bool abRemoveFast);
}   // namespace f4m_1407d4690
