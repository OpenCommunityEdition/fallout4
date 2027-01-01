#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>

// @f4 0x1427d3cb0
// BSTreeNode::CreateClone   bstreenode.cpp:288
namespace f4m_1427d3cc0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;
struct ArrayState {void* field0;void* field8;void* field10;void BSTArray_CopyTo(ArrayState*);};
struct Object {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
int field1e0,field1e4,field1e8,field1ec;ArrayState first,second;Object* BSTreeNode_ctor();void BSLeafAnimNode_CopyMembers(Object*,Clone*);Object* BSTreeNode_CreateClone(Clone*);};
Object* Object::BSTreeNode_CreateClone(Clone* clone){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);Object* result=(Object*)DAT_1438cc980.Allocate(sizeof(Object),16,true);if(result)result=result->BSTreeNode_ctor();else result=0;BSLeafAnimNode_CopyMembers(result,clone);first.BSTArray_CopyTo(&result->first);second.BSTArray_CopyTo(&result->second);result->field1e0=field1e0;result->field1e4=field1e4;result->field1e8=field1e8;return result;}
}   // namespace f4m_1427d3cc0

// @f4 0x1427d3d80
// BSTreeNode::CopyMembers   bstreenode.cpp:299
namespace f4m_1427d3d90 {
// Copy the base subobject, the two trailing arrays and the three scalar fields.

void BSLeafAnimNode_CopyMembers(char* a, char* b);
void BSTArray_CopyTo(char* a, char* b);

void BSTreeNode_CopyMembers(char* self, char* other)
{
    BSLeafAnimNode_CopyMembers(self, other);
    BSTArray_CopyTo(self + 0x1f0, other + 0x1f0);
    BSTArray_CopyTo(self + 0x208, other + 0x208);

    int* s = (int*)(self + 0x1e0);
    int* o = (int*)(other + 0x1e0);
    o[0] = s[0];
    o[1] = s[1];
    o[2] = s[2];
}
}   // namespace f4m_1427d3d90

// @f4 0x1427d3df0
// BSTreeNode::LoadBinary   bstreenode.cpp:85
namespace f4m_1427d3e00 {
class NiStream;

class StreamBuffer
{
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual uint64_t Read(void* dst, uint32_t size) = 0;

    uint64_t position; // +0x08
};

class NiStream
{
public:
    void ReadLinkID();

    char pad00[0x398];
    StreamBuffer* buffer; // +0x398
};

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* self, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* self, uint32_t minCount, uint32_t frontCount,
    uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTreeNodeArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize)
    {
        bool result = true;
        if (newSize == 0) {
            if (this->data)
                size = 0;
        } else if (newSize != size) {
            if (newSize > this->capacity) {
                if (this->capacity == 0)
                    result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
                else
                    result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
                if (!result)
                    return false;
            }
        }
        size = newSize;
        return result;
    }
};

class BSLeafAnimNode
{
public:
    virtual void LoadBinary(NiStream& stream);

    char pad08[0x1e0];
};

class BSTreeNode : public BSLeafAnimNode
{
public:
    virtual void LoadBinary(NiStream& stream);

    uint32_t field1e8;
    BSTreeNodeArray<uint64_t, BSTArrayHeapAllocator> childArray;  // +0x1f0
    BSTreeNodeArray<uint64_t, BSTArrayHeapAllocator> extraArray;  // +0x208
};

// src: PC_PDB_2019 0x1427d3e00
void BSTreeNode::LoadBinary(NiStream& stream)
{
    BSLeafAnimNode::LoadBinary(stream);

    int count;
    StreamBuffer* buf = stream.buffer;
    buf->position += buf->Read(&count, sizeof(count));
    for (int i = 0; i < count; ++i)
        stream.ReadLinkID();
    childArray.SetSize(count);

    buf = stream.buffer;
    buf->position += buf->Read(&count, sizeof(count));
    for (int i = 0; i < count; ++i)
        stream.ReadLinkID();
    extraArray.SetSize(count);
    field1e8 = count;
}
}   // namespace f4m_1427d3e00

// @f4 0x1427d3f70
// BSTreeNode::LinkObject   bstreenode.cpp:107
namespace f4m_1427d3f80 {
class NiStream;
class NiObject;
NiObject* NiStream_GetObjectFromLinkID(NiStream& stream);  // NiStream::GetObjectFromLinkID

// src: RTTI (.?AVBSTreeNode@@, a BSLeafAnimNode); its two bone lists, filled from link IDs
struct TreeNodeLinkView {
    uint8_t unk000[0x1f0];
    NiObject** bones1;       // 1F0
    void* unk1F8;
    uint32_t bones1Count;    // 200
    uint32_t unk204;
    NiObject** bones2;       // 208
    void* unk210;
    uint32_t bones2Count;    // 218
};

void BSLeafAnimNode_LinkObject(TreeNodeLinkView* node, NiStream& stream);  // the base node's LinkObject

// src: modding community (NiObject::LinkObject, slot 28, overridden by BSTreeNode) and RTTI. Links the base node, then
// resolves both bone lists from the stream's link IDs.
void LinkObject(TreeNodeLinkView* node, NiStream& stream)
{
    BSLeafAnimNode_LinkObject(node, stream);
    unsigned int i = 0;
    while (i < node->bones1Count) {
        NiObject** bones = node->bones1;
        bones[i++] = NiStream_GetObjectFromLinkID(stream);
    }
    for (unsigned int j = 0; j < node->bones2Count; ++j) {
        NiObject** bones = node->bones2;
        bones[j] = NiStream_GetObjectFromLinkID(stream);
    }
}
}   // namespace f4m_1427d3f80

// @f4 0x1427d4010
// BSTreeNode::RegisterStreamables   bstreenode.cpp:221
namespace f4m_1427d4020 {
struct TreeUpdateContext;

// Scene node of the tree system; the thirtieth virtual function applies an update.
class BSTreeNodeBase
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool Update(TreeUpdateContext* context);
};

// BSTArray<BSTreeNodeBase*>.
struct TreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BSTreeNodeBase* operator[](uint32_t index) const { return static_cast<BSTreeNodeBase**>(data)[index]; }
};

// Tree node with two lists of child nodes.
class BSTreeNode : public BSTreeNodeBase
{
public:
    bool BSTreeNode_RegisterStreamables(TreeUpdateContext* context);

    uint8_t pad008[0x1e8];
    TreeNodeArray branches;  // 0x1f0
    TreeNodeArray leaves;    // 0x208
};

bool BSLeafAnimNode_RegisterStreamables(BSTreeNode* node, TreeUpdateContext* context);

// Applies the update to this node, then to every branch and leaf.
bool BSTreeNode::BSTreeNode_RegisterStreamables(TreeUpdateContext* context)
{
    if (!BSLeafAnimNode_RegisterStreamables(this, context))
        return false;
    for (uint32_t i = 0; i < branches.size; ++i)
        branches[i]->Update(context);
    for (uint32_t i = 0; i < leaves.size; ++i)
        leaves[i]->Update(context);
    return true;
}
}   // namespace f4m_1427d4020

// @f4 0x1427d40c0
// BSTreeNode::SaveBinary   bstreenode.cpp:239
namespace f4m_1427d40d0 {
struct NiAVObject;

// Binary output with a running byte position.
struct NiBinaryWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t position;  // 0x08
};

// Stream that objects save themselves into.
struct NiStream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SaveLinkID(NiAVObject* object);  // slot 11

    uint8_t pad08[0x3a0 - 0x08];
    NiBinaryWriter* writer;  // 0x3a0
};

// BSTArray<NiAVObject*>.
struct NodeObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiAVObject* operator[](uint32_t index) const { return static_cast<NiAVObject**>(data)[index]; }
};

// Scene node of a tree, with its branch and leaf objects.
struct BSTreeNode
{
    void BSTreeNode_SaveBinary(NiStream* stream);

    uint8_t pad000[0x1f0];
    NodeObjectArray branches;  // 0x1f0
    NodeObjectArray leaves;    // 0x208
};

void BSLeafAnimNode_SaveBinary(BSTreeNode* node, NiStream* stream);

// Saves the base node, then the count and links of the branch objects and of the leaf objects.
void BSTreeNode::BSTreeNode_SaveBinary(NiStream* stream)
{
    BSLeafAnimNode_SaveBinary(this, stream);

    uint32_t count = branches.size;
    NiBinaryWriter* writer = stream->writer;
    writer->position += writer->Write(&count, 4);
    for (uint32_t i = 0; i < branches.size; ++i)
        stream->SaveLinkID(branches[i]);

    count = leaves.size;
    writer = stream->writer;
    writer->position += writer->Write(&count, 4);
    for (uint32_t i = 0; i < leaves.size; ++i)
        stream->SaveLinkID(leaves[i]);
}
}   // namespace f4m_1427d40d0

// @f4 0x1427d41b0
// BSTreeNode::IsEqual   bstreenode.cpp:258
namespace f4m_1427d41c0 {
void BSLeafAnimNode_IsEqual();

void BSTreeNode_IsEqual(void)
{
    BSLeafAnimNode_IsEqual();
    return;
}
}   // namespace f4m_1427d41c0

// @f4 0x1427d41c0
// BSTreeNode::CreateObject   bstreenode.cpp:75
namespace f4m_1427d41d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_ctor(void*);

void BSTreeNode_CreateObject()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 544, 16, true);
    if (result != 0) {
        BSTreeNode_ctor(result);
    }
}
}   // namespace f4m_1427d41d0

// @f4 0x1427d4220
// BSTreeNode::BSTreeNode   bstreenode.cpp:44
namespace f4m_1427d4230 {
extern "C" void BSLeafAnimNode_ctor(void* self);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t a, uint32_t b);
extern "C" uint8_t DAT_1430865c8[];
extern "C" uint8_t DAT_142c4a948[];

struct Cls_1427d4230 {
    uint8_t unk00[0x108];
    uint64_t unk108;
    uint8_t unk110[0xd0];
    uint64_t unk1e0;
    uint32_t unk1e8;
    uint8_t unk1ec[4];
    uint8_t unk1f0[0x18];
    uint8_t unk208[0x18];
};

extern "C" void* BSTreeNode_ctor(Cls_1427d4230* self)
{
    BSLeafAnimNode_ctor(self);
    *reinterpret_cast<void**>(self) = DAT_1430865c8;
    self->unk1e0 = 0;
    self->unk1e8 = 0;
    uint8_t* rbx = self->unk1f0;
    BSTArrayHeapAllocator_ctor(rbx);
    BSTArrayBase_ctor(rbx + 0x10);
    void* rbp = DAT_142c4a948;
    void* functor[2];
    functor[0] = rbp;
    functor[1] = rbx;
    BSTArrayBase_InitialReserve(rbx + 0x10, functor, 0, 8);
    uint8_t* rbx2 = self->unk208;
    BSTArrayHeapAllocator_ctor(rbx2);
    BSTArrayBase_ctor(rbx2 + 0x10);
    functor[0] = rbp;
    functor[1] = rbx2;
    BSTArrayBase_InitialReserve(rbx2 + 0x10, functor, 0, 8);
    self->unk108 &= 0xfffffffeffffffffULL;
    return self;
}
}   // namespace f4m_1427d4230

// @f4 0x1427d4300
// BSTreeNode::BSTreeNode   bstreenode.cpp:58
namespace f4m_1427d4310 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t capacity, uint32_t itemSize) throw();

template <class T>
struct PtrArray_1427d4310
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    explicit PtrArray_1427d4310(uint32_t capacity) throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(T));
    }
};

struct ArrayPair_1427d4310
{
    void* first;
    void* second;
    ArrayPair_1427d4310(void* a, void* b) throw() : first(a), second(b) {}
};

struct Field1e4_1427d4310
{
    uint32_t value[2];
    Field1e4_1427d4310() throw() { value[0] = value[1] = 0; }
};

#pragma pack(push, 1)
class BSTreeNodeBase_FUN_1427d3a80
{
public:
    BSTreeNodeBase_FUN_1427d3a80() throw();
    virtual ~BSTreeNodeBase_FUN_1427d3a80();
    uint8_t pad08[0x100];
    uint64_t flags108;      // 0x108
    uint8_t pad110[0x1e4 - 0x110];
};

// src: RTTI (vtable ??_7BSTreeNode@@6B@)
class BSTreeNode : public BSTreeNodeBase_FUN_1427d3a80
{
public:
    BSTreeNode() throw();
    virtual ~BSTreeNode();

    Field1e4_1427d4310 field1e4;        // 0x1e4
    uint32_t pad1ec;
    PtrArray_1427d4310<void*> first;    // 0x1f0
    PtrArray_1427d4310<void*> second;   // 0x208
};
#pragma pack(pop)

void BSVisit_TraverseScenegraphAVObjects(BSTreeNode* self, const ArrayPair_1427d4310& pair) throw();

BSTreeNode::BSTreeNode() throw() : first(0), second(0)
{
    BSVisit_TraverseScenegraphAVObjects(this, ArrayPair_1427d4310(&first, &second));
    flags108 &= 0xfffffffeffffffffULL;
}
}   // namespace f4m_1427d4310

// @f4 0x1427d44a0
// BSTreeNode::OnVisible   bstreenode.cpp:268
namespace f4m_1427d44b0 {
void BSLeafAnimNode_OnVisible();

void BSTreeNode_OnVisible(void)
{
    BSLeafAnimNode_OnVisible();
    return;
}
}   // namespace f4m_1427d44b0

// @f4 0x1427d44b0
// BSTreeNode::KillSkinnedTreeData   bstreenode.cpp:207
namespace f4m_1427d44c0 {
struct Object;

struct Object
{
	char pad00[0x1e8];
	unsigned int u1e8;
	char pad1ec[0x4];
	unsigned __int64 u1f0;
	char pad1f8[0x8];
	unsigned int u200;
	char pad204[0x14];
	unsigned int u218;
};



unsigned int BSTreeNode_KillSkinnedTreeData(Object* apThis)
{
	apThis->u1e8 = 0;
	if (apThis->u1f0)
	{
	apThis->u200 = 0;
	}
	apThis->u200 = 0;
	apThis->u218 = 0;
	return 0;
}
}   // namespace f4m_1427d44c0

// @f4 0x1427d44e0
// BSTreeNode::GetMultiBoundNode   bstreenode.cpp:364
namespace f4m_1427d44f0 {
class FUN_1427d44f0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void* Get(); // 0x38
};

// Reasoned: Get of the object behind the handle at 0x128, or NULL.
struct FUN_1427d44f0_Owner
{
    void* BSTreeNode_GetMultiBoundNode();

    uint8_t                 unk000[0x128];
    FUN_1427d44f0_Object** handle; // 0x128
};

void* FUN_1427d44f0_Owner::BSTreeNode_GetMultiBoundNode()
{
    if (FUN_1427d44f0_Object* o = *handle)
        return o->Get();
    return NULL;
}
}   // namespace f4m_1427d44f0

// @f4 0x1427d4500
// BSTreeNode::ProcessClone   bstreenode.cpp:311
namespace f4m_1427d4510 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        auto uiKeyBits = reinterpret_cast<unsigned __int64>(akKey);
        BSCRC32::GenerateCRC(uiHash, uiKeyBits, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiAVObject : public NiObject {
};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTArrayOfPointers {
public:
    T* data;
    unsigned int capacity;
    uint32_t pad0C;
    unsigned int size;
    uint32_t pad14;
};

// src: PC_PDB_2019 (class and member names)
class BSTreeNode : public NiNode {
public:
    void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk10[0x1e0 - 0x10];
    float fDistanceBetweenLODTrees;
    unsigned int uiBranchAnimationRangeStart;
    unsigned int uiNumBranchesToAnimate;
    BSTArrayOfPointers<NiAVObject*> kTrunkBones;
    BSTArrayOfPointers<NiAVObject*> kBranchBones;
};

// src: PC_PDB_2019 0x1427d4510
void BSTreeNode::ProcessClone(NiCloningProcess& kCloning)
{
    NiNode::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    if (kCloning.m_kCloneMap.GetAt(this, pkClone)) {
        BSTreeNode* pkDest = static_cast<BSTreeNode*>(pkClone);
        for (unsigned int i = 0; i < kTrunkBones.size; ++i) {
            if (kCloning.m_kCloneMap.GetAt(kTrunkBones.data[i], pkClone)) {
                pkDest->kTrunkBones.data[i] = static_cast<NiAVObject*>(pkClone);
            }
        }
        for (unsigned int i = 0; i < kBranchBones.size; ++i) {
            if (kCloning.m_kCloneMap.GetAt(kBranchBones.data[i], pkClone)) {
                pkDest->kBranchBones.data[i] = static_cast<NiAVObject*>(pkClone);
            }
        }
    }
}
}   // namespace f4m_1427d4510

// @f4 0x1427d4700
// BSTreeNode::FindBones   bstreenode.cpp:356
namespace f4m_1427d4710 {
struct Object_1427d4710 {
    char pad00[0x1f0];
    char first[0x18];   // 1F0
    char second[1];     // 208
};
struct Pair_1427d4710 {
    void* first;
    void* second;
};
void* BSVisit_TraverseScenegraphAVObjects(void* target, Pair_1427d4710* pair);

// Calls BSVisit_TraverseScenegraphAVObjects for the target with the object's two members at +0x1f0 and +0x208.
void* BSTreeNode_FindBones(Object_1427d4710* object, void* target)
{
    Pair_1427d4710 pair;
    pair.first = object->first;
    pair.second = object->second;
    return BSVisit_TraverseScenegraphAVObjects(target, &pair);
}
}   // namespace f4m_1427d4710

// @f4 0x1427d4740
// CreateNS_BSTreeNode::Create   bstreenode.cpp:78
namespace f4m_1427d4750 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_ctor(void*);

void CreateNS_BSTreeNode_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 544, 16, true);
    if (result != 0) {
        BSTreeNode_ctor(result);
    }
}
}   // namespace f4m_1427d4750

// @f4 0x1427d47a0
// `anonymous namespace'::FindFirstBoneWithCollision   bstreenode.cpp:195
namespace f4m_1427d47b0 {
void BSVisit_TraverseScenegraphNodes(void* object, void*** slot);

// Asks BSVisit_TraverseScenegraphNodes for a pointer through a pointer to it, starting from null.
void* FindFirstBoneWithCollision_f(void* object)
{
    void* value = 0;
    void** slot = &value;
    BSVisit_TraverseScenegraphNodes(object, &slot);
    return value;
}
}   // namespace f4m_1427d47b0

// @f4 0x1427d4960
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::DoFindBones>   bsnodevisitation.h:394
namespace f4m_1427d4970 {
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

int DoFindBones_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoFindBones_op_call(visitor, node);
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
}   // namespace f4m_1427d4970

// @f4 0x1427d4a30
// BSVisit::TraverseScenegraphNodes<`anonymous namespace'::DoFindBoneWithCollision>   bsnodevisitation.h:55
namespace f4m_1427d4a40 {
struct SceneNode;

struct SceneObject
{
    virtual void* GetType();
    virtual void* AsGeometry();
    virtual void* AsLight();
    virtual void* AsCamera();
    virtual SceneNode* AsNode();
};

struct SceneNode : SceneObject
{
    unsigned char objectState[0xf8];
    void* attachment;
    unsigned char nodeState[0x20];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childSpan;
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

struct AttachmentVisitor
{
    SceneNode** found;

    VisitResult Visit(SceneNode* node) const
    {
        if (node->attachment)
        {
            *found = node;
            return StopVisit;
        }
        return ContinueVisit;
    }
};

VisitResult BSVisit_TraverseScenegraphNodes(SceneObject* object, const AttachmentVisitor& visitor)
{
    VisitResult result = ContinueVisit;
    if (object)
    {
        SceneNode* node = object->AsNode();
        if (node)
        {
            result = visitor.Visit(node);
            const uint32_t count = node->childSpan;
            for (uint32_t index = 0; index < count; ++index)
            {
                if (result == StopVisit)
                    break;
                SceneObject* child = node->children[index];
                if (child)
                    result = BSVisit_TraverseScenegraphNodes(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d4a40

// @f4 0x1427d4ba0
// `anonymous namespace'::DoFindBones::operator()   bstreenode.cpp:143
namespace f4m_1427d4bb0 {
class Name_FUN_141b41fe0
{
public:
    void* BSFixedString_QString();
};

class Node_1427d4bb0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* GetObject();      // 0x20

    char pad08[8];
    Name_FUN_141b41fe0 name;        // 0x10
};

void* BSstristr(void* name, const char* key);
void BSTArray_Add(void* target, Node_1427d4bb0** node);

class Owner_1427d4bb0
{
public:
    int DoFindBones_op_call(Node_1427d4bb0* node);

    void* first;                    // 0x00
    void* second;                   // 0x08
};

int Owner_1427d4bb0::DoFindBones_op_call(Node_1427d4bb0* node)
{
    Node_1427d4bb0* n = node;
    if (n && n->GetObject())
    {
        void* str = n->name.BSFixedString_QString();
        bool trunk = BSstristr(str, "trunk") != 0;
        bool branch = BSstristr(str, "branch") != 0;
        bool bone = BSstristr(str, "bone") != 0;
        if (trunk && bone)
            BSTArray_Add(first, &node);
        else if (branch && bone)
            BSTArray_Add(second, &node);
    }
    return 0;
}
}   // namespace f4m_1427d4bb0

// @f4 0x1427d4c70
// BSTreeNode::`scalar deleting destructor'
namespace f4m_1427d4c80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_dtor(void*, int);

void* BSTreeNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1427d4c80

// @f4 0x1427d4d40
// BSFadeNode::SetMeshLODUseBoundScale   bsfadenode.h:279
namespace f4m_1427d4d50 {
struct Object_1427d4d50 {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Sets or clears bit 32 of the flags at +0x108.
void BSFadeNode_SetMeshLODUseBoundScale(Object_1427d4d50* object, bool set)
{
    if (set) {
        object->flags |= 0x100000000ull;
    } else {
        object->flags &= ~0x100000000ull;
    }
}
}   // namespace f4m_1427d4d50

// @f4 0x142b4ad50
// `dynamic initializer for 'BSTreeNode::ms_RTTI''   bstreenode.cpp:17
namespace f4m_142b4ad60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTreeNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTreeNode type by name.  src: STRING "BSTreeNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSTreeNode_ms_RTTI, "BSTreeNode", &NiNode_ms_RTTI);
}
}   // namespace f4m_142b4ad60

// @f4 0x142c08980
// `dynamic atexit destructor for 'BSTreeNode::fLeafAnimDampenDistEnd''
namespace f4m_142c08990 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection;
extern void* BSTreeNode_fLeafAnimDampenDistEnd;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLeafAnimDampenDistEnd:Display" (the key of the setting at BSTreeNode_fLeafAnimDampenDistEnd)
void DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display()
{
	BSTreeNode_fLeafAnimDampenDistEnd = DAT_142c556f0;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSTreeNode_fLeafAnimDampenDistEnd));
	Setting_dtor(&BSTreeNode_fLeafAnimDampenDistEnd);
}
}   // namespace f4m_142c08990

// @f4 0x142c089c0
// `dynamic atexit destructor for 'BSTreeNode::fLeafAnimDampenDistStart''
namespace f4m_142c089d0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection;
extern void* BSTreeNode_fLeafAnimDampenDistStart;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLeafAnimDampenDistStart:Display" (the key of the setting at BSTreeNode_fLeafAnimDampenDistStart)
void DestroyINIPrefSetting_fLeafAnimDampenDistStart_Display()
{
	BSTreeNode_fLeafAnimDampenDistStart = DAT_142c556f0;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSTreeNode_fLeafAnimDampenDistStart));
	Setting_dtor(&BSTreeNode_fLeafAnimDampenDistStart);
}
}   // namespace f4m_142c089d0
