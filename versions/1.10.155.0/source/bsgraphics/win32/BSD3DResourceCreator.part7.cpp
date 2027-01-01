#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <d3d11.h>

// @f4 0x141d4cf70
// BSD3DResourceCreator::BufferAllocator::BufferAllocator   bsd3dresourcecreator.cpp:660
namespace f4m_141d4cf80 {
class BSSmallBlockAllocator;

// src: reasoned name for the small-block allocator owned by the memory manager.
extern BSSmallBlockAllocator* DAT_1438ccdb0;

namespace BSSmallBlockAllocatorUtil {
struct BlockPage;
}

namespace {
// src: PC_PDB_2019 0x141d4cf80 (pool type and layout).
struct StoreBlockAlloc {
    typedef void* (*DeletingDestructor)(StoreBlockAlloc* pool, unsigned int flags);

    StoreBlockAlloc(size_t size, unsigned int id);
    ~StoreBlockAlloc();
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate();

    // src: reasoned names for the user pool's state and locking word.
    const DeletingDestructor* dispatchTable;
    BSSmallBlockAllocator* allocator;
    BSSmallBlockAllocatorUtil::BlockPage* activePages;
    BSSmallBlockAllocatorUtil::BlockPage* sparePages;
    void* freeBlocks;
    size_t blockSize;
    unsigned int poolID;
    unsigned int blocksInUse;
    unsigned int lockCount;
};

struct StoreBlock;

// src: PC_PDB_2019 type names. Members describe the links used by each index.
struct AddrAccessNode {
    StoreBlock* parent;
    StoreBlock* left;
    StoreBlock* right;
    bool red;
};

struct FreeAccessNode {
    StoreBlock* parent;
    StoreBlock* left;
    StoreBlock* right;
    bool red;
};

struct StoreBlock : AddrAccessNode, FreeAccessNode {
    StoreBlock* previous;
    StoreBlock* next;
    unsigned int offset;
    unsigned int size;
};

// src: reasoned names for the address index and its highest-address block.
struct StoreBlockTree {
    void BSTIntrusiveRBTree_Insert(StoreBlock* block, bool& inserted);
    StoreBlock* root;
};

struct FreeBlockTree {
    StoreBlock* root;
    StoreBlock* smallestBlock;
};
}

// src: RTTI for the locking pool's dispatch table.
extern const StoreBlockAlloc::DeletingDestructor DAT_142e3b138;

// src: reasoned names from the device assignment, wait and buffer creation.
extern ID3D11Device* BSGraphics_pDevice;
extern ID3D11Device* DAT_146542b90;
extern volatile unsigned int BSGraphics_PresentBarrier;

// src: PC_PDB_2019 0x141d4cf80
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        BufferAllocator();

        class D3DBufferHeap {
        public:
            D3DBufferHeap();  // src: PC_PDB_2019 0x141d4d150
            ~D3DBufferHeap(); // src: PC_PDB_2019 0x141d4d360
            void BufferAllocator_D3DBufferHeap_InsertFreeBlock(StoreBlock* freeBlock);

            // src: reasoned names for the size bins, allocator, block index and backing buffer.
            FreeBlockTree freeBlockBins[16];
            StoreBlockAlloc* blockAllocator;
            size_t allocatedBytes;
            StoreBlockTree blocksByAddress;
            StoreBlock* lastBlock;
            ID3D11Buffer* buffer;
            size_t bufferSize;
        };

    private:
        // src: PC_PDB_2019 0x141d4cf80
        D3DBufferHeap HeapA[8];
        StoreBlockAlloc StoreBlockAllocator;
        unsigned int CurrAllocHeap;
        unsigned int HeapsInUse;
    };
};

static_assert(sizeof(StoreBlock) == 88, "Store block size");
static_assert(sizeof(StoreBlockAlloc) == 64, "Store block allocator size");
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap) == 304, "Buffer heap size");
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator) == 2504, "Buffer allocator size");

namespace {
// src: reasoned name for the initial backing buffer capacity.
const unsigned int heapSize = 128 * 1024 * 1024;
}

extern "C" void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(StoreBlockAlloc* pool, BSSmallBlockAllocator* allocator, size_t blockSize,
                            unsigned int poolID);

StoreBlockAlloc::StoreBlockAlloc(size_t size, unsigned int id)
{
    MemoryManager::Instance();
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, DAT_1438ccdb0, size, id);
    // Q14: This layout view exposes the dispatch slot installed by the locking pool.
    dispatchTable = &DAT_142e3b138;
    lockCount = 0;
}

// src: PC_PDB_2019 0x141d4cf80
BSD3DResourceCreator::BufferAllocator::BufferAllocator()
    : StoreBlockAllocator(sizeof(StoreBlock), 93)
{
    StoreBlockAlloc* pool = &StoreBlockAllocator;

    CurrAllocHeap = 0;
    HeapsInUse = 1;

    D3DBufferHeap* heap = HeapA;
    while (heap != HeapA + sizeof(HeapA) / sizeof(HeapA[0])) {
        heap->blockAllocator = pool;
        StoreBlock* newBlock = static_cast<StoreBlock*>(pool->BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate());
        heap->lastBlock = newBlock;
        newBlock->size = heapSize;
        heap->lastBlock->offset = 0;
        StoreBlock* block = heap->lastBlock;
        bool inserted;
        heap->blocksByAddress.BSTIntrusiveRBTree_Insert(block, inserted);
        StoreBlock* lastBlock = heap->lastBlock;
        if (block->offset > lastBlock->offset)
            heap->lastBlock = block;
        heap->BufferAllocator_D3DBufferHeap_InsertFreeBlock(heap->lastBlock);
        ++heap;
    }

    DAT_146542b90 = BSGraphics_pDevice;
    const D3D11_BUFFER_DESC desc = {
        heapSize,
        D3D11_USAGE_DEFAULT,
        D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS,
        0,
        D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS,
        0,
    };
    unsigned int pending = BSGraphics_PresentBarrier;
    while (pending != 0) {
        Sleep(1);
        pending = BSGraphics_PresentBarrier;
    }
    DAT_146542b90->CreateBuffer(&desc, nullptr, &HeapA[0].buffer);
}
}   // namespace f4m_141d4cf80
