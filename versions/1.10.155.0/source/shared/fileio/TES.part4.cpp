#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140109ff0
// TESObjectCELL::GetUseSkyLighting   tesobjectcell.h:697
namespace f4m_14010a000 {
struct Self14010a000 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; char f040;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x41
bool TESObjectCELL_GetUseSkyLighting(Self14010a000* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_14010a000

// @f4 0x14010a010
// TESWorldSpace::GetWaterEnvMapName   tesworldspace.h:265
namespace f4m_14010a020 {
struct Obj { char m_pad[1]; };
Obj* TESWorldSpace_GetWaterEnvMapName(Obj* self) { return (Obj*)((char*)self + 0x250); }
}   // namespace f4m_14010a020

// @f4 0x14010a020
// Sky::GetWindAngle   sky.h:492
namespace f4m_14010a030 {
struct Obj {
    char m_pad_0x0[0x320];
    float m_value;
};

float Sky_GetWindAngle(Obj* self) { return self->m_value; }
}   // namespace f4m_14010a030

// @f4 0x14010a030
// Sky::GetWindSpeed   sky.h:491
namespace f4m_14010a040 {
struct Obj {
    char m_pad_0x0[0x31c];
    float m_value;
};

float Sky_GetWindSpeed(Obj* self) { return self->m_value; }
}   // namespace f4m_14010a040

// @f4 0x14010a040
// NiCamera::GetWorldDirection   nicamera.inl:23
namespace f4m_14010a050 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword70To0And74To4And78To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[28];
    dest[1] = src[29];
    dest[2] = src[30];
    return dest;
}
}   // namespace f4m_14010a050

// @f4 0x14010a070
// TESObjectLAND::HasVertices   tesland.h:535
namespace f4m_14010a080 {
// TESObjectLAND_HasVertices: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct Object_14010a080 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    void*    value;  // 40

    bool TESObjectLAND_HasVertices();
};

bool Object_14010a080::TESObjectLAND_HasVertices()
{
    return value != 0;
}
}   // namespace f4m_14010a080

// @f4 0x14010a080
// TESObjectCELL::HasWater   tesobjectcell.h:736
namespace f4m_14010a090 {
struct Flags
{
	char pad00[0x40];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool TESObjectCELL_HasWater(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14010a090

// @f4 0x14010a340
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14010a350 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14010a350 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_2(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14010a350::BSTArray_InitialReserve_2(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14010a350

// @f4 0x14010a3f0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:94
namespace f4m_14010a400 {
class BSShaderData;
namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};
}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSShaderData*,
            BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSMaterialDB::DBTraits> >,
    8192> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x14010a400
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_14010a400

// @f4 0x14010a830
// BGSDefaultObject::KillSDM   bgsdefaultobject.h:47
namespace f4m_14010a840 {
extern "C" {
extern BSTArrayHeapAllocator* BGSDefaultObject_pAllObjectsA;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, uint32_t flags);
}

// src: reasoned name
void DestroyGlobalHeapArray()
{
    BSTArrayHeapAllocator* allocator = BGSDefaultObject_pAllObjectsA;
    if (allocator) {
        if (allocator->data) {
            allocator->Deallocate();
            reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
        }

        BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(allocator + 1));
        BSTArrayHeapAllocator_dtor(allocator);

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, allocator, 0);
        BGSDefaultObject_pAllObjectsA = 0;
    }
}
}   // namespace f4m_14010a840

// @f4 0x14010aa30
// TESObjectCELL::MarkerNode   tesobjectcell.h:1284
namespace f4m_14010aa40 {
extern "C" void* TESObjectCELL_Get3D();

extern "C" void* TESObjectCELL_MarkerNode()
{
    uint8_t* obj = static_cast<uint8_t*>(TESObjectCELL_Get3D());
    if (obj != nullptr && static_cast<uint16_t>(1) < *reinterpret_cast<uint16_t*>(obj + 0x132)) {
        uint8_t* arr = *reinterpret_cast<uint8_t**>(obj + 0x128);
        return *reinterpret_cast<void**>(arr + 8);
    }
    return nullptr;
}
}   // namespace f4m_14010aa40
