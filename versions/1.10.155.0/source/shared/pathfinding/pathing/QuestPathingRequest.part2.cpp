#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140288d30
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSPathingLocation>   bstarray.inl:629
namespace f4m_140288d40 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c543e0[];
extern const void* DAT_142c496c8[];

class BSNavmeshInfo;
class BSPathingCell;
class MovementMessage;
class Unknown140288d40NavmeshArray;

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& aRHS);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown140288d40NavmeshArray* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A node of a virtual path.  src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode {
public:
    BSVirtualPathingNode(const BSPathingLocation& aLocation);

    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};

// The allocator of a BSTSmallArray with room for 112 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: PC_PDB_2019 BSTSmallArrayHeapAllocator<112>
struct Unknown140288d40Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[14];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>, its vtable set by hand.
struct Unknown140288d40Functor {
    const void* const* vtable;
    Unknown140288d40Allocator* allocator;
};

// A BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >.
template <class T>
class Unknown140288d40Array {
public:
    T* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<T*>(items);
    }

    template <class A>
    void Construct(uint32_t index, A aArg)
    {
        new (Data() + index) T(aArg);
    }

    // Appends a node built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140288d40 (BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSPathingLocation>)
    template <class A>
    uint32_t BSTArray_Add(A aP0)
    {
        Unknown140288d40Functor functor;
        functor.vtable = DAT_142c543e0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Construct(index, aP0);
        }
        return index;
    }

    Unknown140288d40Allocator allocator;
    BSTArrayBase base;
};

static_assert(sizeof(BSPathingLocation) == 48, "BSPathingLocation");
static_assert(sizeof(BSVirtualPathingNode) == 56, "BSVirtualPathingNode");
static_assert(sizeof(Unknown140288d40Allocator) == 120, "allocator");

template uint32_t Unknown140288d40Array<BSVirtualPathingNode>::BSTArray_Add<BSPathingLocation>(BSPathingLocation aP0);
}   // namespace f4m_140288d40
