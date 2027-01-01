#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bab70
// hkbBindable::copyVariablesToMembers   hkbbindable.cpp:35
namespace f4m_1418bab80 {
class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup {
  char m_data[0x50];
};

class hkbVariableBindingSet : public hkReferencedObject {
public:
  struct Binding {
    char m_data[0x28];
  };
  __forceinline hkBool32 hasOutputBinding() { return m_hasOutputBinding; }
  __forceinline void initMemberOffsets(hkbBindable *bindable) {
    if (!m_initializedOffsets) {
      const int count = m_bindings.getSize();
      for (int i = 0; i < count; i++) {
        initMemberOffsetsInternal(m_bindings[i], bindable);
      }
      m_initializedOffsets = true;
    }
  }
  void copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                              bool reverse, hkbBindable *bindable,
                              hkbBehaviorGraph *rootBehavior);

private:
  void initMemberOffsetsInternal(Binding &binding, hkbBindable *bindable);
public:
  hkArray<Binding> m_bindings;
  hkInt32 m_indexOfBindingToEnable;
  hkBool m_hasOutputBinding;
  hkBool m_initializedOffsets;
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *collector);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &setup,
                                          hkbBehaviorGraph &graph,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &setup,
                                    hkbBehaviorGraph &graph);
private:
  void cacheBindables();
public:
  static __forceinline hkBool32
  copyVariablesToMembersInternal(hkbBindable *bindable,
                                 hkbSyncVariableSetup &syncVariableSetup,
                                 hkbVariableBindingSet &variableBindingSet,
                                 hkbBehaviorGraph &rootBehavior, bool reverse) {
    variableBindingSet.initMemberOffsets(bindable);
    hkBool32 hasOutputBindings = variableBindingSet.hasOutputBinding();
    if (!reverse || hasOutputBindings) {
      variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse,
                                                bindable, &rootBehavior);
    }
    return hasOutputBindings;
  }

  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached;
  hkBool m_hasEnableChanged;
};


// src: PC_PDB_2019 0x1418bab80
hkBool32 hkbBindable::copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                                             hkbBehaviorGraph &rootBehavior,
                                             bool reverse) {
  if (!m_areBindablesCached) {
    cacheBindables();
  }
  hkBool32 hasOutputBindings = false;
  if (m_variableBindingSet) {
    hasOutputBindings = copyVariablesToMembersInternal(
        this, syncVariableSetup, *m_variableBindingSet, rootBehavior, reverse);
  }
  const int count = m_cachedBindables.getSize();
  for (int i = 0; i < count; i++) {
    hkbBindable *bindable = m_cachedBindables[i];
    hasOutputBindings |= copyVariablesToMembersInternal(
        bindable, syncVariableSetup, *bindable->m_variableBindingSet, rootBehavior, reverse);
  }
  return hasOutputBindings;
}
}   // namespace f4m_1418bab80

// @f4 0x1418bacf0
// hkbBindable::copyVariableToEnable   hkbbindable.cpp:63
namespace f4m_1418bad00 {
class hkbBindable;
class hkbBehaviorGraph;
struct hkbSyncVariableSetup;

// src: PC_PDB_2019 (hkbVariableBindingSet, the members used here)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        char m_data[0x28];
    };

    int getEnableIndex() const { return m_indexOfBindingToEnable; }

    __forceinline void initMemberOffsets(hkbBindable* bindable)
    {
        if (!m_initializedOffsets)
        {
            const int numBindings = m_bindings.getSize();
            for (int i = 0; i < numBindings; i++)
            {
                initMemberOffsetsInternal(m_bindings[i], bindable);
            }
            m_initializedOffsets = true;
        }
    }

    void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBindable* bindable, hkbBehaviorGraph* rootBehavior);

private:
    void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);

public:
    hkArray<Binding> m_bindings;        // 10
    int m_indexOfBindingToEnable;       // 20
    hkBool m_hasOutputBinding;          // 24
    hkBool m_initializedOffsets;        // 25
};

// src: PC_PDB_2019 (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

private:
    void cacheBindables();

public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;                // 18
    hkBool m_areBindablesCached;                            // 28
    hkBool m_hasEnableChanged;                              // 29
};

// src: PC_PDB_2019 0x1418bad00
void hkbBindable::copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior)
{
    if (!m_areBindablesCached)
    {
        cacheBindables();
    }

    hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    if (bindingSet != 0 && bindingSet->getEnableIndex() != -1)
    {
        bindingSet->initMemberOffsets(this);
        bindingSet->copyVariableToEnable(syncVariableSetup, this, &rootBehavior);
    }

    const int numCachedBindables = m_cachedBindables.getSize();
    for (int i = 0; i < numCachedBindables; i++)
    {
        hkbBindable* bindable = m_cachedBindables[i];
        hkbVariableBindingSet* bs = bindable->m_variableBindingSet;
        if (bs->getEnableIndex() != -1)
        {
            bs->initMemberOffsets(bindable);
            bs->copyVariableToEnable(syncVariableSetup, bindable, &rootBehavior);
        }
    }
}
}   // namespace f4m_1418bad00

// @f4 0x1418baeb0
// hkbBindable::cacheBindables   hkbbindable.cpp:90
namespace f4m_1418baec0 {
class hkbBindable;
class hkbVariableBindingSet;

class hkbBindableCollector
{
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);

private:
    class CacheBindablesCollector : public hkbBindableCollector
    {
    public:
        virtual void collectBindable(hkbBindable* bindable);
        hkbBindable* m_bindable;
    };

    void cacheBindables();

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 0x1418baec0
void hkbBindable::cacheBindables()
{
    CacheBindablesCollector collector;
    collector.m_bindable = this;
    collectBindables(collector);
    m_cachedBindables.optimizeCapacity(0, true);
    m_areBindablesCached = true;
}
}   // namespace f4m_1418baec0

// @f4 0x1418bafe0
// hkbBindable::CacheBindablesCollector::operator delete   hkbbindable.h:108
namespace f4m_1418baff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbBindable_CacheBindablesCollector_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1418baff0

// @f4 0x1418bb110
// hkbBindable::CacheBindablesCollector::`scalar deleting destructor'
namespace f4m_1418bb120 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dcf720[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbBindable_CacheBindablesCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcf720);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1418bb120

// @f4 0x1418bb250
// hkbBindable::copyVariableToEnableInternal   hkbbindable.inl:74
namespace f4m_1418bb260 {
extern void hkbVariableBindingSet_copyVariableToEnable(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbVariableBindingSet_initMemberOffsetsInternal(uint64_t, uint64_t, uint64_t);

void hkbBindable_copyVariableToEnableInternal(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4)
{
  uint64_t value1;
  int64_t value2;

  if (*(int *)(argument3 + 0x20) != -1) {
    if (*(char *)(argument3 + 0x25) == '\0') {
      if (0 < (int)*(uint32_t *)(argument3 + 0x18)) {
        value2 = 0;
        value1 = (uint64_t)*(uint32_t *)(argument3 + 0x18);
        do {
          hkbVariableBindingSet_initMemberOffsetsInternal((uint64_t)(argument3), (uint64_t)(*(int64_t *)(argument3 + 0x10) + value2), (uint64_t)(argument1));
          value2 = value2 + 0x28;
          value1 = value1 - 1;
        } while (value1 != 0);
      }
      *(uint8_t *)(argument3 + 0x25) = 1;
    }
    hkbVariableBindingSet_copyVariableToEnable((uint64_t)(argument3), (uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(argument4));
  }
  return;
}
}   // namespace f4m_1418bb260

// @f4 0x1418bb2e0
// hkbBindable::copyVariablesToMembersInternal   hkbbindable.inl:56
namespace f4m_1418bb2f0 {
struct hkbSyncVariableSetup;
class hkbBehaviorGraph;
class hkbBindable;

class hkBool
{
public:
	operator bool() const { return m_bool != 0; }
	hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
	char m_bool;
};

template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hkbVariableBindingSet
{
public:
	struct Binding { uint8_t raw[0x28]; };
	void copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, bool reverse, hkbBindable* rootBindable, hkbBehaviorGraph* rootBehavior);
private:
	void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);
public:
	uint8_t unk00[0x10];
	hkArray<Binding> m_bindings;      // 10
	int m_indexOfBindingToEnable;     // 20
	hkBool m_hasOutputBinding;        // 24
	hkBool m_initializedOffsets;      // 25
	friend class hkbBindable;
};

class hkbBindable
{
public:
	static unsigned int copyVariablesToMembersInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior, bool reverse);
};

// src: PC_PDB_2019 0x1418bb2f0
unsigned int hkbBindable::copyVariablesToMembersInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior, bool reverse)
{
	unsigned int hasOutputBinding = 0;
	if (!variableBindingSet.m_initializedOffsets) {
		const int numBindings = variableBindingSet.m_bindings.m_size;
		for (int i = 0; i < numBindings; i++)
			variableBindingSet.initMemberOffsetsInternal(variableBindingSet.m_bindings.m_data[i], bindable);
		variableBindingSet.m_initializedOffsets = true;
	}
	hasOutputBinding = variableBindingSet.m_hasOutputBinding;
	if (!reverse || hasOutputBinding)
		variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse, bindable, &rootBehavior);
	return hasOutputBinding;
}
}   // namespace f4m_1418bb2f0

// @f4 0x1418bb3d0
// hkbVariableBindingSet::initMemberOffsets   hkbvariablebindingset.inl:85
namespace f4m_1418bb3e0 {
extern void hkbVariableBindingSet_initMemberOffsetsInternal(uint64_t, uint64_t, uint64_t);

void hkbVariableBindingSet_initMemberOffsets(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  int64_t value2;

  if (*(char *)(argument1 + 0x25) == '\0') {
    if (0 < (int)*(uint32_t *)(argument1 + 0x18)) {
      value2 = 0;
      value1 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        hkbVariableBindingSet_initMemberOffsetsInternal((uint64_t)(argument1), (uint64_t)(*(int64_t *)(argument1 + 0x10) + value2), (uint64_t)(argument2));
        value2 = value2 + 0x28;
        value1 = value1 - 1;
      } while (value1 != 0);
    }
    *(uint8_t *)(argument1 + 0x25) = 1;
  }
  return;
}
}   // namespace f4m_1418bb3e0
