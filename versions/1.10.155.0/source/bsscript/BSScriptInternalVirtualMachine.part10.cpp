#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x14275df90
// BSScript::Internal::`anonymous namespace'::BuildChildReferenceFunctor::operator()   bsscriptinternalvirtualmachine.cpp:1229
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14275dfa0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static __forceinline void Acquire(T *p) { _InterlockedIncrement(reinterpret_cast<long *>(&p->uiRefCount)); }
  static __forceinline void Release(T *p) {
    long refs = _InterlockedDecrement(reinterpret_cast<long *>(&p->uiRefCount));
    if (refs == 0)
      p->destroy();
  }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (other.pPtr)
      Policy<T>::Acquire(other.pPtr);
  }
  __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    if (other.pPtr != pPtr) {
      T *old = pPtr;
      T *next = other.pPtr;
      if (next)
        Policy<T>::Acquire(next);
      pPtr = next;
      if (old)
        Policy<T>::Release(old);
    }
    return *this;
  }
  BSTSmartPointer(T *p) : pPtr(p) {
    if (p)
      Policy<T>::Acquire(p);
  }
  __forceinline BSTSmartPointer &operator=(BSTSmartPointer &&rhs) {
    if (pPtr != rhs.pPtr) {
      T *tmp = pPtr;
      pPtr = rhs.pPtr;
      rhs.pPtr = tmp;
    }
    return *this;
  }
  __forceinline ~BSTSmartPointer() {
    T *old = pPtr;
    if (old)
      Policy<T>::Release(old);
  }
  void acquire(T *value) {
    if (value) {
      Policy<T>::Acquire(value);
      pPtr = value;
    }
  }
};

namespace BSScript {
class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
  virtual ~ObjectTypeInfo();
  BSFixedString name;
  ObjectTypeInfo *parent;
  __forceinline void destroy() { delete this; }
};
namespace Internal {
namespace {
struct ChildArray : BSTArrayHeapAllocator, BSTArrayBase {};
class ScriptNode : public BSIntrusiveRefCounted {
public:
  BSFixedString name;
  ChildArray children;
  ScriptNode(const BSFixedString &name) : name((uiRefCount = 0, name)) {}
  ~ScriptNode();
  __forceinline void destroy() {
    this->~ScriptNode();
    MemoryManager::Instance().Deallocate(this, false);
  }
};
typedef BSTSmartPointer<ScriptNode> NodePtr;

struct ScriptTable {
  struct Entry {
    BSFixedString key;
    NodePtr value;
    Entry *next;
    Entry(Entry *n, const BSFixedString &k, const NodePtr &v) : key(k), value(v), next(n) {}
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;
  __forceinline Entry *find(const BSFixedString &key) const {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.pData), 0);
    Entry *table = entries;
    Entry *result = 0;
    if (table) {
      Entry *e = &table[(capacity - 1) & crc];
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            result = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return result;
  }
  __forceinline bool get(const BSFixedString &key, NodePtr *out) const {
    Entry *e = out ? find(key) : nullptr;
    bool found = e != 0;
    if (found)
      *out = e->value;
    return found;
  }
  void set(const BSFixedString &, const NodePtr &);
};
struct NoOpPreviousValueFunctor {};
typedef ScriptTable::Entry Entry;

extern Entry *BSTScatterTableKernel_GetNewEntry(ScriptTable *, Entry *);
// @f4-second-body 0x142763810
void BSTScatterTableKernel_ConstructEntry(Entry *apEntry, Entry *apNext, const BSFixedString &aKey, const NodePtr &aValue) {
  new (apEntry) Entry(apNext, aKey, aValue);
}
// SetAt receives the table kernel first and the previous-value handler last.
// @f4-second-body 0x142756840
bool BSTScatterTableKernel_SetAt(ScriptTable *self, Entry *apTable, unsigned auiHashValue, const BSFixedString &aKey,
                   const NodePtr &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool inserted = false;
  if (apTable) {
    Entry *target = &apTable[auiHashValue & size_t(self->capacity - 1)];
    if (!target->next) {
      BSTScatterTableKernel_ConstructEntry(target, self->sentinel, aKey, aValue);
      --self->freeCount;
      inserted = true;
    } else {
      Entry *it = target;
      do {
        if (it->key.pData == aKey.pData) {
          it->value = aValue;
          inserted = true;
          break;
        }
        it = it->next;
      } while (it != self->sentinel);
      if (!inserted) {
        Entry *fresh = BSTScatterTableKernel_GetNewEntry(self, apTable);
        if (fresh) {
          unsigned crc;
          BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(target->key.pData), 0);
          Entry *home = &apTable[crc & size_t(self->capacity - 1)];
          if (target == home) {
            BSTScatterTableKernel_ConstructEntry(fresh, target->next, aKey, aValue);
            target->next = fresh;
          } else {
            while (home->next != target)
              home = home->next;
            memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
            home->next = fresh;
            BSTScatterTableKernel_ConstructEntry(target, self->sentinel, aKey, aValue);
          }
          inserted = true;
        }
      }
    }
  }
  return inserted;
}
// Add receives the child array first and returns the inserted index.
// @f4-second-body 0x142761cd0
unsigned BSTArray_Add(ChildArray *self, const NodePtr &aValue) {
  const unsigned capacity = self->capacity;
  BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(self);
  unsigned index = self->AddUninitialized(allocator, capacity, sizeof(NodePtr));
  if (index != ~0u)
    new (static_cast<NodePtr *>(self->data) + index) NodePtr(aValue);
  return index;
}

extern void BSTScatterTableBase_Rehash(ScriptTable *);
__forceinline void ScriptTable::set(const BSFixedString &key, const NodePtr &node) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.pData), 0);
  const unsigned hash = crc;
  NoOpPreviousValueFunctor noOp;
  while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, node, noOp))
    BSTScatterTableBase_Rehash(this);
}

struct ScriptMap {
  void *allocator;
  ScriptTable table;
};
class BuildChildReferenceFunctor {
public:
  ScriptMap &nodes;
  BSContainer::ForEachResult operator()(const BSFixedString &asScriptName,
                                        const BSTSmartPointer<ObjectTypeInfo> &apObjType);
};

// AddToParentNode passes the functor first, including on recursive calls.
// @f4-second-body 0x14274b7a0
void Internal_BuildChildReferenceFunctor_AddToParentNode(BuildChildReferenceFunctor *self, const NodePtr &apNode,
                   const BSTSmartPointer<ObjectTypeInfo> &apObjType) {
  BSTSmartPointer<ObjectTypeInfo> pparentType;
  pparentType.acquire(apObjType.pPtr->parent);
  if (pparentType.pPtr) {
    NodePtr pparentNode;
    if (!self->nodes.table.get(pparentType.pPtr->name, &pparentNode) || !pparentNode.pPtr) {
      ScriptNode *node = new (MemoryManager::Instance().Allocate(sizeof(ScriptNode), 0, false))
          ScriptNode(pparentType.pPtr->name);
      pparentNode = node;
      self->nodes.table.set(pparentType.pPtr->name, pparentNode);
      Internal_BuildChildReferenceFunctor_AddToParentNode(self, pparentNode, pparentType);
    }
    BSTArray_Add(&pparentNode.pPtr->children, apNode);
  }
}

// src: PC_PDB_2019 0x14275dfa0
BSContainer::ForEachResult
BuildChildReferenceFunctor::operator()(const BSFixedString &asScriptName,
                                       const BSTSmartPointer<ObjectTypeInfo> &apObjType) {
  NodePtr pnode;
  if (!nodes.table.get(asScriptName, &pnode) || !pnode.pPtr) {
    ScriptNode *node =
        new (MemoryManager::Instance().Allocate(sizeof(ScriptNode), 0, false)) ScriptNode(asScriptName);
    pnode = node;
    nodes.table.set(asScriptName, pnode);
    Internal_BuildChildReferenceFunctor_AddToParentNode(this, pnode, apObjType);
  }
  return BSContainer::Continue;
}
}
}
}
}   // namespace f4m_14275dfa0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
