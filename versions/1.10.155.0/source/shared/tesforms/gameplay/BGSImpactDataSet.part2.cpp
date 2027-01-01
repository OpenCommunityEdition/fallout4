#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <new>

// @f4 0x1404ac970
// BGSImpactDataSet::ClearData   bgsimpactdataset.cpp:75
namespace f4m_1404ac980 {
// src: PC_PDB_2019 0x1404ac980
// BGSImpactDataSet::ClearData -- virtual function slot 8.
// Original source file: Shared/TESForms/Gameplay/BGSImpactDataSet.cpp

class BGSMaterialType;
class BGSImpactData;

extern __declspec(thread) uint32_t etMemContextS;

struct AllocationTagScope
{
    explicit AllocationTagScope(uint32_t tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }

    ~AllocationTagScope()
    {
        etMemContextS = previous;
    }

    uint32_t previous;
};

// Scatter-table vocabulary for the impact data map (PDB 1.10.155).
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class T, class Storage>
struct BSTScatterTableEntry
{
    Key key;       // 0x00
    T value;       // 0x08
    void* state;   // 0x10
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class T, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef T mapped_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    static void NoOpFunctor(const typename Traits::key_type& key, const typename Traits::mapped_type& value);
};

typedef BSTScatterTableEntry<const BGSMaterialType*, BGSImpactData*, BSTScatterTableDefaultKVStorage> ImpactDataEntry;
typedef BSTScatterTableHeapAllocator<ImpactDataEntry> ImpactDataAllocator;
typedef BSTScatterTableDefaultHashPolicy<const BGSMaterialType*> ImpactDataHashPolicy;
typedef BSTScatterTableTraits<const BGSMaterialType*, BGSImpactData*, BSTScatterTableDefaultKVStorage,
                              ImpactDataHashPolicy, ImpactDataAllocator, 8>
    ImpactDataTraits;
typedef BSTScatterTableKernel<ImpactDataTraits> ImpactDataKernel;

struct BSTScatterTable
{
    uint32_t field30;         // 0x00
    uint32_t capacity;        // 0x04
    uint32_t freeCount;       // 0x08
    uint32_t size;            // 0x0C
    uint32_t field40;         // 0x10
    uint32_t field44;         // 0x14
    uint32_t field48;         // 0x18
    uint32_t field4c;         // 0x1C
    ImpactDataEntry* entries; // 0x20
};

class BGSImpactDataSet
{
public:
    virtual void ClearData();

private:
    uint8_t unknownBase[0x28];
    BSTScatterTable impactData;
};

void BGSImpactDataSet::ClearData()
{
    AllocationTagScope tag(0x62);

    ImpactDataEntry* entry = impactData.entries;
    if (entry)
    {
        uint32_t remaining = impactData.capacity;
        while (remaining != 0)
        {
            --remaining;
            if (entry->state)
            {
                ImpactDataKernel::NoOpFunctor(entry->key, entry->value);
                entry->state = 0;
            }
            ++entry;
        }
    }
    else
    {
        impactData.capacity = 0;
    }

    impactData.freeCount = impactData.capacity;
    impactData.size = impactData.capacity;
}
}   // namespace f4m_1404ac980

// @f4 0x1404acf60
// BGSImpactDataSet::QueueModelsImpl   bgsimpactdataset.cpp:295
namespace f4m_1404acf70 {
extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

class ScrapHeapContextScope
{
public:
    ScrapHeapContextScope(uint32_t context) : uiPrevious(etMemContextS) { etMemContextS = context; }
    ~ScrapHeapContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class QueuedFile;
class TBO_InstanceData;

enum IO_TASK_PRIORITY
{
};

class TESModel
{
public:
    virtual ~TESModel();

    void QueueChildData(QueuedFile* apQueuedFile, uint32_t auiFlags) const;

    BSFixedString strModel;  // 08
    char pad10[0x30 - 0x10];
};

class BGSTextureSet
{
public:
    void QueueTextureSet(IO_TASK_PRIORITY aePriority, QueuedFile* apQueuedFile, bool abNow) const;
};

class TESForm
{
public:
    virtual ~TESForm();

    char pad08[0x20 - 0x08];
};

class BGSImpactData : public TESForm, public TESModel
{
public:
    char pad50[0x68 - 0x50];
    BGSTextureSet* pDecalTextureSet;  // 68
};

class BGSMaterialType;

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;  // 00
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(uint32_t auiSize) const;
};

template <class Key, class Value, class Entry, class Allocator, uint32_t NODE_SIZE, uint32_t FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
    struct Node
    {
        Entry entries[6];     // 00
        Node* children[7];    // 30
        uint32_t uiCount;     // 68
    };

    BSTBTreePolicy() : uiSize(0), uiMaxEntries(6), pRoot(0), pFreeNode(0)
    {
        Node* node = static_cast<Node*>(this->Allocate(NODE_SIZE));
        node->uiCount = 0;
        node->children[0] = 0;
        pRoot = node;
    }
    ~BSTBTreePolicy();

    bool SetAtIfNotPresentImpl(const Key& akKey, const Value& akValue);

    uint32_t uiSize;        // 08
    uint32_t uiMaxEntries;  // 0C
    Node* pRoot;            // 10
    Node* pFreeNode;        // 18
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T value;
    };

    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Tree;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;      // 00
        Value value;  // 08
        Entry* next;  // 10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd)
        {
            while (pEntry < pEnd && !pEntry->next) {
                ++pEntry;
            }
        }

        iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->next);
            return *this;
        }

        bool operator!=(const iterator& rhs) const { return pEntry != rhs.pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin()
    {
        iterator it;
        if (pEntries) {
            it.pEntry = pEntries;
            it.pEnd = pEntries + uiCapacity;
            while (it.pEntry < it.pEnd ? !it.pEntry->next : false) {
                ++it.pEntry;
            }
        }
        return it;
    }

    iterator end()
    {
        iterator it;
        if (pEntries) {
            it.pEntry = pEntries + uiCapacity;
            it.pEnd = it.pEntry;
        }
        return it;
    }

    uint64_t pad00;      // 00
    uint32_t pad08;      // 08
    uint32_t uiCapacity; // 0C
    uint32_t uiFree;     // 10
    uint32_t uiGood;     // 14
    Entry* pSentinel;    // 18
    uint64_t pad20;      // 20
    Entry* pEntries;     // 28
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType()
                : uiLODFadeMult(1), uiLoadLevel(0), bBlockLoad(true), bPostProcess(false), bLowPriority(true), bLoadTextures(true),
                  bFacegen(true), bOutsideMainThread(true)
            {
            }

            uint32_t uiLODFadeMult;      // 00
            uint32_t uiLoadLevel;        // 04
            bool bBlockLoad : 1;         // 08
            bool bPostProcess : 1;
            bool bLowPriority : 1;
            bool bLoadTextures : 1;
            bool bFacegen : 1;
            bool bOutsideMainThread : 1;
        };
    };
}

namespace TESModelDB
{
    class TESQueuedHandles
    {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils
{
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    };
}

struct BSTSmartPointerGamebryoRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();
};

class BGSImpactDataSet
{
public:
    virtual ~BGSImpactDataSet();

private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arCollection,
                                 IO_TASK_PRIORITY aePriority, QueuedFile* apQueuedFile, const TBO_InstanceData* apInstanceData);

    BSTHashMap<BGSMaterialType*, BGSImpactData*> impactMap;  // 08
};

// src: PC_PDB_2019 0x1404acf70
void BGSImpactDataSet::QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arCollection,
                                       IO_TASK_PRIORITY aePriority, QueuedFile* apQueuedFile, const TBO_InstanceData*)
{
    ScrapHeapContextScope scope(0x5C);
    BSTScrapSet<BGSImpactData*>::Tree impactDataSet;
    BSTScrapSet<BGSTextureSet*>::Tree textureSetSet;
    uint32_t loadFlags = ModelLoader_uiTextureLoadLevel;
    BSTHashMap<BGSMaterialType*, BGSImpactData*>::iterator iter = impactMap.begin();
    BSTHashMap<BGSMaterialType*, BGSImpactData*>::iterator end = impactMap.end();
    while (iter != end) {
        BGSImpactData* impactData = 0;
        if (iter.pEntry) {
            impactData = iter.pEntry->value;
        }
        ++iter;
        if (impactData) {
            if (impactData->strModel.QLength() != 0 && impactDataSet.SetAtIfNotPresentImpl(impactData, impactData)) {
                impactData->QueueChildData(apQueuedFile, loadFlags);
                arCollection->AddRequest(impactData, BSModelDB::DBTraits::ArgsType());
            }
            BGSTextureSet* textureSet = impactData->pDecalTextureSet;
            if (textureSet && textureSetSet.SetAtIfNotPresentImpl(textureSet, textureSet)) {
                textureSet->QueueTextureSet(aePriority, apQueuedFile, false);
            }
        }
    }
}
}   // namespace f4m_1404acf70

// @f4 0x1404af400
// ConcreteFormFactory<BGSImpactDataSet,104>::Create   tesform.h:210
namespace f4m_1404af410 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*);
extern void TESForm_InitializeData(TESForm*);
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class __declspec(novtable) BGSPreloadable {
public:
    virtual void QueueModels();
};

extern const char DAT_1436ef0d8;
class BGSMaterialType;
class BGSImpactData;
template<class Key, class Value> class BSTHashMap {
    struct Entry;
    void* hashPolicy;
    unsigned allocatorState;
    unsigned capacity, freeCount, freeOffset;
    const void* sentinel;
    void* allocator;
    Entry* entries;
public:
    BSTHashMap() : capacity(0), freeCount(0), freeOffset(0),
                   sentinel(&DAT_1436ef0d8), entries(nullptr) {}
};
class BGSImpactDataSet : public TESForm, public BGSPreloadable {
    BSTHashMap<const BGSMaterialType*, BGSImpactData*> ImpactMap;
public:
    virtual ~BGSImpactDataSet();
    virtual void QueueModels();
    BGSImpactDataSet() {
        cFormType = 104;
        TESForm_InitializeData(this);
    }
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x1404af410
TESForm* ConcreteFormFactory<BGSImpactDataSet, 104>::Create() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSImpactDataSet), 0, false);
    return new (storage) BGSImpactDataSet;
}
}   // namespace f4m_1404af410

// @f4 0x142b6bac0
// `anonymous namespace'::`dynamic atexit destructor for 'sImpactDataSetFactory''
namespace f4m_142b6bad0 {
// Destroys the global ConcreteFormFactory<BGSImpactDataSet, 104>: clears the factory slot of form type 104 (0x68), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bad0 {
public:
    virtual ~FormFactoryBase_142b6bad0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSImpactDataSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bad0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSImpactDataSet (form type 104).
extern ConcreteFormFactory<BGSImpactDataSet, 104> sImpactDataSetFactory_f;

// Destroys the global factory at shutdown.
void destroy_sImpactDataSetFactory()
{
    sImpactDataSetFactory_f.ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bad0
