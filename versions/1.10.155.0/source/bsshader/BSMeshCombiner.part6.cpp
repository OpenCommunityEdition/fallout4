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

// @f4 0x1428410f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSStaticTriShapeDB::CpuBuffer *>,BSTScatterTab   bstscattertable.h:148
namespace f4m_142841100 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_142841100

// @f4 0x142841120
// BSTScatterTableDefaultKVStorage<BSStaticTriShapeDB::CpuBuffer *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_142841130 {
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_142841130

// @f4 0x142841140
// BSTScatterTableEntry<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_142841150 {
void* BSTScatterTableEntry_QKey(void* self) {
    return self;
}
}   // namespace f4m_142841150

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
