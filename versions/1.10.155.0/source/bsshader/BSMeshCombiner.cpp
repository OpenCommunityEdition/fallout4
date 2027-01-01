#include "f4_common.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x14283b590
// BSMeshCombiner::AddLODTriShape   bsmeshcombiner.cpp:142
namespace f4m_14283b5a0 {
struct Context_14283b5a0 {
    uint8_t unk00[0x170];
    uint32_t counts[3];             
};

void BSMeshCombiner_AddTriShape(void* a, Context_14283b5a0* ctx, uint8_t flag, uint16_t index, int slot, uint32_t count, void* arg, int* out);

void BSMeshCombiner_AddLODTriShape(void* a, Context_14283b5a0* ctx, uint8_t flag, void* arg)
{
    int out = -1;
    uint16_t total = 0;
    uint32_t i = 0;
    while (i < 3) {
        uint32_t count = ctx->counts[i];
        if (count != 0) {
            BSMeshCombiner_AddTriShape(a, ctx, flag, total, (int)count, i, arg, &out);
        }
        uint16_t c = (uint16_t)count;
        c = (uint16_t)(c + c * 2);
        total = (uint16_t)(total + c);
        ++i;
    }
}
}   // namespace f4m_14283b5a0

// @f4 0x14283b640
// BSMeshCombiner::AddAllMeshes   bsmeshcombiner.cpp:159
namespace f4m_14283b650 {
struct Localm28;
struct Local8;

struct Localm28
{
	unsigned __int64 u0;
	void* p8;
	void* p10;
};

struct Local8
{
	unsigned int u0;
};

void BSVisit_TraverseScenegraphAVObjects(unsigned __int64, void*);

unsigned int BSMeshCombiner_AddAllMeshes(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	kLocalm28.u0 = auiArg0;
	kLocalm28.p8 = &auiArg2;
	kLocalm28.p10 = &kLocal8;
	kLocal8.u0 = 0;
	BSVisit_TraverseScenegraphAVObjects(auiArg1, &kLocalm28);
	return kLocal8.u0;
}
}   // namespace f4m_14283b650

// @f4 0x14283b930
// BSMeshCombiner::CanCombine   bsmeshcombiner.cpp:205
namespace f4m_14283b940 {
extern "C" uint64_t BSGeometry_GetVertexDesc(void* self);
extern "C" bool BSMeshCombiner_MaterialsCompatible(void* self, void* other);

struct Cls_14283b940 {
    uint8_t unk00[0x138];
    uint8_t* unk138;
};

extern "C" bool BSMeshCombiner_CanCombine(Cls_14283b940* self, Cls_14283b940* other)
{
    uint64_t a = BSGeometry_GetVertexDesc(self);
    uint64_t b = BSGeometry_GetVertexDesc(other);
    bool same = (a == b);
    bool r = BSMeshCombiner_MaterialsCompatible(self, other);
    if (same && r) {
        uint8_t* p1 = self->unk138;
        uint8_t* p2 = other->unk138;
        uint64_t v1 = *reinterpret_cast<uint64_t*>(p1 + 0x30);
        uint64_t v2 = *reinterpret_cast<uint64_t*>(p2 + 0x30);
        uint64_t diff = v1 ^ v2;
        if ((diff & 0xfffffdffffffffffULL) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14283b940

// @f4 0x14283e640
// BSMeshCombiner::MaterialsCompatible   bsmeshcombiner.cpp:1039
namespace f4m_14283e650 {
class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual void v1();
    virtual void v2();
    // vtable slot 3 (+0x18): listing calls with (edx = 0, r8b = 1) and compares the 32-bit eax return values
    virtual unsigned int ComputeCRC32(unsigned int aiSrcHash, bool abTextures);
};

class BSShaderProperty : public NiRefObject {
public:
    char pad10[0x58 - sizeof(NiRefObject)];
    BSShaderMaterial* pMaterial;
};

class NiAlphaProperty : public NiRefObject {
public:
    enum AlphaFunction {
        ALPHA_ONE
    };
    enum TestFunction {
        TEST_ALWAYS
    };

    char pad10[0x28 - sizeof(NiRefObject)];
    unsigned short usFlags;
    unsigned char ucTestRef;

    bool GetAlphaBlending() const { return (usFlags & 0x1) != 0; }
    AlphaFunction GetSrcBlendMode() const { return static_cast<AlphaFunction>((usFlags >> 1) & 0xf); }
    AlphaFunction GetDestBlendMode() const { return static_cast<AlphaFunction>((usFlags >> 5) & 0xf); }
    bool GetAlphaTesting() const { return ((usFlags >> 9) & 0x1) != 0; }
    TestFunction GetTestMode() const { return static_cast<TestFunction>((usFlags >> 10) & 0x7); }
};

class BSTriShape : public NiRefObject {
public:
    char pad10[0x130 - sizeof(NiRefObject)];
    NiAlphaProperty* spAlphaProperty;
    BSShaderProperty* spShaderProperty;
};

class BSMeshCombiner {
public:
    static bool MaterialsCompatible(const BSTriShape* apShape0, const BSTriShape* apShape1);
};

// src: PC_PDB_2019 0x14283e650
bool BSMeshCombiner::MaterialsCompatible(const BSTriShape* apShape0, const BSTriShape* apShape1)
{
    if (apShape0->spShaderProperty->pMaterial->ComputeCRC32(0, true) !=
        apShape1->spShaderProperty->pMaterial->ComputeCRC32(0, true))
        return false;

    const NiAlphaProperty* pAlpha0 = apShape0->spAlphaProperty;
    const NiAlphaProperty* pAlpha1 = apShape1->spAlphaProperty;
    if (pAlpha0) {
        if (!pAlpha1) {
        incompat:
            return false;
        }
        if (pAlpha0->GetAlphaTesting() != pAlpha1->GetAlphaTesting())
            return false;
        if (pAlpha0->GetAlphaTesting() &&
            (pAlpha0->ucTestRef != pAlpha1->ucTestRef || pAlpha0->GetTestMode() != pAlpha1->GetTestMode()))
            return false;
        if (pAlpha0->GetAlphaBlending() != pAlpha1->GetAlphaBlending())
            return false;
        if (pAlpha0->GetAlphaBlending() &&
            (pAlpha0->GetSrcBlendMode() != pAlpha1->GetSrcBlendMode() ||
             pAlpha0->GetDestBlendMode() != pAlpha1->GetDestBlendMode()))
            return false;
    } else if (pAlpha1) {
        // Listing +0x00ed..+0x00f2 emits `test rdx, rdx; jne +0xe9; mov al, 1`, sharing the single
        // `xor al, al; jmp +0xf4` block at +0x00e9; plain `return false` here falls through `je +0xf6`
        // into a non-whole block (13 B <= 20 B tail-merge threshold) and duplicates `xor al, al; jmp`.
        goto incompat;
    }
    return true;
}
}   // namespace f4m_14283e650

// @f4 0x14283e770
// <lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c>::operator()   bsmeshcombiner.cpp:161
namespace f4m_14283e780 {
class BSLeafAnimNode;
class BSMeshLODTriShape;
class BSFadeNode;
class BSTriShape;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVisitControl_Continue = 0,
        BSVisitControl_Stop = 1,
        BSVisitControl_StopRecurse = 2
    };
}

class NiAVObject : public NiRefObject
{
public:
    virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual BSFadeNode* IsFadeNode();
    virtual void v07(); virtual void v08(); virtual void v09();
    virtual BSTriShape* IsTriShape();
};

class BSTriShape : public NiAVObject
{
public:
    BSFixedString kName;
    void* pControllers;
    void* pExtraData;
    uint64_t unk28;
    void* pParent;
    uint64_t unk38;
    NiTransform kLocal;
    NiTransform kWorld;
    NiTransform kPreviousWorld;
    NiPoint3 kWorldBoundCenter;
    float fWorldBoundRadius;
    uint64_t unk110;
    uint64_t unk118;
    NiPoint3 kModelBoundCenter;
    float fModelBoundRadius;
    void* pAlphaProperty;
    void* pShaderProperty;
    void* pSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    uint8_t bRegistered;
    uint16_t unk15A;
    uint32_t unk15C;
    uint32_t uiNumTriangles;
};

class BSFadeNode : public NiAVObject
{
public:
    virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual BSLeafAnimNode* IsLeafAnimNode();
};

class BSMeshCombiner
{
public:
    void AddTriShape(BSTriShape* apShape, bool abFlag, uint16_t ausFlags, uint32_t auiNumTris, uint32_t auiStartTri, BSLeafAnimNode* apAnimNode, uint32_t* apuiOut);
    void AddLODTriShape(BSMeshLODTriShape* apShape, bool abFlag, BSLeafAnimNode* apAnimNode);
};

struct BSMeshCombiner_LeafGeometryVisitor
{
    bool& rbFlag;
    BSLeafAnimNode*& rpAnimNode;
    BSMeshCombiner* const& rpCombiner;
    uint32_t& ruiCount;
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries(BSLeafAnimNode* apNode, const BSMeshCombiner_LeafGeometryVisitor& arVisitor);

struct lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c
{
    BSMeshCombiner* pCombiner;
    bool& rbFlag;
    uint32_t& ruiCount;

    BSVisit::BSVisitControl operator()(NiAVObject* ap3D) const;
};

// src: PC_PDB_2019 0x14283e780
BSVisit::BSVisitControl lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c::operator()(NiAVObject* ap3D) const
{
    BSVisit::BSVisitControl eRet = BSVisit::BSVisitControl_Continue;
    if (BSFadeNode* pFadeNode = ap3D->IsFadeNode())
    {
        if (BSLeafAnimNode* pAnimNode = pFadeNode->IsLeafAnimNode())
        {
            eRet = BSVisit::BSVisitControl_StopRecurse;
            BSMeshCombiner_LeafGeometryVisitor kVisitor = { rbFlag, pAnimNode, pCombiner, ruiCount };
            BSVisit_TraverseScenegraphGeometries(pAnimNode, kVisitor);
        }
    }
    else if (BSTriShape* pTriShape = ap3D->IsTriShape())
    {
        if (pTriShape->ucType == 5)
        {
            pCombiner->AddLODTriShape(reinterpret_cast<BSMeshLODTriShape*>(pTriShape), rbFlag, 0);
        }
        else
        {
            pCombiner->AddTriShape(pTriShape, rbFlag, 0, pTriShape->uiNumTriangles, 0, 0, 0);
        }
        ++ruiCount;
    }
    return eRet;
}
}   // namespace f4m_14283e780

// @f4 0x14283e880
// <lambda_3b1d195604c71c195074d842c0cfd030>::operator()   bsmeshcombiner.cpp:172
namespace f4m_14283e890 {
struct Handler;
struct Target {
    char pad[0x158];
    uint8_t kind;
    char pad2[7];
    uint32_t amount;
};

struct Source {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void Vfunc8();
    virtual void Vfunc9();
    virtual Target* GetTarget();
};

void BSMeshCombiner_AddLODTriShape(Handler* handler, Target* target, uint8_t mode, void* arg);
void BSMeshCombiner_AddTriShape(Handler* handler, Target* target, uint8_t mode, void* arg, uint32_t amount, uint32_t zero, void* extra, void* none);

struct Captures {
    uint8_t* mode;
    void** arg;
    Handler** handler;
    int* counter;
};

int lambda_3b1d1956_op_call(Captures* c, Source* source) {
    Target* target = source->GetTarget();
    if (target) {
        if (target->kind == 5)
            BSMeshCombiner_AddLODTriShape(*c->handler, target, *c->mode, *c->arg);
        else
            BSMeshCombiner_AddTriShape(*c->handler, target, *c->mode, 0, target->amount, 0, *c->arg, 0);
        ++*c->counter;
    }
    return 0;
}
}   // namespace f4m_14283e890

// @f4 0x14283e930
// <lambda_a07f230ebf57d5f27bd674ca16ed3a43>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14283e940 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a07f230e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14283e940

// @f4 0x14283e9b0
// <lambda_66e64f9f3ae067cb50442e28f31171e1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14283e9c0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_66e64f9f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14283e9c0

// @f4 0x14283ea40
// <lambda_8b4ae03970f72a6a38080ce2d066df0a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14283ea50 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8b4ae039_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14283ea50

// @f4 0x14283ea60
// <lambda_8b4ae03970f72a6a38080ce2d066df0a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14283ea70 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8b4ae039(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14283ea70

// @f4 0x14283eab0
// <lambda_28b91b8e3d233b0d992bf2bc2573b10e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14283eac0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_28b91b8e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14283eac0

// @f4 0x14283ead0
// <lambda_28b91b8e3d233b0d992bf2bc2573b10e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14283eae0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force_2(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_28b91b8e(void* item)
{
    BSResource_EntryDB_Force_2(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14283eae0

// @f4 0x14283eb00
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrap   bstbtree.h:359
namespace f4m_14283eb10 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_14283eb10

// @f4 0x14283eb60
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::   bstbtree.h:359
namespace f4m_14283eb70 {
extern void BSTBTreePolicy_ClearNode_2(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_2(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_2(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_14283eb70

// @f4 0x14283ebc0
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<   bstbtree.h:1145
namespace f4m_14283ebd0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_14283ebd0

// @f4 0x14283eca0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::NoOp   bstbtree.h:1145
namespace f4m_14283ecb0 {
struct Node_14283ecb0 {
    uint8_t unk00[0x40];
    union {
        Node_14283ecb0* children[5];
        Node_14283ecb0* next;
    };
    uint32_t count;
};

struct Tree_14283ecb0;
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_14283ecb0* self, void* node);

struct Tree_14283ecb0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_14283ecb0* root;
    Node_14283ecb0* freeList;

    void BSTBTreePolicy_ClearNode_2(Node_14283ecb0*& nodeRef, void* scratch, bool releaseMem);
};

void Tree_14283ecb0::BSTBTreePolicy_ClearNode_2(Node_14283ecb0*& nodeRef, void* scratch, bool releaseMem) {
    Node_14283ecb0* node = nodeRef;
    if (node != nullptr) {
        uint32_t n = node->count;
        if (n != 0) {
            Node_14283ecb0** p = node->children;
            do {
                BSTBTreePolicy_ClearNode_2(*p, scratch, releaseMem);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_2(*p, scratch, releaseMem);
        }
        if (releaseMem) {
            BSTObjectArenaScrapAlloc_Deallocate(this, node);
            cap -= 4;
            nodeRef = nullptr;
            return;
        }
        node->next = freeList;
        node->count = 0;
        freeList = node;
        nodeRef = nullptr;
        return;
    }
    nodeRef = nullptr;
}
}   // namespace f4m_14283ecb0

// @f4 0x14283edd0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<unsigned short>   bstbtree.h:461
namespace f4m_14283ede0 {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
struct MeshOffsetsEntry {
    const void *key;
    unsigned short value;
    MeshOffsetsEntry() : key(0), value(0) {}
    MeshOffsetsEntry& operator=(const MeshOffsetsEntry& rhs) {
        key = rhs.key;
        value = rhs.value;
        return *this;
    }
};

extern bool BSTBTreePolicy_InsertEntry(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, const void *const &arKey, unsigned short const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<const void *, unsigned short, MeshOffsetsEntry,
                       BSTObjectArenaScrapAlloc, 128, false> MeshOffsetsTree;
template <>
class BSTBTreePolicy<const void *, unsigned short, MeshOffsetsEntry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef MeshOffsetsEntry Entry;
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const void *const &arKey, const unsigned short &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14283ede0
bool MeshOffsetsTree::InsertEntry(Node *&arpNode, const void *const &arKey, const unsigned short &arValue,
                          unsigned short &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<unsigned short> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 4;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_14283ede0

// @f4 0x14283eec0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::Pr   bstbtree.h:531
namespace f4m_14283eed0 {
typedef unsigned __int64 Key;
typedef unsigned short Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() : key(0), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[4];
  TreePage *children[5];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  Value *previous;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      *result.previous = page->records[last].value;
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 4) {
    BSTBTreePolicy_ShiftRight(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode(tree);
    if (last < 2) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 1);
      unsigned move = 1 - last;
      if (move) {
        size_t bytes = move * sizeof(TreeEntry);
        memmove_s(page->records + last + 1, bytes, page->records + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                  bytes);
      }
      putEntry(page, last, next);
      memcpy_s(right->records, 2 * sizeof(TreeEntry), page->records + 2,
               2 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 2 * sizeof(TreePage *), page->children + 3,
               2 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 2;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 2);
        BSTBTreePolicy_MoveToNode(right, 0, page, 3, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 2)
        BSTBTreePolicy_MoveToNode(right, index, page, 2 + index, 2 - index);
    }
    page->count = 2;
    right->count = 2;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_14283eed0

// @f4 0x14283f220
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSe   bstbtree.h:531
namespace f4m_14283f230 {
class BSTriShape;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSTriShape const *, BSTriShape const *,
                       BSTScrapSet<BSTriShape const *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BSTriShapeScrapTree;

template <>
class BSTBTreePolicy<BSTriShape const *, BSTriShape const *,
                     BSTScrapSet<BSTriShape const *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSTriShape const *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_2(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_2(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode_2();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BSTriShape const * scrap set.
template <>
bool BSTriShapeScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_2(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode_2();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_2(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_2(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_14283f230

// @f4 0x14283f500
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSe   bstbtree.h:461
namespace f4m_14283f510 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node14283f510 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node14283f510* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls14283f510 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node14283f510* f18;   // +0x18
};

struct A14283f510 {
    void* f0;
    void* f8;
};

struct S14283f510 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_2(Cls14283f510*, Node14283f510*, int*, A14283f510*, void*, void*, S14283f510*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls14283f510*, int);

bool BSTBTreePolicy_InsertEntry_3(Cls14283f510* self, Node14283f510** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node14283f510* cur = *pp;
    A14283f510 a;
    a.f8 = 0;
    int status = 0;
    S14283f510 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_2(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node14283f510* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node14283f510*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_14283f510

// @f4 0x14283f5e0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<unsigned short>   bstbtree.h:507
namespace f4m_14283f5f0 {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_4(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_14283f5f0 {
    char pad_a[0x40];
    PoolNode_14283f5f0 *next;
    char pad_b[0x20];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_14283f5f0 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_14283f5f0 *slot;
    PoolNode_14283f5f0 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_14283f5f0(SlotPool_14283f5f0 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_14283f5f0 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_14283f5f0 *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0x4;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_4(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_14283f5f0

// @f4 0x14283f680
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTS   bstbtree.h:507
namespace f4m_14283f690 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_3(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_3(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_14283f690

// @f4 0x14283f720
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:962
namespace f4m_14283f730 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14283f730

// @f4 0x14283f7e0
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:962
namespace f4m_14283f7f0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14283f7f0

// @f4 0x14283f8a0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<unsigned short>   bstbtree.h:280
namespace f4m_14283f8b0 {
void BSTBTreePolicy_InsertEntryAtRoot_2(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_2(first, second, third, fourth, 1);
}
}   // namespace f4m_14283f8b0

// @f4 0x14283f8c0
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<BSTriShape const *,BSTriShape const *,   bstbtree.h:280
namespace f4m_14283f8d0 {
void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_2(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot(first, second, third, fourth, 1);
}
}   // namespace f4m_14283f8d0

// @f4 0x14283f8e0
// BSVisit::TraverseScenegraphAVObjects<<lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c> >   bsnodevisitation.h:431
namespace f4m_14283f8f0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_54fc6ccb_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_54fc6ccb_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14283f8f0

// @f4 0x14283f9b0
// BSVisit::TraverseScenegraphGeometries<<lambda_3b1d195604c71c195074d842c0cfd030> >   bsnodevisitation.h:165
namespace f4m_14283f9c0 {
struct Node_14283f9c0;
struct Leaf_14283f9c0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14283f9c0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14283f9c0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14283f9c0* AsLeaf();
};

struct Node_14283f9c0 {
    uint8_t unk00[0x128];
    Object_14283f9c0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_3b1d1956_op_call(void* visitor, Leaf_14283f9c0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_14283f9c0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14283f9c0* leaf = object->AsLeaf()) {
            result = lambda_3b1d1956_op_call(visitor, leaf);
        } else if (Node_14283f9c0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14283f9c0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14283f9c0

// @f4 0x14283fa80
// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>::BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14283fa90 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14283fa90

// @f4 0x14283faa0
// BSTArray<BSMeshCombiner::ShapeEntry,BSTArrayHeapAllocator>::BSTArray<BSMeshCombiner::ShapeEntry,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14283fab0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14283fab0

// @f4 0x14283fb00
// BSTBTree<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::E   bstbtree.h:1212
namespace f4m_14283fb10 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14283fb10

// @f4 0x14283fb50
// BSTBTree<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:1212
namespace f4m_14283fb60 {
// Base initializer: stores the resolved base pointer at offset 0 of the object.
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);

// Allocates a block of the given byte size through the object's base allocator.
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, unsigned int size);

// Layout of the object this routine constructs.
struct Self {
    void* field00;
    int field08;
    int field0C;
    void* field10;
    void* field18;
};

// Stand-in layout of the allocated block, with named fields at the two offsets
// this routine initializes.
struct AllocBlock {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* field40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    int field68;
};

Self* BSTBTree_ctor_2(Self* self) {
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->field0C = 4;
    self->field08 = 0;
    self->field10 = nullptr;
    self->field18 = nullptr;
    AllocBlock* block = (AllocBlock*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    block->field68 = 0;
    block->field40 = nullptr;
    self->field10 = block;
    return self;
}
}   // namespace f4m_14283fb60

// @f4 0x14283fba0
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape   bstbtree.h:212
namespace f4m_14283fbb0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14283fbb0

// @f4 0x14283fbf0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:212
namespace f4m_14283fc00 {
struct Node_14283fc00 {
    char pad0[0x40];
    void* f40;
    char pad1[0x20];
    int f68;
};

struct Table_14283fc00 {
    void BSTObjectArenaScrapAllocBase_ctor() throw();
    Node_14283fc00* BSTObjectArenaScrapAlloc_Allocate(uint32_t size) throw();
    char pad[8];
    int f8;
    int fc;
    Node_14283fc00* f10;
    void* f18;
};

Table_14283fc00* BSTBTreePolicy_ctor_2(Table_14283fc00* self) {
    self->BSTObjectArenaScrapAllocBase_ctor();
    self->fc = 4;
    self->f8 = 0;
    self->f10 = 0;
    self->f18 = 0;
    Node_14283fc00* n = self->BSTObjectArenaScrapAlloc_Allocate(0x80);
    n->f68 = 0;
    n->f40 = 0;
    self->f10 = n;
    return self;
}
}   // namespace f4m_14283fc00

// @f4 0x14283fd00
// BSTHashMapBase<BSTHashMapTraits<BSTriShape const *,BSTriShape const *,BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::B   bsthashmap.h:151
namespace f4m_14283fd10 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14283fd10

// @f4 0x14283fd50
// BSTHashMapBase<BSTHashMapTraits<void const *,unsigned short,BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits<void const    bsthashmap.h:151
namespace f4m_14283fd60 {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor_2(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14283fd60

// @f4 0x14283fea0
// BSTScrapSet<BSTriShape const *>::BSTScrapSet<BSTriShape const *>   bstscrapset.h:48
namespace f4m_14283feb0 {
struct PoolBlockHeader
{
    char pad00[0x30];
    void* next;
    char pad38[0x30];
    int used;
};

struct BlockPool
{
    void* vtable;
    int count;
    int kind;
    PoolBlockHeader* head;
    void* tail;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockPool* pool);
PoolBlockHeader* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, int size);

// src: reasoned name (initializes pool fields then allocates the first block)
BlockPool* InitBlockPoolWithFirstBlock(BlockPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->kind = 6;
    pool->count = 0;
    pool->head = 0;
    pool->tail = 0;
    PoolBlockHeader* block = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    block->used = 0;
    block->next = 0;
    pool->head = block;
    return pool;
}
}   // namespace f4m_14283feb0

// @f4 0x14283ff10
// BSMeshCombinerUtility::AutoBuffer::AutoBuffer   bsmeshcombinerutility.h:132
namespace f4m_14283ff20 {
void* BSMeshCombinerUtility_TryScrapAlloc(uint32_t id);

// Stores the object BSMeshCombinerUtility_TryScrapAlloc finds for the id.
void** BSMeshCombinerUtility_AutoBuffer_ctor(void** result, uint32_t id)
{
    *result = BSMeshCombinerUtility_TryScrapAlloc(id);
    return result;
}
}   // namespace f4m_14283ff20

// @f4 0x14283ff30
// BSPackedCombinedGeomDataExtra::BSPackedCombinedGeomDataExtra   bspackedcombinedgeomdataextra.h:70
namespace f4m_14283ff40 {
// src: PC_PDB_2019 0x14283ff40
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern unsigned int DAT_1438c92c0;
extern unsigned int DAT_1438c92c4;

class NiExtraData
{
public:
    NiExtraData(const BSFixedString& kName);
    virtual void unused();
    char pad08[0x10];
};

struct ScatterTable_14283ff40
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable_14283ff40(void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}
};

struct Array_14283ff40
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array_14283ff40()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&uiSize);
    }
};

struct PtrPair
{
    void* p90;
    void* p98;
    PtrPair() : p90(nullptr), p98(nullptr) {}
};

struct FlagByte
{
    bool b;
    FlagByte() : b(true) {}
};

class BSPackedCombinedGeomDataExtra : public NiExtraData
{
public:
    BSPackedCombinedGeomDataExtra();
    ScatterTable_14283ff40 kTableA;
    ScatterTable_14283ff40 kTableB;
    Array_14283ff40 kArray;
    PtrPair kPtrPair;
    void* pFieldA0;
    FlagByte kFlag;
};

BSPackedCombinedGeomDataExtra::BSPackedCombinedGeomDataExtra()
    : NiExtraData(BSPackedCombinedGeomDataExtra_TagS), kTableA(&DAT_1438c92c0), kTableB(&DAT_1438c92c4)
{
    pFieldA0 = nullptr;
}
}   // namespace f4m_14283ff40

// @f4 0x14283ffd0
// BSMeshCombiner::DescEntry::DescEntry   bsmeshcombiner.h:70
namespace f4m_14283ffe0 {
// src: PC_PDB_2019 0x14283ffe0
void BSTArrayBase_ctor(void* self);
void BSTArrayHeapAllocator_ctor(void* self);
struct Alloc { uint64_t x; };
struct ArrayBase { uint64_t x; };
struct Elem { Alloc alloc; uint64_t pad; ArrayBase base; };
struct DescEntry {
    uint64_t uldesc;
    Elem shapes[3];
    uint32_t uiNumVerts;
    float fExtra[2];
    bool bHasExtra;
    DescEntry();
};
DescEntry::DescEntry()
{
    uldesc = 0;
    Elem* p = shapes;
    for (int i = 2; i >= 0; --i) {
        BSTArrayHeapAllocator_ctor(&p->alloc);
        BSTArrayBase_ctor(&p->base);
        ++p;
    }
    uiNumVerts = 0;
    bHasExtra = false;
    fExtra[0] = 0;
    fExtra[1] = 0;
}
}   // namespace f4m_14283ffe0

// @f4 0x142840100
// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>::~BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142840110 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_142840110

// @f4 0x1428401a0
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShap   bstbtree.h:237
namespace f4m_1428401b0 {
struct Node_1428401b0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1428401b0* next;
    };
    uint32_t count;
};

struct Tree_1428401b0;
extern "C" void BSTBTreePolicy_ClearNode(Tree_1428401b0* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1428401b0* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_1428401b0* self);

struct Tree_1428401b0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1428401b0* root;
    Node_1428401b0* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_1428401b0::BSTBTreePolicy_dtor() {
    Node_1428401b0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1428401b0* cur = freeList; cur != nullptr; ) {
        Node_1428401b0* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1428401b0

// @f4 0x142840260
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:237
namespace f4m_142840270 {
struct Node_142840270 {
    uint8_t unk00[0x40];
    union {
        void* children[5];
        Node_142840270* next;
    };
    uint32_t count;
};

struct Tree_142840270;
extern "C" void BSTBTreePolicy_ClearNode_2(Tree_142840270* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_142840270* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_142840270* self);

struct Tree_142840270 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_142840270* root;
    Node_142840270* freeList;

    void BSTBTreePolicy_dtor_2();
};

void Tree_142840270::BSTBTreePolicy_dtor_2() {
    Node_142840270* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_2(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_2(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 4;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_142840270* cur = freeList; cur != nullptr; ) {
        Node_142840270* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_142840270

// @f4 0x1428403c0
// BSTScatterTableBase<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTable   bstscattertable.h:1024
namespace f4m_1428403d0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1428403d0

// @f4 0x142840480
// BSTScatterTableBase<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1024
namespace f4m_142840490 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_142840490

// @f4 0x142840770
// BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_142840780 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142840780

// @f4 0x1428407c0
// BSTScatterTableEntry<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1428407d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428407d0

// @f4 0x142840810
// BSPackedCombinedGeomDataExtra::`scalar deleting destructor'
namespace f4m_142840820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPackedCombinedGeomDataExtra_dtor(void*, int);

void* BSPackedCombinedGeomDataExtra_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPackedCombinedGeomDataExtra_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142840820

// @f4 0x142840870
// BSTScrapSet<BSTriShape const *>::Entry::`scalar deleting destructor'
namespace f4m_142840880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142840880

// @f4 0x1428408c0
// MeshOffsetsEntry::`scalar deleting destructor'
namespace f4m_1428408d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MeshOffsetsEntry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428408d0

// @f4 0x142840910
// BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_142840920 {
// Constructors of the two parts of a BSTArray sub-object (not declared in the shared header yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Virtual tables of the array's allocator functor and of its base interface.
extern const void* const DAT_142c4a948[];
extern const void* const DAT_142c496c8[];

// One BSTArray<ShapeEntry, BSTArrayHeapAllocator> of the descriptor entry.
struct DescShapeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    __forceinline void Init() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// BSMeshCombiner::DescEntry  src: PDB 1.10.155
struct DescEntry {
    unsigned __int64 uldesc;
    DescShapeArray shapes[3];
    unsigned int uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;

    __forceinline void Init() {
        uldesc = 0;
        DescShapeArray* pShape = shapes;
        for (int n = 2; n >= 0; --n, ++pShape)
            pShape->Init();
        uiNumVerts = 0;
        bHasExtraLeafAnimData = false;
        fExtraLeafAnimData[0] = 0.0f;
        fExtraLeafAnimData[1] = 0.0f;
    }
};

// The array that owns the descriptor entries: its heap block, its slot count, its element count.
struct DescEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Allocator functor handed to AddUninitialized; the last store drops it back to the base interface.
struct DescAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;

    DescAllocatorFunctor(BSTArrayHeapAllocator* a) : vtable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
unsigned int BSTArray_Add(DescEntryArray* array)
{
    DescAllocatorFunctor functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                      array->allocator.capacity, sizeof(DescEntry));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFFu) {
        DescEntry* entry = static_cast<DescEntry*>(array->allocator.data) + index;
        if (entry)
            entry->Init();
    }
    return index;
}
}   // namespace f4m_142840920

// @f4 0x1428409f0
// BSTArray<BSMeshCombiner::ShapeEntry,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_142840a00 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_2(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned short)apArg1->u8;
	v2->uc = apArg1->uc;
	}
	}
	return v1;
}
}   // namespace f4m_142840a00

// @f4 0x142840a80
// BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142840a90 {
struct BSMeshCombiner_DescEntry;  // BSMeshCombiner::DescEntry

// BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>
struct BSMeshCombiner_DescEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMeshCombiner_DescEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSMeshCombiner::DescEntry) */);
}
}   // namespace f4m_142840a90

// @f4 0x142840ac0
// BSTArray<BSMeshCombiner::ShapeEntry,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142840ad0 {
struct BSMeshCombiner_ShapeEntry;  // BSMeshCombiner::ShapeEntry

// BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>
struct BSMeshCombiner_ShapeEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMeshCombiner_ShapeEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSMeshCombiner::ShapeEntry) */);
}
}   // namespace f4m_142840ad0

// @f4 0x142840b00
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_142840b10 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_142840b10

// @f4 0x142840b50
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_142840b60 {
struct Source_142840b60 {
    char items[4][0x10];  // 00
    void* extras[5];      // 40
};
struct Object_142840b60 {
    char item[0x10];  // 00
    void* extra;      // 10
};

// Copies item index of the source and the extra after it.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Object_142840b60* object, const Source_142840b60* source, uint32_t index)
{
    memcpy_s(object->item, 0x10, source->items[index], 0x10);
    object->extra = source->extras[index + 1];
}
}   // namespace f4m_142840b60

// @f4 0x142840ba0
// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142840bb0 {
struct BSPackedCombinedGeomDataExtra_ShapeData;  // BSPackedCombinedGeomDataExtra::ShapeData

// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>
struct BSPackedCombinedGeomDataExtra_ShapeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPackedCombinedGeomDataExtra_ShapeDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142840bb0

// @f4 0x142840bd0
// BSTHashMapBase<BSTHashMapTraits<BSTriShape const *,BSTriShape const *,BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::C   bsthashmap.h:283
namespace f4m_142840be0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTHashMapBase_Clear(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142840be0

// @f4 0x142840c30
// BSTScrapSet<BSTriShape const *>::Clear   bstscrapset.h:74
namespace f4m_142840c40 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTScrapSet_Clear(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142840c40

// @f4 0x142840c90
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_142840ca0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142840ca0

// @f4 0x142840cf0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_142840d00 {
extern void BSTBTreePolicy_ClearNode_2(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_2(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_2(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142840d00

// @f4 0x142840de0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_142840df0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142840df0

// @f4 0x142840e20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_142840e30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142840e30

// @f4 0x142840e60
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_142840e70 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_142840e70

// @f4 0x142840ea0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_142840eb0 {
struct Item_142840eb0 {
    char pad00[0x40];
    Item_142840eb0* next;  // 40
    char pad48[0x20];
    uint32_t state;        // 68
};
struct Pool_142840eb0 {
    char pad00[0xc];
    int32_t used;              // 0C
    char pad10[8];
    Item_142840eb0* free;      // 18
};
void BSTObjectArenaScrapAlloc_Deallocate(Pool_142840eb0* pool, Item_142840eb0* item);

// Returns the item: released through BSTObjectArenaScrapAlloc_Deallocate when discarding, else pushed on the free list.
void BSTBTreePolicy_DeleteNode_2(Pool_142840eb0* pool, Item_142840eb0* item, bool discard)
{
    if (discard) {
        BSTObjectArenaScrapAlloc_Deallocate(pool, item);
        pool->used -= 4;
        return;
    }
    Item_142840eb0* head = pool->free;
    item->state = 0;
    item->next = head;
    pool->free = item;
}
}   // namespace f4m_142840eb0

// @f4 0x142840f10
// BSPackedCombinedGeomDataExtra::GetRTTI   bspackedcombinedgeomdataextra.h:40
namespace f4m_142840f20 {
class NiRTTI;
class BSPackedCombinedGeomDataExtra;
extern const NiRTTI BSPackedCombinedGeomDataExtra_ms_RTTI;

// src: RTTI identifies the receiver of BSPackedCombinedGeomDataExtra_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPackedCombinedGeomDataExtra_GetRTTI(const BSPackedCombinedGeomDataExtra*)
{
    return &BSPackedCombinedGeomDataExtra_ms_RTTI;
}
}   // namespace f4m_142840f20

// @f4 0x142840f20
// BSPackedCombinedGeomDataExtra::KeepForExport   bspackedcombinedgeomdataextra.h:86
namespace f4m_142840f30 {
class BSPackedCombinedGeomDataExtra;

bool BSPackedCombinedGeomDataExtra_KeepForExport(const BSPackedCombinedGeomDataExtra*)
{
    return true;
}
}   // namespace f4m_142840f30

// @f4 0x142840f30
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_142840f40 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_2(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_142840f40

// @f4 0x142840fb0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_142840fc0 {
// BSTBTreePolicy_MoveToNode: copies a run of entries from another set into this one: the 16-byte parts (from +0) and the 8-byte
// parts (from +0x48) of the given count, starting at the given positions on each side. The set and its parts are
// private stand-ins in own words (four entries per part array, as the offsets give).

struct WidePart
{
    uint8_t unknown000[0x10];
};

struct NarrowPart
{
    uint8_t unknown000[0x8];
};

struct EntrySet
{
    void BSTBTreePolicy_MoveToNode(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count);

    WidePart wide[4];
    uint8_t unknown040[0x8];
    NarrowPart narrow[4];
};

void EntrySet::BSTBTreePolicy_MoveToNode(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        memcpy_s(&wide[index], count * sizeof(WidePart), &source.wide[sourceIndex], count * sizeof(WidePart));
        memcpy_s(&narrow[index], count * sizeof(NarrowPart), &source.narrow[sourceIndex], count * sizeof(NarrowPart));
    }
}
}   // namespace f4m_142840fc0

// @f4 0x142841050
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_142841060 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_2(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_142841060

// @f4 0x1428410a0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1428410b0 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x40);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 4;
    }
    *reinterpret_cast<void**>(node + 0x40) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1428410b0

// @f4 0x1428410f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTab   bstscattertable.h:148
namespace f4m_142841100 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_142841100

// @f4 0x142841100
// BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:148
namespace f4m_142841110 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_142841110

// @f4 0x142841110
// BSLeafAnimNode::QFrequency   bsleafanimnode.h:56
namespace f4m_142841120 {
float BSLeafAnimNode_QFrequency(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1c8);
}
}   // namespace f4m_142841120

// @f4 0x142841120
// BSTScatterTableDefaultKVStorage<BSStaticTriShapeDB::CpuBuffer *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_142841130 {
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_142841130

// @f4 0x142841130
// BSTScatterTableDefaultKVStorage<BSGraphics::TriShape *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_142841140 {
// BSTScatterTableDefaultKVStorage_QKey_2: hands its argument back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self)
{
    return self;
}
}   // namespace f4m_142841140

// @f4 0x142841140
// BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_142841150 {
void* BSTScatterTableEntry_QKey(void* self) {
    return self;
}
}   // namespace f4m_142841150

// @f4 0x142841150
// BSTScatterTableEntry<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_142841160 {
void* BSTScatterTableEntry_QKey_2(void* self) {
    return self;
}
}   // namespace f4m_142841160

// @f4 0x142841160
// BSTScrapSet<BSTriShape const *>::Entry::QKey   bstscrapset.h:41
namespace f4m_142841170 {
void* BSTScrapSet_Entry_QKey(void* self) {
    return self;
}
}   // namespace f4m_142841170

// @f4 0x142841170
// MeshOffsetsEntry::QKey   bsmeshcombinerutility.h:37
namespace f4m_142841180 {
struct UnkObject {
    void* unk00;
};

void* MeshOffsetsEntry_QKey(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142841180

// @f4 0x142841180
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::QLeftEntryNode   bstbtree.h:180
namespace f4m_142841190 {
struct Object_142841190
{
    void* BSTBTreePolicy_Node_QLeftEntryNode(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_142841190::BSTBTreePolicy_Node_QLeftEntryNode(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_142841190

// @f4 0x142841190
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::Node::QLeftEntryNode   bstbtree.h:180
namespace f4m_1428411a0 {
struct Object_1428411a0
{
    void* BSTBTreePolicy_Node_QLeftEntryNode_2(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object_1428411a0::BSTBTreePolicy_Node_QLeftEntryNode_2(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_1428411a0

// @f4 0x1428411a0
// BSMeshLODTriShape::QNumPrimitivesAtLevel   bsmeshlodtrishape.h:96
namespace f4m_1428411b0 {
struct Object_1428411b0 {
    char pad00[0x170];
    uint32_t values[1];  // 170
};

// Returns entry index of the array at +0x170.
uint32_t BSMeshLODTriShape_QNumPrimitivesAtLevel(Object_1428411b0* object, uint32_t index)
{
    return object->values[index];
}
}   // namespace f4m_1428411b0

// @f4 0x1428411b0
// BSMeshCombinerUtility::AutoBuffer::QPtr   bsmeshcombinerutility.h:143
namespace f4m_1428411c0 {
struct UnkObject {
    void* unk00;
};

void* BSMeshCombinerUtility_AutoBuffer_QPtr(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428411c0

// @f4 0x1428411c0
// BSLeafAnimNode::QReferenceAmplitude   bsleafanimnode.h:44
namespace f4m_1428411d0 {
float BSLeafAnimNode_QReferenceAmplitude(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1c4);
}
}   // namespace f4m_1428411d0

// @f4 0x1428411d0
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::QRightEntryNode   bstbtree.h:184
namespace f4m_1428411e0 {
struct Object_1428411e0
{
    void* BSTBTreePolicy_Node_QRightEntryNode(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_1428411e0::BSTBTreePolicy_Node_QRightEntryNode(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1428411e0

// @f4 0x1428411e0
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::Node::QRightEntryNode   bstbtree.h:184
namespace f4m_1428411f0 {
struct Object_1428411f0
{
    void* BSTBTreePolicy_Node_QRightEntryNode_2(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object_1428411f0::BSTBTreePolicy_Node_QRightEntryNode_2(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1428411f0

// @f4 0x1428411f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTab   bstscattertable.h:163
namespace f4m_142841200 {
extern char DAT_1438c92c0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1438c92c0;
}
}   // namespace f4m_142841200

// @f4 0x142841200
// BSTScatterTableKernel<BSTScatterTableTraits<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGraphics::TriShape *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:163
namespace f4m_142841210 {
extern char DAT_1438c92c4;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_1438c92c4;
}
}   // namespace f4m_142841210

// @f4 0x142841210
// BSTScatterTableDefaultKVStorage<BSStaticTriShapeDB::CpuBuffer *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_142841220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142841220

// @f4 0x142841220
// BSTScatterTableDefaultKVStorage<BSGraphics::TriShape *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_142841230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142841230

// @f4 0x142841230
// BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142841240 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142841240

// @f4 0x142841240
// BSTScatterTableEntry<BSGraphics::TriShape *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142841250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142841250

// @f4 0x142841250
// BSTScrapSet<BSTriShape const *>::Entry::QValue   bstscrapset.h:43
namespace f4m_142841260 {
void* BSTScrapSet_Entry_QValue(void* self) {
    return self;
}
}   // namespace f4m_142841260

// @f4 0x142841260
// MeshOffsetsEntry::QValue   bsmeshcombinerutility.h:39
namespace f4m_142841270 {
// Stand-in for the object whose 16-bit field at +0x08 is read.
struct WordTarget08 {
    uint32_t unk00;  // +0x00
    uint32_t unk04;  // +0x04
    uint16_t word08; // +0x08
};

uint16_t MeshOffsetsEntry_QValue(WordTarget08* self)
{
    return self->word08;
}
}   // namespace f4m_142841270

// @f4 0x142841270
// BSTScrapSet<BSTriShape const *>::Entry::Set   bstscrapset.h:35
namespace f4m_142841280 {
void BSTScrapSet_Entry_Set(unsigned __int64* destination, const unsigned __int64* source)
{
    *destination = *source;
}
}   // namespace f4m_142841280

// @f4 0x142841280
// MeshOffsetsEntry::Set   bsmeshcombinerutility.h:31
namespace f4m_142841290 {
// A pointer at +0x0 and a 16-bit value at +0x8.
struct PointerAndShort_142841290
{
	void* m_pointer;        // 00
	unsigned short m_value;  // 08

	void MeshOffsetsEntry_Set(void* a_pointer, unsigned short a_value);
};

// Sets both.
void PointerAndShort_142841290::MeshOffsetsEntry_Set(void* a_pointer, unsigned short a_value)
{
	m_pointer = a_pointer;
	m_value = a_value;
}
}   // namespace f4m_142841290

// @f4 0x142841290
// BSTHashMapBase<BSTHashMapTraits<BSTriShape const *,BSTriShape const *,BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::S   bsthashmap.h:196
namespace f4m_1428412a0 {
void BSTBTreePolicy_SetAtIfNotPresentImpl_3();

void BSTHashMapBase_SetAtIfNotPresent(void)
{
    BSTBTreePolicy_SetAtIfNotPresentImpl_3();
    return;
}
}   // namespace f4m_1428412a0

// @f4 0x1428412a0
// BSTHashMapBase<BSTHashMapTraits<void const *,unsigned short,BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0> > >::SetAtIfNotPresent   bsthashmap.h:202
namespace f4m_1428412b0 {
void BSTBTreePolicy_InsertEntryAtRoot_2(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTHashMapBase_SetAtIfNotPresent_2(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_2(first, second, third, fourth, 1);
}
}   // namespace f4m_1428412b0

// @f4 0x1428412c0
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_1428412d0 {
struct TreeNode_1428412d0 {
    uint64_t keys[6];
    TreeNode_1428412d0* children[7];
    uint32_t keyCount;
};

struct TreeSplit_1428412d0 {
    uint64_t key;
    TreeNode_1428412d0* right;
    TreeSplit_1428412d0() : right(0) {}
};

struct TreePosition_1428412d0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1428412d0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1428412d0;
void* BSTObjectArenaScrapAlloc_Allocate(Tree_1428412d0* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_2(Tree_1428412d0* tree, TreeNode_1428412d0* node, uint32_t& splitNeeded,
                   TreeSplit_1428412d0& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_1428412d0& position, bool replace);

struct Tree_1428412d0 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_1428412d0* root;
    TreeNode_1428412d0* freeList;

    TreeNode_1428412d0* AllocNode() {
        TreeNode_1428412d0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1428412d0*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_3(Tree_1428412d0* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1428412d0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1428412d0* oldRoot = tree->root;
    TreeSplit_1428412d0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1428412d0 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_2(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_1428412d0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1428412d0

// @f4 0x1428414c0
// BSTBTreePolicy<BSTriShape const *,BSTriShape const *,BSTScrapSet<BSTriShape const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1428414d0 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_2(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1428414d0

// @f4 0x142841530
// BSTBTreePolicy<void const *,unsigned short,MeshOffsetsEntry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_142841540 {
// One stored entry of the node: a 64-bit key and a small payload.  src: reasoned name
struct NodeEntry
{
    uint64_t m_uKey;    // 0x00
    uint32_t m_uValue;  // 0x08
    uint32_t m_uPad;    // 0x0C
};

// A four-entry node of the tree: the entries, the child pointers and the live
// entry count.  src: reasoned name
struct TreeNode
{
    NodeEntry m_kEntries[4];  // 0x00
    void* m_apChildren[5];    // 0x40
    uint32_t m_uCount;        // 0x68
};

// Opens one slot at pos: the entries from pos on and the child pointers from
// pos+1 on move one place to the right.  src: reasoned name
void BSTBTreePolicy_ShiftRight(TreeNode* self, uint32_t pos, uint32_t count)
{
    uint32_t n = count - pos;
    if (n == 0)
        return;

    memmove_s(&self->m_kEntries[pos] + 1, n * sizeof(NodeEntry),
              &self->m_kEntries[pos], n * sizeof(NodeEntry));

    void** child = self->m_apChildren + pos + 1;
    void** dest = self->m_apChildren + pos + 2;
    memmove_s(dest, n * sizeof(void*), child, n * sizeof(void*));
}
}   // namespace f4m_142841540

// @f4 0x142b4be60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142b4be70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4be70

// @f4 0x142b4be70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4be80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142b4be80

// @f4 0x142b4be80
// `anonymous namespace'::`dynamic initializer for 'MarkerName''   bsmeshcombiner.cpp:49
namespace f4m_142b4be90 {
class BSFixedString;

extern BSFixedString DAT_146723160;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_MarkerName();
extern int atexit_f(void (*cleanup)());

void init_MarkerName()
{
    BSFixedString_ctor(&DAT_146723160, "EditorMarker");
    atexit_f(destroy_MarkerName);
}
}   // namespace f4m_142b4be90

// @f4 0x142c094b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142c094c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c094c0

// @f4 0x142c094c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c094d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c094d0

// @f4 0x142c094d0
// `anonymous namespace'::`dynamic atexit destructor for 'MarkerName''
namespace f4m_142c094e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146723160;
void BSFixedString_dtor(void *object);

void destroy_MarkerName() { BSFixedString_dtor(&DAT_146723160); }
}   // namespace f4m_142c094e0
