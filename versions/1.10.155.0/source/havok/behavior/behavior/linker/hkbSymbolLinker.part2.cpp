#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b15c0
// hkbSymbolLinker::link   hkbsymbollinker.cpp:25
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418b15d0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hkStringMapOperations {};
extern hkUlong hkCachedHashMap_getWithDefault(const void *self, hkUlong key, hkUlong def) throw();
extern void hkCachedHashMap_insert(void *self, hkUlong key, hkUlong val) throw();
extern unsigned int hkMapBase_insert(void *self, hkMemoryAllocator &alloc, hkUlong key, hkUlong val) throw();

struct hkbStringMapIntMap {
  hkUlong m_pad[3];
  int getWithDefault(const char *key, int def) const {
    return static_cast<int>(hkCachedHashMap_getWithDefault(this, (hkUlong)key, (hkUlong)def));
  }
  void insert(const char *key, int val) { hkCachedHashMap_insert(this, (hkUlong)key, (hkUlong)val); }
};

extern void *hkStringPtr_ctor(void *self, const char *string) throw();
extern void *hkStringPtr_ctor_2(void *self, const void *other) throw();
extern void hkStringPtr_dtor(void *self) throw();

struct hkbNamePtr {
  hkbNamePtr(const char *name) throw() { hkStringPtr_ctor(this, name); }
  hkbNamePtr(const hkbNamePtr &other) throw() { hkStringPtr_ctor_2(this, &other); }
  ~hkbNamePtr() throw() { hkStringPtr_dtor(this); }
  const char *cString() const { return reinterpret_cast<const char *>(reinterpret_cast<hkUlong>(m_stringAndFlag) & ~static_cast<hkUlong>(1)); }
  const char *m_stringAndFlag;
};

struct hkbIdPointerMap {
  hkbIdPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
  void insert(int key, int val) { hkMapBase_insert(this, hkContainerHeapAllocator::s_alloc, key, val); }
  void *m_elem;
  int m_numElems;
  int m_hashMod;
};

class hkbSymbolIdMap : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbSymbolIdMap() {}
  hkArray<int> m_internalToExternalMap;
  hkbIdPointerMap m_externalToInternalMap;
};

class hkbSymbolLinker {
public:
  hkbSymbolIdMap *link(const char *const *symbolNames, int numSymbolNames);
  hkArray<hkbNamePtr> m_idToNameMap;
  hkbStringMapIntMap m_nameToIdMap;
};

// src: PC_PDB_2019 0x1418b15d0
hkbSymbolIdMap *hkbSymbolLinker::link(const char *const *symbolNames, int numSymbolNames) {
  hkbSymbolIdMap *map = new hkbSymbolIdMap();
  for (int i = 0; i < numSymbolNames; i++) {
    const char *name = symbolNames[i];
    int id = m_nameToIdMap.getWithDefault(name, -1);
    if (id == -1) {
      id = m_idToNameMap.getSize();
      {
        hkbNamePtr nameString(name);
        m_idToNameMap.pushBack(nameString);
      }
      m_nameToIdMap.insert(m_idToNameMap[id].cString(), id);
    }
    map->m_internalToExternalMap.pushBack(id);
    map->m_externalToInternalMap.insert(id, i);
  }
  return map;
}
}   // namespace f4m_1418b15d0
#pragma pop_macro("g_vectorfConstants")
