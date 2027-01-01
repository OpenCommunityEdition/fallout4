#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141d4f0b0
// BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request,8192,1>::Next   bstlocklessqueue.h:289
namespace f4m_141d4f0c0 {
struct LockFreeQueue_141d4f0c0 {
    void* items[0x2000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next();
};

// src: reasoned name
void* LockFreeQueue_141d4f0c0::BSTLocklessQueue_PtrMultiProdCons_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x1fff];
            items[head & 0x1fff] = nullptr;
            _mm_mfence();
            long tail = readTail;
            if (!items[readTail & 0x1fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x1fff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_141d4f0c0

// @f4 0x141d4f170
// BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,64,1>::Next   bstlocklessqueue.h:289
namespace f4m_141d4f180 {
// Lock-free ring of 64 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing141d4f180 {
    void* slots[64];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_141d4f180(LockFreePointerRing141d4f180* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x3f];
    ring->slots[reserved & 0x3f] = 0;
    _mm_mfence();
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x3f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_141d4f180

// @f4 0x141d4f230
// BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo,32768>::Next   bstlocklessqueue.h:144
namespace f4m_141d4f240 {
// A single-reader ring of 0x8000 pointers.
struct Ring_141d4f240
{
    void* BSTLocklessQueue_PtrSingleProdCons_Next(); // pop

    void*             items[0x8000]; // 0x00000
    volatile uint32_t read;          // 0x40000
    uint8_t           unk40004[0x7c];
    volatile uint32_t write;         // 0x40080
};

void* Ring_141d4f240::BSTLocklessQueue_PtrSingleProdCons_Next()
{
    uint32_t w = write;
    if (read == w)
    {
        return NULL;
    }
    void* item = items[read];
    read = (read + 1) & 0x7fff;
    _mm_mfence();
    return item;
}
}   // namespace f4m_141d4f240

// @f4 0x141d4f270
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request,8192,1>,BSD3DResourceCreator::Request,4096,1>::Produce   bstlocklessqueue.h:354
namespace f4m_141d4f280 {
struct Object;

struct Object
{
    uint8_t pad0[0x38000];
    unsigned char m38000; // +0x38000
};

void BSTLocklessQueue_PtrMultiProdCons_Add(void*);

void BSTLocklessQueue_ObjQueueBase_Produce(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add(&apArg1->m38000);
}
}   // namespace f4m_141d4f280

// @f4 0x141d4f280
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,64,1>,BSD3DResourceCreator::ResourceToEscalatePriority,32,1>::Produce   bstlocklessqueue.h:354
namespace f4m_141d4f290 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSTLocklessQueue_PtrMultiProdCons_Add_2(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_2(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_2(&apArg1->m200);
}
}   // namespace f4m_141d4f290

// @f4 0x141d4f290
// `anonymous namespace'::AddrAccess::QKey   bsd3dresourcecreator.cpp:172
namespace f4m_141d4f2a0 {
struct Object_141d4f2a0
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t AddrAccess_QKey(const Object_141d4f2a0* object)
{
    return object->value;
}
}   // namespace f4m_141d4f2a0

// @f4 0x141d4f2a0
// `anonymous namespace'::FreeAccess::QKey   bsd3dresourcecreator.cpp:188
namespace f4m_141d4f2b0 {
struct Object141d4f2b0 {
    char pad00[0x54];
    uint32_t packed;  // 54 (low 29 bits: value, top 3 bits: flags)

    uint32_t FreeAccess_QKey() const;
};

// The low 29 bits of the packed word at +0x54.
uint32_t Object141d4f2b0::FreeAccess_QKey() const
{
    return packed & 0x1fffffff;
}
}   // namespace f4m_141d4f2b0

// @f4 0x141d4f2b0
// `anonymous namespace'::TAccess<`anonymous namespace'::AddrAccessNode>::QLeftChild   bsd3dresourcecreator.cpp:147
namespace f4m_141d4f2c0 {
__int64 TAccess_QLeftChild(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d4f2c0

// @f4 0x141d4f2c0
// `anonymous namespace'::TAccess<`anonymous namespace'::FreeAccessNode>::QLeftChild   bsd3dresourcecreator.cpp:147
namespace f4m_141d4f2d0 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* TAccess_QLeftChild_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace f4m_141d4f2d0

// @f4 0x141d4f2d0
// `anonymous namespace'::RBTNode::QLeftChild   bsd3dresourcecreator.cpp:97
namespace f4m_141d4f2e0 {
__int64 RBTNode_QLeftChild(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d4f2e0

// @f4 0x141d4f2e0
// `anonymous namespace'::AddrAccess::QMaxKeyValue   bsd3dresourcecreator.cpp:174
namespace f4m_141d4f2f0 {
int AddrAccess_QMaxKeyValue()
{
    return -1;
}
}   // namespace f4m_141d4f2f0

// @f4 0x141d4f2f0
// `anonymous namespace'::FreeAccess::QMaxKeyValue   bsd3dresourcecreator.cpp:190
namespace f4m_141d4f300 {
// Always returns -1.
int32_t FreeAccess_QMaxKeyValue()
{
    return -1;
}
}   // namespace f4m_141d4f300

// @f4 0x141d4f300
// `anonymous namespace'::AddrAccessNode::QNode   bsd3dresourcecreator.cpp:166
namespace f4m_141d4f310 {
void* AddrAccessNode_QNode(void* value)
{
    return value;
}
}   // namespace f4m_141d4f310

// @f4 0x141d4f310
// `anonymous namespace'::AddrAccessNode::QNode   bsd3dresourcecreator.cpp:164
namespace f4m_141d4f320 {
void* AddrAccessNode_QNode_2(void* value)
{
    return value;
}
}   // namespace f4m_141d4f320

// @f4 0x141d4f320
// `anonymous namespace'::FreeAccessNode::QNode   bsd3dresourcecreator.cpp:182
namespace f4m_141d4f330 {
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FreeAccessNode_QNode(void* self)
{
    return (char*)self + 0x20;
}
}   // namespace f4m_141d4f330

// @f4 0x141d4f330
// `anonymous namespace'::FreeAccessNode::QNode   bsd3dresourcecreator.cpp:180
namespace f4m_141d4f340 {
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FreeAccessNode_QNode_2(void* self)
{
    return (char*)self + 0x20;
}
}   // namespace f4m_141d4f340

// @f4 0x141d4f340
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::LeftRight::QOtherSide   bstintrusiverbtree.h:28
namespace f4m_141d4f350 {
// Answers the block's secondary link.
void* BSTIntrusiveRBTree_LeftRight_QOtherSide(void** block)
{
    return block[1];
}
}   // namespace f4m_141d4f350

// @f4 0x141d4f350
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::LeftRight::QOtherSide   bstintrusiverbtree.h:28
namespace f4m_141d4f360 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* BSTIntrusiveRBTree_LeftRight_QOtherSide_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_141d4f360

// @f4 0x141d4f360
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::RightLeft::QOtherSide   bstintrusiverbtree.h:36
namespace f4m_141d4f370 {
__int64 BSTIntrusiveRBTree_RightLeft_QOtherSide(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d4f370

// @f4 0x141d4f370
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::RightLeft::QOtherSide   bstintrusiverbtree.h:36
namespace f4m_141d4f380 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* BSTIntrusiveRBTree_RightLeft_QOtherSide_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace f4m_141d4f380

// @f4 0x141d4f380
// `anonymous namespace'::TAccess<`anonymous namespace'::AddrAccessNode>::QParent   bsd3dresourcecreator.cpp:143
namespace f4m_141d4f390 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt18ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[3]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141d4f390

// @f4 0x141d4f390
// `anonymous namespace'::TAccess<`anonymous namespace'::FreeAccessNode>::QParent   bsd3dresourcecreator.cpp:143
namespace f4m_141d4f3a0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt38ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[7]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141d4f3a0

// @f4 0x141d4f3a0
// `anonymous namespace'::RBTNode::QParent   bsd3dresourcecreator.cpp:89
namespace f4m_141d4f3b0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt18ByFFFFFFFFFFFFFFFE_141d4f3b0(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[3]) & 0xfffffffffffffffe;
}
}   // namespace f4m_141d4f3b0

// @f4 0x141d4f3b0
// `anonymous namespace'::TAccess<`anonymous namespace'::AddrAccessNode>::QRightChild   bsd3dresourcecreator.cpp:151
namespace f4m_141d4f3c0 {
// Answers the block's secondary link.
void* TAccess_QRightChild(void** block)
{
    return block[1];
}
}   // namespace f4m_141d4f3c0

// @f4 0x141d4f3c0
// `anonymous namespace'::TAccess<`anonymous namespace'::FreeAccessNode>::QRightChild   bsd3dresourcecreator.cpp:151
namespace f4m_141d4f3d0 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* TAccess_QRightChild_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_141d4f3d0

// @f4 0x141d4f3d0
// `anonymous namespace'::RBTNode::QRightChild   bsd3dresourcecreator.cpp:99
namespace f4m_141d4f3e0 {
// Answers the block's secondary link.
void* RBTNode_QRightChild(void** block)
{
    return block[1];
}
}   // namespace f4m_141d4f3e0

// @f4 0x141d4f3e0
// `anonymous namespace'::TAccess<`anonymous namespace'::AddrAccessNode>::QRootPtr   bsd3dresourcecreator.cpp:155
namespace f4m_141d4f3f0 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* TAccess_QRootPtr(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_141d4f3f0

// @f4 0x141d4f3f0
// `anonymous namespace'::TAccess<`anonymous namespace'::FreeAccessNode>::QRootPtr   bsd3dresourcecreator.cpp:155
namespace f4m_141d4f400 {
// mov rax, qword ptr [rcx + 0x30]. // src: reasoned name

void* TAccess_QRootPtr_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x30);
}
}   // namespace f4m_141d4f400

// @f4 0x141d4f400
// `anonymous namespace'::RBTNode::QRootPtr   bsd3dresourcecreator.cpp:105
namespace f4m_141d4f410 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* RBTNode_QRootPtr(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_141d4f410

// @f4 0x141d4f410
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::LeftRight::QThisSide   bstintrusiverbtree.h:27
namespace f4m_141d4f420 {
struct Object_141d4f420
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTIntrusiveRBTree_LeftRight_QThisSide(const Object_141d4f420* object)
{
    return object->value;
}
}   // namespace f4m_141d4f420

// @f4 0x141d4f420
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::LeftRight::QThisSide   bstintrusiverbtree.h:27
namespace f4m_141d4f430 {
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* BSTIntrusiveRBTree_LeftRight_QThisSide_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}
}   // namespace f4m_141d4f430

// @f4 0x141d4f430
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::RightLeft::QThisSide   bstintrusiverbtree.h:35
namespace f4m_141d4f440 {
// Answers the block's secondary link.
void* BSTIntrusiveRBTree_RightLeft_QThisSide(void** block)
{
    return block[1];
}
}   // namespace f4m_141d4f440

// @f4 0x141d4f440
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::RightLeft::QThisSide   bstintrusiverbtree.h:35
namespace f4m_141d4f450 {
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* BSTIntrusiveRBTree_RightLeft_QThisSide_2(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}
}   // namespace f4m_141d4f450

// @f4 0x141d4f450
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::AddrAccess>::Remove   bstintrusiverbtree.h:204
namespace f4m_141d4f460 {
struct TaggedRBNode_141d4f460 {
    TaggedRBNode_141d4f460* left;
    TaggedRBNode_141d4f460* right;
    TaggedRBNode_141d4f460** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4f460* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4f460*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4f460* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_141d4f460** rootPtr, TaggedRBNode_141d4f460*& x, TaggedRBNode_141d4f460*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_141d4f460** rootPtr, TaggedRBNode_141d4f460*& x, TaggedRBNode_141d4f460*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141d4f460(TaggedRBNode_141d4f460* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141d4f460** rootPtr = node->rootPtr;
    TaggedRBNode_141d4f460* x;
    TaggedRBNode_141d4f460* xParent;
    TaggedRBNode_141d4f460* y = node;
    TaggedRBNode_141d4f460* cx;
    TaggedRBNode_141d4f460* cp;

    TaggedRBNode_141d4f460* left = node->left;
    TaggedRBNode_141d4f460* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141d4f460* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141d4f460

// @f4 0x141d4f5e0
// BSTIntrusiveRBTree<`anonymous namespace'::StoreBlock,unsigned int,A0xae24bf95::FreeAccess>::Remove   bstintrusiverbtree.h:204
namespace f4m_141d4f5f0 {
struct TaggedRBNode_141d4f5f0 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141d4f5f0* left;
    TaggedRBNode_141d4f5f0* right;
    TaggedRBNode_141d4f5f0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4f5f0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4f5f0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4f5f0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_3(TaggedRBNode_141d4f5f0** rootPtr, TaggedRBNode_141d4f5f0*& x, TaggedRBNode_141d4f5f0*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_4(TaggedRBNode_141d4f5f0** rootPtr, TaggedRBNode_141d4f5f0*& x, TaggedRBNode_141d4f5f0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141d4f5f0(TaggedRBNode_141d4f5f0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141d4f5f0** rootPtr = node->rootPtr;
    TaggedRBNode_141d4f5f0* x;
    TaggedRBNode_141d4f5f0* xParent;
    TaggedRBNode_141d4f5f0* y = node;
    TaggedRBNode_141d4f5f0* cx;
    TaggedRBNode_141d4f5f0* cp;

    TaggedRBNode_141d4f5f0* left = node->left;
    TaggedRBNode_141d4f5f0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141d4f5f0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_3(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_4(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141d4f5f0

// @f4 0x141d4f780
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::RemoveFreeBlock   bsd3dresourcecreator.cpp:319
namespace f4m_141d4f790 {
struct ID3D11Buffer;
namespace {
    class StoreBlockAlloc;
    struct StoreBlock {
        unsigned char activeTreeNode[0x20];
        StoreBlock* left;
        StoreBlock* right;
        StoreBlock** tree;
        uintptr_t parentAndColor;
        StoreBlock* previous;
        StoreBlock* next;
        unsigned int offset;
        unsigned int sizeAndFlags;
        enum { sizeMask = 0x1fffffff, inFreeTree = 0x40000000 };
        StoreBlock* Parent() const {
            return reinterpret_cast<StoreBlock*>(parentAndColor & ~uintptr_t(1));
        }
        void SetParent(StoreBlock* parent) {
            parentAndColor = (parentAndColor & 1) | reinterpret_cast<uintptr_t>(parent);
        }
    };
}
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            void RemoveFreeBlock(StoreBlock* apFreeBlock);
            StoreBlock* pSmallBlockA[16];
            unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
            StoreBlockAlloc* pStoreBlockAllocator;
            StoreBlock* pFreeList;
            StoreBlock* pActiveList;
            StoreBlock* pLastBlock;
            ID3D11Buffer* pBuffer;
            unsigned int TotalFree, TotalAllocated;
        };
    };
};
extern "C" void BSTIntrusiveRBTree_Remove(StoreBlock*);

// src: PC_PDB_2019 0x141d4f790
void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::RemoveFreeBlock(StoreBlock* apFreeBlock)
{
    const unsigned int bucket = ((apFreeBlock->sizeAndFlags & StoreBlock::sizeMask) >> 8) - 1;
    if (bucket < 16) {
        StoreBlock* next = apFreeBlock->next;
        if (next == apFreeBlock) {
            pSmallBlockA[bucket] = 0;
        } else {
            next->previous = apFreeBlock->previous;
            apFreeBlock->previous->next = apFreeBlock->next;
            if (pSmallBlockA[bucket] == apFreeBlock)
                pSmallBlockA[bucket] = next;
        }
        --SmallBlockFreeeCountA[bucket];
    } else if (apFreeBlock->sizeAndFlags & StoreBlock::inFreeTree) {
        StoreBlock* next = apFreeBlock->next;
        if (next != apFreeBlock) {
            StoreBlock** root = &pFreeList;

            next->parentAndColor = (apFreeBlock->parentAndColor & 1)
                ? next->parentAndColor | 1 : next->parentAndColor & ~uintptr_t(1);
            StoreBlock* parent = apFreeBlock->Parent();
            next->SetParent(parent);
            if (!parent)
                *root = next;
            else if (parent->left == apFreeBlock)
                parent->left = next;
            else
                parent->right = next;
            next->left = apFreeBlock->left;
            if (next->left)
                next->left->SetParent(next);
            next->right = apFreeBlock->right;
            if (next->right)
                next->right->SetParent(next);
            next->tree = root;
            next->sizeAndFlags |= StoreBlock::inFreeTree;
            next->previous = apFreeBlock->previous;
            apFreeBlock->previous->next = next;
        } else {
            BSTIntrusiveRBTree_Remove(apFreeBlock);
        }
        apFreeBlock->sizeAndFlags &= ~StoreBlock::inFreeTree;
    } else {
        apFreeBlock->next->previous = apFreeBlock->previous;
        apFreeBlock->previous->next = apFreeBlock->next;
    }
}
}   // namespace f4m_141d4f790

// @f4 0x141d4fc10
// BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::Shutdown   bsgraphicsresourcecache.h:71
namespace f4m_141d4fc20 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fc20

// @f4 0x141d4fc40
// BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::Shutdown   bsgraphicsresourcecache.h:71
namespace f4m_141d4fc50 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_Shutdown_2(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fc50

// @f4 0x141d4fc70
// BSGraphics::ResourceCache<BSGraphics::Buffer>::Shutdown   bsgraphicsresourcecache.h:71
namespace f4m_141d4fc80 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_Shutdown_3(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fc80

// @f4 0x141d4fca0
// BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>::Shutdown   bsgraphicsresourcecache.h:71
namespace f4m_141d4fcb0 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_Shutdown_4(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fcb0

// @f4 0x141d4fcd0
// BSGraphics::ResourceCache<BSGraphics::Texture>::Shutdown   bsgraphicsresourcecache.h:71
namespace f4m_141d4fce0 {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_Shutdown_5(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace f4m_141d4fce0

// @f4 0x141d4fd20
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::TryAlloc   bsd3dresourcecreator.cpp:598
namespace f4m_141d4fd30 {
struct Block_141d4fd30
{
    char pad00[0x50];
    uint32_t field50;           // 0x50
    uint32_t sizeAndFlags;      // 0x54
};

struct Request_141d4fd30
{
    void* owner;                // 0x00
    char pad08[0x28];
    uint32_t size;              // 0x30
    char pad34[0x14];
    uint32_t field48;           // 0x48
    char pad4c;
    bool flag4d;                // 0x4d
};

struct Pool_141d4fd30
{
    char pad00[0x120];
    void* current;              // 0x120
    uint32_t limit;             // 0x128

    void BufferAllocator_D3DBufferHeap_AllocateD3DBuffer();
    Block_141d4fd30* BufferAllocator_D3DBufferHeap_AllocateBlock(uint32_t size, uint32_t alignment);
    bool BufferAllocator_D3DBufferHeap_TryAlloc(Request_141d4fd30* req);
};

bool Pool_141d4fd30::BufferAllocator_D3DBufferHeap_TryAlloc(Request_141d4fd30* req)
{
    bool result = false;
    if (req->size < 0x8000000 && limit >= req->size)
    {
        if (!current)
            BufferAllocator_D3DBufferHeap_AllocateD3DBuffer();
        Block_141d4fd30* block = BufferAllocator_D3DBufferHeap_AllocateBlock(req->size, 0x10);
        if (block)
        {
            req->owner = current;
            req->flag4d = true;
            req->size = block->sizeAndFlags & 0x1fffffff;
            req->field48 = block->field50;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141d4fd30

// @f4 0x141d4fdb0
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::TryFree   bsd3dresourcecreator.cpp:623
namespace f4m_141d4fdc0 {
namespace BSGraphics
{
    class Buffer
    {
    public:
        void* pBuffer;
        void* pData;
        Buffer* pNext;
        void* pShaderResource;
        void* pUnorderedAccess;
        void* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        unsigned int PendingRequests;
        unsigned int DataOffset;
    };
}

struct StoreBlock
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    void* unk10[8];
    unsigned int uiOffset;
};

namespace BSD3DResourceCreator
{
    namespace BufferAllocator
    {
        class D3DBufferHeap
        {
        public:
            bool TryFree(BSGraphics::Buffer* apBuffer);
            void BufferAllocator_D3DBufferHeap_DeallocateBlock(StoreBlock* apBlock);

            StoreBlock* pSmallBlockA[16];
            unsigned int SmallBlockFreeeCountA[16];
            unsigned int SmallBlockMaxFreeCountA[16];
            void* pStoreBlockAllocator;
            StoreBlock* pFreeList;
            StoreBlock* pActiveList;
            StoreBlock* pLastBlock;
            void* pBuffer;
            unsigned int TotalFree;
            unsigned int TotalAllocated;
        };

        // src: PC_PDB_2019 0x141d4fdc0
        bool D3DBufferHeap::TryFree(BSGraphics::Buffer* apBuffer)
        {
            bool bOwned = apBuffer->pBuffer == pBuffer;
            if (bOwned)
            {
                StoreBlock* pNode = pActiveList;
                unsigned int uiKey = apBuffer->DataOffset;
                StoreBlock* pBest = 0;
                unsigned int uiBestKey = 0xFFFFFFFF;
                while (pNode)
                {
                    if (uiBestKey == uiKey)
                        break;
                    unsigned int uiNodeKey = pNode->uiOffset;
                    if (uiNodeKey >= uiKey)
                    {
                        if (uiNodeKey < uiBestKey)
                        {
                            pBest = pNode;
                            uiBestKey = uiNodeKey;
                        }
                    }
                    if (uiKey < uiNodeKey)
                        pNode = pNode->pLeft;
                    else if (uiKey > uiNodeKey)
                        pNode = pNode->pRight;
                }
                if (pBest)
                    BufferAllocator_D3DBufferHeap_DeallocateBlock(pBest);
            }
            return bOwned;
        }
    }
}
}   // namespace f4m_141d4fdc0
