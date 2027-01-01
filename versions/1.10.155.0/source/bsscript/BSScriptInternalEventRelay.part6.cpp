#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x142795350
// BSScript::Internal::EventRelay::RemoveAllRelays   bsscriptinternaleventrelay.cpp:221
namespace f4m_142795360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
void BSScript_Object_IncRef(void*);
int BSScript_Object_DecRef(void*);
__declspec(noalias) void BSTScatterTableBase_ConditionalRemoveImpl(void*, void*);

void Internal_EventRelay_RemoveAllRelays(void* a, void* b)
{
    void* p = *(void**)b;
    if (p != 0)
    {
        BSScript_Object_IncRef(p);
    }
    BSTScatterTableBase_ConditionalRemoveImpl((uint8_t*)a + 0x10, &p);
    void* q = p;
    if (q != 0)
    {
        int r = BSScript_Object_DecRef(q);
        if (r == 0)
        {
            BSScript_Object_dtor(q);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, q, 0);
        }
    }
}
}   // namespace f4m_142795360

// @f4 0x142795610
// BSScript::Internal::EventRelay::PreSave   bsscriptinternaleventrelay.cpp:326
namespace f4m_142795620 {
extern "C" void Internal_WritableStringTable_AddToStringTable(void* a, void* b);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

struct SaveLoadInterface;

struct SaveLoadInterfaceVtbl {
    uint64_t pad[0xa0 / 8];
    void* (*getScriptObject)(SaveLoadInterface* self);
};

struct SaveLoadInterface {
    SaveLoadInterfaceVtbl* vtbl;
};

struct Relay {
    Table events;
};

void Internal_EventRelay_PreSave(const Relay* relay, SaveLoadInterface* arSaveLoadInterface)
{
    TableIterator it = relay->events.begin();
    TableIterator last = relay->events.end();
    while (it != last) {
        SaveLoadInterfaceVtbl* vtbl = arSaveLoadInterface->vtbl;
        void* scriptObject = vtbl->getScriptObject(arSaveLoadInterface);
        Internal_WritableStringTable_AddToStringTable(scriptObject, it.cur);
        ++it;
    }
}
}   // namespace f4m_142795620

// @f4 0x1427956c0
// BSScript::Internal::EventRelay::Save   bsscriptinternaleventrelay.cpp:352
namespace f4m_1427956d0 {
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
  void *pStart;
  void *pEnd;
  char *pCurrent;
};
} // namespace BSStorageDefs
class BSIntrusiveRefCounted {
public:
  unsigned int uiRefCount;
};
class BSStorage {
public:
  virtual ~BSStorage();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void FUN_vslot4();
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const void *apData);

  BSStorageDefs::ErrorCode WriteData(unsigned __int64 auiSize, const void *apData) {
    BSStorageDefs::ErrorCode eResult;
    if (UseStreamBuffer && upStreamBuffer) {
      eResult = PrepareStreamBuffer(auiSize);
      if (eResult == BSStorageDefs::kSuccess) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<unsigned int *>(pBuffer->pCurrent) = *static_cast<const unsigned int *>(apData);
        pBuffer->pCurrent += auiSize;
      }
    } else {
      eResult = Write(auiSize, apData);
    }
    return eResult;
  }

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
  BSIntrusiveRefCounted kRefCount;
  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
namespace BSScript {
class Object;
class IVirtualMachine;
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
} // namespace BSScript

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

namespace BSScript {
namespace Internal {
class EventRelay : public BSIntrusiveRefCounted {
public:
  class TargetList;
  // Writes each event's target list; the result is kept in the functor.
  class SaveRelayFunctor {
  public:
    SaveRelayFunctor(BSStorage &arStorage, const IVMSaveLoadInterface &arSaveLoadInterface)
        : pStorage(&arStorage), pSaveLoadInterface(&arSaveLoadInterface), bResult(true) {}
    BSContainer::ForEachResult operator()(const BSFixedString &arEventName, const BSTSmartPointer<TargetList> &arspTargets);
    bool QResult() const { return bResult; }

  private:
    BSStorage *pStorage;
    const IVMSaveLoadInterface *pSaveLoadInterface;
    bool bResult;
  };

  bool Save(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) const;

  BSTHashMap<BSFixedString, BSTSmartPointer<TargetList> > kEvents;
};

// src: PC_PDB_2019 0x1427956d0
bool EventRelay::Save(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) const {
  unsigned int uiCount = kEvents.QSize();
  bool bResult = arkStorage.WriteData(4, &uiCount) == BSStorageDefs::kSuccess;
  if (bResult) {
    SaveRelayFunctor kFunctor(arkStorage, akSaveLoadInterface);
    kEvents.ForEach(kFunctor);
    bResult = kFunctor.QResult();
  }
  return bResult;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_1427956d0

// @f4 0x142795f60
// BSScript::Internal::EventRelay::DumpEventsSentToObj   bsscriptinternaleventrelay.cpp:456
namespace f4m_142795f70 {
struct Params {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

int lambda_035a5b9a_op_call(Params* p, uint64_t* key, uint64_t* value);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

int Internal_EventRelay_DumpEventsSentToObj(Table* table, uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = a;
    p.b = b;
    p.c = c;
    p.d = d;
    p.e = e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = lambda_035a5b9a_op_call(&p, &it.cur->key, &it.cur->value);
        ++it;
    }
    return result;
}
}   // namespace f4m_142795f70

// @f4 0x142796030
// BSScript::Internal::EventRelay::RemoveObjectFunctor::operator()   bsscriptinternaleventrelay.cpp:137
namespace f4m_142796040 {
struct RemoveHint
{
};

struct SetEntry
{
    const void* key;
    SetEntry* next;
};

void BSCRC32_GenerateCRC(uint32_t& crc, const void* key, uint32_t seed);

// Scatter-table set of 8-byte keys.
struct KeySet
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SetEntry* sentinel;
    uint64_t unk18;
    SetEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt(SetEntry* table, uint32_t hash, const void* const& key, RemoveHint& hint);
    uint32_t size() const { return capacity - free; }
};

struct KeySetOwner
{
    uint8_t unk00[0x10];
    KeySet keys;
};

int EventRelay_RemoveObjectFunctor_op_call(const void* const& key, void* unused, KeySetOwner*& owner, bool& empty)
{
    empty = owner == 0;
    if (!empty)
    {
        KeySetOwner* current = owner;
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, key, 0);
        RemoveHint hint;
        current->keys.BSTScatterTableKernel_ConditionalRemoveAt(current->keys.entries, crc, key, hint);
        empty = owner->keys.size() == 0;
    }
    return 1;
}
}   // namespace f4m_142796040

// @f4 0x1427960b0
// BSScript::Internal::EventRelay::PreSaveRelayFunctor::operator()   bsscriptinternaleventrelay.cpp:152
namespace f4m_1427960c0 {
class Source_1427960c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void* Get();  // slot 20
};
void Internal_WritableStringTable_AddToStringTable(void* object, void* argument);

// Passes what slot 20 of the held source returns to Internal_WritableStringTable_AddToStringTable; answers 1.
uint32_t EventRelay_PreSaveRelayFunctor_op_call(Source_1427960c0** holder, void* argument)
{
    Internal_WritableStringTable_AddToStringTable((*holder)->Get(), argument);
    return 1;
}
}   // namespace f4m_1427960c0

// @f4 0x1427960f0
// BSScript::Internal::EventRelay::SaveRelayFunctor::operator()   bsscriptinternaleventrelay.cpp:162
namespace f4m_142796100 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> BSStorageDefs::ErrorCode Write(T akValue);
  template <class T> int WriteData(T value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> struct BSTSmartPointer {
  T *ptr;
};

namespace BSScript {
class Object;
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
} // namespace Internal

class IVMSaveLoadInterface {
public:
  virtual void s0() = 0;
  virtual void s1() = 0;
  virtual void s2() = 0;
  virtual void s3() = 0;
  virtual void s4() = 0;
  virtual void s5() = 0;
  virtual void s6() = 0;
  virtual void s7() = 0;
  virtual void s8() = 0;
  virtual void s9() = 0;
  virtual void s10() = 0;
  virtual void s11() = 0;
  virtual void s12() = 0;
  virtual void s13() = 0;
  virtual void s14() = 0;
  virtual void s15() = 0;
  virtual void s16() = 0;
  virtual void s17() = 0;
  virtual void s18() = 0;
  virtual Internal::WritableStringTable &GetWritableStringTable() const = 0;
};
} // namespace BSScript

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

struct TargetEntry {
  ObjectPtr key;
  TargetEntry *next;
};

struct TargetIterator {
  TargetEntry *cur;
  TargetEntry *limit;
};

struct TargetSet {
  __forceinline TargetIterator Begin() const {
    TargetIterator it = {0, 0};
    if (entries) {
      it.limit = entries + capacity;
      it.cur = entries;
      bool found = false;
      while (!found && it.cur < it.limit) {
        if (it.cur->next)
          found = true;
        else
          ++it.cur;
      }
    }
    return it;
  }

  __forceinline TargetIterator End() const {
    TargetIterator it;
    if (entries) {
      it.limit = entries + capacity;
      it.cur = it.limit;
    } else {
      it.cur = 0;
      it.limit = 0;
    }
    return it;
  }

  template <class F> __forceinline void ForEach(F &f) const {
    int result = 1;
    TargetIterator it = Begin();
    TargetIterator end = End();
    while (it.cur != end.cur && result == 1) {
      result = f(it.cur->key);
      do {
        ++it.cur;
      } while (it.cur < it.limit && !it.cur->next);
    }
  }

  uint64_t pad00;
  uint32_t pad08;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t good;
  void *sentinel;
  void *allocator;
  TargetEntry *entries;
};

namespace BSScript {
namespace Internal {
class EventRelay {
public:
  struct TargetList {
    unsigned references;
    unsigned pad04;
    TargetSet kTargets;
  };

  struct SaveRelayFunctor {
    BSContainer::ForEachResult operator()(const BSFixedString &asEventName,
                                          const BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> &apTargetList);

    BSStorage &rkStorage;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    bool bSuccess;
  };
};

namespace {
struct SaveTargetFunctor;
}
extern int Internal_SaveTargetFunctor_op_call(SaveTargetFunctor *self, const ObjectPtr &akObj);
namespace {
struct SaveTargetFunctor {
  BSStorage *pStorage;
  const IVMSaveLoadInterface *pInterface;
  bool bSuccess;
  BSContainer::ForEachResult operator()(const ObjectPtr &akObj) { return static_cast<BSContainer::ForEachResult>(Internal_SaveTargetFunctor_op_call(this, akObj)); }
};
} // namespace
} // namespace Internal
} // namespace BSScript

// src: PC_PDB_2019 0x142796100
BSContainer::ForEachResult BSScript::Internal::EventRelay::SaveRelayFunctor::operator()(
    const BSFixedString &asEventName, const BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> &apTargetList) {
  bSuccess = bSuccess && kSaveLoadInterface.GetWritableStringTable().WriteString(rkStorage, asEventName);
  if (apTargetList.ptr) {
    bSuccess = bSuccess && rkStorage.Write<unsigned int>(apTargetList.ptr->kTargets.capacity - apTargetList.ptr->kTargets.freeCount) == 0;
    SaveTargetFunctor ksaveFunctor;
    ksaveFunctor.pStorage = &rkStorage;
    ksaveFunctor.pInterface = &kSaveLoadInterface;
    ksaveFunctor.bSuccess = true;
    apTargetList.ptr->kTargets.ForEach(ksaveFunctor);
  } else {
    bSuccess = bSuccess && rkStorage.WriteData(0u) == 0;
  }
  return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace f4m_142796100

// @f4 0x1427966e0
// <lambda_52f4adbee5e1ab1b20c95afc65b99ad1>::operator()   bsscriptinternaleventrelay.cpp:275
namespace f4m_1427966f0 {
struct SmartPtr {
    void* object; // +0x0
};

struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual unsigned char s31(__int64, __int64, int, __int64, unsigned char);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual unsigned char s23(__int64, __int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual __int64 s53();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
    virtual unsigned char s2(__int64);
};

static __forceinline unsigned char DoPolicyCall(vc0* policy, SmartPtr* typePtr, void* name, int zero, SmartPtr* args, unsigned char flag)
{
    return policy->s31((__int64)typePtr->object, (__int64)name, zero, (__int64)args->object, flag);
}

extern "C" void (*DAT_142c178d0[])();
static __forceinline __declspec(noreturn) void BadFunctionCall()
{
    DAT_142c178d0[0]();
}

void BSTArray_SetSize(__int64, int);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
__int64 BSFixedString_QString(__int64);
void BSScript_ObjectBindPolicy_BindObject(__int64, __int64, __int64);
void BSScript_Variable_FromObject(__int64, __int64, __int64);
void BSScript_Variable_Cleanup(__int64);
void BSScript_Variable_Assign(__int64, __int64);

uint8_t lambda_52f4adbe_op_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1006;
    unsigned char v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    int v1032;
    __int64 v1030;
    __int64 v1031;
    unsigned char v1037;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned char v1057;
    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1074;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1115;
    __int64 v1116;
    __int64 v1129;
    __int64 v1130;
    unsigned char v1135;
    unsigned int v1144;
    __int64 v1145;
    unsigned int v1146;
    __int64 v1160;
    __int64 v1161;
    __int64 v1162;
    __int64 v1176;
    __int64 v1177;
    unsigned int v1191;
    unsigned int v1192;
    __int64 v1193;
    __int64 v1194;
    __int64 v1195;
    __int64 v1196;
    __int64 v1197;
    __int64 v1198;
    __int64 v1212;
    __int64 v1226;
    unsigned int v1227;
    __int64 v1228;
    __int64 v1229;
    __int64 v1243;
    __int64 v1257;
    __int64 v1271;
    unsigned int v1272;
    __int64 v1273;
    __int64 v1274;
    __int64 v1275;
    __int64 v1276;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1007 = (unsigned char)0;
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)(v1006)) == 0) {
        v1010 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
        v1011 = (__int64)(*(__int64*)((char*)(v1010)));
        v1012 = (__int64)(v1011 + (__int64)16);
        v1017 = (__int64)BSFixedString_QString((__int64)(v1012));
        v1026 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        v1027 = (__int64)(*(__int64*)((char*)(v1009) + 16));
        v1028 = (__int64)(*(__int64*)((char*)(v1026)));
        v1029 = (__int64)((SmartPtr*)(*(void**)((char*)(v1009) + 16)))->object;
        v1030 = (__int64)(v1017);
        v1031 = (__int64)(*(__int64*)((char*)(v1009)));
        v1032 = (int)0;
        v1037 = (unsigned char)DoPolicyCall((vc0*)(v1026), (SmartPtr*)(v1027), (void*)(v1030), (int)(v1032), (SmartPtr*)(v1009), (unsigned char)(v1007));
        if (v1037 != (unsigned char)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1009)));
            if ((__int64)*(__int64*)((char*)(v1046)) != 0) goto L1427967ac;
        }
        v1047 = (__int64)(*(__int64*)((char*)(v1009) + 24));
        v1048 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        v1049 = (__int64)(*(__int64*)((char*)(v1009)));
        v1050 = (__int64)(*(__int64*)((char*)(v1047)));
        v1051 = (__int64)(*(__int64*)((char*)(v1048)));
        v1052 = (__int64)(v1050 + (__int64)16);
        v1057 = (unsigned char)((vc1*)(v1048))->s23((__int64)(v1052), (__int64)(v1049));
        if (v1057 != (unsigned char)0) {
            v1066 = (__int64)(*(__int64*)((char*)(v1009)));
            if ((__int64)*(__int64*)((char*)(v1066)) != 0) {
                v1067 = (__int64)(*(__int64*)((char*)(v1009) + 8));
                v1068 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                v1069 = (__int64)(*(__int64*)((char*)(v1067)));
                v1074 = (__int64)((vc2*)(v1067))->s53();
                v1083 = (__int64)(*(__int64*)((char*)(v1068)));
                v1084 = (__int64)(v1066);
                v1085 = (__int64)(v1074);
                BSScript_ObjectBindPolicy_BindObject((__int64)(v1085), (__int64)(v1084), (__int64)(v1083));
            }
        }
    }
L1427967ac:;
    v1099 = (__int64)(*(__int64*)((char*)(v1009)));
    if ((__int64)*(__int64*)((char*)(v1099)) != 0) {
        v1100 = (__int64)0;
        v1101 = (__int64)((__int64)&lframe + (__int64)40);
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1100);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1100);
        *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1100));
        BSTArrayBase_ctor((__int64)(v1101));
        v1115 = (__int64)(*(__int64*)((char*)(v1009) + 32));
        v1116 = (__int64)(*(__int64*)((char*)(v1115) + 24));
        if (v1116 == (__int64)0) {
            BadFunctionCall();
        }
        v1129 = (__int64)(*(__int64*)((char*)(v1116)));
        v1130 = (__int64)((__int64)&lframe + (__int64)16);
        v1135 = (unsigned char)((vc3*)(v1116))->s2((__int64)(v1130));
        v1007 = (unsigned char)(v1135);
        if (v1135 != (unsigned char)0) {
            v1144 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
            v1145 = (__int64)(v1008);
            v1146 = (unsigned int)(v1144 + (unsigned int)1);
            BSTArray_SetSize((__int64)(v1145), (int)((int)(v1146)));
            v1160 = (__int64)(*(__int64*)((char*)(v1009) + 24));
            v1161 = (__int64)(*(__int64*)((char*)(v1009)));
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1100);
            v1162 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1100);
            *(int*)((char*)((__int64)&lframe)) = (int)((unsigned int)(v1100));
            BSScript_Variable_FromObject((__int64)(v1162), (__int64)(v1161), (__int64)(v1160));
            v1176 = (__int64)(*(__int64*)((char*)(v1008) + 8));
            v1177 = (__int64)((__int64)&lframe);
            BSScript_Variable_Assign((__int64)(v1176), (__int64)(v1177));
            v1191 = (unsigned int)((unsigned int)(v1100));
            if ((unsigned int)*(int*)((char*)((__int64)&lframe) + 40) > v1191) {
                do {
                    v1192 = (unsigned int)(v1191 + (unsigned int)1);
                    v1193 = (unsigned int)(v1191);
                    v1194 = (__int64)(v1193 << (unsigned char)4);
                    v1195 = (unsigned int)(v1192);
                    v1196 = (__int64)(v1194 + (__int64)*(__int64*)((char*)((__int64)&lframe) + 24));
                    v1197 = (__int64)(v1195 << (unsigned char)4);
                    v1198 = (__int64)(v1197 + (__int64)*(__int64*)((char*)(v1008) + 8));
                    BSScript_Variable_Assign((__int64)(v1198), (__int64)(v1196));
                    v1191 = (unsigned int)(v1192);
                } while (v1192 < (unsigned int)*(int*)((char*)((__int64)&lframe) + 40));
            }
            v1212 = (__int64)((__int64)&lframe);
            BSScript_Variable_Cleanup((__int64)(v1212));
        }
        v1226 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
        if (v1226 != (__int64)0) {
            v1227 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
            if (v1227 != (unsigned int)0) {
                v1228 = (unsigned int)(v1227);
                do {
                    v1229 = (__int64)(v1226);
                    BSScript_Variable_Cleanup((__int64)(v1229));
                    v1226 = (__int64)(v1226 + (__int64)16);
                    v1228 = (__int64)(v1228 - (__int64)1);
                } while (v1228 != (__int64)0);
            }
            v1243 = (__int64)((__int64)&lframe + (__int64)16);
            BSScrapArrayAllocator_Deallocate((__int64)(v1243));
            *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1100));
        }
        v1257 = (__int64)((__int64)&lframe + (__int64)40);
        BSTArrayBase_dtor((__int64)(v1257));
    }
    v1271 = (__int64)((__int64)&v_l8);
    v1272 = (unsigned int)((unsigned char)(v1007));
    v1273 = (__int64)(*(__int64*)((char*)(v1271) + 16));
    v1274 = (__int64)(*(__int64*)((char*)(v1271) + 24));
    v1275 = (__int64)(*(__int64*)((char*)(v1271) + 32));
    v1276 = (__int64)(*(__int64*)((char*)(v1271) + 40));
    v_w_rsp = (__int64)(v1271);
    return (uint8_t)(v1272);
}
}   // namespace f4m_1427966f0

// @f4 0x142796900
// <lambda_035a5b9a562be163d6297bac6228ed16>::operator()   bsscriptinternaleventrelay.cpp:458
namespace f4m_142796910 {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

struct ScatterEntry {
    uint64_t value;
    ScatterEntry* next;
};

struct TargetScatterTable {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t capacity;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ScatterEntry* entries;

    struct iterator {
        ScatterEntry* cur;
        ScatterEntry* end;

        iterator() : cur(0), end(0) {}

        void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
            cur = apFirst;
            end = apLast;
            bool bFound = false;
            while (!bFound && cur < end) {
                if (cur->next) {
                    bFound = true;
                } else {
                    ++cur;
                }
            }
        }

        iterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        ScatterEntry& operator*() const {
            return *cur;
        }

        bool operator!=(const iterator& arOther) const {
            return cur != arOther.cur;
        }
    };

    iterator begin() {
        iterator it;
        if (entries) {
            it.Start(entries, entries + capacity);
        }
        return it;
    }

    iterator end() {
        iterator it;
        if (entries) {
            it.cur = entries + capacity;
            it.end = it.cur;
        }
        return it;
    }
};

struct InnerEventFunctor {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* eventName;

    InnerEventFunctor(void* ap00, void* ap08, void* ap10, void* ap18, void* ap20, void* apEventName)
        : capture00(ap00), capture08(ap08), capture10(ap10), capture18(ap18), capture20(ap20), eventName(apEventName) {}

    ForEachResult operator()(ScatterEntry& arEntry) const;
};

extern "C" ForEachResult lambda_42d55911_op_call(const InnerEventFunctor* apFunctor, ScatterEntry* apEntry);

inline ForEachResult InnerEventFunctor::operator()(ScatterEntry& arEntry) const {
    return lambda_42d55911_op_call(this, &arEntry);
}

struct lambda_035a5b9a_op_call {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;

    ForEachResult operator()(void* aEventName, TargetScatterTable** aspTargets) const;
};

// src: PC_PDB_2019 0x142796910
ForEachResult lambda_035a5b9a_op_call::operator()(void* aEventName, TargetScatterTable** aspTargets) const {
    TargetScatterTable* pTargets = *aspTargets;
    if (pTargets) {
        InnerEventFunctor functor(capture00, capture08, capture10, capture18, capture20, aEventName);
        TargetScatterTable::iterator it = pTargets->begin();
        TargetScatterTable::iterator last = pTargets->end();
        ForEachResult eResult = kContinue;
        for (; it != last && eResult == kContinue; ++it) {
            eResult = functor(*it);
        }
    }
    return kContinue;
}
}   // namespace f4m_142796910

// @f4 0x142796a30
// <lambda_42d5591191966a80f357bbec16f44691>::operator()   bsscriptinternaleventrelay.cpp:462
namespace f4m_142796a40 {
extern "C" const void* const DAT_143082868[];

struct VirtualTarget_142796a40 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void* unk190() = 0;
};

struct Param_142796a40 {
    void* unk00;                      
};

struct Worker_142796a40 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    VirtualTarget_142796a40* unk20;   
    void* unk28;                      
};

struct Captured_142796a40 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
};

struct Error_142796a40 {
    const void* const* vtable;        
    Captured_142796a40* captured;     
};

struct String_142796a40 {
    void* data;                       
};

struct Frame_142796a40 {
    Error_142796a40 error;            
    String_142796a40 str;             
    Captured_142796a40 captured;      
};

extern "C" void* BSScript_Object_GetHandle(void* value);
extern "C" int BSFixedString_QLength(void* checker);
extern "C" bool BSScript_IsTypeOrParentType(void* checker, void* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(Error_142796a40* error);
extern "C" void BSFixedString_ctor(String_142796a40* str);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* target, Error_142796a40* error, int mode);
extern "C" void BSScript_ICachedErrorMessage_dtor(Error_142796a40* error);
extern "C" void BSFixedString_dtor(String_142796a40* str);

int lambda_42d55911_op_call(Worker_142796a40* worker, Param_142796a40* param)
{
    void* first = param->unk00;
    if (first == 0)
        return 1;

    if (BSScript_Object_GetHandle(first) != worker->unk10)
        return 1;

    if (BSFixedString_QLength(worker->unk18) != 0) {
        if (!BSScript_IsTypeOrParentType(worker->unk18, param->unk00))
            return 1;
    }

    Frame_142796a40 frame;

    void* v0 = worker->unk00;
    VirtualTarget_142796a40* v4 = worker->unk20;
    frame.captured.unk10 = param;
    frame.captured.unk00 = v0;
    void* v1 = worker->unk08;
    frame.captured.unk20 = v4;
    frame.captured.unk08 = v1;
    void* v3 = worker->unk28;
    frame.captured.unk18 = v3;

    void* target = v4->unk190();
    BSScript_ICachedErrorMessage_ctor(&frame.error);
    frame.error.vtable = DAT_143082868;
    frame.error.captured = &frame.captured;
    BSFixedString_ctor(&frame.str);
    BSScript_ErrorLogger_PostCachedError(target, &frame.error, 0);
    BSFixedString_dtor(&frame.str);
    BSScript_ICachedErrorMessage_dtor(&frame.error);

    return 1;
}
}   // namespace f4m_142796a40

// @f4 0x142796d80
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><<lambda_52f4adbee5e1ab1b20c95afc65b99ad1> >   bstscrapfunction.h:74
namespace f4m_142796d90 {
void BSCore_CreateThreadScrapFunction(void* apThis);

void* BSTThreadScrapFunction_ctor(void* apThis)
{
	BSCore_CreateThreadScrapFunction(apThis);
	return apThis;
}
}   // namespace f4m_142796d90

// @f4 0x142796dd0
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,BSTThreadScrapSTLAllocator<void> >   functional:618
namespace f4m_142796de0 {
void std_Func_class_Do_alloc(void* result, void* source, void* extra);

// Builds the result from the fourth argument and a scratch value in the third argument's slot.
void* std_function_ctor(void* result, void* unused1, void* unused2, void* source)
{
    char scratch;
    std_Func_class_Do_alloc(result, source, &scratch);
    return result;
}
}   // namespace f4m_142796de0

// @f4 0x1427971a0
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_42d5591191966a80f357bbec16f   bstset.h:102
namespace f4m_1427971b0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_42d55911_op_call(void* context, Slot* slot);
int BSTSetBase_ForEach(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_42d55911_op_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_1427971b0

// @f4 0x142797240
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_abf463d387a6ff67dfaaf71451f   bstset.h:102
namespace f4m_142797250 {
// One slot in the object scatter table. A null pNext marks an empty slot.
struct ScriptObjectSetEntry {
    void* value;
    ScriptObjectSetEntry* pNext;
};

// Header of the set's scatter table.
struct ScriptObjectSet {
    char pad0[0xc];
    uint32_t uiSize;
    char pad1[0x18];
    ScriptObjectSetEntry* pTable;
};

int lambda_abf463d3_op_call(void* functor, ScriptObjectSetEntry* element);

// BSTSetBase<...>::ForEach<lambda> // src: PDB 1.10.155
void BSTSetBase_ForEach_2(ScriptObjectSet* aSet, void* aFunctor) {
    ScriptObjectSetEntry* pTable = aSet->pTable;
    ScriptObjectSetEntry* last = nullptr;
    ScriptObjectSetEntry* it = nullptr;
    ScriptObjectSetEntry* end = nullptr;
    if (pTable != nullptr) {
        it = aSet->pTable;
        end = &pTable[aSet->uiSize];
        while (it < end ? it->pNext == nullptr : false)
            ++it;
    }
    if (aSet->pTable != nullptr)
        last = &pTable[aSet->uiSize];
    int keepGoing = 1;
    while (it != last) {
        if (keepGoing != 1)
            break;
        keepGoing = lambda_abf463d3_op_call(aFunctor, it);
        do
            ++it;
        while (it < end && it->pNext == nullptr);
    }
}
}   // namespace f4m_142797250

// @f4 0x1427973a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:1505
namespace f4m_1427973b0 {
int lambda_035a5b9a_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_035a5b9a_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1427973b0

// @f4 0x142797440
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_142797450 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_42d55911_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_2(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_42d55911_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_142797450

// @f4 0x1427974e0
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1505
namespace f4m_1427974f0 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_abf463d3_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_3(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_abf463d3_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_1427974f0

// @f4 0x142797620
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefa   bstscattertable.h:1520
namespace f4m_142797630 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// One entry of the array: a value plus the object it publishes.  src: reasoned name
struct Entry {
    unsigned char unknown00[0x10];
    void* object;  // +0x10
};

// The array the entries live in.  src: reasoned name
class EntryArray {
public:
    unsigned char unknown00[4];
    uint32_t count;    // +0x04
    unsigned char unknown08[0x18];
    Entry* entries;    // +0x20
};

// The object the entries are handed to; the target is its twentieth virtual
// function.  src: reasoned name
struct EntrySinkVtbl {
    void* pUnk00[0x14];                    // 0x00
    void* (*GetTarget)(void* apSink);      // 0xa0
};

struct EntrySink {
    EntrySinkVtbl* vtbl;  // +0x00
};

struct EntryVisitor {
    EntrySink* sink;  // +0x00
};

extern "C" void Internal_WritableStringTable_AddToStringTable(void* apTarget, Entry* apEntry);

// True while there is more of the array to scan and the entry is unset.
// src: reasoned name
inline bool EntryArray_MoreToSkip(Entry* apEntry, Entry* apEnd)
{
    return apEntry < apEnd && !apEntry->object;
}

// Hands every published entry to the visitor's current target.  src: reasoned name
void EntryArray_Publish_142797630(EntryArray* self, EntryVisitor* apVisitor)
{
    Entry* end = 0;
    Entry* it = 0;
    Entry* skipEnd = 0;
    if (self->entries)
    {
        it = self->entries;
        skipEnd = self->entries + self->count;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
    if (self->entries)
        end = self->entries + self->count;
    while (it != end)
    {
        Internal_WritableStringTable_AddToStringTable(apVisitor->sink->vtbl->GetTarget(apVisitor->sink), it);
        ++it;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
}
}   // namespace f4m_142797630

// @f4 0x1427977e0
// BSScript::ErrorLogger::PostError<<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a> >   bsscripterrorlogger.h:236
namespace f4m_1427977f0 {
extern char DAT_143082868;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143082868;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427977f0

// @f4 0x142797e40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a> >::CachedErrorMessageImpl<<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a> >   bsscripterrorlogger.h:159
namespace f4m_142797e50 {
extern void* DAT_143082868[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082868;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142797e50

// @f4 0x142797f60
// BSScript::Internal::EventRelay::RemoveObjectFunctor::RemoveObjectFunctor   bsscriptinternaleventrelay.h:89
namespace f4m_142797f70 {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* EventRelay_RemoveObjectFunctor_ctor(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace f4m_142797f70

// @f4 0x142797fe0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a> >::~CachedErrorMessageImpl<<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a> >
namespace f4m_142797ff0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142797ff0

// @f4 0x142798030
// BSScript::Internal::EventRelay::RemoveObjectFunctor::~RemoveObjectFunctor
namespace f4m_142798040 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);

// Releases the held object (BSScript_Object_DecRef); when that was the last reference, destroys it (BSScript_Object_dtor) and frees it on the engine heap.
void EventRelay_RemoveObjectFunctor_dtor(void** holder)
{
    void* object = *holder;
    if (object && !BSScript_Object_DecRef(object)) {
        BSScript_Object_dtor(object);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_142798040

// @f4 0x1427982f0
// BSScript::Internal::`anonymous namespace'::SaveTargetFunctor::operator()   bsscriptinternaleventrelay.cpp:35
namespace f4m_142798300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    uint8_t m10; // +0x10
    unsigned int Internal_SaveTargetFunctor_op_call(Object2* apArg2);
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual uint32_t vf5(int, void*);
    uint8_t pad8[0x8];
    Object5* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
};

struct Object6
{
    void* __restrict m0; // +0x0
};

int BSStorage_PrepareStreamBuffer(void*, int);

unsigned int Object::Internal_SaveTargetFunctor_op_call(Object2* apArg2)
{
    void* tmp;
    int value5;
    Object4* value;
    Object5* value2;
    void* value3;
    if (this->m10 != 0) {
        tmp = this->m8->vf8(apArg2->m0);
        value = this->m0;
        if (value->m18 != 0 && value->m10 != 0)
        {
            if ((BSStorage_PrepareStreamBuffer(value, 8 + 0)) != 0)
            {
                goto L_82;
            }
            value2 = value->m10;
            value3 = value->m10->m10;
            value->m10->m10->m0 = tmp;
            (*(__int64*)&value2->m10) += 8;
            value5 = 1 + 0;
            goto L_84;
        }
        if ((value->vf5(8, &tmp)) != 0)
        {
            goto L_82;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        value5 = 1;
        goto L_84;
    }
    L_82: ;
    value5 = 0;
    L_84: ;
    this->m10 = value5;
    return ((uint8_t)value5 != 0);
}
}   // namespace f4m_142798300

// @f4 0x142798390
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a> >::`scalar deleting destructor'
namespace f4m_1427983a0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3a5d9d4f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3a5d9d4f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3a5d9d4f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3a5d9d4f* CachedErrorMessageImpl_3a5d9d4f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3a5d9d4f::~CachedErrorMessageImpl_3a5d9d4f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427983a0

// @f4 0x142798400
// std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_142798410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142798410

// @f4 0x1427986f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142798700 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_3a5d9d4f_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_3a5d9d4f_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142798700

// @f4 0x142798980
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<BSScript   bsthashmap.h:238
namespace f4m_142798990 {
struct UnkTable_142798990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_142798990
{
    uint64_t unk00;
    UnkTable_142798990 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_142798990* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_142798990* owner, uint64_t* key)
{
    UnkTable_142798990* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_142798990

// @f4 0x142798ee0
// std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142798ef0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143082888;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_52f4adbe_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_143082888;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_142798ef0

// @f4 0x142798f80
// std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142798f90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_52f4adbe...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda52f4adbeFuncImpl
{
    virtual Lambda52f4adbeFuncImpl* _Copy(void* where) = 0;
    virtual Lambda52f4adbeFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda52f4adbeFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda52f4adbeFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142798f90

// @f4 0x142798fe0
// std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142798ff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_52f4adbe_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_52f4adbe_op_call(&apArg1->m8);
}
}   // namespace f4m_142798ff0

// @f4 0x142798ff0
// std::_Callable_base<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>::_Get   xrefwrap:326
namespace f4m_142799000 {
struct Holder;

Holder* std_Callable_base_Get(Holder* self)
{
    return self;
}
}   // namespace f4m_142799000

// @f4 0x142799000
// std::_Callable_base<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>::_Get   xrefwrap:321
namespace f4m_142799010 {
void* std_Callable_base_Get_2(void* self) {
    return self;
}
}   // namespace f4m_142799010

// @f4 0x142799010
// std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142799020 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142799020

// @f4 0x142799020
// std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_142799030 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143082888;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_52f4adbe_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_143082888;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_142799030

// @f4 0x1427990c0
// std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1427990d0 {
// src: reasoned name

extern unsigned char DAT_1438c3020[];

void* std_Func_impl_Target_type()
{
    return DAT_1438c3020;
}
}   // namespace f4m_1427990d0

// @f4 0x1427990d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1427990e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1427990e0

// @f4 0x142799120
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_142799130 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142799130
