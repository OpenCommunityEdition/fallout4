#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1425329b0
// BSPathEventManager::BSPathEventManager   bspatheventmanager.cpp:30
namespace f4m_1425329c0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern char DAT_1438a7b38[];            // "deadbeef" sentinel entry

struct ZeroSpinLock : BSSpinLock {
    ZeroSpinLock() throw() { owningThread = 0; lockCount = 0; }
};

struct EventSinkArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    EventSinkArray() throw() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};

struct BSPathEvent;

template<class Event> struct BSTEventSource {
    ZeroSpinLock lock;
    EventSinkArray registeredSinks;
    EventSinkArray pendingAdditions;
    EventSinkArray pendingRemovals;
    bool sending;
    BSTEventSource() throw() : sending(false) {}
};

class BSPathEventManager;
extern BSPathEventManager* DAT_145aa4700;       // BSPathEventManager::pinstanceS

struct BSTSingletonSDM_BSPathEventManager {
    char pad;
    BSTSingletonSDM_BSPathEventManager() throw();
};

// BSTHashMap<BSPathingRequest const*, BSTArray<unsigned int>*, BSTDefaultScatterTable>
struct PathingCallbackTable {
    PathingCallbackTable() throw() : tableA(0), tableB(0), tableC(0), tableEntries(DAT_1438a7b38), tableTail(0) {}
    char pad68[0xc];
    uint32_t tableA;                    // 0x74
    uint32_t tableB;                    // 0x78
    uint32_t tableC;                    // 0x7c
    void* tableEntries;                 // 0x80
    char pad88[8];
    void* tableTail;                    // 0x90
};

class BSPathEventManager : public BSTSingletonSDM_BSPathEventManager, public BSTEventSource<BSPathEvent>
{
public:
    BSPathEventManager() throw();
    virtual ~BSPathEventManager();

    PathingCallbackTable PathingCallbacks;      // 0x68
    uint32_t uiNextUniqueID;            // 0x98
};

inline BSTSingletonSDM_BSPathEventManager::BSTSingletonSDM_BSPathEventManager() throw()
{
    DAT_145aa4700 = static_cast<BSPathEventManager*>(this);
}

// src: PC_PDB_2019 0x1425329c0
BSPathEventManager::BSPathEventManager() throw()
    : uiNextUniqueID(0)
{
}
}   // namespace f4m_1425329c0

// @f4 0x142532d50
// BSPathEventManager::TriggerEvents   bspatheventmanager.cpp:79
namespace f4m_142532d60 {
class MemoryManager;
class BSPathingRequest;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void BSCRC32_GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self) throw();

struct BSPathEvent {
  unsigned int uiID;
  bool bResult;
};

template <class T> class BSTEventSource {
public:
  void Notify(const T& arEvent) throw();
  char data[0x58];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray() throw() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  static void operator delete(void* p) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), p, false);
  }
};

template <class K, class V> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry* next;
};

template <class K, class V> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<K, V> Entry;
  char policy[8];
  unsigned traits, capacity, freeCount, lastFree;
  Entry* sentinel;
  void* allocator;
  Entry* entries;
  static unsigned Hash(const K& key) throw() {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
    return hash;
  }
  __forceinline Entry* Find(const K& key) const throw() {
    unsigned hash = Hash(key);
    Entry* found = 0;
    if (entries) {
      Entry* entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const K& key, V& value) const throw() {
    Entry* entry = Find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool Remove(const K& key) throw() {
    unsigned hash = Hash(key);
    if (!entries)
      return false;
    Entry* entry = entries + (hash & (capacity - 1));
    if (!entry->next)
      return false;
    Entry* prev = 0;
    do {
      if (entry->key == key) {
        Entry* next = entry->next;
        if (next == sentinel) {
          if (prev)
            prev->next = sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
          next->next = 0;
        }
        ++freeCount;
        return true;
      }
      prev = entry;
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

class BSPathEventManager {
public:
  typedef BSTArray<unsigned int, BSTArrayHeapAllocator> CallbackArray;
  void TriggerEvents(const BSPathingRequest* apRequest, bool abResult);

  char vtableAndSingleton[0x10];
  BSTEventSource<BSPathEvent> source;
  BSTScatterTable<const BSPathingRequest*, CallbackArray*> PathingCallbacks;
  unsigned int uiNextUniqueID;
};

// src: PC_PDB_2019 0x142532d60
void BSPathEventManager::TriggerEvents(const BSPathingRequest* apRequest, bool abResult)
{
  if (apRequest) {
    CallbackArray* pcallbacks;
    if (PathingCallbacks.GetAt(apRequest, pcallbacks)) {
      if (pcallbacks) {
        BSPathEvent theEvent;
        theEvent.bResult = abResult;
        for (unsigned int i = 0; i < pcallbacks->size; ++i) {
          theEvent.uiID = static_cast<unsigned int*>(pcallbacks->data)[i];
          source.Notify(theEvent);
        }
        delete pcallbacks;
      }
      PathingCallbacks.Remove(apRequest);
    }
  }
}
}   // namespace f4m_142532d60

// @f4 0x1425337a0
// BSTEventSource<BSPathEvent>::~BSTEventSource<BSPathEvent>
namespace f4m_1425337b0 {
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
}   // namespace f4m_1425337b0

// @f4 0x142533ab0
// BSPathEventManager::`scalar deleting destructor'
namespace f4m_142533ac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathEventManager_dtor(void*, int);

void* BSPathEventManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathEventManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_142533ac0
