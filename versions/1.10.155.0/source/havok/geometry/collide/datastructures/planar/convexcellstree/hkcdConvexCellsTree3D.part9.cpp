#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>

// @f4 0x141fdb9b0
// hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>::operator delete   hkcdconvexcellstree.h:28
namespace f4m_141fdb9c0 {
// src: PC_PDB_2019 0x141fdb9c0
// hkcdConvexCellsTree<...>::operator delete

// The thread-local memory router of the Havok memory system.
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Memory interface of the Havok memory system: the third entry of the table
// frees a block of the given size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int numBytesIn) = 0;
    virtual void BlockFree(void* p, int numBytesIn) = 0;
};

// The per-thread stack allocator, 0x50 bytes.
class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int numBytesIn);
    virtual void BlockFree(void* p, int numBytesIn);

private:
    void* impl;                             // 0x08
    int slabSize;                           // 0x10
    void* cur;                              // 0x18
    void* end;                              // 0x20
    void* firstNonLifoEnd;                  // 0x28
    void* cachedEmptySlab;                  // 0x30
    hkMemoryAllocator* slabAllocator;       // 0x38
    hkMemoryAllocator* largeAllocator;      // 0x40
    hkMemoryAllocator* internalAllocator;   // 0x48
};

// Per-thread entry of the Havok memory system.
class hkMemoryRouter
{
public:
    static hkMemoryRouter* GetInstance()
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkLifoAllocator stack;                  // 0x00
    hkMemoryAllocator* temp;                // 0x50
    hkMemoryAllocator* heap;                // 0x58
    hkMemoryAllocator* debug;               // 0x60
    hkMemoryAllocator* solver;              // 0x68
    void* userData;                         // 0x70
    unsigned int refObjLocalStore;          // 0x78
};

class hkcdConvexCellsCollection
{
public:
    struct Cell;
    struct CellIdDiscriminant;
};

template <class T, unsigned int OFFSET, class DISCRIMINANT>
struct hkHandle
{
    T value;
};

template <class CELL, class HANDLE, class COLLECTION>
class hkcdConvexCellsTree
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// The block handed out for a tree node: its byte size sits at 0x0A, 0xFFFF
// marks a block too large to have been taken from the small-block pool.
struct hkcdConvexCellsTreeBlock
{
    unsigned __int64 header;    // 0x00
    unsigned short kind;        // 0x08
    unsigned short size;        // 0x0A
};

template <>
void hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,
                         hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>,
                         hkcdConvexCellsCollection>::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkcdConvexCellsTreeBlock* block = static_cast<const hkcdConvexCellsTreeBlock*>(p);
    unsigned int size = static_cast<unsigned int>(nbytes);
    if (block->size != 0xFFFF)
        size = block->size;

    hkMemoryRouter::GetInstance()->heap->BlockFree(p, static_cast<int>(size));
}
}   // namespace f4m_141fdb9c0
