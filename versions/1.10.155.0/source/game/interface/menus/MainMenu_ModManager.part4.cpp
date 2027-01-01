#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140b6f070
// ModManager::GetBlacklistCallbackFn   mainmenu_modmanager.cpp:882
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b6f080 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
namespace BSPlatform {
enum BNetResult : int;
}
class DynamicMemoryManagementPol;
extern const char DAT_142c4bb83[];
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short usLen, usMaxLen;
  const Char *c_str() const { return pString ? pString : DAT_142c4bb83; }
  bool Set(const Char *, size_t);
  BSStringT(const BSStringT &rhs) : pString(0), usLen(0), usMaxLen(0) {
    Set(rhs.c_str(), 0);
  }
  int StrCmp(const BSStringT &other) const {
    const Char *rhs = other.c_str();
    const Char *lhs = c_str();
    int result = 0;
    if (rhs)
      result = _stricmp(lhs, rhs);
    else if (pString)
      result = 1;
    return result;
  }
  bool operator==(const BSStringT &other) const { return !StrCmp(other); }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *entries() const { return static_cast<T *>(data); }
  struct const_iterator {
    const T *current;
    const_iterator(const T *it) : current(it) {}
    const T &operator*() const { return *current; }
    bool operator!=(const const_iterator &rhs) const {
      return current != rhs.current;
    }
    const_iterator &operator++() {
      ++current;
      return *this;
    }
  };
  const_iterator begin() const { return size == 0 ? 0 : entries(); }
  const_iterator end() const { return size == 0 ? 0 : entries() + size; }
  void push_back(const T &value) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<Allocator> functor(this);
      index = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (index != ~0u)
      new (entries() + index) T(value);
  }
};
struct AsyncModRequest {
  virtual ~AsyncModRequest();
  unsigned __int64 requestId;
  unsigned type;
  BSPlatform::BNetResult result;
};
extern BSReadWriteLock ModManager_AsyncLogLock;
extern BSTArray<AsyncModRequest *> ModManager_AsyncRequestLog;
extern BSTArray<BSString> ModManager_BlacklistedModsA;
namespace ModManager {
// src: PC_PDB_2019 0x140b6f080
void GetBlacklistCallbackFn(BSPlatform::BNetResult aeResult,
                            unsigned __int64 aRequestID,
                            const BSTArray<BSString> &arBlacklist) {
  ModManager_AsyncLogLock.LockForRead();
  const unsigned __int64 id = aRequestID;
  unsigned request = ~0u;
  for (unsigned i = 0, count = ModManager_AsyncRequestLog.size; i < count && request == ~0u;
       ++i)
    if (ModManager_AsyncRequestLog.entries()[i]->requestId == id)
      request = i;
  if (request != ~0u) {
    for (const BSString &item : arBlacklist) {
      unsigned found = ~0u;
      for (unsigned i = 0, count = ModManager_BlacklistedModsA.size;
           i < count && found == ~0u; ++i)
        if (ModManager_BlacklistedModsA.entries()[i] == item)
          found = i;
      if (found == ~0u)
        ModManager_BlacklistedModsA.push_back(item);
    }
    ModManager_AsyncRequestLog.entries()[request]->result = aeResult;
  }
  ModManager_AsyncLogLock.UnlockRead();
}
} // namespace ModManager
}   // namespace f4m_140b6f080
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
