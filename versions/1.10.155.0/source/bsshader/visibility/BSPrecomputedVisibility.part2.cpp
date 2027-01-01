#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"

// @f4 0x1427ad120
// BSPrecomputedVisibility::CellVisibilityData::Save   bsprecomputedvisibility.cpp:747
namespace f4m_1427ad130 {
// src: PC_PDB_2019 0x1427ad130

namespace Umbra
{
    class Tome
    {
    public:
        unsigned int getSize() const;
    };
}

namespace NiFile
{
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2
    };
}

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int aiOffset);
    virtual unsigned int GetPosition() const;
    virtual void GetBufferInfo(void* arInfo);
    virtual unsigned long long DoRead(void* apBuffer, unsigned long long auiBytes);
    virtual unsigned long long DoWrite(const void* apBuffer, unsigned long long auiBytes);

    unsigned long long Write(const void* apBuffer, unsigned long long auiBytes)
    {
        unsigned long long uiWritten = DoWrite(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned long long uiAbsoluteCurrentPos;
};

class BSFile : public NiBinaryStream
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, unsigned long long auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual bool Open(bool abTestOnly, bool abNoThrow);
    void Close();

    // remaining file state (buffers, name, handles), only touched by BSFile itself
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

namespace BSPrecomputedVisibility
{
    class CellVisibilityData : public BSIntrusiveRefCounted
    {
    public:
        void Save(const char* apFilename);

        const Umbra::Tome* pUmbraTome;
    };
}

void BSPrecomputedVisibility::CellVisibilityData::Save(const char* apFilename)
{
    if (pUmbraTome && apFilename && *apFilename)
    {
        unsigned int uiSize = pUmbraTome->getSize();
        if (uiSize)
        {
            BSFile outfile(apFilename, NiFile::WRITE_ONLY, uiSize, false);
            if (outfile.Open(false, false))
            {
                outfile.Write(pUmbraTome, uiSize);
                outfile.Close();
            }
        }
    }
}
}   // namespace f4m_1427ad130

// @f4 0x1427ad250
// BSPrecomputedVisibility::TomeCollection::TomeCollection   bsprecomputedvisibility.cpp:2105
namespace f4m_1427ad260 {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" __declspec(thread) unsigned etMemContextS;
extern "C" char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned alignment, bool aligned);
};

class MemoryContext {
    unsigned previous;

public:
    explicit MemoryContext(unsigned context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContext() { etMemContextS = previous; }
};

namespace Umbra {
class Allocator;
class __declspec(align(16)) TomeCollection {
    unsigned char state[0x80];

public:
    explicit TomeCollection(Allocator* allocator);
    void init(Allocator* allocator);
};
}

namespace BSPrecomputedVisibility {
class TomeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

public:
    TomeArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

class TomeCollection {
    unsigned collectionFlags;
    Umbra::TomeCollection* collection;
    TomeArray tomes;
    unsigned growBy;

public:
    TomeCollection();
};

// src: PC_PDB_2019 0x1427ad260
TomeCollection::TomeCollection() : collectionFlags(0)
{
    growBy = 10;
    MemoryContext memoryContext(0x27);
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(Umbra::TomeCollection),
                                                          __alignof(Umbra::TomeCollection), true);
    collection = storage ? new (storage) Umbra::TomeCollection(nullptr) : nullptr;
    collection->init(nullptr);
}
}
}   // namespace f4m_1427ad260

// @f4 0x1427ad3f0
// BSPrecomputedVisibility::TomeCollection::SetCellVisibilityData   bsprecomputedvisibility.cpp:2123
namespace f4m_1427ad400 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1427ad400
{
    explicit ScopedMemoryContext_1427ad400(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1427ad400() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ItemArray_1427ad400 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;          // 0x10
};

void BSTArray_DestructItems(ItemArray_1427ad400* array, uint32_t first, uint32_t count) throw();
void BSTArray_CopyTo(void* target, ItemArray_1427ad400* array) throw();

struct Owner_1427ad400
{
    char pad00[0x10];
    ItemArray_1427ad400 items;  // 0x10

    void BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData(void* target);
};

void Owner_1427ad400::BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData(void* target)
{
    ScopedMemoryContext_1427ad400 memoryContext(0x27);
    ItemArray_1427ad400* array = &items;
    if (array->data)
    {
        BSTArray_DestructItems(array, 0, array->base.size);
        array->Deallocate();
        array->base.size = 0;
    }
    BSTArray_CopyTo(target, array);
}
}   // namespace f4m_1427ad400

// @f4 0x1427ad4f0
// BSPrecomputedVisibility::TomeCollection::Build   bsprecomputedvisibility.cpp:2151
namespace f4m_1427ad500 {
// src: PC_PDB_2019 0x1427ad500

extern __declspec(thread) uint32_t etMemContextS;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

extern const void* const DAT_142c496c8[];   // BSTArrayBase::IAllocatorFunctor vtable
extern const void* const DAT_142c49db8[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class AutoMemContext {
public:
    AutoMemContext(uint32_t aeContext)
    {
        ePrevious = etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    uint32_t ePrevious;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

struct ScrapAllocatorFunctorBase {
    ScrapAllocatorFunctorBase(BSScrapArrayAllocator* apAllocator) : pVTable(DAT_142c49db8), allocator(apAllocator) {}

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSScrapArrayAllocator* allocator;
};

struct ScrapAllocatorFunctor : ScrapAllocatorFunctorBase {
    ScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator) : ScrapAllocatorFunctorBase(apAllocator) {}
    ~ScrapAllocatorFunctor() { pVTable = DAT_142c496c8; }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBasePart {
public:
    ~BSScrapArray()
    {
        if (this->data) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        uint32_t i = 0;
        if (i < size) {
            const T* pData = static_cast<const T*>(this->data);
            for (; i < size && uiIndex == (uint32_t)-1; ++i, ++pData) {
                if (*pData == aItem)
                    uiIndex = i;
            }
        }
        return uiIndex;
    }

    void push_back(T aItem)
    {
        uint32_t index = AddUninitialized(ScrapAllocatorFunctor(this), this->capacity, sizeof(T));
        if (index != (uint32_t)-1)
            new (&static_cast<T*>(this->data)[index]) T(aItem);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

namespace Umbra {
class Tome;
class TomeCollection {
public:
    int Umbra_TomeCollection_build(const Tome** appTomes, int aiCount, void* apAllocator, const TomeCollection* apPrevious);
};
}

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            apObject->~T();
            HeapFree(apObject);
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

namespace BSPrecomputedVisibility {

class CellVisibilityData {
public:
    char pad00[8];
    const Umbra::Tome* pTome;
};

struct CellVisibilityDataRecord {
    CellVisibilityData* pData;
    uint64_t uiExtra;
};

class TomeCollection : public BSIntrusiveRefCounted {
public:
    ~TomeCollection();
    bool Build(BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> aspPreviousTomeCollection);

    Umbra::TomeCollection* pUmbraTomeCollection;
    BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> CellVisibilityDataA;
    uint32_t eBuildResult;
};

bool TomeCollection::Build(BSTSmartPointer<TomeCollection, BSTSmartPointerIntrusiveRefCount> aspPreviousTomeCollection)
{
    AutoMemContext context(0x27);
    BSScrapArray<const Umbra::Tome*> tomesA;
    for (CellVisibilityDataRecord& record : CellVisibilityDataA) {
        const Umbra::Tome* pTome = record.pData->pTome;
        if (tomesA.Find(pTome) == (uint32_t)-1)
            tomesA.push_back(pTome);
    }
    eBuildResult = pUmbraTomeCollection->Umbra_TomeCollection_build((const Umbra::Tome**)tomesA.data, tomesA.size, 0,
                                                       aspPreviousTomeCollection.get() ? aspPreviousTomeCollection->pUmbraTomeCollection : 0);
    return eBuildResult == 0;
}

}
}   // namespace f4m_1427ad500

// @f4 0x1427ad720
// BSPrecomputedVisibility::MultiCellVisibilityData::MultiCellVisibilityData   bsprecomputedvisibility.cpp:1168
namespace f4m_1427ad730 {
typedef void* HANDLE;
struct CRITICAL_SECTION { void* debugInfo; long lockCount; long recursionCount; void* owningThread; void* lockSemaphore; uint64_t spinCount; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

// Sets up the visibility system: registers itself, makes its lock and the two
// wake-up events, starts the visibility query and shadow query threads, and
// creates its work buffers and the two arrays of numbered job slots.

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);

inline void* HeapAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const char* data;
};

class QueryJob_FUN_1427b3990
{
public:
    QueryJob_FUN_1427b3990();
    ~QueryJob_FUN_1427b3990();
    static void* operator new[](size_t size) { return HeapAllocate(size); }

    uint64_t data[0x19210 / 8];
    uint32_t unk19210;
    uint32_t id;                 // +0x19214
    uint8_t  pad[8];
};

class ShadowPart_FUN_1428a8350
{
public:
    ShadowPart_FUN_1428a8350();
    uint8_t data[0x19000];
};

class ShadowList_FUN_1428a7b60
{
public:
    ShadowList_FUN_1428a7b60();
    uint8_t data[0x20];
};

class ShadowJob
{
public:
    ShadowJob() : unk19000(0), unk19028(0), unk19030(0), id(-1) {}
    ~ShadowJob();
    static void* operator new[](size_t size) { return HeapAllocate(size); }

    ShadowPart_FUN_1428a8350 part;
    uint64_t                 unk19000;
    ShadowList_FUN_1428a7b60 list;
    uint64_t                 unk19028;
    uint32_t                 unk19030;
    int32_t                  id;     // +0x19034
};

void  BSTArrayHeapAllocator_ctor(void* alloc);
void  BSTArrayBase_ctor(void* base);
class BSThread_FUN_141b50290
{
public:
    BSThread_FUN_141b50290(const BSFixedString& name, bool flag, uint32_t a, uint32_t b, uint32_t c, bool d, HANDLE* wake, bool e);
    static void* operator new(size_t size) { return HeapAllocate(size); }

    void* unk00;
};
void* Umbra_ShadowCullerExt_ctor(void* memory);
void* Umbra_OcclusionBuffer_ctor(void* memory);
extern void* DAT_1458d0aa8;
extern "C" const char DAT_143083780[];
extern "C" const char DAT_143083790[];
extern char DAT_1438c4228[];

// Registers the one instance as soon as it is built.
class VisibilitySingleton
{
public:
    VisibilitySingleton() { DAT_1458d0aa8 = this; }
};

class CriticalSectionLock
{
public:
    CriticalSectionLock() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

struct UpdateLocks {
    BSSpinLock tome;
    uint32_t dynamicLock;
    UpdateLocks() { tome.owningThread = 0; tome.lockCount = 0; tome; dynamicLock = 0; }  // the lock is read back once after it is cleared
};

// A wake-up event and the thread that waits on it.
class ThreadSlot
{
public:
    ThreadSlot() : wake(CreateEventA(0, 0, 0, 0)) {}

    HANDLE                  wake;
    BSThread_FUN_141b50290* thread;
};

class HeapArray
{
public:
    HeapArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData : public VisibilitySingleton
{
public:
    MultiCellVisibilityData();

    uint64_t            unk00;
    CriticalSectionLock lock;           // 08
    UpdateLocks         updateLocks;       // 30
    ThreadSlot          query;          // 40
    ThreadSlot          shadow;         // 50
    uint64_t            unk60;
    uint32_t            unk68;
    HeapArray           array70;        // 70
    uint64_t            unk88;
    uint32_t            unk90;
    uint32_t            unk94;
    uint32_t            unk98;
    uint32_t            unk9c;
    void*               unka0;
    uint64_t            unka8;
    uint64_t            unkb0;
    HeapArray           arrayb8;        // b8
    uint64_t            unkd0;
    uint64_t            unkd8;
    uint64_t            unke0;
    uint64_t            unke8;
    void*               bufferA;        // f0
    void*               bufferB;        // f8
    uint32_t            unk100;
    bool                unk104;
    bool                unk105;
    QueryJob_FUN_1427b3990* queryJobs;  // 108
    ShadowJob*          shadowJobs;     // 110
    void*               bufferC;        // 118
};

}  // namespace BSPrecomputedVisibility

// src: PC_PDB_2019 0x1427ad730
BSPrecomputedVisibility::MultiCellVisibilityData::MultiCellVisibilityData()
    : unk60(0), unk68(0), unk94(0), unk98(0), unk9c(0), unka0(DAT_1438c4228), unkb0(0),
      unkd0(0), unkd8(0), unke0(0), unke8(0), unk100(0), unk104(false), unk105(false)
{
    query.thread = new BSThread_FUN_141b50290(BSFixedString(DAT_143083780), true, 4, 1, 0, false, &query.wake, false);
    {
        shadow.thread = new BSThread_FUN_141b50290(BSFixedString(DAT_143083790), false, 5, 5, 0, false, &shadow.wake, false);
    }

    void* memory = HeapAllocate(0xd000);
    bufferA = memory ? Umbra_ShadowCullerExt_ctor(memory) : 0;
    memory = HeapAllocate(0xd000);
    bufferB = memory ? Umbra_ShadowCullerExt_ctor(memory) : 0;

    queryJobs = new QueryJob_FUN_1427b3990[4];
    queryJobs[0].id = 0;
    queryJobs[1].id = 1;
    queryJobs[2].id = 2;
    queryJobs[3].id = 3;

    memory = HeapAllocate(0x10800);
    bufferC = memory ? Umbra_OcclusionBuffer_ctor(memory) : 0;

    shadowJobs = new ShadowJob[5];
    shadowJobs[0].id = 0;
    shadowJobs[1].id = 1;
    shadowJobs[2].id = 2;
    shadowJobs[3].id = 3;
    shadowJobs[4].id = 4;
}
}   // namespace f4m_1427ad730

// @f4 0x1427ae2e0
// BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery   bsprecomputedvisibility.cpp:1120
namespace f4m_1427ae2f0 {
typedef uint64_t vfunc_t(...);

class NiCamera;
namespace BSJobs {
class JobList;
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
namespace BSPreCulledObjects { bool QEnabled(); }
namespace BSJobs {
class JobList {
public:
    void Submit(BSJobs::JobList *, bool);
};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void LaunchQuery(NiCamera * apCamera);
};
}

extern uint8_t BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn;
extern char DAT_1438c41d0;
extern __declspec(thread) uint32_t etMemContextS;
void BSJobs_JobList_AddJob(uint8_t *, vfunc_t *, uint8_t *, char *);

void BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery(uint8_t *, uint8_t *, uint8_t *);
void BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_2(uint8_t *, uint8_t *, uint8_t *);
void BSPrecomputedVisibility_DoorStateData_Update(uint8_t *);
void BSPrecomputedVisibility_DoorStateData_Update_2(uint8_t *);

int Umbra_TomeCollection_getNumTomes(uint64_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1427ae2f0
void BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery(NiCamera * apCamera)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCamera;
    uint8_t *v2;
    bool v3;
    int v4;
    int64_t v5;
    int64_t v7;

    MemoryContextScope ctx0(0x27);
    v3 = BSPreCulledObjects::QEnabled();
    if (((v3) && (a1 != (uint8_t *)0x0)) && (DAT_1438c41d0 != '\0')) {
        if (*(int *)(self + 0x80) == 1) {
            v2 = *(uint8_t **)(**(int64_t **)(self + 0x70) + 8);
            *(uint8_t **)(self + 0xd8) = v2;
            if (v2 != (uint8_t *)0x0) {
                BSPrecomputedVisibility_DoorStateData_Update(v2);
                v7 = 0;
                v5 = 4;
                do {
                    BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery ((uint8_t *)(*(int64_t *)(self + 0x108) + v7),a1, *(uint8_t **)(self + 0xd8));
                    BSJobs_JobList_AddJob(*(uint8_t **)(self + 0x48),(vfunc_t *)&BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn, (uint8_t *)(*(int64_t *)(self + 0x108) + v7),(char *)0x0);
                    v7 = v7 + 0x19220;
                    v5 = v5 + -1;
                } while (v5 != 0);
                ((BSJobs::JobList *)(*(uint8_t **)(self + 0x48)))->Submit((BSJobs::JobList *)((uint8_t *)0x0), false);
                *(uint32_t *)(self + 0x100) = 1;
            }
        }
        else if ((*(int64_t *)(self + 0xe0) != 0) && (v4 = Umbra_TomeCollection_getNumTomes(*(uint64_t *)(*(int64_t *)(self + 0xe0) + 8)), 0 < v4)) {
            BSPrecomputedVisibility_DoorStateData_Update_2(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 8));
            v7 = 0;
            v5 = 4;
            do {
                BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_2 ((uint8_t *)(*(int64_t *)(self + 0x108) + v7),a1, *(uint8_t **)(*(int64_t *)(self + 0xe0) + 8));
                BSJobs_JobList_AddJob(*(uint8_t **)(self + 0x48),(vfunc_t *)&BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn, (uint8_t *)(*(int64_t *)(self + 0x108) + v7),(char *)0x0);
                v7 = v7 + 0x19220;
                v5 = v5 + -1;
            } while (v5 != 0);
            ((BSJobs::JobList *)(*(uint8_t **)(self + 0x48)))->Submit((BSJobs::JobList *)((uint8_t *)0x0), false);
            *(uint32_t *)(self + 0x100) = 2;
        }
    }
    return;
}
}   // namespace f4m_1427ae2f0

// @f4 0x1427af030
// BSPrecomputedVisibility::MultiCellVisibilityData::TrySwapTomes   bsprecomputedvisibility.cpp:1886
namespace f4m_1427af040 {
namespace BSPrecomputedVisibility { class TomeCollection; }

class MemoryManager {
    friend class BSPrecomputedVisibility::TomeCollection;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern bool BSPrecomputedVisibility_DoorStateData_bDoorStateChanged;

namespace BSPrecomputedVisibility {
class TomeCollection {
public:
    ~TomeCollection();
    void operator delete(void* a_memory)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(a_memory, false);
    }

    volatile long refCount;   // +0x00
    uint32_t pad04;
    void* tomes;              // +0x08
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_other);
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> TomePointer_1427af040;

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void TrySwapTomes();


    uint8_t unk000[0x30];
    BSSpinLock lock;                  // +0x30
    uint8_t unk038[0xe0 - 0x38];
    TomePointer_1427af040 tomes;      // +0xe0
    TomePointer_1427af040 pending;    // +0xe8
    uint8_t unk0f0[0x10];
    uint32_t busy;                    // +0x100
};
}

// src: PC_PDB_2019 0x1427af040
// When idle: takes the pending tome collection if it has tomes (under the lock) and flags the change.
void BSPrecomputedVisibility::MultiCellVisibilityData::TrySwapTomes()
{
    if (busy == 0) {
        BSAutoLock<BSSpinLock> guard(lock);
        if (pending.ptr && pending.ptr->tomes) {
            tomes = pending;
            TomeCollection* old = pending.ptr;
            if (old) {
                pending.ptr = 0;
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
            BSPrecomputedVisibility_DoorStateData_bDoorStateChanged = true;
        }
    }
}
}   // namespace f4m_1427af040

// @f4 0x1427af450
// BSPrecomputedVisibility::MultiCellVisibilityData::RegisterDynamicObject   bsprecomputedvisibility.cpp:2051
namespace f4m_1427af460 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard {
    int32_t previousContext;

    explicit MemoryContextGuard(int32_t context) {
        previousContext = etMemContextS;
        etMemContextS = context;
    }

    ~MemoryContextGuard() {
        etMemContextS = previousContext;
    }
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : m_pObject(object) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        T* object = m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = object;
        }
        return *this;
    }

    T* m_pObject;
};

struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* slot = reinterpret_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

struct BSCriticalSectionPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
};

struct BitBufferPlaceholder {
    uint64_t q0;
    uint64_t q1;
};

struct BSTSetPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData {
public:
    struct PendingDynamicObjectUpdate {
        NiPointer<NiAVObject> sp3D;
        bool bUnregister;

        PendingDynamicObjectUpdate(NiAVObject* object, bool unregister)
            : sp3D(object)
            , bUnregister(unregister) {
        }
    };

    void RegisterDynamicObject(NiAVObject* ap3D);

    uint64_t singletonPad;
    BSCriticalSectionPlaceholder kUpdateAllLock;
    BSSpinLock kUpdateTomeLock;
    BSNonReentrantSpinLock kUpdateDynamicLock;
    uint32_t lockPad;
    uint64_t QueryDoneEvent;
    void* pQueryJobList;
    uint64_t ShadowQueryDoneEvent;
    void* pShadowQueryJobList;
    BitBufferPlaceholder DuplicateMask;
    BSTArray<uint64_t> ActiveCellVisibilityDataA;
    BSTSetPlaceholder DynamicObjectsA;
    BSTArray<PendingDynamicObjectUpdate> PendingDynamicObjectUpdatesA;
};

// src: PC_PDB_2019 0x1427af460
void MultiCellVisibilityData::RegisterDynamicObject(NiAVObject* ap3D) {
    MemoryContextGuard memoryContext(0x27);
    if (ap3D) {
        PendingDynamicObjectUpdate update(ap3D, false);
        BSAutoLock<BSNonReentrantSpinLock> lock(kUpdateDynamicLock);
        PendingDynamicObjectUpdatesA.Add(update);
    }
}

}
}   // namespace f4m_1427af460

// @f4 0x1427af580
// BSPrecomputedVisibility::MultiCellVisibilityData::UnregisterDynamicObject   bsprecomputedvisibility.cpp:2067
namespace f4m_1427af590 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard {
    int32_t previousContext;

    explicit MemoryContextGuard(int32_t context) {
        previousContext = etMemContextS;
        etMemContextS = context;
    }

    ~MemoryContextGuard() {
        etMemContextS = previousContext;
    }
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : m_pObject(object) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        T* object = m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = object;
        }
        return *this;
    }

    T* m_pObject;
};

struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* slot = reinterpret_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

struct BSCriticalSectionPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
};

struct BitBufferPlaceholder {
    uint64_t q0;
    uint64_t q1;
};

struct BSTSetPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData {
public:
    struct PendingDynamicObjectUpdate {
        NiPointer<NiAVObject> sp3D;
        bool bUnregister;

        PendingDynamicObjectUpdate(NiAVObject* object, bool unregister)
            : sp3D(object)
            , bUnregister(unregister) {
        }
    };

    void UnregisterDynamicObject(NiAVObject* ap3D);

    uint64_t singletonPad;
    BSCriticalSectionPlaceholder kUpdateAllLock;
    BSSpinLock kUpdateTomeLock;
    BSNonReentrantSpinLock kUpdateDynamicLock;
    uint32_t lockPad;
    uint64_t QueryDoneEvent;
    void* pQueryJobList;
    uint64_t ShadowQueryDoneEvent;
    void* pShadowQueryJobList;
    BitBufferPlaceholder DuplicateMask;
    BSTArray<uint64_t> ActiveCellVisibilityDataA;
    BSTSetPlaceholder DynamicObjectsA;
    BSTArray<PendingDynamicObjectUpdate> PendingDynamicObjectUpdatesA;
};

// src: PC_PDB_2019 0x1427af590
void MultiCellVisibilityData::UnregisterDynamicObject(NiAVObject* ap3D) {
    MemoryContextGuard memoryContext(0x27);
    if (ap3D) {
        PendingDynamicObjectUpdate update(ap3D, true);
        BSAutoLock<BSNonReentrantSpinLock> lock(kUpdateDynamicLock);
        PendingDynamicObjectUpdatesA.Add(update);
    }
}

}
}   // namespace f4m_1427af590

// @f4 0x1427af6b0
// BSPrecomputedVisibility::MultiCellVisibilityData::Update   bsprecomputedvisibility.cpp:1935
namespace f4m_1427af6c0 {
struct CRITICAL_SECTION {
  void *debug;
  long count, recursion;
  void *owner;
  void *semaphore;
  size_t spin;
};
extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void Sleep(unsigned long);

extern __declspec(thread) unsigned etMemContextS;
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
// Rehash takes the table base following the set policy.
struct DynamicSetTable;
extern void BSTScatterTableBase_Rehash(DynamicSetTable *self);
template <class T> class NiPointer {
public:
  T *m_pObject;
  template <class U> NiPointer(const NiPointer<U> &src) : m_pObject(src.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

class NiObjectGarbage {
public:
  static bool Add(const NiPointer<NiRefObject> &apObject);
};

struct BSCriticalSection {
  CRITICAL_SECTION section;
  void Lock() { EnterCriticalSection(&section); }
  void Unlock() { LeaveCriticalSection(&section); }
};
template <class T> struct DynamicLockPolicy {
  static void Lock(T &lock) {
    unsigned attempts = 0;
    while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0)) {
      if (attempts < 10000) {
        ++attempts;
        Sleep(0);
      } else
        Sleep(1);
    }
    _mm_mfence();
  }
  static void Unlock(T &lock) {
    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
  }
};

class NiAVObject : public NiRefObject {};

struct DynamicSetTable {
  struct Entry {
    NiAVObject *value;
    Entry *next;
    bool Equals(NiAVObject *key) const { return value == key; }
    bool IsFree() const { return next == 0; }
    __forceinline void Init(NiAVObject *obj, Entry *link) {
      value = obj;
      next = link;
    }
  };
  unsigned policy, capacity, freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(NiAVObject *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }
  __forceinline void Erase(NiAVObject *key) {
    unsigned hash = Hash(key);
    if (!entries)
      return;
    Entry *current = entries + (hash & (capacity - 1));
    if (current->IsFree())
      return;
    Entry *previous = 0;
    do {
      if (current->Equals(key)) {
        Entry *next = current->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          current->next = 0;
        } else {
          current->next = 0;
          memcpy_s(current, sizeof(Entry), next, sizeof(Entry));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = current;
      current = current->next;
    } while (current != sentinel);
  }
  __forceinline Entry *GetNewEntry(Entry *table, unsigned mask) {
    Entry *vacant = 0;
    unsigned available = freeCount;
    if (!available)
      return 0;
    // The probe advances the shared offset before testing the slot.
    unsigned cursor = freeOffset;
    do {
      freeOffset = (cursor - 1) & mask;
      cursor = freeOffset;
      Entry *probe = table + freeOffset;
      if (probe->IsFree())
        vacant = probe;
    } while (!vacant);
    freeCount = available - 1;
    return vacant;
  }
  __forceinline bool SetAt(Entry *table, unsigned hash, NiAVObject *key) {
    if (!table)
      return false;
    Entry *home = table + (hash & (capacity - 1));
    if (home->IsFree()) {
      home->Init(key, sentinel);
      --freeCount;
      return true;
    }
    Entry *current = home;
    do {
      if (current->Equals(key))
        return true;
      current = current->next;
    } while (current != sentinel);
    Entry *vacant = GetNewEntry(table, capacity - 1);
    if (!vacant)
      return false;
    Entry *owner = table + (Hash(home->value) & (capacity - 1));
    if (home == owner) {
      vacant->Init(key, home->next);
      home->next = vacant;
    } else {
      while (owner->next != home)
        owner = owner->next;
      memcpy_s(vacant, sizeof(Entry), home, sizeof(Entry));
      owner->next = vacant;
      home->Init(key, sentinel);
    }
    return true;
  }
  __forceinline void Insert(NiAVObject *const &input) {
    // Keep the same key reference through hashing and any rehash retries.
    NiAVObject *const &key = input;
    unsigned hash = Hash(key);
    while (!SetAt(entries, hash, key))
      BSTScatterTableBase_Rehash(this);
  }
};
namespace BSPrecomputedVisibility {
struct AutoMemContext {
  unsigned previous;
  AutoMemContext() : previous(etMemContextS) { etMemContextS = 39; }
  ~AutoMemContext() { etMemContextS = previous; }
};

struct MultiCellVisibilityData
    : BSTSingletonSDM<MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer> {
  struct BuildResult {
    char collection[40];
    unsigned error;
  };

  struct TomeCollectionBuildTask {
    virtual ~TomeCollectionBuildTask();
    char taskData[40];
    long refCount;
    enum State { Completed = 5, Cancelled = 6 };
    unsigned state;
    void *collection;
    BuildResult *result;
  };

  struct PendingDynamicObjectUpdate {
    NiPointer<NiAVObject> object;
    bool remove;
  };

  struct IteratorBase {
    ~IteratorBase() {}
  };

  struct UpdateIterator : IteratorBase {
    PendingDynamicObjectUpdate *value;
    explicit UpdateIterator(PendingDynamicObjectUpdate *p) : value(p) {}
    bool operator!=(const UpdateIterator &rhs) const { return value != rhs.value; }
    UpdateIterator &operator++() {
      ++value;
      return *this;
    }
    PendingDynamicObjectUpdate &operator*() const { return *value; }
  };

  struct UpdateArray : BSTArray<PendingDynamicObjectUpdate, BSTArrayHeapAllocator> {
    UpdateIterator begin() const {
      return UpdateIterator(size == 0 ? 0 : static_cast<PendingDynamicObjectUpdate *>(data));
    }
    UpdateIterator end() const {
      return UpdateIterator(size == 0 ? 0 : static_cast<PendingDynamicObjectUpdate *>(data) + size);
    }
    void Clear() {
      PendingDynamicObjectUpdate *item = static_cast<PendingDynamicObjectUpdate *>(data);
      if (item) {
        unsigned count = size;
        if (count) {
          size_t remaining = count;
          do {
            item->~PendingDynamicObjectUpdate();
            ++item;
          } while (--remaining);
        }
        Deallocate();
        size = 0;
      }
    }
  };

  BSCriticalSection kUpdateAllLock;
  BSSpinLock kUpdateTomeLock;
  BSNonReentrantSpinLock kUpdateDynamicLock;
  void *QueryDoneEvent;
  void *pQueryJobList;
  void *ShadowQueryDoneEvent;
  void *pShadowQueryJobList;
  struct {
    void *data;
    unsigned capacity;
  } DuplicateMask;
  struct CellVisibilityDataRecord;
  BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> ActiveCellVisibilityDataA;
  // DynamicObjectsA stores its set policy immediately before the table base.
  void *setPolicy;
  DynamicSetTable DynamicObjectsA;
  UpdateArray PendingDynamicObjectUpdatesA;
  TomeCollectionBuildTask *spTomeCollectionBuildTask;
  void *pSingleCellUmbraTome;
  void *spUmbraTomeCollection;
  void *spPendingUmbraTomeCollection;
  void *pShadowCuller;
  void *pRainCuller;
  unsigned CurrentQueryMode;
  bool bIsPaused, bNeedsBuild;

  __forceinline void DiscardTask() {
    TomeCollectionBuildTask *old = spTomeCollectionBuildTask;
    spTomeCollectionBuildTask = 0;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
    bNeedsBuild = true;
  }
private:
  void StageTomeBuildJobResult();
  void SubmitTomeCollectionBuildJob(bool aBuildImmediately);
public:
  void TrySwapTomes();
  void Update(bool abImmediate);
};

// src: PC_PDB_2019 0x1427af6c0
void MultiCellVisibilityData::Update(bool abImmediate) {
  AutoMemContext context;
  if (!bIsPaused) {
    BSAutoLock<BSCriticalSection> all(kUpdateAllLock);
    {
      BSAutoLock<BSNonReentrantSpinLock, DynamicLockPolicy> dynamic(kUpdateDynamicLock);
      for (auto &update : PendingDynamicObjectUpdatesA) {
        if (update.remove)
          DynamicObjectsA.Erase(update.object);
        else
          DynamicObjectsA.Insert(update.object);
        NiObjectGarbage::Add(update.object);
      }
      PendingDynamicObjectUpdatesA.Clear();
    }
    if (!spPendingUmbraTomeCollection) {
      TomeCollectionBuildTask *task = spTomeCollectionBuildTask;
      if (task) {
        if (task->state == TomeCollectionBuildTask::Completed) {
          if (!task->result->error)
            StageTomeBuildJobResult();
          else
            DiscardTask();
        } else if (task->state == TomeCollectionBuildTask::Cancelled)
          DiscardTask();
      } else if (bNeedsBuild) {
        SubmitTomeCollectionBuildJob(abImmediate);
        bNeedsBuild = false;
      }
    }
    if (spPendingUmbraTomeCollection)
      TrySwapTomes();
  }
}
} // namespace BSPrecomputedVisibility
}   // namespace f4m_1427af6c0

// @f4 0x1427b0040
// BSPrecomputedVisibility::MultiCellVisibilityData::StageTomeBuildJobResult   bsprecomputedvisibility.cpp:2029
namespace f4m_1427b0050 {
namespace BSPrecomputedVisibility { class TomeCollection; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_other);
    T* ptr;
};

typedef BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> TomePointer_1427b0050;

class Loader_1427b0050 {
public:
    virtual ~Loader_1427b0050();

    uint8_t unk08[0x28];
    volatile long refCount;           // +0x30
    uint32_t unk34;
    uint64_t unk38;
    TomePointer_1427b0050 tomes;      // +0x40
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
    void StageTomeBuildJobResult();

public:
    uint8_t unk00[0x30];
    BSSpinLock lock;                  // +0x30
    uint8_t unk38[0xd0 - 0x38];
    Loader_1427b0050* loader;         // +0xd0
    uint8_t unkd8[0x10];
    TomePointer_1427b0050 tomes;      // +0xe8
};
}

// src: PC_PDB_2019 0x1427b0050
// Takes the build job's tome collection (under the lock) when it has one, then drops the job.
void BSPrecomputedVisibility::MultiCellVisibilityData::StageTomeBuildJobResult()
{
    if (loader->tomes.ptr) {
        {
            BSAutoLock<BSSpinLock> guard(lock);
            tomes = loader->tomes;
        }
    }
    Loader_1427b0050* old = this->loader;
    if (old) {
        this->loader = 0;
        const long count = _InterlockedDecrement(&old->refCount);
        if (count == 0) {
            delete old;
        }
    }
}
}   // namespace f4m_1427b0050

// @f4 0x1427b00e0
// BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask::Run   bsprecomputedvisibility.cpp:2165
namespace f4m_1427b00f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* a_ptr) : ptr(a_ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    BSTSmartPointer(const BSTSmartPointer& a_other) : ptr(a_other.ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& a_other)
    {
        T* old = ptr;
        if (a_other.ptr != old) {
            if (a_other.ptr) {
                _InterlockedIncrement(&a_other.ptr->refCount);
            }
            ptr = a_other.ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* operator->() const { return ptr; }

    T* ptr;
};

extern "C" long _InterlockedIncrement(long*);
extern "C" long _InterlockedDecrement(long*);

struct ArrayStandIn
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(ArrayStandIn* a_array, uint32_t a_index, uint32_t a_count);

struct Source
{
    long refCount;
};

class Node_FUN_1427ad260
{
public:
    void* operator new(size_t a_size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(a_size, 0, false);
    }

    void operator delete(void* a_memory)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(a_memory, false);
    }

    Node_FUN_1427ad260();
    ~Node_FUN_1427ad260() { BSPrecomputedVisibility_TomeCollection_dtor(); }

    void BSPrecomputedVisibility_TomeCollection_dtor();
    void BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData(ArrayStandIn* a_items);
    void BSPrecomputedVisibility_TomeCollection_Build(BSTSmartPointer<Source> a_source);

    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct MemoryContextScope
{
    MemoryContextScope(uint32_t a_context) : previous(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTSmartPointer<Node_FUN_1427ad260> node;
    BSTSmartPointer<Source> source;
    ArrayStandIn items;

    void MultiCellVisibilityData_TomeCollectionBuildTask_Run();
};

void Owner::MultiCellVisibilityData_TomeCollectionBuildTask_Run()
{
    MemoryContextScope context(39);
    BSTSmartPointer<Node_FUN_1427ad260> created(new Node_FUN_1427ad260());
    created->BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData(&items);
    created->BSPrecomputedVisibility_TomeCollection_Build(source);
    if (items.allocator.data) {
        BSTArray_DestructItems(&items, 0, items.base.size);
        items.allocator.Deallocate();
        items.base.size = 0;
    }
    node = created;
}
}   // namespace f4m_1427b00f0

// @f4 0x1427b4650
// BSPrecomputedVisibility::BackgroundShadowQuery::`vector deleting destructor'
namespace f4m_1427b4660 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void Umbra_Query_dtor(void* apObject);
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() throw() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

namespace Umbra {

class ShadowCullerExt;

class QueryExt {
public:
    ~QueryExt() throw() {
        Umbra_Query_dtor(this);
    }

    uint8_t pad00[102400];
};

class IndexList {
public:
    uint8_t pad00[32];
};

} // namespace Umbra

namespace BSPrecomputedVisibility {

// src: PC_PDB_2019 0x1427b4660
struct BackgroundShadowQuery {
    ~BackgroundShadowQuery() throw() {
        if (pStaticCasterBuffer) {
            MemoryManager::GetSingleton()->Deallocate(pStaticCasterBuffer, true);
        }
    }

    static void operator delete(void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    static void operator delete[](void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    Umbra::QueryExt QueryObject;               // 0x00000
    Umbra::ShadowCullerExt* pShadowCuller;     // 0x19000
    Umbra::IndexList StaticCasters;            // 0x19008
    int* pStaticCasterBuffer;                  // 0x19028
    int ObjectCount;                           // 0x19030
    int JobIndex;                              // 0x19034
};

} // namespace BSPrecomputedVisibility

template <int Dummy>
void DestroyBackgroundShadowQuery(BSPrecomputedVisibility::BackgroundShadowQuery* apArray) {
    delete[] apArray;
}

template void DestroyBackgroundShadowQuery<0>(BSPrecomputedVisibility::BackgroundShadowQuery*);
}   // namespace f4m_1427b4660
