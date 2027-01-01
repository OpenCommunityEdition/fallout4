#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <windows.h>
#include "NiRefObject.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x1424d84b0
// DynamicNavmesh::SubmitBuildTask   bsdynamicnavmesh.cpp:666
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424d84c0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019, array base classes and CopyTo declaration
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;

    BSTArray& operator=(BSTArray&& source)
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }

        std::swap(size, source.size);
        std::swap(this->capacity, source.capacity);
        std::swap(this->data, source.data);
        return *this;
    }
};

// src: PC_PDB_2019, singleton base and active precut set
class BSTSingletonSDMOpStaticBuffer;

template <class T, class Operations>
class BSTSingletonSDM {
    uintptr_t singletonState; // src: reasoned name, singleton base storage
};

class BSTScatterTableDefaultHashPolicy;

template <class Key, class HashPolicy>
class BSTSet {
    struct Entry;
    uintptr_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const Entry* sentinel;
    uintptr_t unk20;
    Entry* entries;
};

// src: PC_PDB_2019, allocation context guard
enum MEM_CONTEXT {
    DynamicNavmeshBuild = 0x4a // src: reasoned name, allocation context used for navmesh builds
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context, bool = false, const char* = nullptr, int = 0)
        : previousContext(etMemContextS)
    {
        etMemContextS = static_cast<uint32_t>(context);
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019, intrusive smart pointer used by the navigation mesh code
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* pointer) : pPtr(pointer)
    {
        if (pPtr)
            pPtr->IncRef();
    }

    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        T* replacement = other.pPtr;
        if (replacement != previous) {
            if (replacement)
                replacement->IncRef();
            pPtr = replacement;
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }

    bool HasValue() const { return pPtr != nullptr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PC_PDB_2019, class and member declarations
class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer> {
    struct PrecutActivationRecord;
    struct OperationRecord;

public:
    class BuildTask {
    public:
        BuildTask() throw() : refCount(0) {} // Q14: The task constructor only initializes its arrays.
        static void* operator new(size_t size) throw()
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        static void operator delete(void* memory)
        {
            MemoryManager::Instance().Deallocate(memory, false);
        }
        ~BuildTask();

        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedDecrement(&refCount); }

        long refCount; // src: reasoned name, intrusive task reference count
        BSTArray<OperationRecord> BuildOperationsA; // src: PDB 1.10.155
        BSTArray<PrecutActivationRecord> BuildPrecutTogglesA; // src: PDB 1.10.155
        BSTArray<unsigned int> BuildNewNavmeshesToPrecutA; // src: PDB 1.10.155
    };

private:
    class BuildThread {
        uintptr_t unk00;
        uintptr_t unk08;
        uintptr_t unk10;
        uintptr_t unk18;
        uintptr_t unk20;
        uintptr_t unk28;
        uintptr_t unk30;
        uintptr_t unk38;
        uintptr_t unk40;
        uintptr_t unk48;
        uintptr_t unk50;
        uintptr_t unk58;
        uintptr_t unk60;
        uintptr_t unk68;
        uintptr_t unk70;
        uintptr_t unk78;
        uintptr_t unk80;
        uintptr_t unk88;
        uintptr_t unk90;
        struct WorkEvent {
            HANDLE hEvent;
        };
        WorkEvent HasWork; // src: PDB 1.10.155
        uintptr_t unkA0;
        BSTSmartPointer<BuildTask> spBuildTask; // src: PDB 1.10.155

        void ResetAllNavmeshReplacements();
        void CreateRecordsForOverlappedNavmeshes();

    public:
        // src: reasoned name, queues a task only if the worker has no task
        void SubmitTask(const BSTSmartPointer<BuildTask>& task)
        {
            if (!spBuildTask.HasValue()) {
                spBuildTask = task;
                ResetAllNavmeshReplacements();
                CreateRecordsForOverlappedNavmeshes();
                SetEvent(HasWork.hEvent);
            }
        }
    };

    BSTArray<PrecutActivationRecord> PrecutTogglesA;
    BSTArray<unsigned int> NewNavmeshesToPrecutA;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> ActivePrecutIDsA;
    BSTArray<OperationRecord> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;

    void SubmitBuildTask();
};

// src: PC_PDB_2019 0x1424d84c0
void DynamicNavmesh::SubmitBuildTask()
{
    AutoMemContext memoryContext(DynamicNavmeshBuild);
    BSAutoLock<BSSpinLock> operationsLock(kUpdateOperationsLock);
    BSAutoLock<BSSpinLock> precutLock(kUpdatePrecutLock);
    BSTSmartPointer<BuildTask> task(new BuildTask);

    OperationsA.CopyTo(task->BuildOperationsA);
    task->BuildPrecutTogglesA = std::move(PrecutTogglesA);
    task->BuildNewNavmeshesToPrecutA = std::move(NewNavmeshesToPrecutA);
    pBuildThread->SubmitTask(task);
    bNeedsBuild = false;
}
}   // namespace f4m_1424d84c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424da5c0
// DynamicNavmesh::BuildThread::ResetAllNavmeshReplacements   bsdynamicnavmesh.cpp:1066
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424da5d0 {
#define BSTARRAY_SPECIAL_MEMBERS

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (NavMeshInfo, a counted object; element type assumed)
class NavMeshInfo : public NiRefObject
{
};

// A counted pointer to a NiRefObject.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    void reset()
    {
        T* pOld = pObject;
        if (pOld)
        {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->iRefCount) == 0)
            {
                delete pOld;
            }
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (NavMesh: its reference count at 0x30)
class NavMesh
{
public:
    virtual ~NavMesh();

    char cData08[0x28];
    long iRefCount;   // 0x30
};


// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        T& operator*() const { return *pCurrent; }

        T* pCurrent;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Destroys every element.
    void Clear()
    {
        const uint32_t uiCount = size;
        T* pItem = static_cast<T*>(this->data);
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            pItem->~T();
            ++pItem;
        }
    }

    // Destroys every element and frees the buffer.
    void clear()
    {
        if (this->data)
        {
            Clear();
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace DynamicNavmesh
{
    // src: PC_PDB_2019 (DynamicNavmesh::BuildThread: the navmesh replacements at 0x50)
    class BuildThread
    {
    public:
        // src: PC_PDB_2019 (NavmeshReplacementRecord, 48 bytes; field names assumed)
        struct NavmeshReplacementRecord
        {
            void* pInfo;                                                     // 0x00
            BSTSmartPointer<NavMesh> spReplacement;                          // 0x08
            BSTSmartPointer<NavMesh> spOriginal;                             // 0x10
            BSTArray<NiPointer<NavMeshInfo>, BSTArrayHeapAllocator> InfosA;  // 0x18
        };

    private:
        void ResetAllNavmeshReplacements();

        char cData00[0x50];
        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;   // 0x50
    };

    // Drops every replacement navmesh and the infos kept with it.
    // src: PC_PDB_2019 0x1424da5d0
    void BuildThread::ResetAllNavmeshReplacements()
    {
        ScopedMemoryContext kContext(0x4a);
        for (BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator>::iterator it = CurrentNavmeshReplacementsA.begin(), itEnd = CurrentNavmeshReplacementsA.end(); it != itEnd; ++it)
        {
            NavmeshReplacementRecord& rRecord = *it;
            rRecord.spReplacement.reset();
            BSTArray<NiPointer<NavMeshInfo>, BSTArrayHeapAllocator>& rInfos = rRecord.InfosA;
            rInfos.clear();
        }
    }
}
}   // namespace f4m_1424da5d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424dd050
// DynamicNavmesh::BuildThread::BreakEdgeAndUpdateOpenEdgeList   bsdynamicnavmesh.cpp:1546
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424dd060 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 0x18 bytes: vertices, neighbouring triangles per edge, flags at 0x10)
struct BSNavmeshTriangle
{
    unsigned short usVertices[3];     // 0x00
    unsigned short usTriangles[3];    // 0x06 (0xffff: an open edge)
    char cData0C[4];
    unsigned int uiEdgeFlags;         // 0x10 (bits 0-2: the edge is a portal)
    char cData14[4];
};

// src: PC_PDB_2019 (BSNavmesh: Triangles at 0x28)
class BSNavmesh
{
public:
    int BreakTriangleOnEdge(unsigned short ausTriangle, int aiEdge, unsigned short ausVertex);

    unsigned short GetTriangleCount() const { return static_cast<unsigned short>(Triangles.size); }

    char cData00[0x28];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle: the navmesh, the triangle, the edge)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle), iEdge(aiEdge)
    {
    }

    BSNavmesh* pNavmesh;          // 0x00
    unsigned short usTriangle;    // 0x08
    char cPad0A[6];
    int iEdge;                    // 0x10
    char cPad14[4];
};

namespace DynamicNavmesh
{
    // src: PC_PDB_2019 (DynamicNavmesh::BuildThread)
    class BuildThread
    {
    private:
        void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex, unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA);
    };

    // Breaks the triangle on an open edge at a new vertex, then lists the open edges of the two triangles that adds.
    // src: PC_PDB_2019 0x1424dd060
    void BuildThread::BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex, unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA)
    {
        const BSFastNavmeshEdgeHandle& rEdge = arOpenEdgesA[aOpenEdgeArrayIndex];
        apNavmesh->BreakTriangleOnEdge(rEdge.usTriangle, rEdge.iEdge, aVertIndex);
        const int iCount = apNavmesh->GetTriangleCount();
        for (unsigned short usTriangle = static_cast<unsigned short>(iCount - 2); usTriangle < iCount; ++usTriangle)
        {
            const BSNavmeshTriangle& rTriangle = apNavmesh->Triangles[usTriangle];
            for (int iSide = 0; iSide < 3; ++iSide)
            {
                if (!(rTriangle.uiEdgeFlags & (1 << iSide)) && rTriangle.usTriangles[iSide] == 0xffff)
                {
                    const uint32_t uiCapacity = arOpenEdgesA.capacity;
                    const uint32_t uiIndex = arOpenEdgesA.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOpenEdgesA), uiCapacity, sizeof(BSFastNavmeshEdgeHandle));
                    new (&arOpenEdgesA[uiIndex]) BSFastNavmeshEdgeHandle(apNavmesh, usTriangle, iSide);
                }
            }
        }
    }
}
}   // namespace f4m_1424dd060
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424e17c0
// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::AppendTo<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>   bstarray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424e17d0 {
// src: PC_PDB_2019 0x1424e17d0
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshObstacleData : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arSource) : m_pObject(arSource.m_pObject)
    {
        T* pObject = arSource.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    T* m_pObject;
};

typedef NiPointer<BSNavmeshObstacleData> ObstaclePointer;

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::AppendTo<ObstaclePointer, BSTArrayHeapAllocator>(
    BSTArray<ObstaclePointer, BSTArrayHeapAllocator>&) const;
}   // namespace f4m_1424e17d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
