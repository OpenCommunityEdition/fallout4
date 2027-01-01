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
