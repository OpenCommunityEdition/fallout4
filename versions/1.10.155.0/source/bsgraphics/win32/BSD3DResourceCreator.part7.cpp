#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <d3d11.h>

// @f4 0x141d4cdf0
// BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,64,1>::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,64,1>   bstlocklessqueue.h:193
namespace f4m_141d4ce00 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace f4m_141d4ce00

// @f4 0x141d4ce30
// BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo,32768>::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo,32768>   bstlocklessqueue.h:92
namespace f4m_141d4ce40 {
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage40000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x40000);
    fields[65536] = 0;
    fields[65568] = 0;
    return fields;
}
}   // namespace f4m_141d4ce40

// @f4 0x141d4ceb0
// BSSmallBlockAllocatorUtil::TLockingUserPool<64,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::TLockingUserPool<64,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>   bssmallblockallocator.h:409
namespace f4m_141d4cec0 {
// src: RTTI (??_7?$TLockingUserPool@$0EA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e3b0d8, the vtable installed here).
extern const void* const DAT_142e3b0d8;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d4cec0 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d4cec0* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x40-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d4cec0* LockingUserPool_141d4cec0::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor(void* a_owner, uint32_t a_flags)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, a_owner, 0x40, a_flags);
	m_vtable = &DAT_142e3b0d8;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d4cec0

// @f4 0x141d4cef0
// BSSmallBlockAllocatorUtil::TLockingUserPool<80,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::TLockingUserPool<80,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>   bssmallblockallocator.h:409
namespace f4m_141d4cf00 {
// src: RTTI (??_7?$TLockingUserPool@$0FA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e3b0e8, the vtable installed here).
extern const void* const DAT_142e3b0e8;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x50, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d4cf00 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d4cf00* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_2(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x50-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d4cf00* LockingUserPool_141d4cf00::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_2(void* a_owner, uint32_t a_flags)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, a_owner, 0x50, a_flags);
	m_vtable = &DAT_142e3b0e8;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d4cf00

// @f4 0x141d4cf30
// BSSmallBlockAllocatorUtil::TLockingUserPool<88,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::TLockingUserPool<88,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>   bssmallblockallocator.h:409
namespace f4m_141d4cf40 {
// src: RTTI (??_7?$TLockingUserPool@$0FI@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e3b138, the vtable installed here).
extern const void* const DAT_142e3b138;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d4cf40 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d4cf40* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_3(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x58-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d4cf40* LockingUserPool_141d4cf40::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_3(void* a_owner, uint32_t a_flags)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, a_owner, 0x58, a_flags);
	m_vtable = &DAT_142e3b138;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d4cf40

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
