#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include <intrin.h>

// @f4 0x1417036e0
// BShkbUtils::LinkSubBehaviorSymbols   bshkbutils.cpp:474
namespace f4m_1417036f0 {
struct hkStringMapOperations {};
template <class Operations, class Allocator> class hkCachedHashMap {
  void *m_elem;
  int m_numElems, m_hashMod;
  Operations m_operations;

public:
  hkCachedHashMap(Operations);
  ~hkCachedHashMap();
};
class hkbSymbolLinker {
  hkArray<hkStringPtr, hkContainerHeapAllocator> m_idToNameMap;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;

public:
  hkbSymbolLinker() : m_nameToIdMap(hkStringMapOperations()) {}
};
class hkbBehaviorGraph {
public:
  char graphState[0xc8];
  struct Data {
    char graphData[0x68];
    void *m_stringData;
  } *m_data;
};
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
};
template <class T, unsigned N> class BSTSmallArray {
  unsigned capacity;
  union {
    T *heap;
    T storage[N];
  };

public:
  unsigned size;
  const T &operator[](unsigned i) const { return (capacity >> 31 ? storage : heap)[i]; }
};
extern void hkbBehaviorLinkingUtils_linkBehaviorAttributes(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &attributeLinker);
extern void hkbBehaviorLinkingUtils_linkBehaviorVariables(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &variableLinker);
extern void hkbBehaviorLinkingUtils_linkBehaviorEvents(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &eventLinker);
extern void hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &characterPropertyLinker);
extern void hkbBehaviorLinkingUtils_linkSubBehavior(class hkbBehaviorGraph &rootBehavior, class hkbBehaviorGraph &subBehavior,
                          class hkbSymbolLinker *attributeLinker, class hkbSymbolLinker *variableLinker,
                          class hkbSymbolLinker *eventLinker, class hkbSymbolLinker *characterPropertyLinker);
namespace BShkbUtils {
// src: PC_PDB_2019 0x1417036f0
void LinkSubBehaviorSymbols(hkbBehaviorGraph &arRootSubBehavior,
                            const BSTSmallArray<LoadedBehavior, 1> &arLoadedSubBehaviorA) {
  if (arRootSubBehavior.m_data && arRootSubBehavior.m_data->m_stringData) {
    hkbSymbolLinker hkbattributeSymbolLinker, hkbvariableSymbolLinker, hkbeventSymbolLinker,
        hkbcharacterPropertySymbolLinker;
    hkbBehaviorLinkingUtils_linkBehaviorAttributes(arRootSubBehavior, hkbattributeSymbolLinker);
    hkbBehaviorLinkingUtils_linkBehaviorVariables(arRootSubBehavior, hkbvariableSymbolLinker);
    hkbBehaviorLinkingUtils_linkBehaviorEvents(arRootSubBehavior, hkbeventSymbolLinker);
    hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(arRootSubBehavior, hkbcharacterPropertySymbolLinker);
    for (unsigned i = 1; i < arLoadedSubBehaviorA.size; ++i)
      if (arLoadedSubBehaviorA[i].behavior)
        hkbBehaviorLinkingUtils_linkSubBehavior(arRootSubBehavior, *arLoadedSubBehaviorA[i].behavior, &hkbattributeSymbolLinker,
                      &hkbvariableSymbolLinker, &hkbeventSymbolLinker, &hkbcharacterPropertySymbolLinker);
  }
}
}
}   // namespace f4m_1417036f0

// @f4 0x141703c70
// BShkbUtils::RetrieveEventNamesAndIDsFromSymbolLinker   bshkbutils.cpp:580
namespace f4m_141703c80 {
class BSFixedString {
public:
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  BSFixedString &operator=(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};

extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
extern void BSTScatterTableBase_Rehash(void *self);

class hkbSymbolLinker {
public:
  hkArray<hkStringPtr> m_idToNameMap;
};

struct BSTDefaultScatterTable;

template <class K, class V, class S> class BSTHashMap;

struct BSTScatterTableBase {
  struct Entry {
    BSFixedString key;
    int value;
    Entry *next;
    Entry(const BSFixedString &k, const int &v, Entry *n)
        : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSFixedString &key,
                      const int &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline void SetAt(const BSFixedString &key, const int &value) {
    unsigned secondHash;
    BSCRC32_GenerateCRC(secondHash, (unsigned __int64)key.data, 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          new (entry) Entry(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC(homeHash, (unsigned __int64)entry->key.data, 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash(this);
    }
  }
};

template <> class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> {
public:
  void *vptr;
  BSTScatterTableBase table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool SetSize(unsigned);
  void Clear() {
    T *items = static_cast<T *>(this->data);
    if (items) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      this->Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
namespace BShkbUtils {
// src: PC_PDB_2019 0x141703c80
void RetrieveEventNamesAndIDsFromSymbolLinker(
    const hkbSymbolLinker &arEventLinker,
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armEventToID,
    BSTArray<BSFixedString, BSTArrayHeapAllocator> &arEventNamesA,
    const char *apNameToPrint) {
  arEventNamesA.Clear();
  arEventNamesA.SetSize(arEventLinker.m_idToNameMap.getSize());
  for (int i = 0; i < arEventLinker.m_idToNameMap.getSize(); ++i) {
    BSFixedString eventName(arEventLinker.m_idToNameMap[i].cString());
    arEventNamesA[i] = eventName;
    armEventToID.table.SetAt(eventName, i);
  }
}
} // namespace BShkbUtils
}   // namespace f4m_141703c80

// @f4 0x141703ec0
// BShkbUtils::RetrieveVariableNamesAndIDsFromSymbolLinker   bshkbutils.cpp:598
namespace f4m_141703ed0 {
class BSFixedString {
public:
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};

extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void BSTScatterTableBase_Rehash(void *self);

class hkbSymbolLinker {
public:
  hkArray<hkStringPtr> m_idToNameMap;
};

struct BSTDefaultScatterTable;

template <class K, class V, class S> class BSTHashMap;

struct BSTScatterTableBase {
  struct Entry {
    BSFixedString key;
    int value;
    Entry *next;
    Entry(const BSFixedString &k, const int &v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSFixedString &key, const int &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline void SetAt(const BSFixedString &key, const int &value) {
    unsigned secondHash;
    BSCRC32_GenerateCRC(secondHash, (unsigned __int64)key.data, 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          new (entry) Entry(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC(homeHash, (unsigned __int64)entry->key.data, 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash(this);
    }
  }
};

template <> class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> {
public:
  void *vptr;
  BSTScatterTableBase table;
};

namespace BShkbUtils {
// src: PC_PDB_2019 0x141703ed0
void RetrieveVariableNamesAndIDsFromSymbolLinker(
    const hkbSymbolLinker &arVariableLinker,
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armVariableToID,
    const BSFixedString &arProjectName) {
  for (int i = 0; i < arVariableLinker.m_idToNameMap.getSize(); ++i) {
    BSFixedString variableName(arVariableLinker.m_idToNameMap[i].cString());
    armVariableToID.table.SetAt(variableName, i);
  }
}
}
}   // namespace f4m_141703ed0

// @f4 0x141704600
// BShkbUtils::CreateBoneMapping   bshkbutils.cpp:748
namespace f4m_141704610 {
struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (!count)
            DeleteThis();
        return count;
    }
    long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        T* incoming = other.m_pObject;
        if (previous != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            m_pObject = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class BSFlattenedBoneRef;

// An NiNode in the game; only what this function needs.
class BSFlattenedBoneTree : public NiAVObject
{
public:
    static bool GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&);
};

// Field names inferred: the getters read the tree at +00 and use a negative index for the tree itself.
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : iBoneIndex(-1) {}
    NiPointer<BSFlattenedBoneTree> spTree;
    int iBoneIndex;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int count);
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141704610
void CreateBoneMapping(const BSFixedString& arProjectName, const hkaSkeleton& arHavokSkeleton,
    NiAVObject& arGamebryoSkeleton, BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>& arBoneMappingA)
{
    unsigned int count = arHavokSkeleton.m_bones.getSize();
    arBoneMappingA.SetSize(count);
    for (unsigned int i = 0; i < count; ++i)
    {
        BSFlattenedBoneRef boneRef;
        BSFlattenedBoneTree::GetBoneByName(&arGamebryoSkeleton, BSFixedString(arHavokSkeleton.m_bones[i].m_name.cString()), boneRef);
        arBoneMappingA[i] = boneRef;
    }
}
}
}   // namespace f4m_141704610

// @f4 0x1417050b0
// BShkbUtils::IsGraphInTransition   bshkbutils.cpp:1144
namespace f4m_1417050c0 {
// src: PC_PDB_2019 0x1417050c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)
class hkaBoneAttachment;
class hkbBindableCollector;
class hkbCharacterControllerDriver;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbBehaviorGraph;
class hkbGeneratorOutput;
class hkbNode;
class hkbHandIkDriver;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbSyncVariableSetup;
class hkbWorld;
struct hkbBehaviorGraphData;
struct hkbGenerateNodesJob;
struct hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;

class hkbAnimationBindingSet;
class hkbCharacter;
class hkbCharacterSetup;
class hkbContext;
class hkbEvent;
class hkbProjectData;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableValueSet;
class hkPseudoRandomGenerator;

// src: PDB 1.10.155 (enumeration hkbNodeType; the values the code uses)
enum hkbNodeType
{
    HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT = 0x30,
    HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT = 0x30,
    HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT = 0x31,
    HKB_NODE_TYPE_END_OF_SPU_TRANSITION_EFFECTS = 0x32,
    HKB_NODE_TYPE_MANUAL_SELECTOR_TRANSITION_EFFECT = 0x32
};

// src: PDB 1.10.155 (struct and members; the size, 0x18)
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
    unsigned char unknown014[0x4];
};

// src: Havok 2014.1.0 SDK, hkLocalArray.h (class template, constructor, destructor, wasReallocated and members;
// __forceinline is HK_FORCE_INLINE there)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};


// src: PDB 1.10.155 (struct and members; the size, 0x40)
struct hkbNodeInfo
{
    enum Flags
    {
        FLAG_NONE = 0,
        FLAG_IGNORE_EVENTS = 1,
        FLAG_IS_GENERATOR = 2,
        FLAG_SYNC_TO_PARENT = 4,
        FLAG_STOPPED = 8,
        FLAG_HAS_ACTIVATE_BEEN_CALLED = 0x10,
        FLAG_TOUCHED = 0x20,
        FLAG_IS_MODIFIER_ENABLED = 0x40
    };

    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
    unsigned char m_countParents;
    hkFlags<Flags, signed char> m_flags;
};

// src: PDB 1.10.155 (class, base and virtual slots 4 to 6; the size, 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);

    unsigned char unknown010[0x20];
};

// src: PDB 1.10.155 (class, base, members, virtual slots 7 to 22, the nested ChildrenInfo and isTransitionEffect; the size, 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState
    {
        CLONE_STATE_DEFAULT = 0,
        CLONE_STATE_TEMPLATE = 1,
        CLONE_STATE_CLONE = 2
    };

    struct ChildrenInfo
    {
        ChildrenInfo(hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& childInfos)
            : m_childInfos(childInfos)
        {
        }

        hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& m_childInfos;
    };

    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, float);
    virtual void handleEvent(const hkbContext&, const hkbEvent&);
    virtual void deactivate(const hkbContext&);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, ChildrenInfo&);
    virtual bool isValid(const hkbCharacter*, hkStringPtr&) const;
    virtual void precompute(const hkbContext&);
    virtual hkbNode* cloneNode(hkbBehaviorGraph&) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject&) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph&, hkReferencedObject&) const;
    virtual void setInternalState(const hkReferencedObject&);
    virtual void setInternalStateUser(const hkbContext&, const hkReferencedObject&, const hkPointerMap<short, hkbNodeInternalStateInfo const*, hkContainerHeapAllocator>&);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>&) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>&) const;

    bool isTransitionEffect() const
    {
        return m_type >= HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT && m_type <= HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT + 15;
    }

    static const hkInternalClassMember Members[0];

    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PDB 1.10.155 (class, base, members, virtual slots 4 to 5; the size, 0xd8)
class hkbCharacter : public hkReferencedObject
{
public:
    virtual ~hkbCharacter();
    hkbCharacterSetup* accessSetup() { return m_setup.val(); }
    virtual void getNearbyRigidBodies(const hkVector4f& sensorPosWS, float maxDistance, hkbPhysicsInterface* physicsInterface, hkArray<hkReferencedObject*, hkContainerHeapAllocator>& rigidBodies, unsigned int collisionFilterInfo, bool excludeThisCharacter, bool inCharactersOnly);
    virtual void getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters);

    static const hkInternalClassMember Members[0];

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;  // 0x10
    unsigned __int64 m_userData;                                          // 0x20
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;                                  // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PDB 1.10.155 (class, base, members; the size, 0x88)
class hkbGenerator : public hkReferencedObject
{
public:
    unsigned char unknown010[0x78];
};

// src: PDB 1.10.155 (enumeration hkbBehaviorGraph::VariableMode)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData;

    enum VariableMode
    {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };

    virtual void collectBindables(hkbBindableCollector& arCollector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& arSetup, hkbBehaviorGraph& arGraph, bool abFrom);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& arSetup, hkbBehaviorGraph& arGraph);
    virtual void activate(const hkbContext& arContext);
    virtual void update(const hkbContext& arContext, float afDeltaTime);
    virtual void handleEvent(const hkbContext& arContext, const hkbEvent& arEvent);
    virtual void deactivate(const hkbContext& arContext);
    virtual int getMaxNumChildren(int aiMaxChildren);
    virtual void getChildren(int aiChildIndex, hkbNode::ChildrenInfo& arChildrenInfo);
    virtual bool isValid(const hkbCharacter* apCharacter, hkStringPtr& arString) const;
    virtual void precompute(const hkbContext& arContext);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& arGraph) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& arState) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& arGraph, hkReferencedObject& arState) const;
    virtual void setInternalState(const hkReferencedObject& arState);
    virtual void setInternalStateUser(const hkbContext& arContext, const hkReferencedObject& arState, const hkPointerMap<short, hkbNodeInternalStateInfo const*, hkContainerHeapAllocator>& arMap);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& arEvents) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& arVariables) const;
    virtual void generate(const hkbContext& arContext, const hkbGeneratorOutput** appOutputs, hkbGeneratorOutput& arOutput, float afTime) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& arContext);
    virtual void setLocalTime(const hkbContext& arContext, float afTime);
    virtual void startEcho(float afDeltaTime);
    virtual void preUpdate(const hkbContext& arContext, float afTime);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& arChildren, const hkbContext& arContext);

    void initVariablesBeforeActivate();

    static const hkInternalClassMember Members[0];

    hkEnum<VariableMode, signed char> m_variableMode;                             // 0x88
    unsigned char unknown089[0x7];
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;             // 0x90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkbVariableValueSet* m_variableValueSet;                                      // 0x110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;
    hkbNodePartitionInfo* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    unsigned char unknown144[0x4];
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
    unsigned short m_nextUniqueId;
    hkBool m_isActive;                                                            // 0x1aa
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

namespace BShkbUtils
{
    // src: PC_PDB_2019 0x1417050c0
    bool IsGraphInTransition(const hkbCharacter& arCharacter)
    {
        bool bInTransition = false;
        hkbBehaviorGraph* pGraph = arCharacter.m_behaviorGraph.val();
        if (pGraph && pGraph->m_isActive)
        {
            hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& activeNodes = *pGraph->m_activeNodes;
            for (int i = 0; !bInTransition && i < activeNodes.getSize(); ++i)
            {
                hkbNodeInfo* pNodeInfo = activeNodes[i];
                if (!pNodeInfo || !pNodeInfo->m_nodeTemplate || !pNodeInfo->m_nodeTemplate->isTransitionEffect())
                {
                    bInTransition = false;
                    continue;
                }
                hkbNode* pNodeClone = pNodeInfo->m_nodeClone;
                bInTransition = true;
                if (!pNodeClone || pNodeClone->m_type != HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT)
                    continue;
                hkLocalArray<hkbNodeChildInfo> childInfos(pNodeClone->getMaxNumChildren(1));
                hkbNode::ChildrenInfo childInfo(childInfos);
                pNodeClone->getChildren(1, childInfo);
                unsigned int uiNumNotStopped = 0;
                const int numChildren = childInfo.m_childInfos.getSize();
                for (int j = 0; j < numChildren; ++j)
                {
                    uiNumNotStopped += childInfo.m_childInfos[j].m_stopped == false;
                }
                bInTransition = uiNumNotStopped > 1;
            }
        }
        return bInTransition;
    }
}
}   // namespace f4m_1417050c0

// @f4 0x141705d50
// BShkbUtils::GraphTraverser::Next   bshkbutils.cpp:1736
namespace f4m_141705d60 {
class hkbNode;
struct ChildInfo {
    hkbNode *node;
    void *context;
    void *behavior;
};
template <class T> class hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;

  public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }
    ~hkLocalArray() {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
struct ChildCollector {
    hkArray<ChildInfo> *children;
};
struct NodeMethods {
    void *inherited[11];
    int (*childCount)(hkbNode *, int);
    void (*getChildren)(hkbNode *, int, ChildCollector &);
};
class hkbNode {
  public:
    NodeMethods *methods;
};

struct BSTObjectArenaScrapAlloc {
    void *allocator;
};
template <class T, class Alloc, unsigned N> struct BSTObjectArena : private Alloc {
    struct Page {
        char cBuffer[sizeof(T) * N];
        Page *pNext;
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    char *pCurrAddPos;
    char *pCurrHeadPos;
    unsigned Size;
    void removeFront() {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= pHead->cBuffer + sizeof(pHead->cBuffer)) {
            Page *pNext = pHead->pNext;
            if (pHead == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else
                pCurrHeadPos = pNext->cBuffer;
            pHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNext;
        }
        --Size;
    }
};
namespace BShkbUtils {
class GraphTraverser {
    BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32> VisitQueue;
    char SeenNodes[32];
    int Flags;

  public:
    hkbNode *Next();
};
} // namespace BShkbUtils
extern bool BSTBTreePolicy_SetAtIfNotPresentImpl(void *, hkbNode *const &, hkbNode *const &);
extern void *BSTObjectArena_Reserve(void *);
// src: PC_PDB_2019 0x141705d60
hkbNode *BShkbUtils::GraphTraverser::Next() {
    hkbNode *node = 0;
    if (VisitQueue.Size) {
        node = *reinterpret_cast<hkbNode **>(VisitQueue.pCurrHeadPos);
        VisitQueue.removeFront();

        hkLocalArray<ChildInfo> storage(node->methods->childCount(node, Flags));
        ChildCollector childInfos = {&storage};
        node->methods->getChildren(node, Flags, childInfos);
        for (int i = 0; i < childInfos.children->getSize(); ++i) {
            hkbNode *childInfo = (*childInfos.children)[i].node;
            if (BSTBTreePolicy_SetAtIfNotPresentImpl(SeenNodes, childInfo, childInfo)) {
                hkbNode **slot = static_cast<hkbNode **>(BSTObjectArena_Reserve(&VisitQueue));
                if (slot)
                    *slot = childInfo;
            }
        }
    }
    return node;
}
}   // namespace f4m_141705d60

// @f4 0x1417060a0
// BShkbUtils::SetupStateMachineTemplateMap   bshkbutils.cpp:1269
namespace f4m_1417060b0 {
// BShkbUtils::SetupStateMachineTemplateMap
// src: PC_PDB_2019 0x1417060b0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class hkbNode
{
public:
	char pad00[0x40];
	unsigned short m_id;
	signed char m_cloneState;
	unsigned char m_type;
	void* m_nodeInfo;
};

class hkbStateMachine : public hkbNode
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class PreviousValueFunctor>
	bool SetAt(Entry* apTable, unsigned int auiHash, const Key& aKey, const Value& aValue, PreviousValueFunctor& aPreviousValueFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	bool Insert(const Key& aKey, const Value& aValue)
	{
		unsigned int uiHash = this->GetHash(aKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!this->SetAt(this->kAllocator.pEntries, uiHash, aKey, aValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

typedef BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> SMEntry;
typedef BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<SMEntry>, 8> SMTraits;

struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
class BSTHashMap
{
public:
	unsigned __int64 uiPad00;
	BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
		BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > kTable;

	bool Insert(const Key& aKey, const Value& aValue) { return kTable.Insert(aKey, aValue); }
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
public:
	~BSTObjectArena();
	char pad00[0x40];
};

template <class T>
struct BSTScrapSetEntry
{
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
	~BSTBTreePolicy();
	char pad00[0x30];
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
	};
	BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

namespace BShkbUtils
{
	class GraphTraverser
	{
	public:
		GraphTraverser(int aiNodeTypes, hkbNode* apRoot);
		hkbNode* Next();

		BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> VisitQueue;
		BSTScrapSet<hkbNode*> SeenNodes;
	};

	void SetupStateMachineTemplateMap(hkbNode& arRootToTraverse, BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>& arIdToStateMachineTemplateMap)
	{
		GraphTraverser traverser(4, &arRootToTraverse);
		for (hkbNode* pNode = traverser.Next(); pNode; pNode = traverser.Next())
		{
			if (pNode->m_type == 8)
			{
				hkbStateMachine& rstateMachine = static_cast<hkbStateMachine&>(*pNode);
				arIdToStateMachineTemplateMap.Insert(pNode->m_id, &rstateMachine);
			}
		}
	}
}
}   // namespace f4m_1417060b0

// @f4 0x1417069e0
// `anonymous namespace'::LoadBehaviorHelper   bshkbutils.cpp:1961
namespace f4m_1417069f0 {
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena() throw();

private:
  void *Reserve() throw();

public:
  void push(const T &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pPos) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};

class hkbNode : public hkReferencedObject {
public:
  char nodeData[0x43 - sizeof(hkReferencedObject)];
  unsigned char m_type;
};
class hkbBehaviorGraph : public hkbNode {
public:
  char graphData[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
};
class hkbBehaviorReferenceGenerator : public hkbNode {
public:
  char generatorData[0x88 - sizeof(hkbNode)];
  hkStringPtr m_behaviorName;
};
struct LoadedBehavior {
  hkbBehaviorGraph *graph;
  explicit LoadedBehavior(hkReferencedObject *value) throw();
  LoadedBehavior(const LoadedBehavior &other) throw();
  ~LoadedBehavior() throw() {
    if (graph)
      graph->removeReference();
  }
};
extern void LoadedBehavior_ctor(LoadedBehavior *, hkReferencedObject *) throw();
extern void LoadedBehavior_ctor_2(LoadedBehavior *, const LoadedBehavior &) throw();
inline LoadedBehavior::LoadedBehavior(hkReferencedObject *value) throw() {
  LoadedBehavior_ctor(this, value);
}
inline LoadedBehavior::LoadedBehavior(const LoadedBehavior &other) throw() {
  LoadedBehavior_ctor_2(this, other);
}

class BSResourceAssetLoader {
public:
  struct Methods {
    void *preceding[4];
    hkbBehaviorGraph *(*load)(BSResourceAssetLoader *, const char *,
                              const char *, const hkClass &);
  } *methods;
};
extern hkClass hkbBehaviorGraphClass;
struct SeenNodeSet {
  char treeState[32];
  ~SeenNodeSet() throw();
};
extern void BSTBTreePolicy_dtor(SeenNodeSet *) throw();
inline SeenNodeSet::~SeenNodeSet() throw() { BSTBTreePolicy_dtor(this); }
namespace BShkbUtils {
class GraphTraverser {
  BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32> VisitQueue;
  SeenNodeSet SeenNodes;
  int Flags;

public:
  GraphTraverser(int, hkbNode *) throw();
  hkbNode *Next() throw();
};
} // namespace BShkbUtils
typedef BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>
    BehaviorArena;
// src: PC_PDB_2019 0x1417069f0
hkbBehaviorGraph *
LoadBehaviorHelper(const char *apRootDir, const char *apFilename,
                   BSResourceAssetLoader &arResourceAssetLoader,
                   BehaviorArena &arUniqueGraphA) {
  hkRefPtr<hkbBehaviorGraph> graph;
  graph.setAndDontIncrementRefCount(arResourceAssetLoader.methods->load(
      &arResourceAssetLoader, apRootDir, apFilename, hkbBehaviorGraphClass));
  if (graph) {
    LoadedBehavior temp(graph);
    int found = -1, index = 0;
    for (BehaviorArena::const_iterator it = arUniqueGraphA.begin(),
                                       end = arUniqueGraphA.end();
         it != end; ++index, ++it) {
      if ((*it).graph == temp.graph) {
        found = index;
        break;
      }
    }
    if (found == -1)
      arUniqueGraphA.push(temp);
    BShkbUtils::GraphTraverser traverser(12, graph->m_rootGenerator);
    while (graph) {
      hkbNode *node = traverser.Next();
      if (!node)
        break;
      if (node->m_type != 2)
        continue;
      const char *filename = static_cast<hkbBehaviorReferenceGenerator *>(node)
                                 ->m_behaviorName.cString();
      if (filename &&
          !LoadBehaviorHelper(apRootDir, filename, arResourceAssetLoader,
                              arUniqueGraphA)) {
        graph = static_cast<hkbBehaviorGraph *>(0);
        break;
      }
    }
  }
  return graph;
}
}   // namespace f4m_1417069f0

// @f4 0x141707130
// `anonymous namespace'::LoadCharacterData   bshkbutils.cpp:2148
namespace f4m_141707140 {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

template <uint32_t SIZE>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace FilePathUtilities {
    bool Join(const char* apPath, const char* apFile, BSStaticStringT<260>& arResult);
}


class hkbProjectStringData : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_animationFilenames;
    hkArray<hkStringPtr> m_behaviorFilenames;
    hkArray<hkStringPtr> m_characterFilenames;
    hkArray<hkStringPtr> m_eventNames;
    hkStringPtr m_animationPath;
    hkStringPtr m_behaviorPath;
    hkStringPtr m_characterPath;
};

class hkbProjectData : public hkReferencedObject {
public:
    hkVector4f m_worldUpWS;
    hkRefPtr<hkbProjectStringData> m_stringData;
};

class hkbCharacterData;
extern const hkClass hkbCharacterDataClass;

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkbCharacterSetup();
    void setData(hkbCharacterData* apData);
    char cPad[0x68 - 0x10];
};

class hkbAssetLoader : public hkReferencedObject {
public:
    virtual void* loadAsset(const char* apRootPath, const char* apFilename, const hkClass& arClass) = 0;
};

class BSResourceAssetLoader : public hkbAssetLoader {
};

struct hkbBehaviorLoadingUtils {
    static void loadRetargetingSkeletonMappers(hkbCharacterSetup* apSetup, hkbAssetLoader& arLoader, const char* apPath, hkArray<hkStringPtr>& arLoadedFiles);
};

void LoadCharacterData_f(const char* apRootPath, hkbProjectData& arhkbProjectData, class hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader);

class hkbCharacter : public hkReferencedObject {
    friend void LoadCharacterData_f(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader);
public:
    char cPad[0x78 - 0x10];
    hkRefPtr<hkbCharacterSetup> m_setup;
private:
    void refreshOutput();
};

// src: PC_PDB_2019 0x141707140 (`anonymous namespace'::LoadCharacterData)
void LoadCharacterData_f(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, BSResourceAssetLoader& arResourceAssetLoader)
{
    MemoryContextScope kScope(0x73);
    BSStaticStringT<260> scharacterPath;
    hkbProjectStringData* pStringData = arhkbProjectData.m_stringData;
    FilePathUtilities::Join(apRootPath, pStringData->m_characterPath.cString(), scharacterPath);
    if (pStringData->m_characterFilenames.getSize() >= 1) {
        hkbCharacterData* pData = static_cast<hkbCharacterData*>(arResourceAssetLoader.loadAsset(scharacterPath.c_str(), pStringData->m_characterFilenames[0].cString(), hkbCharacterDataClass));
        if (pData) {
            hkbCharacterSetup* pSetup = new hkbCharacterSetup();
            pSetup->setData(pData);
            reinterpret_cast<hkReferencedObject*>(pData)->removeReference();
            arhkbCharacter.m_setup = pSetup;
            arhkbCharacter.refreshOutput();
            pSetup->removeReference();

            hkArray<hkStringPtr> loadedFilesA;
            hkbBehaviorLoadingUtils::loadRetargetingSkeletonMappers(arhkbCharacter.m_setup, arResourceAssetLoader, pStringData->m_animationPath.cString(), loadedFilesA);
        }
    }
}
}   // namespace f4m_141707140

// @f4 0x141707600
// `anonymous namespace'::LoadRagdoll   bshkbutils.cpp:2678
namespace f4m_141707610 {
class hkClass
{
public:
    const char* getName() const;
};

class hkRootLevelContainer
{
public:
    struct NamedVariant
    {
        hkStringPtr m_name;
        hkStringPtr m_className;
        void* m_object;
    };

    void* findObjectByType(const char* typeName, const void* previousObject) const;

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants;
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaSkeletonMapperData
{
public:
    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapperData m_mapping;
};

class hknpRagdollData : public hkReferencedObject
{
public:
    unsigned char m_unknown010[0x68];
    hkRefPtr<const hkaSkeleton> m_skeleton;
};

class hkbRagdollInterface : public hkReferencedObject
{
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    float m_ragdollBlendOutTime;
    unsigned char m_worldFromModelModeData[8];
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUint64 m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    void* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkReferencedObject> m_characterControllerDriver;
    hkRefPtr<hkReferencedObject> m_footIkDriver;
    hkRefPtr<hkReferencedObject> m_handIkDriver;
    hkRefPtr<hkReferencedObject> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;

    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);
};

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface
{
public:
    hkbnpSerializedRagdollInterface(hknpRagdollData* ragdollData);

    hknpRagdollData* m_ragdollData;
};

extern hkClass hknpRagdollDataClass_f;  // hknpRagdollDataClass
extern hkClass hkaSkeletonMapperClass_f;  // hkaSkeletonMapperClass

// src: PC_PDB_2019 0x141707610
namespace
{
bool LoadRagdoll(hkbCharacter& arhkbCharacter, hkRootLevelContainer const& arRootContainer)
{
    hknpRagdollData* ragdollData =
        static_cast<hknpRagdollData*>(arRootContainer.findObjectByType(hknpRagdollDataClass_f.getName(), nullptr));
    const hkaSkeleton* ragdollSkeleton = ragdollData ? ragdollData->m_skeleton : nullptr;
    bool loaded = false;
    bool result = ragdollSkeleton != nullptr;
    if (ragdollSkeleton)
    {
        hkbRagdollInterface* ragdollInterface = new hkbnpSerializedRagdollInterface(ragdollData);
        arhkbCharacter.setRagdollInterface(ragdollInterface);
        ragdollInterface->removeReference();

        for (hkaSkeletonMapper* mapper =
                 static_cast<hkaSkeletonMapper*>(arRootContainer.findObjectByType(hkaSkeletonMapperClass_f.getName(), nullptr));
             mapper != nullptr;
             mapper = static_cast<hkaSkeletonMapper*>(
                 arRootContainer.findObjectByType(hkaSkeletonMapperClass_f.getName(), mapper)))
        {
            if (mapper->m_mapping.m_skeletonA == ragdollSkeleton)
                arhkbCharacter.m_setup->m_ragdollToAnimationSkeletonMapper = mapper;
            if (mapper->m_mapping.m_skeletonB == ragdollSkeleton)
                arhkbCharacter.m_setup->m_animationToRagdollSkeletonMapper = mapper;
        }

        if (arhkbCharacter.m_ragdollDriver)
        {
            arhkbCharacter.m_ragdollDriver->m_useAsynchronousStepping = true;
            arhkbCharacter.m_ragdollDriver->m_autoAddRemoveRagdollToWorld = false;
        }
        loaded = true;
    }
    return loaded || result;
}
}  // namespace
}   // namespace f4m_141707610

// @f4 0x141708270
// `anonymous namespace'::ConvertAnnotationsToTriggers   bshkbutils.cpp:2381
namespace f4m_141708280 {
struct hkaAnnotationTrack
{
    struct Annotation
    {
        float m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimatedReferenceFrame;

class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;                       // 0x10 (hkEnum<AnimationType,int>)
    float m_duration;                 // 0x14
    int m_numberOfTransformTracks;    // 0x18
    int m_numberOfFloatTracks;        // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion;                        // 0x20
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;    // 0x28
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;    // 0x10
    hkRefPtr<hkaAnimation> m_animation;    // 0x18
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;                                                          // 0x10
    float m_weight;                                                             // 0x14
    hkArray<unsigned char, hkContainerHeapAllocator> m_transformTrackWeights;   // 0x18
    hkArray<unsigned char, hkContainerHeapAllocator> m_floatTrackWeights;       // 0x28
    hkRefPtr<hkaAnimationBinding> m_binding;                                    // 0x38
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
};

class hkbEventPayload;

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbClipTriggerArray;

// Stand-in: hkbGenerator's own and inherited (hkbNode, hkbBindable) members are not used here; the filler only
// places hkbClipGenerator's fields at their PC_PDB_2019 offsets (first one at 0x88).
class hkbGenerator : public hkReferencedObject
{
public:
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    void addTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation);

    hkStringPtr m_animationBundleName;              // 0x88
    hkStringPtr m_animationName;                    // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;       // 0x98
    unsigned int m_userPartitionMask;               // 0xa0
    float m_cropStartAmountLocalTime;               // 0xa4
    float m_cropEndAmountLocalTime;                 // 0xa8
    float m_startTime;                              // 0xac
    float m_playbackSpeed;                          // 0xb0
    float m_enforcedDuration;                       // 0xb4
    float m_userControlledTimeFraction;             // 0xb8
    short m_animationBindingIndex;                  // 0xbc
    signed char m_mode;                             // 0xbe (hkEnum<PlaybackMode,signed char>)
    char m_flags;                                   // 0xbf
    unsigned __int64 uiUnknownC0;                   // m_animDatas (hkArray), not used here
    unsigned __int64 uiUnknownC8;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;   // 0xd0
};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    // reasoned names: the slot at 0x28 maps the table's event id before it reaches addTrigger
    virtual int getExternal(int internal) const;   // 20
    virtual int getInternal(int external) const;   // 28
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int auiSeed);
}


namespace BSStringPool {
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

struct BSTScatterTableEntry
{
    BSFixedString key;
    int value;
    BSTScatterTableEntry* pNext;
};

template<class K, class V, template<class, class> class Table>
class BSTHashMap;
template<class K, class V> class BSTDefaultScatterTable;

template<>
class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>
{
public:
    unsigned int size() const { return uiSize - uiFree; }

    BSTScatterTableEntry* GetAtImpl(BSTScatterTableEntry* apTable, unsigned int auiHash, const BSFixedString& akKey) const
    {
        BSTScatterTableEntry* pResult = 0;
        if (apTable) {
            BSTScatterTableEntry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key.pData == akKey.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEOL);
            }
        }
        return pResult;
    }

    bool GetAt(const BSFixedString& akKey, int& aValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        BSTScatterTableEntry* pEntry = GetAtImpl(pTable, uiHash, akKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    unsigned __int64 uiUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiSize;             // 0x0c
    unsigned int uiFree;             // 0x10
    unsigned int uiLastFree;         // 0x14
    BSTScatterTableEntry* pEOL;      // 0x18
    unsigned __int64 uiAllocator;    // 0x20
    BSTScatterTableEntry* pTable;    // 0x28
};


namespace {

// src: PC_PDB_2019 0x141708280
void ConvertAnnotationsToTriggers(hkbClipGenerator& arClipGenerator,
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& arAnnotationToEventIdMap,
    const hkbSymbolIdMap* apEventIdMap)
{
    if (arAnnotationToEventIdMap.size() == 0)
        return;

    hkaAnimation* pAnimation = (arClipGenerator.m_animationControl && arClipGenerator.m_animationControl->m_binding)
        ? arClipGenerator.m_animationControl->m_binding->m_animation : hkRefPtr<hkaAnimation>();

    const int iNumTracks = pAnimation ? pAnimation->m_annotationTracks.getSize() : 0;
    for (int i = 0; i < iNumTracks; ++i) {
        const hkaAnnotationTrack& track = pAnimation->m_annotationTracks[i];
        const int iNumAnnotations = track.m_annotations.getSize();
        for (int j = 0; j < iNumAnnotations; ++j) {
            const hkaAnnotationTrack::Annotation& annotation = track.m_annotations[j];
            BSFixedString eventName(annotation.m_text.cString());
            int eventId = -1;
            arAnnotationToEventIdMap.GetAt(eventName, eventId);
            if (eventId != -1) {
                if (apEventIdMap)
                    eventId = apEventIdMap->getInternal(eventId);
                if (eventId != -1) {
                    hkbEventBase event = { eventId, 0 };
                    arClipGenerator.addTrigger(annotation.m_time, event, false, false, true);
                }
            }
        }
    }
}

}
}   // namespace f4m_141708280

// @f4 0x141708a40
// `anonymous namespace'::ClipAddingFunctor::operator()   bshkbutils.cpp:2661
namespace f4m_141708a50 {
class BSFixedString {
public:
	BSFixedString(const char* apString);
	BSFixedString(const BSFixedString& aRhs);
	~BSFixedString();
	void* pData;
};

template <unsigned int N>
class BSStaticStringT {
public:
	BSStaticStringT() : pString(0), uiLength(0) {}
	const char* c_str() const { return pString ? pString : ""; }

	char acBuffer[N];
	char* pString;
	unsigned int uiLength;
};

namespace FilePathUtilities {
bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}


struct hkaDefaultAnimationControl {
	char unk00[0x10];
	float fLocalTime;
};

class hkbClipGenerator {
public:
	char unk00[0x30];
	uint64_t uiType;
	hkStringPtr m_name;
	char unk40[0x48];
	hkStringPtr m_animationBundleName;
	hkStringPtr m_animationName;
	char unk98[0x18];
	float m_playbackSpeed;
	char unkB4[8];
	short m_animationBindingIndex;
	signed char m_mode;
	char m_flags;
	char unkC0[0x10];
	hkaDefaultAnimationControl* m_animationControl;
};

class hkbContext;

struct SubgraphIdentifier {
	uint64_t uiID;
};

void SubgraphIdentifier_ctor(SubgraphIdentifier* apID);

namespace BSBehaviorGraphSwapUtils {
bool GetIDForContext(const hkbContext& arContext, SubgraphIdentifier& arID);
}

namespace BShkbUtils {
struct RecursionParameters {
	float fBlendWeight;
	float fMotionWeight;
	unsigned short usUserData;
	unsigned char InactiveAndDepth;
	bool bUseNodeMap;
};
}

namespace AnimationGraphData {
struct WeightedClipData {
	WeightedClipData(uint64_t auiID, const char* apGraphName, const char* apClipName, float afSpeed, float afBlend, float afMotion, float afOffset, bool abA, short asIndex, bool abC)
		: uiID(auiID), GraphName(apGraphName), ClipName(apClipName), fSpeed(afSpeed), fBlend(afBlend), fMotion(afMotion), fOffset(afOffset), bA(abA), bB(asIndex == -1), bC(abC)
	{
	}

	uint64_t uiID;
	BSFixedString GraphName;
	BSFixedString ClipName;
	float fSpeed;
	float fBlend;
	float fMotion;
	float fOffset;
	bool bA;
	bool bB;
	bool bC;
};
}

class ClipArena {
public:
	void* BSTObjectArena_Reserve_2();
};

class ClipAddingFunctor {
public:
	virtual bool ClipAddingFunctor_op_call(const hkbContext& arContext, float afTimeOffset, hkbClipGenerator& arClipGenerator, BShkbUtils::RecursionParameters& arRecursionParams);

	ClipArena* pArena;
};


// src: PC_PDB_2019 0x141708a50
bool ClipAddingFunctor::ClipAddingFunctor_op_call(const hkbContext& arContext, float afTimeOffset, hkbClipGenerator& arClipGenerator, BShkbUtils::RecursionParameters& arRecursionParams)
{
	float fOffset = 0.0f;
	if (arClipGenerator.m_animationControl)
		fOffset = afTimeOffset + arClipGenerator.m_animationControl->fLocalTime;
	BSStaticStringT<260> animationName;
	BSStaticStringT<260> unused;
	FilePathUtilities::SplitExt(arClipGenerator.m_animationName.cString(), animationName, unused);
	SubgraphIdentifier identifier;
	SubgraphIdentifier_ctor(&identifier);
	BSBehaviorGraphSwapUtils::GetIDForContext(arContext, identifier);
	short sIndex = arClipGenerator.m_animationBindingIndex;
	AnimationGraphData::WeightedClipData kData(identifier.uiID, arClipGenerator.m_name.cString(), animationName.c_str(), arClipGenerator.m_playbackSpeed, arRecursionParams.fBlendWeight, arRecursionParams.fMotionWeight, fOffset, (arClipGenerator.m_flags & 4) > 0, sIndex, arClipGenerator.uiType == 8);
	void* pMem = pArena->BSTObjectArena_Reserve_2();
	if (pMem)
		new (pMem) AnimationGraphData::WeightedClipData(kData);
	return true;
}
}   // namespace f4m_141708a50

// @f4 0x141709d10
// `anonymous namespace'::LinkBehavior<BSTSmallArray<LoadedBehavior,1> >   bshkbutils.cpp:2120
namespace f4m_141709d20 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void virtual01();
    virtual void virtual02();
    virtual void deleteThisReferencedObject() const;

    void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        mutable long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };
};

class hkbSymbolLinker;
class hkbBehaviorGraphStringData;

class hkbBehaviorGraphData {
public:
    char pad000[0x68];
    hkbBehaviorGraphStringData* m_stringData;  // 68
};

class hkBool {
public:
    hkBool& operator=(bool b)
    {
        m_bool = static_cast<char>(b);
        return *this;
    }
    char m_bool;
};

class hkbBehaviorGraph : public hkReferencedObject {
public:
    char pad010[0xb8];
    hkbBehaviorGraphData* m_data;  // c8
    char pad0d0[0xdb];
    hkBool m_isLinked;  // 1ab
};

template <class TYPE>
class hkRefPtr {
public:
    hkRefPtr(TYPE* e)
    {
        m_pntr = e;
        if (e) {
            e->addReference();
        }
    }
    hkRefPtr(const hkRefPtr& rp)
    {
        m_pntr = rp.m_pntr;
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
    }
    ~hkRefPtr()
    {
        TYPE* p = m_pntr;
        if (p) {
            p->removeReference();
        }
    }
    operator TYPE*() const { return m_pntr; }
    TYPE* operator->() const { return m_pntr; }
    TYPE* val() const { return m_pntr; }

    TYPE* m_pntr;
};

// One behavior graph loaded for a character.
struct LoadedBehavior {
    LoadedBehavior(const LoadedBehavior& rhs);

    hkRefPtr<hkbBehaviorGraph> spBehavior;
};

// The small-buffer block of a BSTSmallArray; bit 31 of the capacity marks the local buffer.
template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() const { return (capacity & 0x80000000) ? (void*)local : heap; }

    uint32_t capacity;  // 00
    union {
        void* heap;
        char local[BUFFER_SIZE];
    };  // 08
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : item(0) {}
    BSTArrayIterator(T* item) : item(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : item(other.item) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other)
    {
        if (this != &other) {
            item = other.item;
        }
        return *this;
    }
    T& operator*() const { return *item; }
    T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetItems() const { return static_cast<T*>(this->GetData()); }
    T& operator[](uint32_t index) { return GetItems()[index]; }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }
};

void LinkBehavior_f(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker, hkbSymbolLinker* variableLinker,
                   hkbSymbolLinker* eventLinker, hkbSymbolLinker* characterPropertyLinker);

class hkbBehaviorLinkingUtils {
public:
    static void linkBehaviorAttributes(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorVariables(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorEvents(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);
    static void linkBehaviorCharacterProperties(hkbBehaviorGraph& behavior, hkbSymbolLinker& linker);

private:
    static void linkSubBehavior(hkbBehaviorGraph& rootBehavior, hkbBehaviorGraph& subBehavior, hkbSymbolLinker* attributeLinker,
                                hkbSymbolLinker* variableLinker, hkbSymbolLinker* eventLinker,
                                hkbSymbolLinker* characterPropertyLinker);
    friend void LinkBehavior_f(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker,
                              hkbSymbolLinker* variableLinker, hkbSymbolLinker* eventLinker,
                              hkbSymbolLinker* characterPropertyLinker);
};

// Links the root behavior's symbols, then each sub-behavior into the root.
void LinkBehavior_f(BSTSmallArray<LoadedBehavior, 1>& behaviors, hkbSymbolLinker* attributeLinker, hkbSymbolLinker* variableLinker,
                   hkbSymbolLinker* eventLinker, hkbSymbolLinker* characterPropertyLinker)
{
    if (!behaviors.empty()) {
        hkRefPtr<hkbBehaviorGraph> spRootBehavior = behaviors[0].spBehavior;
        if (spRootBehavior) {
            spRootBehavior->m_isLinked = true;
            if (spRootBehavior->m_data && spRootBehavior->m_data->m_stringData) {
                hkbBehaviorLinkingUtils::linkBehaviorAttributes(*spRootBehavior, *attributeLinker);
                hkbBehaviorLinkingUtils::linkBehaviorVariables(*spRootBehavior, *variableLinker);
                hkbBehaviorLinkingUtils::linkBehaviorEvents(*spRootBehavior, *eventLinker);
                hkbBehaviorLinkingUtils::linkBehaviorCharacterProperties(*spRootBehavior, *characterPropertyLinker);
            }
            BSTSmallArray<LoadedBehavior, 1>::iterator it;
            it = behaviors.begin();
            BSTSmallArray<LoadedBehavior, 1>::iterator itEnd = behaviors.end();
            for (; it != itEnd; ++it) {
                LoadedBehavior behavior(*it);
                if (behavior.spBehavior) {
                    hkbBehaviorLinkingUtils::linkSubBehavior(*spRootBehavior, *behavior.spBehavior, attributeLinker, variableLinker,
                                                             eventLinker, characterPropertyLinker);
                }
            }
        }
    }
}
}   // namespace f4m_141709d20

// @f4 0x14170a540
// BSResource::Replicate<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>   bsresourceutil.h:96
namespace f4m_14170a550 {
class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* pVTable;
        uint32_t uiCtrl;
        volatile long iRefCount;
    };

    // src: RTTI (a base of EntryDBBase)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        T_Entry* pHead;
        T_Entry* pTail;
        uint64_t uiCount;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // Entries whose last handle went away wait one full turn of the release queue.
        void Release(HkxEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 31);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1438ccfd0;
    }

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        explicit RHandleType(T_Entry* apEntry)
        {
            if (apEntry)
            {
                _InterlockedIncrement(&apEntry->iRefCount);
            }
            pEntry = apEntry;
        }

        ~RHandleType()
        {
            Release(pEntry);
        }

        void Swap(RHandleType& arOther)
        {
            if (arOther.pEntry != pEntry)
            {
                T_Entry* pPrevious = pEntry;
                pEntry = arOther.pEntry;
                arOther.pEntry = pPrevious;
            }
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };

    template <class T_Entry, class T_EntryDB>
    void Replicate(RHandleType<T_Entry, T_EntryDB>& arDest, const RHandleType<T_Entry, T_EntryDB>& arSource);

    typedef RHandleType<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

    // Gives arDest its own reference to arSource's entry; the handle it held before is released.
    // src: PC_PDB_2019 0x14170a550
    template <>
    void Replicate<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> >(HkxHandle& arDest, const HkxHandle& arSource)
    {
        arDest.Swap(arSource.pEntry ? HkxHandle(arSource.pEntry) : HkxHandle());
    }
}
}   // namespace f4m_14170a550

// @f4 0x14170c0f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1024
namespace f4m_14170c100 {
// Destroys a scatter table of BSFixedString pairs that lives in a scrap heap: releases every used entry,
// returns the entry block to the scrap heap and empties the table.

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (symbol name)
    ~BSFixedString();

    void* data;
};

// src: PC_PDB_2019 (class name)
class ScrapHeap {
public:
    // src: PC_PDB_2019 (symbol name)
    void Deallocate(void* block);
};

// src: PC_PDB_2019 (class name)
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019 (class name)
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    void Deallocate(Entry* entries) { heap->Deallocate(entries); }

    ScrapHeap* heap;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int Unknown>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Allocator AllocatorType;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    // src: PC_PDB_2019 (symbol name)
    static void NoOpFunctor(const KeyType& key, const ValueType& value);

    uint32_t unk00;
    uint32_t capacity;  // src: reasoned name
    uint32_t free;      // src: reasoned name
    uint32_t lastFree;  // src: reasoned name
    const EntryType* sentinel;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType EntryType;

protected:
    BSTScatterTableBase(unsigned int initialCapacity);
    ~BSTScatterTableBase();

public:
    typename Traits::AllocatorType allocator;  // src: reasoned name
    EntryType* entries;                         // src: reasoned name
};

typedef BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<
                                  BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> >,
                              8>
    BSFixedStringScrapTableTraits;

// src: PC_PDB_2019 0x14170c100
template <>
BSTScatterTableBase<BSFixedStringScrapTableTraits>::~BSTScatterTableBase()
{
    if (entries) {
        EntryType* entry = entries;
        uint32_t count = this->capacity;
        while (count) {
            --count;
            if (entry->next) {
                NoOpFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~EntryType();
            }
            ++entry;
        }
        allocator.Deallocate(entries);
        this->capacity = 0;
        entries = 0;
    } else {
        this->capacity = 0;
    }
    this->free = this->capacity;
    this->lastFree = this->capacity;
}
}   // namespace f4m_14170c100

// @f4 0x14170c260
// hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::~hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>   hklocalarray.h:54
namespace f4m_14170c270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct ProspectiveTransitionInfo {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_14170c270

// @f4 0x14170cda0
// BShkbUtils::CreateStateArrayFunctor::operator()   bshkbutils.cpp:676
namespace f4m_14170cdb0 {
class BSFixedString {
public:
    BSFixedString();
    explicit BSFixedString(const char* value);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& other);
    uint32_t QLength() const;
    const char* QString() const;

private:
    const char* entry;
};

extern BSFixedString StateNamePrefixSC;
extern "C" int (__cdecl* const __imp__strnicmp)(const char*, const char*, size_t);

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, unsigned int BlockSize>
class BSTObjectArena {
public:
    void Add(const T& value) { new (Reserve()) T(value); }

private:
    void* Reserve();
    unsigned char arenaState[0x40];
};

class hkbVariableValueSet : public hkReferencedObject {
public:
    const int* m_wordVariableValues;
};

namespace BShkbUtils {
class CreateStateArrayFunctor : public BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32> {
public:
    BSContainer::ForEachResult operator()(const BSFixedString& variableName, int variableIndex);

private:
    const hkbVariableValueSet* variableValues;
    int maxStateIndex;
};
}

// src: PC_PDB_2019 0x14170cdb0
BSContainer::ForEachResult BShkbUtils::CreateStateArrayFunctor::operator()(const BSFixedString& variableName,
                                                                          int variableIndex) {
    if (variableName.QLength() > StateNamePrefixSC.QLength()) {
        const char* prefix = StateNamePrefixSC.QString();
        const char* name = variableName.QString();
        if (__imp__strnicmp(name, prefix, StateNamePrefixSC.QLength()) == 0) {
            BSTTuple<BSFixedString, int> state;
            const char* fullName = variableName.QString();
            state.first = BSFixedString(fullName + StateNamePrefixSC.QLength());
            const int value = variableValues->m_wordVariableValues[variableIndex];
            state.second = value < 0 ? 0 : value;
            if (state.second > maxStateIndex)
                maxStateIndex = state.second;
            Add(state);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14170cdb0
