#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x142531de0
// MovementNavmeshBoundsManager::AddOperation   movementnavmeshboundsmanager.cpp:42
namespace f4m_142531df0 {
class NavmeshBoundsBuildObstacleOperation {
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& a_other) : ptr(a_other.ptr)
    {
        if (a_other.ptr) {
            _InterlockedIncrement(&a_other.ptr->refCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    T* ptr;
};

typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> OperationPtr_142531df0;

struct PtrArray_142531df0 {
    void Push(const OperationPtr_142531df0& a_ptr)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
        if (index != 0xffffffff) {
            new (static_cast<OperationPtr_142531df0*>(allocator.data) + index) OperationPtr_142531df0(a_ptr);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

class MovementNavmeshBoundsManager {
public:
    bool AddOperation(OperationPtr_142531df0& aspObstacleQuery);


    uint32_t unk00;
    BSSpinLock lock;            // +0x04
    uint32_t unk0c;
    PtrArray_142531df0 items;   // +0x10
};

// src: PC_PDB_2019 0x142531df0
// Appends a new reference to the obstacle operation, under the lock; always true.
bool MovementNavmeshBoundsManager::AddOperation(OperationPtr_142531df0& aspObstacleQuery)
{
    BSAutoLock<BSSpinLock> guard(lock);
    items.Push(aspObstacleQuery);
    return true;
}
}   // namespace f4m_142531df0

// @f4 0x142531fb0
// MovementNavmeshBoundsManager::Update   movementnavmeshboundsmanager.cpp:72
namespace f4m_142531fc0 {
struct TriggerEnterEventSink;

extern __declspec(thread) int32_t etMemContextS;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint32_t DAT_1438a7b28;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

struct ObstacleArray_142531fc0 {
    uint8_t unk00[0x2b0];                 
};

struct PathingLocation_142531fc0 {
    uint32_t unk00;                      
    uint8_t unk04[0x2c];                 
};

struct BuildOperation_142531fc0 {
    long refCount;                       
    uint8_t unk04[4];                    
    ObstacleArray_142531fc0 obstacles;   
    uint32_t unk2b8;                     
    uint8_t unk2bc[4];                   
    PathingLocation_142531fc0 location;  
    float unk2f0;                        
    float unk2f4;                        
};

void BSPathingLocation_dtor(PathingLocation_142531fc0* location);
void BSTArray_dtor(ObstacleArray_142531fc0* array);
bool VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges(PathingLocation_142531fc0& location, float first, float second,
                   ObstacleArray_142531fc0& array);
void BSTArray_Remove(void* array, uint32_t index, uint32_t count);

struct Manager_142531fc0 {
    uint32_t unk00;                       
    BSSpinLock lock;                      
    BSTArrayHeapAllocator allocator;      
    BSTArrayBase base;                    
};

struct AllocationContextScope_142531fc0 {
    int32_t previous;                     

    AllocationContextScope_142531fc0() : previous(etMemContextS)
    {
    }
    ~AllocationContextScope_142531fc0()
    {
        etMemContextS = previous;
    }
};

static inline void EnsureMemoryManager_142531fc0()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
}

void MovementNavmeshBoundsManager_Update(Manager_142531fc0* manager)
{
    AllocationContextScope_142531fc0 context;
    (&etMemContextS)[0] = 0x47;
    uint32_t index = 0u;
    BSAutoLock<BSSpinLock> autoLock(manager->lock);

    while (manager->base.size != 0u)
    {
        if (index >= DAT_1438a7b28)
            break;

        BuildOperation_142531fc0* operation = *static_cast<BuildOperation_142531fc0**>(manager->allocator.data);
        if (operation)
            _InterlockedIncrement(&operation->refCount);

        ++index;
        VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges(operation->location, operation->unk2f0, operation->unk2f4,
                      operation->obstacles);
        operation->unk2b8 = 0u;
        BSTArray_Remove(&manager->allocator, 0, 1);

        if (_InterlockedDecrement(&operation->refCount) == 0)
        {
            BSPathingLocation_dtor(&operation->location);
            BSTArray_dtor(&operation->obstacles);
            EnsureMemoryManager_142531fc0();
            MemoryManager_Deallocate(&DAT_1438cc980, (TriggerEnterEventSink*)operation, false);
        }
    }
}
}   // namespace f4m_142531fc0

// @f4 0x142532730
// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142532740 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSPathingLocation;
extern void BSPathingLocation_dtor(BSPathingLocation*);
class BSPathingLocation {
    float Location[3];
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};
namespace VelocityObstacle { class ObstaclePolygon; }
template<class T, unsigned N> class BSTSmallArray;
typedef BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> ObstaclePolygons;
extern void BSTArray_dtor(ObstaclePolygons*);
template<> class BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> {
    __declspec(align(8)) unsigned char storage[688];
public:
    ~BSTSmallArray() { BSTArray_dtor(this); }
};

class BSIntrusiveRefCounted {
public:
    long refCount;
};
class NavmeshBoundsBuildObstacleOperation : public BSIntrusiveRefCounted {
    ObstaclePolygons Polygons;
    int eResult;
    BSPathingLocation Location;
    float fDistance, fOffset;
public:
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> ObstaclePointer;
template<>
// src: PC_PDB_2019 0x142532740
void BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObstaclePointer* items = static_cast<ObstaclePointer*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~ObstaclePointer();
}
}   // namespace f4m_142532740

// @f4 0x1425328c0
// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1425328d0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSPathingLocation;
extern void BSPathingLocation_dtor(BSPathingLocation*);
class BSPathingLocation {
    float Location[3];
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};
namespace VelocityObstacle { class ObstaclePolygon; }
template<class T, unsigned N> class BSTSmallArray;
typedef BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> ObstaclePolygons;
extern void BSTArray_dtor(ObstaclePolygons*);
template<> class BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> {
    __declspec(align(8)) unsigned char storage[688];
public:
    ~BSTSmallArray() { BSTArray_dtor(this); }
};

class BSIntrusiveRefCounted {
public:
    long refCount;
};
class NavmeshBoundsBuildObstacleOperation : public BSIntrusiveRefCounted {
    ObstaclePolygons Polygons;
    int eResult;
    BSPathingLocation Location;
    float fDistance, fOffset;
public:
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), object, false);
    }
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};
typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> ObstaclePointer;

extern void BSTArray_DestructItems(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template <>
// src: PC_PDB_2019 0x1425328d0
void BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        ObstaclePointer* items = static_cast<ObstaclePointer*>(data);
        if (items) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                items[i].~ObstaclePointer();
            size = 0;
        }
    } else {
        BSTArray_DestructItems(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(ObstaclePointer));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1425328d0
