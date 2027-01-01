#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1419b0550
// hkbExpressionCondition::hkbExpressionCondition   hkbexpressioncondition.cpp:18
namespace f4m_1419b0560 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
};

extern unsigned char DAT_142de4428[];
void hkStringPtr_ctor(void*);

void* hkbExpressionCondition_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142de4428;
    hkStringPtr_ctor(&apArg1->m10);
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_1419b0560

// @f4 0x1419b0680
// hkbExpressionCondition::compile   hkbexpressioncondition.cpp:27
namespace f4m_1419b0690 {
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() throw() { return hkContainerTempAllocator_s_alloc; }
extern const char DAT_142c4bb83[], DAT_142ca0304[], DAT_142c55330[];

class StrBuf;
extern void hkStringBuf_ctor(StrBuf *self, const hkStringPtr &s) throw();
extern unsigned int hkStringBuf_replace(StrBuf *self, const char *from, const char *to, int rtype) throw();
class StrBuf {
public:
  StrBuf() throw() {
    m_data = m_inplace;
    m_capacityAndFlags = 0x80000080;
    m_size = 1;
    m_inplace[0] = 0;
  }
  explicit StrBuf(const hkStringPtr &s) throw() { hkStringBuf_ctor(this, s); }
  ~StrBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
  }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

struct hkStringMapOperations {};
template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  ~hkCachedHashMap() throw();
  void insert(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};
template <class V, class A> class hkStringMap {
public:
  hkStringMap() throw() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) throw() { m_map.insert((hkUlong)key, (hkUlong)val); }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

extern bool hkbCompiledExpressionSet_addExpression(void *self, const char *expression, void *varNameToIdMap, void *characterPropertyNameToIdMap,
                          StrBuf &errorStr) throw();

class hkbCompiledExpressionSet : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbCompiledExpressionSet() throw();
  bool addExpression(const char *expression, hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap,
                     hkStringMap<int, hkContainerHeapAllocator> *characterPropertyNameToIdMap, StrBuf &errorStr) throw() {
    return hkbCompiledExpressionSet_addExpression(this, expression, varNameToIdMap, characterPropertyNameToIdMap, errorStr);
  }
  char m_pad[0x38 - 0x10];
};

struct hkbBehaviorGraphStringData {
  char m_pad[0x30];
  hkArray<hkStringPtr> m_variableNames;
  hkArray<hkStringPtr> m_characterPropertyNames;
};
struct hkbBehaviorGraphData {
  char m_pad[0x68];
  hkbBehaviorGraphStringData *m_stringData;
};
class hkbBehaviorGraph {
public:
  char m_pad[0xc8];
  hkbBehaviorGraphData *m_data;
};
class hkbContext {
public:
  char m_pad[0x10];
  hkbBehaviorGraph *m_behavior;
};

class hkbExpressionCondition : public hkReferencedObject {
public:
  void compile(const hkbContext &context) throw();
  hkStringPtr m_expression;
  hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
};

// src: PC_PDB_2019 0x1419b0690
void hkbExpressionCondition::compile(const hkbContext &context) throw() {
  if (m_compiledExpressionSet == 0) {
    m_compiledExpressionSet.setAndDontIncrementRefCount(new hkbCompiledExpressionSet());
    hkStringMap<int, hkContainerHeapAllocator> variableNameToIdMap;
    hkStringMap<int, hkContainerHeapAllocator> characterPropertyNameToIdMap;
    const hkbBehaviorGraphData *data = context.m_behavior->m_data;
    if (data) {
      const hkbBehaviorGraphStringData *stringData = data->m_stringData;
      const int numVariables = stringData->m_variableNames.getSize();
      for (int i = 0; i < numVariables; i++)
        variableNameToIdMap.insert(stringData->m_variableNames[i].cString(), i);
      const int numProperties = stringData->m_characterPropertyNames.getSize();
      for (int i = 0; i < numProperties; i++)
        characterPropertyNameToIdMap.insert(stringData->m_characterPropertyNames[i].cString(), i);
    }
    StrBuf expression(m_expression);
    hkStringBuf_replace(&expression, DAT_142ca0304, DAT_142c4bb83, 1);
    hkStringBuf_replace(&expression, DAT_142c55330, DAT_142c4bb83, 1);
    StrBuf errorStr;
    m_compiledExpressionSet->addExpression(expression.cString(), &variableNameToIdMap, &characterPropertyNameToIdMap,
                                           errorStr);
  }
}
}   // namespace f4m_1419b0690
