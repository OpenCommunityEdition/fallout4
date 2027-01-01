#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <type_traits>

// @f4 0x1410f46c0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1410f46d0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_1410f46d0

// @f4 0x1410f47d0
// CombatBehaviorStack::Allocate<CombatBehaviorBash>   combatbehaviorstack.inl:74
namespace f4m_1410f47e0 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410f47e0

// @f4 0x1410f4820
// CombatBehaviorStack::Allocate<CombatBehaviorBlock>   combatbehaviorstack.inl:74
namespace f4m_1410f4830 {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_2(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace f4m_1410f4830

// @f4 0x1410f48a0
// CombatBehaviorStack::Allocate<CombatBehaviorBlockAttack>   combatbehaviorstack.inl:74
namespace f4m_1410f48b0 {
// CombatBehaviorStack_Allocate_3: appends a new 16-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_3();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_3()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1410f48b0

// @f4 0x1410f4910
// CombatBehaviorStack::Allocate<CombatBehaviorBlockThreat>   combatbehaviorstack.inl:74
namespace f4m_1410f4920 {
// Appends a 16-byte slot initialized to four -FLT_MAX values and returns a handle (buffer, offset) to it.

struct SlotBuffer;

struct LowestFloats
{
	LowestFloats() : a(-3.402823466e+38f), b(-3.402823466e+38f), c(-3.402823466e+38f), d(-3.402823466e+38f) {}

	float a;  // 00
	float b;  // 04
	float c;  // 08
	float d;  // 0C
};

struct SlotHandle
{
	SlotBuffer* buffer;  // 00
	uint32_t offset;     // 08
};

struct SlotBuffer
{
	void CombatBehaviorStack_CheckBuffer(uint32_t a_size) throw();
	SlotHandle CombatBehaviorStack_Allocate_4();

	char* data;      // 00
	uint32_t unk08;  // 08
	uint32_t size;   // 0C
};

SlotHandle SlotBuffer::CombatBehaviorStack_Allocate_4()
{
	uint32_t newSize = size + 16;
	CombatBehaviorStack_CheckBuffer(newSize);
	uint32_t offset = size;
	SlotHandle handle;
	handle.buffer = this;
	handle.offset = offset;
	size = newSize;
	new (data + offset) LowestFloats();
	return handle;
}
}   // namespace f4m_1410f4920

// @f4 0x1410f4ac0
// CombatBehaviorStack::Allocate<CombatBehaviorParry>   combatbehaviorstack.inl:74
namespace f4m_1410f4ad0 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_6(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410f4ad0

// @f4 0x1410f4bb0
// CombatBehaviorTree::CreateContext<CombatBehaviorContextBlock,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavior   combatbehaviortree.inl:205
namespace f4m_1410f4bc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d69438[];
void CombatBehaviorTreeNode_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);

void* CombatBehaviorTree_CreateContext(void* apArg1, void* apArg2, int apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* rbx = MemoryManager_Allocate(DAT_1438cc980, 0x38, 0, false);
    if (rbx)
    {
        CombatBehaviorTreeNode_ctor(rbx);
        *(void**)rbx = (void*)DAT_142d69438;
        *(void**)((char*)rbx + 0x28) = *(void**)apArg1;
        *(int*)((char*)rbx + 0x30) = *(int*)apArg2;
        return rbx;
    }
    return rbx;
}
}   // namespace f4m_1410f4bc0

// @f4 0x1410f4c90
// CombatBehaviorTree::CreateObject<CombatBehaviorBash>   combatbehaviortree.inl:100
namespace f4m_1410f4ca0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBash;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Create();
}   // namespace f4m_1410f4ca0

// @f4 0x1410f4d00
// CombatBehaviorTree::CreateObject<CombatBehaviorBlock>   combatbehaviortree.inl:100
namespace f4m_1410f4d10 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBlock;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::Create();
}   // namespace f4m_1410f4d10

// @f4 0x1410f4d70
// CombatBehaviorTree::CreateObject<CombatBehaviorBlockAttack>   combatbehaviortree.inl:100
namespace f4m_1410f4d80 {
struct MemoryManager;

struct BlockAttackNode {
    const void* dispatch;
    void* configuration;
    BlockAttackNode* parent;
    const char* name;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d694f8[];

extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern BlockAttackNode* CombatBehaviorTreeNode_ctor(BlockAttackNode* node);

BlockAttackNode* CombatBehaviorTree_CreateObject() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    BlockAttackNode* node = static_cast<BlockAttackNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(BlockAttackNode), 0, false));
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = DAT_142d694f8;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410f4d80

// @f4 0x1410f4de0
// CombatBehaviorTree::CreateObject<CombatBehaviorBlockThreat>   combatbehaviortree.inl:100
namespace f4m_1410f4df0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBlockThreat;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::Create();
}   // namespace f4m_1410f4df0

// @f4 0x1410f4e50
// CombatBehaviorTree::CreateObject<CombatBehaviorParry>   combatbehaviortree.inl:100
namespace f4m_1410f4e60 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorParry;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorParry>::Create();
}   // namespace f4m_1410f4e60

// @f4 0x1410f4f00
// CombatBehaviorStack::Deallocate<CombatBehaviorContextBlock>   combatbehaviorstack.inl:138
namespace f4m_1410f4f10 {
// src: reasoned (an entry header; its name length at 0x18)
struct EntryInfo_1410f4f10
{
    uint8_t  unk00[0x18];
    uint32_t nameLength; // 0x18
};

void CombatBehaviorContextMelee_dtor(void* entry); // destroys an entry in place

// src: reasoned (a stack of variable-size entries)
struct EntryStack_1410f4f10
{
    void                 CombatBehaviorStack_Deallocate();
    EntryInfo_1410f4f10* BSTSingletonImplicit_QInstance();

    uint8_t* base; // 0x00
    uint32_t unk08;
    uint32_t top;  // 0x0C, offset of the end of the last entry
};

// Pops the top entry: destroys it and moves the top back by its padded size.
void EntryStack_1410f4f10::CombatBehaviorStack_Deallocate()
{
    uint32_t size = ((BSTSingletonImplicit_QInstance()->nameLength + 3) & ~3u) + 0x70;
    CombatBehaviorContextMelee_dtor(base + (top - size));
    top -= (size + 3) & ~3u;
}
}   // namespace f4m_1410f4f10

// @f4 0x1410f51b0
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextBlock>   combatbehaviorstack.h:97
namespace f4m_1410f51c0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_140879730* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_1410f51c0

// @f4 0x1410f51d0
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextBlock>   combatbehaviorstack.h:50
namespace f4m_1410f51e0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_140879730* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_1410f51e0

// @f4 0x1410f5310
// CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextBlock,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav   combatbehaviortreenode.h:363
namespace f4m_1410f5320 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d69438;

struct FUN_1410f5320_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" FUN_1410f5320_Struct* CombatBehaviorTreeCreateContextNode2_ctor(FUN_1410f5320_Struct* self, uint64_t* src, uint32_t* value)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d69438;
    self->unk28 = *src;
    self->unk30 = *value;
    return self;
}
}   // namespace f4m_1410f5320

// @f4 0x1410f5360
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>
namespace f4m_1410f5370 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d693d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d693d8;
    return this;
}
}   // namespace f4m_1410f5370

// @f4 0x1410f5390
// CombatBehaviorTreeNodeObject<CombatBehaviorBash>::CombatBehaviorTreeNodeObject<CombatBehaviorBash>
namespace f4m_1410f53a0 {
struct DispatchObject1410f53a0 { const void* dispatch; };
extern const char DAT_142d695b8[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410f53a0* self);

DispatchObject1410f53a0* CombatBehaviorTreeNodeObject_ctor(DispatchObject1410f53a0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d695b8;
    return self;
}
}   // namespace f4m_1410f53a0

// @f4 0x1410f53c0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::CombatBehaviorTreeNodeObject<CombatBehaviorBlock>
namespace f4m_1410f53d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69678[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d69678;
    return this;
}
}   // namespace f4m_1410f53d0

// @f4 0x1410f53f0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>
namespace f4m_1410f5400 {
struct DispatchObject1410f5400 { const void* dispatch; };
extern const char DAT_142d694f8[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410f5400* self);

DispatchObject1410f5400* CombatBehaviorTreeNodeObject_ctor_3(DispatchObject1410f5400* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d694f8;
    return self;
}
}   // namespace f4m_1410f5400

// @f4 0x1410f5420
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>
namespace f4m_1410f5430 {
struct DispatchObject1410f5430 { const void* dispatch; };
extern const char DAT_142d69738[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410f5430* self);

DispatchObject1410f5430* CombatBehaviorTreeNodeObject_ctor_4(DispatchObject1410f5430* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d69738;
    return self;
}
}   // namespace f4m_1410f5430

// @f4 0x1410f5450
// CombatBehaviorTreeNodeObject<CombatBehaviorParry>::CombatBehaviorTreeNodeObject<CombatBehaviorParry>
namespace f4m_1410f5460 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d697f8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d697f8;
    return this;
}
}   // namespace f4m_1410f5460

// @f4 0x1410f5480
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>
namespace f4m_1410f5490 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69558[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d69558;
    return this;
}
}   // namespace f4m_1410f5490

// @f4 0x1410f54b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>
namespace f4m_1410f54c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69618[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d69618;
    return this;
}
}   // namespace f4m_1410f54c0

// @f4 0x1410f54e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>
namespace f4m_1410f54f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69498[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_3();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d69498;
    return this;
}
}   // namespace f4m_1410f54f0

// @f4 0x1410f5510
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>
namespace f4m_1410f5520 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d696d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d696d8;
    return this;
}
}   // namespace f4m_1410f5520

// @f4 0x1410f5540
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>
namespace f4m_1410f5550 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69798[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d69798;
    return this;
}
}   // namespace f4m_1410f5550

// @f4 0x1410f5570
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> > >::CombatBehaviorTreeV   combatbehaviortreenode.h:281
namespace f4m_1410f5580 {
struct BehaviorNode;
struct ContextBlock {};
struct StringEntry;

typedef bool (ContextBlock::*ContextPredicate)() const;

struct BehaviorValueNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    uint64_t value;
    ContextPredicate predicate;
};

extern const char DAT_142d69858;

void CombatBehaviorTreeNode_ctor(BehaviorValueNode* node);

BehaviorValueNode* CombatBehaviorTreeValueNodeT_ctor(BehaviorValueNode* node, const ContextPredicate* predicate, uint64_t value)
{
    CombatBehaviorTreeNode_ctor(node);
    node->value = value;
    node->dispatch = &DAT_142d69858;
    node->predicate = *predicate;
    return node;
}
}   // namespace f4m_1410f5580

// @f4 0x1410f55c0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comba
namespace f4m_1410f55d0 {
// Stand-ins for the array halves; their default constructors are BSTArrayHeapAllocator_ctor and BSTArrayBase_ctor
// (constructors listed in BSTArray.h, not declared there yet).
class ArrayAllocator_FUN_141b10fd0
{
public:
    ArrayAllocator_FUN_141b10fd0();

    void* data;
    uint32_t capacity;
};

class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

class Array_1410f55d0
{
public:
    Array_1410f55d0();

    ArrayAllocator_FUN_141b10fd0 allocator;   // 0x00
    ArrayBase_FUN_141b10d00 base;             // 0x10
};

Array_1410f55d0::Array_1410f55d0()
{
}
}   // namespace f4m_1410f55d0

// @f4 0x1410f57b0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comb
namespace f4m_1410f57c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1410f57c0

// @f4 0x1410f5870
// CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextBlock,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav
namespace f4m_1410f5880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410f5880

// @f4 0x1410f58d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::`scalar deleting destructor'
namespace f4m_1410f58e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBlock;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f58e0

// @f4 0x1410f5930
// CombatBehaviorTreeNodeObject<CombatBehaviorBash>::`scalar deleting destructor'
namespace f4m_1410f5940 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBash>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBash>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBash>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBash@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBash>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5940

// @f4 0x1410f5990
// CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::`scalar deleting destructor'
namespace f4m_1410f59a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlock>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlock>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlock>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f59a0

// @f4 0x1410f59f0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::`scalar deleting destructor'
namespace f4m_1410f5a00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlockAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5a00

// @f4 0x1410f5a50
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::`scalar deleting destructor'
namespace f4m_1410f5a60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlockThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5a60

// @f4 0x1410f5ab0
// CombatBehaviorTreeNodeObject<CombatBehaviorParry>::`scalar deleting destructor'
namespace f4m_1410f5ac0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorParry>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorParry>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorParry>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorParry@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorParry>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5ac0

// @f4 0x1410f5b10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::`scalar deleting destructor'
namespace f4m_1410f5b20 {
// CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatBashNode
{
public:
    virtual CombatBashNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(unsigned int a_flags);

    void CombatBehaviorTreeNode_dtor();
};

CombatBashNode* CombatBashNode::CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(unsigned int a_flags)
{
    CombatBehaviorTreeNode_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1410f5b20

// @f4 0x1410f5b70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::`scalar deleting destructor'
namespace f4m_1410f5b80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5b80

// @f4 0x1410f5bd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::`scalar deleting destructor'
namespace f4m_1410f5be0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlockAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5be0

// @f4 0x1410f5c30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::`scalar deleting destructor'
namespace f4m_1410f5c40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlockThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5c40

// @f4 0x1410f5c90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::`scalar deleting destructor'
namespace f4m_1410f5ca0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorParry@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5ca0

// @f4 0x1410f5cf0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock,bool (__cdecl CombatBehaviorContextBlock::*)(void)const> > >::`scalar deleting de
namespace f4m_1410f5d00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBlock;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextBlock@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410f5d00

// @f4 0x1410f5d50
// CombatBehaviorContextBlock::`scalar deleting destructor'
namespace f4m_1410f5d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextMelee_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextBlock_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMelee_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410f5d60

// @f4 0x1410f5e20
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Abort   combatbehaviortreenode.inl:287
namespace f4m_1410f5e30 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f5e30 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f5e30 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410f5e30* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f5e30::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410f5e30* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f5e30

// @f4 0x1410f5e30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5e40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5e40

// @f4 0x1410f5e60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5e70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5e70

// @f4 0x1410f5e90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5ea0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5ea0

// @f4 0x1410f5ec0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5ed0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5ed0

// @f4 0x1410f5ef0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410f5f00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410f5f00

// @f4 0x1410f6140
// CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f6150 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorBash {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorBash::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorBash_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorBash::Context>();
    thread->GetObject<CombatBehaviorBash>()->CombatBehaviorBash_Enter();
}
}   // namespace f4m_1410f6150

// @f4 0x1410f6180
// CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f6190 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlock_Enter(void* self);

struct FUN_1408972d0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(FUN_1408972d0_Struct* self, FUN_1408972d0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    CombatBehaviorBlock_Enter(target);
}
}   // namespace f4m_1410f6190

// @f4 0x1410f61f0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f6200 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlockAttack_Enter(void* self);

struct Container_140897390 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_2(void* unused_rcx, Container_140897390* self)
{
    uint32_t newSize = self->size + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    CombatBehaviorBlockAttack_Enter(self->data + off);
}
}   // namespace f4m_1410f6200

// @f4 0x1410f6250
// CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f6260 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlockThreat_Enter(void* self);

struct Container_140897390 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_3(void* unused_rcx, Container_140897390* self)
{
    uint32_t newSize = self->size + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    CombatBehaviorBlockThreat_Enter(self->data + off);
}
}   // namespace f4m_1410f6260

// @f4 0x1410f62b0
// CombatBehaviorTreeNodeObject<CombatBehaviorParry>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410f62c0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void CombatBehaviorStack_CheckBuffer(GrowStack4* stack, uint32_t size);   // makes room for the new size
void CombatBehaviorParry_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorParry_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_Enter_4(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    CombatBehaviorStack_CheckBuffer(stack, size);
    stack->size = size;
    CombatBehaviorParry_Enter(stack->data + stack->frame);
}
}   // namespace f4m_1410f62c0

// @f4 0x1410f63b0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1410f63c0 {
// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void CombatBehaviorContextMelee_dtor(void* apObject);

struct ObjectPtr {
    void* p0;
    void* p1;
};

struct CombatBehaviorStackLayout {
    char*    pBase;     // +0
    char     gap08[4];  // +8
    uint32_t uiPos;     // +0xC
};

struct CombatBehaviorThreadLayout {
    CombatBehaviorStackLayout Stack;   // +0  (16 bytes)
    char  gap10[0x128 - 0x10];
    ObjectPtr ContextPtr;              // +0x128
};

void CombatBehaviorTreeCreateContextNode_Exit(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = BSTSingletonImplicit_QInstance();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    CombatBehaviorContextMelee_dtor(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace f4m_1410f63c0

// @f4 0x1410f6430
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f6440 {
// Runtime data a combat behavior tree node hands to its child-count virtuals:
// the base of the child record buffer and the signed count they adjust.
struct CombatBehaviorNodeData
{
    void* recordBuffer;  // 0x00
    int   unk08;         // 0x08
    int   childCount;    // 0x0C
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "");

// Stand-in for the behavior tree node object base; only the virtual slots
// around slot 3 are declared here.
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorNodeData* nodeData);
};

// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>
// (src: RTTI): shrinks the child count of the given node data by 4.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(CombatBehaviorNodeData* nodeData)
{
    nodeData->childCount -= 4;
}
}   // namespace f4m_1410f6440

// @f4 0x1410f6440
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f6450 {
// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorBlock {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        uint8_t pad00[0x18];
    };

    // CombatBehaviorBlock::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorBlock_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorBlock>()->CombatBehaviorBlock_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorBlock::Context) + 3) & ~3u;
    CombatBehaviorBlock::Context* context = reinterpret_cast<CombatBehaviorBlock::Context*>(stack.buffer + (stack.size - popped));
    (void)context;
    stack.size -= popped;
}
}   // namespace f4m_1410f6450

// @f4 0x1410f6470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f6480 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorBlockAttack_Exit(uint64_t value);

void CombatBehaviorTreeNodeObjectBase_Exit_2(uint64_t context, Object* object)
{
    CombatBehaviorBlockAttack_Exit(object->unknown120 + object->unknown000);
    object->unknown00c -= 0x10;
}
}   // namespace f4m_1410f6480

// @f4 0x1410f64a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f64b0 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorBlockThreat_Exit(uint64_t value);

void CombatBehaviorTreeNodeObjectBase_Exit_3(uint64_t context, Object* object)
{
    CombatBehaviorBlockThreat_Exit(object->unknown120 + object->unknown000);
    object->unknown00c -= 0x10;
}
}   // namespace f4m_1410f64b0

// @f4 0x1410f64d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410f64e0 {
// src: RTTI: virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>.
// Shrinks the signed child counter at +0x0C of the tree node it is given by 4.

class CbParryTreeNodeSlot3
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_4(void* node);
};

void CbParryTreeNodeSlot3::CombatBehaviorTreeNodeObjectBase_Exit_4(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1410f64e0

// @f4 0x1410f64e0
// CombatBehaviorContext<CombatBehaviorContextMelee>::Fail   combatbehaviorcontext.inl:35
namespace f4m_1410f64f0 {
struct ScrapStackEntry_1410f64f0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410f64f0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410f64f0* heap;
        ScrapStackEntry_1410f64f0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410f64f0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410f64f0& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410f64f0
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410f64f0 entries; // 010
};

__declspec(thread) extern ScrapStack_1410f64f0* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_1410f64f0* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_1410f64f0* stack);
void CombatBehaviorThread_Abort(ScrapStack_1410f64f0* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_1410f64f0* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_1410f64f0

// @f4 0x1410f6640
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f6650 {
extern int DAT_145ad8f48;
extern unsigned char DAT_145ad8f40[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad8f48 & 1) == 0)
    {
        DAT_145ad8f48 = DAT_145ad8f48 | 1;
        BSFixedString_ctor(DAT_145ad8f40, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8f40;
}
}   // namespace f4m_1410f6650

// @f4 0x1410f66a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f66b0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad8f58;
extern FixedString DAT_145ad8f50;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_3();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if (!(DAT_145ad8f58 & 1))
    {
        DAT_145ad8f58 |= 1;
        BSFixedString_ctor(&DAT_145ad8f50, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return &DAT_145ad8f50;
}
}   // namespace f4m_1410f66b0

// @f4 0x1410f6700
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f6710 {
extern int DAT_145ad8f38;
extern unsigned char DAT_145ad8f30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad8f38 & 1) == 0)
    {
        DAT_145ad8f38 = DAT_145ad8f38 | 1;
        BSFixedString_ctor(DAT_145ad8f30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8f30;
}
}   // namespace f4m_1410f6710

// @f4 0x1410f6760
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f6770 {
extern int DAT_145ad8f68;
extern unsigned char DAT_145ad8f60[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145ad8f68 & 1) == 0)
    {
        DAT_145ad8f68 = DAT_145ad8f68 | 1;
        BSFixedString_ctor(DAT_145ad8f60, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8f60;
}
}   // namespace f4m_1410f6770

// @f4 0x1410f67c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410f67d0 {
extern int DAT_145ad8f78;
extern unsigned char DAT_145ad8f70[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad8f78 & 1) == 0)
    {
        DAT_145ad8f78 = DAT_145ad8f78 | 1;
        BSFixedString_ctor(DAT_145ad8f70, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8f70;
}
}   // namespace f4m_1410f67d0

// @f4 0x1410f6910
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_1410f6920 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance();

int CombatBehaviorStaticBlackboardBase_GetMemberSize()
{
    Object* obj = BSTSingletonImplicit_QInstance();
    return obj->field;
}
}   // namespace f4m_1410f6920

// @f4 0x1410f6930
// CombatBehaviorContext<CombatBehaviorContextMelee>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_1410f6940 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1410f6940

// @f4 0x1410f69b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f69c0 {
class BSFixedString;
class CombatBehaviorBash;
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    const BSFixedString& GetTypeName() const;
};

extern BSFixedString DAT_145ad8f40;
extern uint32_t DAT_145ad8f48;
extern void BSFixedString_ctor(BSFixedString* string, const char* value);
extern void GetClassType_2_destroy_type_2();
extern int atexit_f(void (*callback)());

// src: RTTI for CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>; string identifies the node type.
template <>
const BSFixedString& CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetTypeName() const
{
    if (!(DAT_145ad8f48 & 1)) {
        DAT_145ad8f48 |= 1;
        BSFixedString_ctor(&DAT_145ad8f40, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8f40;
}
}   // namespace f4m_1410f69c0

// @f4 0x1410f6a10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f6a20 {
extern int DAT_145ad8f58;
extern unsigned char DAT_145ad8f50[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad8f58 & 1) == 0)
    {
        DAT_145ad8f58 = DAT_145ad8f58 | 1;
        BSFixedString_ctor(DAT_145ad8f50, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad8f50;
}
}   // namespace f4m_1410f6a20

// @f4 0x1410f6a70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f6a80 {
extern int DAT_145ad8f38;
extern unsigned char DAT_145ad8f30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad8f38 & 1) == 0)
    {
        DAT_145ad8f38 = DAT_145ad8f38 | 1;
        BSFixedString_ctor(DAT_145ad8f30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8f30;
}
}   // namespace f4m_1410f6a80

// @f4 0x1410f6ad0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f6ae0 {
extern int DAT_145ad8f68;
extern unsigned char DAT_145ad8f60[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad8f68 & 1) == 0)
    {
        DAT_145ad8f68 = DAT_145ad8f68 | 1;
        BSFixedString_ctor(DAT_145ad8f60, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8f60;
}
}   // namespace f4m_1410f6ae0

// @f4 0x1410f6b30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410f6b40 {
extern int DAT_145ad8f78;
extern unsigned char DAT_145ad8f70[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if ((DAT_145ad8f78 & 1) == 0)
    {
        DAT_145ad8f78 = DAT_145ad8f78 | 1;
        BSFixedString_ctor(DAT_145ad8f70, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8f70;
}
}   // namespace f4m_1410f6b40

// @f4 0x1410f6cb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410f6cc0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410f6cc0

// @f4 0x1410f6e80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410f6e90 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_5(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1410f6e90

// @f4 0x1410f6ec0
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_1410f6ed0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TransferStorage
{
    void* entries;
    uint32_t capacity;
};

struct TransferState
{
    uint32_t count;
};

struct TransferList
{
    TransferStorage storage;
    TransferState state;
};

extern volatile long DAT_145ad8f8c;
extern TransferList DAT_145ad8f90;
extern uint32_t DAT_145ad8fb0;

void BSTArrayHeapAllocator_ctor(TransferStorage* storage);
void BSTArrayBase_ctor(TransferState* state);
void QInstance_10_destroy_instance();
int atexit_f(void (*cleanup)());

struct InitializationWait
{
    uint32_t attempts;

    void Pause()
    {
        if (attempts < 10000)
        {
            ++attempts;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

TransferList* BSTSingletonImplicit_QInstance()
{
    long state = DAT_145ad8f8c;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_145ad8f8c, 1, 0);
        if (state == 1)
        {
            InitializationWait wait = { 0 };
            do
            {
                wait.Pause();
                state = DAT_145ad8f8c;
            } while (state == 1);
        }
    }

    if (!(DAT_145ad8fb0 & 1))
    {
        DAT_145ad8fb0 |= 1;
        BSTArrayHeapAllocator_ctor(&DAT_145ad8f90.storage);
        BSTArrayBase_ctor(&DAT_145ad8f90.state);
        atexit_f(QInstance_10_destroy_instance);
    }

    if (state == 0)
    {
        _mm_mfence();
        DAT_145ad8f8c = 2;
    }
    return &DAT_145ad8f90;
}
}   // namespace f4m_1410f6ed0

// @f4 0x1410f6f80
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_1410f6f90 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorContextMelee_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorContextMelee_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410f6f90

// @f4 0x1410f6fa0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f6fb0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_1410f6fb0

// @f4 0x1410f7080
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410f7090 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_4()
{
}
}   // namespace f4m_1410f7090

// @f4 0x1410f7090
// CombatBehaviorContext<CombatBehaviorContextMelee>::Update   combatbehaviorcontext.h:55
namespace f4m_1410f70a0 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Update()
{
}
}   // namespace f4m_1410f70a0

// @f4 0x1410f70a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBash_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70b0 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread1410f70b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70b0::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread1410f70b0* thread)
{
    CombatBehaviorBash_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70b0

// @f4 0x1410f70b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70c0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70c0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlock_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70c0 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread1410f70c0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70c0::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread1410f70c0* thread)
{
    CombatBehaviorBlock_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70c0

// @f4 0x1410f70c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlockAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70d0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410f70d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70d0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410f70d0* thread)
{
    CombatBehaviorBlockAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70d0

// @f4 0x1410f70d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlockThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70e0 {
    void CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1410f70e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70e0::CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1410f70e0* thread)
{
    CombatBehaviorBlockThreat_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70e0

// @f4 0x1410f70e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410f70f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f70f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorParry_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f70f0 {
    void CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410f70f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f70f0::CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410f70f0* thread)
{
    CombatBehaviorParry_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f70f0

// @f4 0x1410f70f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_1410f7100 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Block_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_1410f7100

// @f4 0x1410f7130
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Validate   combatbehaviortreenode.inl:319
namespace f4m_1410f7140 {
// CombatBehaviorTreeCreateContextNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410f7140

// @f4 0x1410f7140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7150 {
class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f7150

// @f4 0x1410f7150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7160 {
class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_1410f7160

// @f4 0x1410f7160
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7170 {
class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_1410f7170

// @f4 0x1410f7170
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7180 {
class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f7180

// @f4 0x1410f7180
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410f7190 {
class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410f7190

// @f4 0x142bebd70
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for '
namespace f4m_142bebd80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8f90;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad8f90.heap.data) {
        BSTArray_DestructItems(&DAT_145ad8f90, 0, DAT_145ad8f90.base.size);
        DAT_145ad8f90.heap.Deallocate();
        DAT_145ad8f90.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad8f90.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad8f90.heap);
}
}   // namespace f4m_142bebd80

// @f4 0x142bebde0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f40;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad8f40); }
}   // namespace f4m_142bebdf0

// @f4 0x142bebdf0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebe00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f50;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145ad8f50); }
}   // namespace f4m_142bebe00

// @f4 0x142bebe00
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebe10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f30;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ad8f30); }
}   // namespace f4m_142bebe10

// @f4 0x142bebe10
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebe20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f60;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145ad8f60); }
}   // namespace f4m_142bebe20

// @f4 0x142bebe20
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bebe30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8f70;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ad8f70); }
}   // namespace f4m_142bebe30
