#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>

// @f4 0x141355af0
// GameScript::SoundCallbackMgr::SoundCallbackMgr   bgsgamescriptsoundcallbackmgr.cpp:151
namespace f4m_141355b00 {
// Empty scatter table stored in the callback manager. Only its footprint and the
// fields the constructor clears are needed here.
// src: PDB 1.10.155 BSTScatterTable<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,...>,...>
struct ScatterTable
{
    char gapKernel;                 // 0x20
    unsigned int uiSize;            // 0x24
    unsigned int uiFree;            // 0x28
    unsigned int uiLastFree;        // 0x2c
    void* pTerminator;              // 0x30
    char gapAllocator;              // 0x38
    void* pTable;                   // 0x40
};

namespace GameScript
{

// Script sound callback manager singleton. src: PDB 1.10.155 GameScript::SoundCallbackMgr
struct SoundCallbackMgr
{
    const unsigned char* vftable;   // 0x00
    char gap8[4];                   // 0x08
    volatile BSSpinLock lock;       // 0x0c
    char gap14[0xc];                // 0x14
    ScatterTable waitingSounds;     // 0x20

    SoundCallbackMgr();             // src: PDB 1.10.155 GameScript::SoundCallbackMgr::SoundCallbackMgr
};

// Singleton instance slot. src: PDB 1.10.155 BSTSingletonSDMBase<...>::QInstancePtr::pinstanceS
extern SoundCallbackMgr* DAT_145add0c8;

// Class vftable. src: PDB 1.10.155 GameScript::SoundCallbackMgr::`vftable'
extern const unsigned char DAT_142d91220[];

// Shared empty-table terminator. src: PDB 1.10.155 BSTScatterTableKernel<...>::QTerminatorAddr::deadbeef
extern unsigned char DAT_143810e68[];

SoundCallbackMgr::SoundCallbackMgr()
{
    unsigned __int64* past = (unsigned __int64*)this + 1;
    if (past != nullptr)
        DAT_145add0c8 = (SoundCallbackMgr*)(past - 1);
    else
        DAT_145add0c8 = nullptr;
    vftable = DAT_142d91220;
    lock.owningThread = 0;
    lock.lockCount = 0;
    (void)lock;
    waitingSounds.uiSize = 0;
    waitingSounds.uiFree = 0;
    waitingSounds.pTerminator = DAT_143810e68;
    waitingSounds.uiLastFree = 0;
    waitingSounds.pTable = nullptr;
}

} // namespace GameScript
}   // namespace f4m_141355b00

// @f4 0x141355b50
// GameScript::SoundCallbackMgr::~SoundCallbackMgr   bgsgamescriptsoundcallbackmgr.cpp:155
namespace f4m_141355b60 {
// GameScript_SoundCallbackMgr_dtor: GameScript::SoundCallbackMgr destructor body: clears the callback table
// (running BSTScatterTableKernel_NoOpFunctor on each entry) and drops the global instance pointer.

namespace GameScript
{
    class SoundCallbackMgr;
}

struct SoundCallbackTable
{
    void BSTScatterTableBase_KillTable(void (*a_callback)(void*), bool a_clear);
};

void BSTScatterTableKernel_NoOpFunctor(void* a_entry);

extern GameScript::SoundCallbackMgr* DAT_145add0c8;

namespace GameScript
{
    class SoundCallbackMgr
    {
    public:
        virtual ~SoundCallbackMgr() {}

        void GameScript_SoundCallbackMgr_dtor();

        unsigned char pad08[0x18];
        SoundCallbackTable callbacks;
    };
}

void GameScript::SoundCallbackMgr::GameScript_SoundCallbackMgr_dtor()
{
    this->GameScript::SoundCallbackMgr::~SoundCallbackMgr();
    callbacks.BSTScatterTableBase_KillTable(BSTScatterTableKernel_NoOpFunctor, true);
    DAT_145add0c8 = 0;
}
}   // namespace f4m_141355b60

// @f4 0x141355e30
// GameScript::SoundCallbackMgr::SaveGame   bgsgamescriptsoundcallbackmgr.cpp:169
namespace f4m_141355e40 {
enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
struct BSStorage;
extern StorageError BSStorage_PrepareStreamBuffer(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs, flags;
  StreamBuffer *buffer;
  bool buffered;
  template <class T> StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

struct StoredValue {
  void *header;
  void *payload;
};
struct Entry {
  unsigned key;
  StoredValue *value;
  Entry *next;
};
struct SoundCallbackMgr;
struct Iterator {
  enum Position { First, End };
  Iterator(const SoundCallbackMgr &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  Entry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};

struct SoundCallbackMgr {
  void *methods;
  unsigned refs;
  BSSpinLock lock;
  unsigned state;
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
inline Iterator::Iterator(const SoundCallbackMgr &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.entries) {
      limit = t.entries + t.capacity;
      entry = t.entries;
      skip();
    }
  } else {
    entry = t.entries ? t.entries + t.capacity : 0;
    limit = entry;
  }
}

extern void BSSpinLock_Lock(BSSpinLock *, const char *);
struct ScopedLock {
  BSSpinLock *lock;
  ScopedLock(BSSpinLock &object) : lock(&object) { BSSpinLock_Lock(lock, 0); }
  void release() {
    if (lock) {
      long n = lock->lockCount;
      long left = n - 1;
      if (!left) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&lock->lockCount, left, n);
      } else
        _InterlockedDecrement((long *)&lock->lockCount);
    }
  }
};
inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->storage.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}
extern bool GameScript_SaveSuspendedScriptArray(BSStorage *, void *const *);
bool GameScript_SoundCallbackMgr_SaveGame(SoundCallbackMgr *table, BSStorage *output) {
  ScopedLock locker(table->lock);
  bool success = output->put(table->capacity - table->freeCount) == Written;
  if (success) {
    bool completed = true;
    Iterator current(*table, Iterator::First);
    Iterator end(*table, Iterator::End);
    enum VisitResult { Stop, Continue };
    VisitResult action = Continue;
    auto reserve = [output](StorageSize count) -> StorageError {
      StorageError error = Written;
      if (output->buffer->remaining() < count) {
        error = flush(output);
        if (error == Written && output->buffer->remaining() < count)
          error = NoSpace;
      }
      return error;
    };
    while (current != end && action == Continue) {

      bool entryWritten;
      if (completed) {
        unsigned value = current->key;
        StorageError error = Written;
        if (output->buffered && output->buffer) {
          error = reserve(sizeof(value));
          if (error == Written) {
            StreamBuffer *active = output->buffer;
            *reinterpret_cast<unsigned *>(active->cursor) = value;
            active->cursor += sizeof(value);
          }
        } else
          error = output->write(sizeof(value), &value);
        entryWritten = error == Written && current->value &&
                       GameScript_SaveSuspendedScriptArray(output, &current->value->payload);
      } else
        entryWritten = false;
      completed = entryWritten;
      action = completed ? Continue : Stop;
      ++current;
    }
    success = completed;
  }
  locker.release();
  return success;
}
}   // namespace f4m_141355e40

// @f4 0x1413565b0
// GameScript::SoundCallbackMgr::SoundCompletionCallback   bgsgamescriptsoundcallbackmgr.cpp:162
namespace f4m_1413565c0 {
void GameScript_SoundCallbackMgr_SoundCompletionCallback(void* soundId, bool completed);

namespace GameScript {
class SoundCallbackMgr
{
    friend void f4m_1413565c0::GameScript_SoundCallbackMgr_SoundCompletionCallback(void* soundId, bool completed);
private:
    void HandleSoundCompletion(unsigned int soundId, bool completed);
};
}
extern GameScript::SoundCallbackMgr* DAT_145add0c8;     // the sound callback manager

// Completion callback given to BSSoundHandle: the user data is the id of the sound.
void GameScript_SoundCallbackMgr_SoundCompletionCallback(void* soundId, bool completed)
{
    DAT_145add0c8->HandleSoundCompletion(static_cast<unsigned int>(reinterpret_cast<uintptr_t>(soundId)), completed);
}
}   // namespace f4m_1413565c0

// @f4 0x1413565d0
// GameScript::SoundMgrInternal::WaitingOnSoundScripts::ResumeAllScripts   bgsgamescriptsoundcallbackmgr.cpp:52
namespace f4m_1413565e0 {
struct Object_1413565e0;
struct Object2_1413565e0;
struct Object3_1413565e0;
struct Object4_1413565e0;
struct Object5_1413565e0;
struct Object6_1413565e0;
struct Object7_1413565e0;

struct Object_1413565e0
{
    uint8_t pad0[0x8];
    Object5_1413565e0* m8; 
    uint8_t pad10[0x8];
    unsigned int m18; 
};

struct Object2_1413565e0
{
    int m0; 
    uint8_t pad4[0x4];
    Object3_1413565e0* m8; 
};

struct Object3_1413565e0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188(int, void*);
};

struct Object4_1413565e0
{
    uint8_t pad0[0x10];
    int m10; 
};

struct Object5_1413565e0
{
    uint8_t pad0[0x8];
    unsigned char m8; 
};

struct Object6_1413565e0
{
    Object7_1413565e0* m0; 
};

struct Object7_1413565e0
{
    virtual void unk0(int);
    int m8; 
};


void BSTArrayHeapAllocator_Deallocate(Object4_1413565e0*);

void SoundMgrInternal_WaitingOnSoundScripts_ResumeAllScripts(Object_1413565e0* apArg1, void* apArg2)
{
    for (unsigned int index = 0; index < apArg1->m18; ++index)
    {
        Object2_1413565e0* sub = (Object2_1413565e0*)((uint8_t*)apArg1->m8 + (((unsigned __int64)index) << 4));
        sub->m8->unk188(sub->m0, apArg2);
    }
    Object6_1413565e0* value12 = (Object6_1413565e0*)apArg1->m8;
    Object4_1413565e0* value13 = (Object4_1413565e0*)&apArg1->m8;
    unsigned __int64 value14 = (unsigned __int64)apArg1;
    if (apArg1->m8 != 0)
    {
        Object4_1413565e0* sub2 = (Object4_1413565e0*)&apArg1->m8;
        Object6_1413565e0* value10 = (Object6_1413565e0*)apArg1->m8;
        unsigned __int64 value11 = (unsigned __int64)apArg1;
        if (sub2->m10 != 0)
        {
            void* value5 = &apArg1->m8->m8;
            int value6 = sub2->m10;
            Object6_1413565e0* cur2 = (Object6_1413565e0*)value5;
            unsigned __int64 cur3 = (unsigned int)value6;
            do
            {
                if (cur2->m0 != 0)
                {
                    Object7_1413565e0* value9 = cur2->m0;
                    if (_InterlockedDecrement((long*)&cur2->m0->m8) == 0)
                    {
                        value9->unk0(1);
                    }
                }
                cur2 = (Object6_1413565e0*)((uint8_t*)cur2 + 0x10);
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value10 = cur2;
            value11 = cur3;
        }
        BSTArrayHeapAllocator_Deallocate(sub2);
        sub2->m10 = 0;
        value12 = value10;
        value13 = sub2;
        value14 = value11;
    }
}
}   // namespace f4m_1413565e0

// @f4 0x1413566b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:606
namespace f4m_1413566c0 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_destructor(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_1413566c0(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1413566c0

// @f4 0x1413567b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterT   bstscattertable.h:1520
namespace f4m_1413567c0 {
int SoundMgrInternal_SaveSoundCallbacksFunctor_op_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = SoundMgrInternal_SaveSoundCallbacksFunctor_op_call(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_1413567c0

// @f4 0x141356850
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:342
namespace f4m_141356860 {
struct Entry141356860 {
    uint32_t key;
    uint32_t unk04;
    uint8_t value[0x8];
    Entry141356860* next;
};

struct Table141356860 {
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[0x8];
    Entry141356860* sentinel;
};

struct Result141356860;

void BSTSmartPointer_op_assign(Result141356860* result, void* value);

// Finds the key in the hash table and, when present, copies its value into result.
bool BSTScatterTableKernel_GetAt(Table141356860* table, Entry141356860* entries, uint32_t hash, const uint32_t* key,
                   Result141356860* result)
{
    Entry141356860* found = nullptr;
    if (entries) {
        Entry141356860* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool present = found != nullptr;
    if (present)
        BSTSmartPointer_op_assign(result, found->value);
    return present;
}
}   // namespace f4m_141356860

// @f4 0x1413568c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterT   bstscattertable.h:962
namespace f4m_1413568d0 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_14134e0a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_14134e0a0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref_14134e0a0 {
    volatile long refCount;
};

extern "C" uint32_t BSTScatterTableBase_KillTable(Cls_14134e0a0* self, void (*fn)(void*, void**), uint8_t flag)
{
    void* rdi = self->unk20;
    uint32_t r14 = 0;
    uint8_t r12 = flag;
    if (rdi != nullptr) {
        uint32_t ebp = self->unk04;
        if (ebp != 0) {
            do {
                --ebp;
                Entry_14134e0a0* entry = reinterpret_cast<Entry_14134e0a0*>(rdi);
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref_14134e0a0*>(rbx)->refCount) == 0) {
                            BSTArray_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (DAT_1438cce00 != 2) {
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
                        }
                    }
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
            } while (ebp != 0);
        }
        if (r12 != 0) {
            void* rbx = self->unk20;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
            self->unk04 = r14;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace f4m_1413568d0

// @f4 0x1413569d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:438
namespace f4m_1413569e0 {
struct RefObj_1413569e0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_dtor(uint64_t* m);
}

struct SmartPtr_1413569e0 {
    RefObj_1413569e0* ptr;

    __forceinline SmartPtr_1413569e0& operator=(const SmartPtr_1413569e0& other) {
        RefObj_1413569e0* old = ptr;
        RefObj_1413569e0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArray_dtor(&old->member08);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1413569e0(const SmartPtr_1413569e0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1413569e0 {
    uint32_t key;
    SmartPtr_1413569e0 value;
    ScatterEntry_1413569e0* next;

    ScatterEntry_1413569e0(const uint32_t& newKey, const SmartPtr_1413569e0& newValue, ScatterEntry_1413569e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1413569e0;
extern ScatterEntry_1413569e0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1413569e0* table, ScatterEntry_1413569e0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1413569e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1413569e0* sentinel;

    bool SetAt(ScatterEntry_1413569e0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1413569e0* value);
};

// src: PC_PDB_2019 0x1413569e0
bool ScatterTable_1413569e0::SetAt(ScatterEntry_1413569e0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_1413569e0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1413569e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1413569e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1413569e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1413569e0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1413569e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1413569e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1413569e0), entry, sizeof(ScatterEntry_1413569e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1413569e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1413569e0

// @f4 0x141356bb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterT   bstscattertable.h:1058
namespace f4m_141356bc0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_141356bc0

// @f4 0x141356e20
// GameScript::SoundMgrInternal::WaitingOnSoundScripts::WaitingOnSoundScripts   bgsgamescriptsoundcallbackmgr.cpp:25
namespace f4m_141356e30 {
// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);

// A BSTArray: its heap block and its count, each built by its own constructor.
struct Array_141356e30
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array_141356e30* Init()
	{
		BSTArrayHeapAllocator_ctor(&m_allocator);
		BSTArrayBase_ctor(&m_base);
		return this;
	}
};

// A 32-bit value followed by a BSTArray.
struct CountedArray_141356e30
{
	int32_t         m_value;  // 00
	Array_141356e30 m_array;  // 08

	CountedArray_141356e30* SoundMgrInternal_WaitingOnSoundScripts_ctor();
};

// Constructor: the value cleared, then the empty array.
CountedArray_141356e30* CountedArray_141356e30::SoundMgrInternal_WaitingOnSoundScripts_ctor()
{
	m_value = 0;
	m_array.Init();
	return this;
}
}   // namespace f4m_141356e30

// @f4 0x141356ed0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<unsigned int,BSTS
namespace f4m_141356ee0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTArray_dtor((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_141356ee0

// @f4 0x141356f30
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned   bstscattertable.h:73
namespace f4m_141356f40 {
// BSTScatterTableEntry_dtor: clears the cached pointer and drops the shared block's reference; the last
// reference tears down the payload and returns the block to the small-block pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedPayload
{
    void BSTArray_dtor();
};

struct SharedBlock
{
    long refCount;
    unsigned char pad04[0x4];
    SharedPayload payload;
};

struct SharedHandle
{
    void BSTScatterTableEntry_dtor();

    void* unk00;
    SharedBlock* block;
    void* cached;
};

void SharedHandle::BSTScatterTableEntry_dtor()
{
    SharedBlock* shared = block;
    cached = 0;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->payload.BSTArray_dtor();
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, shared, 0);
    }
}
}   // namespace f4m_141356f40

// @f4 0x141356fe0
// BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefC   bstsmartpointer.h:165
namespace f4m_141356ff0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArray_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTArray_dtor((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_141356ff0

// @f4 0x141357080
// BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141357090 {
// BSTSmartPointer_op_assign: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with BSTArray_dtor; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void BSTArray_dtor(ObjectMember* member);   // the member's destructor

struct CountedObject
{
    ~CountedObject() { BSTArray_dtor(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_op_assign(const CountedPointer& other);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_op_assign(const CountedPointer& other)
{
    CountedObject* ptr = other._ptr;
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_141357090

// @f4 0x1413571b0
// GameScript::SoundMgrInternal::SaveSoundCallbacksFunctor::operator()   bgsgamescriptsoundcallbackmgr.cpp:92
namespace f4m_1413571c0 {
// src: PC_PDB_2019 0x1413571c0
// Game/Script/EventHandlers/BGSGameScriptSoundCallbackMgr.cpp

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSStorage, reduced to the stream buffer used by the inline writers)
class BSStorage
{
public:
    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace GameScript
{
    struct SuspendedScript;

    bool SaveSuspendedScriptArray(BSStorage& arStorage, const BSTArray<SuspendedScript, BSTArrayHeapAllocator>& arArray);

    namespace SoundMgrInternal
    {
        // src: PC_PDB_2019
        class WaitingOnSoundScripts
        {
        public:
            uint32_t uiRefCount;                                        // 00
            BSTArray<SuspendedScript, BSTArrayHeapAllocator> Scripts;   // 08
        };
    }
}

// src: PC_PDB_2019
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript
{
    namespace SoundMgrInternal
    {
        // src: PC_PDB_2019
        class SaveSoundCallbacksFunctor
        {
        public:
            BSContainer::ForEachResult operator()(unsigned int auiSoundID, const BSTSmartPointer<WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>& akWaiting);

            bool bSuccess;          // 00
            BSStorage& rkStorage;   // 08
        };

        BSContainer::ForEachResult SaveSoundCallbacksFunctor::operator()(unsigned int auiSoundID, const BSTSmartPointer<WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>& akWaiting)
        {
            bSuccess = bSuccess && rkStorage.SaveData(auiSoundID);
            bSuccess = bSuccess && akWaiting && SaveSuspendedScriptArray(rkStorage, akWaiting->Scripts);
            return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
        }
    }
}
}   // namespace f4m_1413571c0

// @f4 0x141357270
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141357280 {
class MemoryManager;

struct SharedValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct SharedValueArrayControl {
    volatile long referenceCount;
    SharedValueArray array;
};

struct SharedValueArrayOwner {
    void* unknown00;
    SharedValueArrayControl* control;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSTArray_dtor(SharedValueArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
SharedValueArrayOwner* DestroySharedValueArrayOwner(SharedValueArrayOwner* owner, uint32_t flags)
{
    SharedValueArrayControl* control = owner->control;
    owner->value = nullptr;
    if (control && _InterlockedDecrement(&control->referenceCount) == 0) {
        BSTArray_dtor(&control->array);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, control, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_141357280

// @f4 0x141357320
// GameScript::SoundCallbackMgr::`scalar deleting destructor'
namespace f4m_141357330 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d91220[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145add0c8;
void* BSTScatterTableBase_KillTable(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_SoundCallbackMgr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d91220;
    BSTScatterTableBase_KillTable(&apArg1->m20, BSTScatterTableKernel_NoOpFunctor, 1);
    DAT_145add0c8 = 0;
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
}   // namespace f4m_141357330

// @f4 0x1413573a0
// GameScript::SoundMgrInternal::WaitingOnSoundScripts::`scalar deleting destructor'
namespace f4m_1413573b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_dtor(void*, int);

void* SoundMgrInternal_WaitingOnSoundScripts_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTArray_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1413573b0

// @f4 0x141357410
// GameScript::SoundMgrInternal::WaitingOnSoundScripts::AddWaitingScript   bgsgamescriptsoundcallbackmgr.cpp:31
namespace f4m_141357420 {
// SoundMgrInternal_WaitingOnSoundScripts_AddWaitingScript: appends a (key, counted reference) entry to the array.

struct EntryObject
{
    virtual void DeleteThis(unsigned int a_flags) throw();

    long refCount;
};

struct EntryObjectPtr
{
    explicit EntryObjectPtr(EntryObject* a_object) throw() : ptr(a_object)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    EntryObjectPtr(const EntryObjectPtr& a_other) throw() : ptr(a_other.ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~EntryObjectPtr() throw()
    {
        EntryObject* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    EntryObject* ptr;
};

struct KeyedEntry
{
    KeyedEntry(unsigned int a_key, const EntryObjectPtr& a_object) throw() : key(a_key), object(a_object) {}

    unsigned int key;
    EntryObjectPtr object;
};

struct KeyedEntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct KeyedEntryList
{
    void SoundMgrInternal_WaitingOnSoundScripts_AddWaitingScript(unsigned int a_key, EntryObject* a_object);

    void* unk00;
    KeyedEntryArray entries;
};

void KeyedEntryList::SoundMgrInternal_WaitingOnSoundScripts_AddWaitingScript(unsigned int a_key, EntryObject* a_object)
{
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    {
        KeyedEntryArray* list = &entries;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
        uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(KeyedEntry));
        KeyedEntry* entry = static_cast<KeyedEntry*>(list->allocator.data) + index;
        if (entry) {
            entry->key = a_key;
            entry->object.ptr = a_object;
            if (a_object) {
                _InterlockedIncrement(&a_object->refCount);
            }
        }
    }
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->DeleteThis(1);
    }
}
}   // namespace f4m_141357420

// @f4 0x1413574a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >:   bstscattertable.h:1665
namespace f4m_1413574b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413574b0

// @f4 0x141357590
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >:   bstscattertable.h:1666
namespace f4m_1413575a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413575a0

// @f4 0x141357620
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:301
namespace f4m_141357630 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141357630

// @f4 0x141357680
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterT   bstscattertable.h:1133
namespace f4m_141357690 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141357690

// @f4 0x141357720
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:236
namespace f4m_141357730 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141357730

// @f4 0x141357810
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:148
namespace f4m_141357820 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141357820

// @f4 0x141357820
// BSTSingletonSDM<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_141357830 {
extern void* DAT_145add0c8;

void* BSTSingletonSDM_QInstance()
{
    return DAT_145add0c8;
}
}   // namespace f4m_141357830

// @f4 0x141357830
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr> > >::QInstance   bstsingleton.h:138
namespace f4m_141357840 {
extern void* DAT_145add0c8;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145add0c8;
}
}   // namespace f4m_141357840

// @f4 0x141357840
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141357850 {
extern char DAT_145add0c8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145add0c8;
}
}   // namespace f4m_141357850

// @f4 0x141357850
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_141357860 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141357860

// @f4 0x141357860
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141357870 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_141357870

// @f4 0x141357870
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<G   bsthashmap.h:309
namespace f4m_141357880 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141357880

// @f4 0x141357880
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterT   bstscattertable.h:1243
namespace f4m_141357890 {
struct Record_141357890
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_141357890* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141357890

// @f4 0x141357890
// GameScript::SoundMgrInternal::SaveSoundCallbacksFunctor::QSuccess   bgsgamescriptsoundcallbackmgr.cpp:85
namespace f4m_1413578a0 {
unsigned char SoundMgrInternal_SaveSoundCallbacksFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1413578a0

// @f4 0x1413578a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:163
namespace f4m_1413578b0 {
extern char DAT_143810e68;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143810e68;
}
}   // namespace f4m_1413578b0

// @f4 0x1413578b0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1413578c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413578c0

// @f4 0x1413578c0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1413578d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413578d0

// @f4 0x1413578d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterT   bstscattertable.h:916
namespace f4m_1413578e0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1413578e0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_1413578e0* next;
};

struct Table_FUN_1413578e0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1413578e0* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_1413578e0* table, Entry_FUN_1413578e0* entries, unsigned int hash, Entry_FUN_1413578e0* source);

void BSTScatterTableBase_Rehash(Table_FUN_1413578e0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1413578e0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1413578e0* entries = (Entry_FUN_1413578e0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1413578e0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1413578e0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1413578e0

// @f4 0x1413579e0
// BSTSmartPointerIntrusiveRefCount<GameScript::SoundMgrInternal::WaitingOnSoundScripts>::Release   bstsmartpointer.h:428
namespace f4m_1413579f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTArray_dtor(void* member);

class SharedData_1413579f0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;     // 0x00
    char pad04[4];
    char member08[0x10];        // 0x08
};

void BSTSmartPointerIntrusiveRefCount_Release(SharedData_1413579f0* data)
{
    if (data && _InterlockedDecrement(&data->refCount) == 0)
    {
        BSTArray_dtor(data->member08);
        delete data;
    }
}
}   // namespace f4m_1413579f0

// @f4 0x141357a30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<G   bsthashmap.h:238
namespace f4m_141357a40 {
struct UnkMap_141357a40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141357a40
{
    uint64_t unk00;
    UnkMap_141357a40 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_141357a40* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_141357a40* a_this, const uint32_t* a_key)
{
    UnkMap_141357a40* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141357a40

// @f4 0x141357a80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:691
namespace f4m_141357a90 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_141357a90

// @f4 0x141357aa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterT   bstscattertable.h:1159
namespace f4m_141357ab0 {
struct UnkMap_141357ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_141357ab0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_141357ab0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141357ab0

// @f4 0x141357b00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatte   bstscattertable.h:370
namespace f4m_141357b10 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141357b10

// @f4 0x141357c50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterT   bstscattertable.h:1077
namespace f4m_141357c60 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141357c60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141357c60* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_141357c60* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_141357c60* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_141357c60

// @f4 0x142ad46b0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad46c0 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad46c0

// @f4 0x142ad46e0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad46f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad46f0

// @f4 0x142ad4710
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad4720 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad4720

// @f4 0x142ad4740
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad4750 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad4750

// @f4 0x142ad4770
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad4780 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad4780

// @f4 0x142ad47a0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad47b0 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad47b0

// @f4 0x142bf7a70
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7a80 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by BSScript_Constants_destroy_sBaseObjectNameC.
void BSScript_Constants_destroy_sBaseObjectNameC()
{
    BSFixedString_dtor(&sBaseObjectNameC_f);
}
}   // namespace f4m_142bf7a80

// @f4 0x142bf7a80
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7a90 {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_f;

void BSScript_Constants_destroy_sEmptyStateNameC()
{
    BSFixedString_dtor(&sEmptyStateNameC_f);
}
}   // namespace f4m_142bf7a90

// @f4 0x142bf7a90
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7aa0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by BSScript_Constants_destroy_sSelfVarNameC.
void BSScript_Constants_destroy_sSelfVarNameC()
{
    BSFixedString_dtor(&sSelfVarNameC_f);
}
}   // namespace f4m_142bf7aa0

// @f4 0x142bf7aa0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7ab0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by BSScript_Constants_destroy_sStateVarNameC.
void BSScript_Constants_destroy_sStateVarNameC()
{
    BSFixedString_dtor(&sStateVarNameC_f);
}
}   // namespace f4m_142bf7ab0

// @f4 0x142bf7ab0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7ac0 {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_f;

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f);
}
}   // namespace f4m_142bf7ac0

// @f4 0x142bf7ac0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf7ad0 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by ScriptShared_destroy_sUserFlagConditional.
void ScriptShared_destroy_sUserFlagConditional()
{
    BSFixedString_dtor(&sUserFlagConditional_f);
}
}   // namespace f4m_142bf7ad0
