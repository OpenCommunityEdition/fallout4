#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d4d140
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::D3DBufferHeap   bsd3dresourcecreator.cpp:539
namespace f4m_141d4d150 {
namespace BSD3DResourceCreator {
namespace BufferAllocator {

class D3DBufferHeap {
public:
    void* pSmallBlockA[16];
    unsigned __int64 SmallBlockFreeeCountA[8];
    unsigned int SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    void* pFreeList;
    void* pActiveList;
    void* pLastBlock;
    void* pBuffer;
    unsigned __int64 TotalFree;

    D3DBufferHeap();
};

// src: PC_PDB_2019 0x141d4d150
D3DBufferHeap::D3DBufferHeap()
{
    pStoreBlockAllocator = 0;
    pFreeList = 0;
    pActiveList = 0;
    pLastBlock = 0;
    pBuffer = 0;
    TotalFree = 0x8000000;
    memset(pSmallBlockA, 0, 0x80);
    memset(SmallBlockFreeeCountA, 0, 0x40);
    for (unsigned int i = 0; i < 16; ++i)
        SmallBlockMaxFreeCountA[i] = 0x2000 / ((i + 1) * 0x100);
}

}}
}   // namespace f4m_141d4d150

// @f4 0x141d4d230
// `anonymous namespace'::StoreBlockAlloc::StoreBlockAlloc   bsd3dresourcecreator.cpp:209
namespace f4m_141d4d240 {
extern const unsigned char DAT_142e3b138[];
extern unsigned char DAT_1438cc980[];
extern unsigned __int64 DAT_1438ccdb0;
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(void* self, void* allocator, unsigned int blockSize, unsigned int totalBlocks); // BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase // src: PDB 1.10.155

struct BSNonReentrantSpinLock {
    unsigned int uiLock;
};

struct BSSmallBlockAllocatorUtil_Pool {
    void* pPageList;
    void* pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
};

struct BSSmallBlockAllocatorUtil_UserPoolBase {
    const void* __vftable;
    BSSmallBlockAllocatorUtil_Pool MyPool;
    void* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

struct StoreBlockAlloc {
    BSSmallBlockAllocatorUtil_UserPoolBase UserPool;
    BSNonReentrantSpinLock MyLock;
};

// `anonymous namespace'::StoreBlockAlloc::StoreBlockAlloc // src: PDB 1.10.155
StoreBlockAlloc* StoreBlockAlloc_ctor(StoreBlockAlloc* aAlloc)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(aAlloc, (void*)DAT_1438ccdb0, 0x58, 0x5d);
    aAlloc->UserPool.__vftable = DAT_142e3b138;
    unsigned int* pLock = &aAlloc->MyLock.uiLock;
    *pLock = 0;
    return aAlloc;
}
}   // namespace f4m_141d4d240

// @f4 0x141d4d2f0
// BSD3DResourceCreator::BufferAllocator::~BufferAllocator   bsd3dresourcecreator.cpp:670
namespace f4m_141d4d300 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase
{
public:
    virtual ~UserPoolBase(void);
};

}

namespace BSD3DResourceCreator {

class BufferAllocator
{
public:
    class D3DBufferHeap
    {
    public:
        ~D3DBufferHeap(void);
        uint8_t unknown000[0x130];
    };

    D3DBufferHeap heaps[8];
    BSSmallBlockAllocatorUtil::UserPoolBase pool;
};

}

void BSD3DResourceCreator_BufferAllocator_dtor(BSD3DResourceCreator::BufferAllocator* object)
{
    object->~BufferAllocator();
}
}   // namespace f4m_141d4d300

// @f4 0x141d4d350
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::~D3DBufferHeap   bsd3dresourcecreator.cpp:549
namespace f4m_141d4d360 {
struct TreeNode_141d4d360 {
    TreeNode_141d4d360* left;    
    TreeNode_141d4d360* right;   
    uint64_t unk10;              
    uint64_t parent;             
};

struct Container_141d4d360 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unkA0;              
    uint64_t unkA8;              
    uint64_t unkB0;              
    uint64_t unkB8;              
    uint64_t unkC0;              
    uint64_t unkC8;              
    uint64_t unkD0;              
    uint64_t unkD8;              
    uint64_t unkE0;              
    uint64_t unkE8;              
    uint64_t unkF0;              
    uint64_t unkF8;              
    uint64_t unk100;             
    uint64_t unk108;             
    uint64_t unk110;             
    TreeNode_141d4d360* root;    
    uint64_t unk120;             
};

void BufferAllocator_D3DBufferHeap_RemoveFreeBlock(Container_141d4d360*, TreeNode_141d4d360*);
void BSTIntrusiveRBTree_Remove(TreeNode_141d4d360*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(uint64_t, TreeNode_141d4d360*);

void BufferAllocator_D3DBufferHeap_dtor(Container_141d4d360* self)
{
    TreeNode_141d4d360* node = self->root;
    if (node != nullptr)
    {
        do
        {
            TreeNode_141d4d360* next = nullptr;
            TreeNode_141d4d360* cur = node;
            if (cur != nullptr)
            {
                TreeNode_141d4d360* left = cur->left;
                if (left != nullptr)
                {
                    next = left;
                    TreeNode_141d4d360* r = left->right;
                    while (r != nullptr)
                    {
                        next = r;
                        r = r->right;
                    }
                }
                else
                {
                    uint64_t p = cur->parent & ~(uint64_t)1;
                    while (p != 0 && next == nullptr)
                    {
                        if (*(TreeNode_141d4d360**)(p + 8) == cur)
                        {
                            next = (TreeNode_141d4d360*)p;
                        }
                        else
                        {
                            cur = (TreeNode_141d4d360*)p;
                            p = *(uint64_t*)(p + 0x18) & ~(uint64_t)1;
                        }
                    }
                }
            }

            if ((*(uint32_t*)((uint8_t*)node + 0x54) & 0x80000000) == 0)
                BufferAllocator_D3DBufferHeap_RemoveFreeBlock(self, node);

            if (node == self->root)
            {
                TreeNode_141d4d360* replacement = nullptr;
                TreeNode_141d4d360* cur2 = node;
                TreeNode_141d4d360* left = cur2->left;
                if (left != nullptr)
                {
                    replacement = left;
                    TreeNode_141d4d360* r = left->right;
                    while (r != nullptr)
                    {
                        replacement = r;
                        r = r->right;
                    }
                }
                else
                {
                    uint64_t p = cur2->parent & ~(uint64_t)1;
                    while (p != 0 && replacement == nullptr)
                    {
                        if (*(TreeNode_141d4d360**)(p + 8) == cur2)
                        {
                            replacement = (TreeNode_141d4d360*)p;
                        }
                        else
                        {
                            cur2 = (TreeNode_141d4d360*)p;
                            p = *(uint64_t*)(p + 0x18) & ~(uint64_t)1;
                        }
                    }
                }
                self->root = replacement;
            }

            BSTIntrusiveRBTree_Remove(node);
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(self->unk100, node);

            node = next;
        } while (node != nullptr);
    }

    if (self->unk120 != 0)
    {
        void** vtbl = *(void***)self->unk120;
        ((void(*)(void*))vtbl[2])((void*)self->unk120);
    }
}
}   // namespace f4m_141d4d360

// @f4 0x141d4d4b0
// `anonymous namespace'::StoreBlockAlloc::~StoreBlockAlloc
namespace f4m_141d4d4c0 {
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor();

void StoreBlockAlloc_dtor(void)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor();
    return;
}
}   // namespace f4m_141d4d4c0

// @f4 0x141d4d4c0
// `anonymous namespace'::DeviceProxy::operator->   bsd3dresourcecreator.cpp:60
namespace f4m_141d4d4d0 {
extern volatile unsigned BSGraphics_PresentBarrier;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
struct ID3D11Device;

// `anonymous namespace'::DeviceProxy::operator->  // src: PDB 1.10.155
ID3D11Device* DeviceProxy_op_arrow(void** thisPtr)
{
    if (BSGraphics_PresentBarrier != 0) {
        do {
            Sleep(1u);
        } while (BSGraphics_PresentBarrier != 0);
    }
    return (ID3D11Device*)*thisPtr;
}
}   // namespace f4m_141d4d4d0
