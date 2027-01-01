#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "Setting.h"
#include <float.h>
#include "Actor.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x140889920
// CombatBehaviorStack::Allocate<CombatBehaviorGrenadeFlushTarget>   combatbehaviorstack.inl:74
namespace f4m_140889930 {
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
Cursor* CombatBehaviorStack_Allocate_3(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_140889930

// @f4 0x140889970
// CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrow>   combatbehaviorstack.inl:74
namespace f4m_140889980 {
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
Cursor* CombatBehaviorStack_Allocate_4(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_140889980

// @f4 0x1408899c0
// CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrowAtGroup>   combatbehaviorstack.inl:74
namespace f4m_1408899d0 {
// CombatBehaviorStack  // src: PDB 1.10.155
struct CombatBehaviorStack {
    unsigned __int8* pBuffer;    // +0x00
    unsigned int uiBufferSize;   // +0x08
    unsigned int uiSize;         // +0x0C

    // CombatBehaviorStack::ObjectPtr  // src: PDB 1.10.155
    struct ObjectPtr {
        CombatBehaviorStack* pStack;    // +0x00
        unsigned int uiPosition;        // +0x08
    };

    // CombatBehaviorStack::CheckBuffer  // src: PDB 1.10.155
    void CombatBehaviorStack_CheckBuffer(unsigned int uiRequiredSize);

    // CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrowAtGroup>  // src: PDB 1.10.155
    ObjectPtr CombatBehaviorStack_Allocate_5();
};

// Makes room for one more 4-byte slot on the behavior stack and returns an ObjectPtr
// that pins the stack and remembers the offset the new slot starts at.
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::CombatBehaviorStack_Allocate_5()
{
    unsigned int uiNewSize = uiSize + 4;
    CombatBehaviorStack_CheckBuffer(uiNewSize);
    CombatBehaviorStack::ObjectPtr result;
    result.pStack = this;
    result.uiPosition = uiSize;
    uiSize = uiNewSize;
    return result;
}
}   // namespace f4m_1408899d0

// @f4 0x140889b60
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cd   combatbehaviortree.inl:178
namespace f4m_140889b70 {
// Type from PDB 1.10.155: CombatBehaviorTreeNode, size 0x48
struct CombatBehaviorTreeNode // src: PDB 1.10.155
{
    uint64_t _vftable;      // +0x00
    char pad_0x08[0x20];    // +0x08
    uint64_t field_0x28;    // +0x28
    uint64_t field_0x30;    // +0x30
    uint64_t field_0x38;    // +0x38
    uint8_t field_0x40;     // +0x40 (bool flag)
    char pad_0x41[0x7];     // +0x41
};

struct CombatBehaviorExpression_Base // src: PDB 1.10.155
{
    uint64_t Value[3];
};

// Callee declarations
extern CombatBehaviorTreeNode *CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode *thisPtr);
extern void *MemoryManager_Allocate(void *cbuffer, size_t size, unsigned align, bool zero);
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);

// Globals from DECLS.txt
extern const unsigned char DAT_142d0d238[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

CombatBehaviorTreeNode *CombatBehaviorTree_CreateConditionalNode(CombatBehaviorExpression_Base *arCondition, bool abFail)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    CombatBehaviorTreeNode *node = (CombatBehaviorTreeNode *)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->_vftable = (uint64_t)DAT_142d0d238;
        node->field_0x28 = arCondition->Value[0];
        node->field_0x30 = arCondition->Value[1];
        node->field_0x38 = arCondition->Value[2];
        node->field_0x40 = abFail;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_140889b70

// @f4 0x140889ca0
// CombatBehaviorTree::CreateContext<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavi   combatbehaviortree.inl:195
namespace f4m_140889cb0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0cf98;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d0cf98;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_140889cb0

// @f4 0x140889d90
// CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeFlushTarget>   combatbehaviortree.inl:100
namespace f4m_140889da0 {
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

class CombatBehaviorGrenadeFlushTarget;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Create();
}   // namespace f4m_140889da0

// @f4 0x140889e00
// CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeThrow>   combatbehaviortree.inl:100
namespace f4m_140889e10 {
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

class CombatBehaviorGrenadeThrow;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Create();
}   // namespace f4m_140889e10

// @f4 0x140889e70
// CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeThrowAtGroup>   combatbehaviortree.inl:100
namespace f4m_140889e80 {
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

class CombatBehaviorGrenadeThrowAtGroup;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::Create();
}   // namespace f4m_140889e80

// @f4 0x140889ee0
// CombatBehaviorStack::Deallocate<CombatBehaviorContextGrenade>   combatbehaviorstack.inl:138
namespace f4m_140889ef0 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" void CombatBehaviorContextGrenade_dtor(void* ptr);

struct Cls_140889ef0 {
    void* data;
    uint32_t unk08;
    uint32_t offset;
};

extern "C" void CombatBehaviorStack_Deallocate(Cls_140889ef0* self)
{
    void* p = BSTSingletonImplicit_QInstance(self);
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    ebx = (ebx + 3) & 0xFFFFFFFCU;
    ebx += 0x30;
    uint32_t ecx = self->offset;
    ecx -= ebx;
    CombatBehaviorContextGrenade_dtor(reinterpret_cast<uint8_t*>(self->data) + ecx);
    self->offset -= (ebx + 3) & 0xFFFFFFFCU;
}
}   // namespace f4m_140889ef0

// @f4 0x14088a2e0
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextGrenade>   combatbehaviorstack.h:97
namespace f4m_14088a2f0 {
struct UnkStruct_14088d920 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14088d920* BSTSingletonImplicit_QInstance();

uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_14088d920* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace f4m_14088a2f0

// @f4 0x14088a300
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextGrenade>   combatbehaviorstack.h:50
namespace f4m_14088a310 {
struct UnkStruct_14088d920 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14088d920* BSTSingletonImplicit_QInstance();

uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_14088d920* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x30;
    return val;
}
}   // namespace f4m_14088a310

// @f4 0x14088adb0
// CombatBehaviorContext<CombatBehaviorContextGrenade>::CombatBehaviorContext<CombatBehaviorContextGrenade>
namespace f4m_14088adc0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14088adc0

// @f4 0x14088add0
// CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>::CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>   combatbehaviorflowcontrol.inl:336
namespace f4m_14088ade0 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_uiEventID;

void CombatPtr_ctor(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction;
    CombatEventSource_Register(context->manager->target, CombatEventT_uiEventID, &request);
    return object;
}
}   // namespace f4m_14088ade0

// @f4 0x14088af20
// CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade,CombatBehaviorContextBase>
namespace f4m_14088af30 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14088af30

// @f4 0x14088af40
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.h:224
namespace f4m_14088af50 {
extern void* DAT_142d0d238[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 3 words copied into the object.
struct CopiedWords3 {
    void* words[3];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView_14088af50 {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    void* copied2;  // 38
    bool flag;  // 40
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView_14088af50* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGrenade@@P81@EBAMXZ@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 3 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView_14088af50* CombatBehaviorTreeConditionalNode_ctor(CombatBehaviorTreeConditionalNodeView_14088af50* object, const CopiedWords3* words, bool flag)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d0d238;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->copied2 = words->words[2];
    object->flag = flag;
    return object;
}
}   // namespace f4m_14088af50

// @f4 0x14088aff0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBeh   combatbehaviortreenode.h:351
namespace f4m_14088b000 {
extern void* DAT_142d0cf98[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d0cf98;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_14088b000

// @f4 0x14088b030
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>
namespace f4m_14088b040 {
extern char DAT_142d0cf38;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0cf38;
    return object;
}
}   // namespace f4m_14088b040

// @f4 0x14088b060
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>
namespace f4m_14088b070 {
extern char DAT_142d0d118;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d118;
    return object;
}
}   // namespace f4m_14088b070

// @f4 0x14088b090
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>
namespace f4m_14088b0a0 {
extern char DAT_142d0d058;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_2(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d058;
    return object;
}
}   // namespace f4m_14088b0a0

// @f4 0x14088b0c0
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>
namespace f4m_14088b0d0 {
extern char DAT_142d0d1d8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_3(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d1d8;
    return object;
}
}   // namespace f4m_14088b0d0

// @f4 0x14088b0f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>
namespace f4m_14088b100 {
extern char DAT_142d0d0b8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0d0b8;
    return object;
}
}   // namespace f4m_14088b100

// @f4 0x14088b120
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>
namespace f4m_14088b130 {
extern char DAT_142d0cff8;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_2(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d0cff8;
    return object;
}
}   // namespace f4m_14088b130

// @f4 0x14088b150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>
namespace f4m_14088b160 {
// Behavior tree node wrapping the grenade-throw-at-group behavior.  src: RTTI
struct CombatGrenadeThrowAtGroupNode {
    const void* const* vtable;
};

// Vtable of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>.
extern const void* const DAT_142d0d178[];

void CombatBehaviorTreeNode_ctor(CombatGrenadeThrowAtGroupNode* node);

// Constructs the grenade-throw-at-group behavior node on top of its base.  src: RTTI
CombatGrenadeThrowAtGroupNode* CombatBehaviorTreeNodeObjectBase_ctor_3(CombatGrenadeThrowAtGroupNode* node)
{
    CombatBehaviorTreeNode_ctor(node);
    node->vtable = DAT_142d0d178;
    return node;
}
}   // namespace f4m_14088b160

// @f4 0x14088b2d0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Com
namespace f4m_14088b2e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatStaticBlackboardMemberArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14088b2e0

// @f4 0x14088b6f0
// CombatBehaviorContext<CombatBehaviorContextGrenade>::~CombatBehaviorContext<CombatBehaviorContextGrenade>
namespace f4m_14088b700 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorContext_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14088b700

// @f4 0x14088b750
// CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>::~CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>   combatbehaviorflowcontrol.inl:349
namespace f4m_14088b760 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_14088b760

// @f4 0x14088b7b0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade,CombatBehaviorContextBase>
namespace f4m_14088b7c0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14088b7c0

// @f4 0x14088b8d0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGre   combatblackboard.inl:601
namespace f4m_14088b8e0 {
struct FieldDescriptor;
struct FieldDispatch
{
    void* metadataMethods[4];
    void (*visit)(FieldDescriptor* descriptor, void* field);
};

struct FieldDescriptor
{
    FieldDispatch* dispatch;
    const char* name;
    uint32_t offset;
};

struct FieldArray
{
    FieldDescriptor** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct FieldOwner
{
    void CombatStaticBlackboard_dtor();
};

FieldArray* BSTSingletonImplicit_QInstance(FieldOwner* owner);

void FieldOwner::CombatStaticBlackboard_dtor()
{
    FieldArray* fields = BSTSingletonImplicit_QInstance(this);
    if (fields->count)
    {
        for (uint32_t index = 0; index < fields->count; ++index)
        {
            FieldDescriptor* descriptor = fields->entries[index];
            descriptor->dispatch->visit(descriptor, reinterpret_cast<unsigned char*>(this) + descriptor->offset);
        }
    }
}
}   // namespace f4m_14088b8e0

// @f4 0x14088b930
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Co
namespace f4m_14088b940 {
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
}   // namespace f4m_14088b940

// @f4 0x14088b990
// CombatBehaviorContextGrenade::~CombatBehaviorContextGrenade
namespace f4m_14088b9a0 {
extern unsigned CombatEventT_uiEventID;
extern unsigned tls_index;

struct CombatBehaviorThread;
struct CombatController;

struct CombatProjectileAimController
{
    virtual void unk00();
    virtual void DeleteThis() = 0;
    long m_uiRefCount; // +8  // src: PDB 1.10.155
};

struct WeaponInstanceData
{
    virtual void Release(int flags) = 0;
    long BSIntrusiveRefCounted; // +8  // src: PDB 1.10.155
};

struct CombatPtr
{
    void* ptr;
    void* extension;
};

struct CombatBehaviorThread
{
    char pad[0x158];
    CombatController* pController; // +0x158  // src: PDB 1.10.155
};

struct CombatController
{
    char pad[0x68];
    void* pCombatController; // +0x68  // src: PDB 1.10.155
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

CombatPtr* CombatPtr_ctor(CombatPtr* out, CombatBehaviorThread* thread, void* context);
void CombatEventSource_Unregister(void* controller, unsigned int eventId, const CombatPtr* combatPtr);

struct CombatBlackboardMember
{
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void apply(void* target) = 0;
    unsigned long long pad; // +8
    unsigned int field10; // +0x10
};

struct SingletonArray
{
    CombatBlackboardMember** pBuffer; // +0
    char pad[8];
    int iSize; // +0x10
};

SingletonArray* BSTSingletonImplicit_QInstance();

class CombatBehaviorContextGrenade
{
public:
    ~CombatBehaviorContextGrenade(); // src: PC_PDB_2019 0x14088b9a0
private:
    char gap0; // +0  // src: PDB 1.10.155
    char pad1[7];
    CombatProjectileAimController* spAimController; // +8  // src: PDB 1.10.155
    struct WeaponInstance
    {
        void* pObject;
        WeaponInstanceData* spInstanceData; // +8
    };
    WeaponInstance Weapon; // +0x10  // src: PDB 1.10.155
};

CombatBehaviorContextGrenade::~CombatBehaviorContextGrenade()
{
    WeaponInstanceData* instanceData = Weapon.spInstanceData;
    if (instanceData != nullptr)
    {
        unsigned int newRefCount = _InterlockedDecrement(&instanceData->BSIntrusiveRefCounted);
        if (newRefCount == 0)
            instanceData->Release(1);
    }

    CombatProjectileAimController* aimController = spAimController;
    if (aimController != nullptr)
    {
        unsigned int newRefCount = _InterlockedDecrement(&aimController->m_uiRefCount);
        if (newRefCount == 0)
            aimController->DeleteThis();
    }

    uintptr_t contextAddress = reinterpret_cast<uintptr_t>(this) + 1;
    unsigned int zero = 0;
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorContextGrenade* context;
    if (contextAddress != 0)
        context = reinterpret_cast<CombatBehaviorContextGrenade*>(contextAddress - 1);
    else
        context = reinterpret_cast<CombatBehaviorContextGrenade*>(zero);

    void* combatController = thread->pController->pCombatController;
    CombatPtr combatPtr;
    CombatPtr* result = CombatPtr_ctor(&combatPtr, thread, context);
    CombatEventSource_Unregister(combatController, CombatEventT_uiEventID, result);

    SingletonArray* array = BSTSingletonImplicit_QInstance();
    bool hasMembers = array->iSize != 0;
    if (hasMembers)
    {
        for (unsigned int memberIndex = 0; memberIndex < (unsigned int)array->iSize; ++memberIndex)
        {
            CombatBlackboardMember* member = array->pBuffer[memberIndex];
            char* target = &this->gap0 + member->field10;
            member->apply(target);
        }
    }
}
}   // namespace f4m_14088b9a0

// @f4 0x14088bcf0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb
namespace f4m_14088bd00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_14088bd00

// @f4 0x14088bdb0
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBeh
namespace f4m_14088bdc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode1_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_14088bdc0

// @f4 0x14088be10
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::`scalar deleting destructor'
namespace f4m_14088be20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_14088be20

// @f4 0x14088be70
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::`scalar deleting destructor'
namespace f4m_14088be80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_14088be80

// @f4 0x14088bed0
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::`scalar deleting destructor'
namespace f4m_14088bee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_14088bee0

// @f4 0x14088bf30
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::`scalar deleting destructor'
namespace f4m_14088bf40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_14088bf40

// @f4 0x14088bf90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::`scalar deleting destructor'
namespace f4m_14088bfa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_14088bfa0

// @f4 0x14088bff0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::`scalar deleting destructor'
namespace f4m_14088c000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_14088c000

// @f4 0x14088c050
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::`scalar deleting destructor'
namespace f4m_14088c060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_14088c060

// @f4 0x14088c170
// CombatBehaviorContextGrenade::`scalar deleting destructor'
namespace f4m_14088c180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextGrenade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextGrenade_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextGrenade_dtor(apArg1, apArg2);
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
}   // namespace f4m_14088c180

// @f4 0x14088c240
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Abort   combatbehaviortreenode.inl:287
namespace f4m_14088c250 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorContext_Abort(unsigned __int64, Ptr*);
void CombatBehaviorTreeCreateContextNode_Abort(int, Ptr* p) { CombatBehaviorContext_Abort(p->m_off + p->m_base, p); }
}   // namespace f4m_14088c250

// @f4 0x14088c250
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14088c260 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14088c260

// @f4 0x14088c280
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14088c290 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_2()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14088c290

// @f4 0x14088c2b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14088c2c0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_3()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14088c2c0

// @f4 0x14088c790
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBeh   combatbehaviortreenode.inl:379
namespace f4m_14088c7a0 {
class CombatBehaviorContextGrenade;
class CombatBehaviorEquipContext;
class CombatInventoryItem;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;

template <class T>
class NiPointer;

template <class T, class Func>
class CombatBehaviorMemberFunc;

template <class Func>
class CombatBehaviorExpression {
public:
    uint64_t func;
};

class CombatBehaviorStack {
public:
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    ObjectPtr CombatBehaviorStack_Allocate_2(const void* expr);

    template <class T>
    void Push(const T& value);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

template <class T>
inline void CombatBehaviorStack::Push(const T& value) {
    uint32_t newSize = size + sizeof(T);
    CombatBehaviorStack_CheckBuffer(newSize);
    char* dest = data + size;
    size = newSize;
    *reinterpret_cast<T*>(dest) = value;
}

struct CombatBehaviorNodeFrame {
    CombatBehaviorTreeNode* node;
    uint32_t stackOffset;
};

class CombatBehaviorThread {
public:
    void CombatBehaviorThread_Descend(uint32_t childIndex);

    CombatBehaviorStack stack;
    uint32_t frameCapacity;
    uint32_t unk14;
    CombatBehaviorNodeFrame inlineFrames[16];
    BSTArrayBase frameCount;
    uint32_t unk11C;
    uint32_t stackFrameOffset;
    uint32_t unk124;
    CombatBehaviorStack::ObjectPtr currentContext;
    CombatBehaviorTreeNode* currentNode;
    CombatBehaviorTreeNode* previousNode;
    uint32_t mode;
    uint32_t status;
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void* GetName();
    virtual void Enter(CombatBehaviorThread* thread);

    uint64_t name;
    CombatBehaviorTreeNode* parent;
    CombatBehaviorTreeNode** children;
    uint32_t childCount;
    uint32_t unk24;
};

class CombatBehaviorTreeCreateContextNodeBase : public CombatBehaviorTreeNode {
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase {
};

template <class Context, class Expr>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeCreateContextNode<Context> {
public:
    virtual void Enter(CombatBehaviorThread* thread);

    Expr expr;
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<
    CombatBehaviorEquipContext,
    const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> >
    GrenadeItemExpr;

// Allocates the grenade context on the thread's stack, pushes the previous context, and descends into child 0.
// src: RTTI (CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, ...>, vtable slot 2)
template <>
void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, GrenadeItemExpr>::Enter(
    CombatBehaviorThread* thread) {
    thread->stack.CombatBehaviorStack_Allocate_2(&expr);
    thread->stack.Push(thread->currentContext);

    CombatBehaviorStack::ObjectPtr ref;
    ref.stack = &thread->stack;
    ref.offset = thread->frameCount.size - 1;
    thread->currentContext = ref;

    if (thread->mode != 1) {
        thread->CombatBehaviorThread_Descend(0);
    }
}
}   // namespace f4m_14088c7a0

// @f4 0x14088c900
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14088c910 {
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
class CombatBehaviorGrenadeFlushTarget {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorGrenadeFlushTarget::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGrenadeFlushTarget_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorGrenadeFlushTarget::Context>();
    thread->GetObject<CombatBehaviorGrenadeFlushTarget>()->CombatBehaviorGrenadeFlushTarget_Enter();
}
}   // namespace f4m_14088c910

// @f4 0x14088c940
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14088c950 {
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
class CombatBehaviorGrenadeThrow {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorGrenadeThrow::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGrenadeThrow_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorGrenadeThrow::Context>();
    thread->GetObject<CombatBehaviorGrenadeThrow>()->CombatBehaviorGrenadeThrow_Enter();
}
}   // namespace f4m_14088c950

// @f4 0x14088c980
// CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14088c990 {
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
void CombatBehaviorGrenadeThrowAtGroup_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorGrenadeThrowAtGroup_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_Enter(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    CombatBehaviorStack_CheckBuffer(stack, size);
    stack->size = size;
    CombatBehaviorGrenadeThrowAtGroup_Enter(stack->data + stack->frame);
}
}   // namespace f4m_14088c990

// @f4 0x14088c9c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_14088c9d0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextGrenade behaviors run in.  src: RTTI
class CombatBehaviorContextGrenade {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextGrenade* context = object.Get<CombatBehaviorContextGrenade>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_14088c9d0

// @f4 0x14088ca40
// CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_14088ca50 {
struct SerializedBuffer;
struct ObjectData;
struct LoadParameters;

struct DataReference
{
    SerializedBuffer* buffer;
    uint32_t offset;

    void CombatBehaviorEventSink_EvalBehaviorFunction(LoadParameters* parameters);
};

struct ScopedBufferContext
{
    SerializedBuffer* previous;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ScopedBufferContext* context, SerializedBuffer* buffer);
void AutoSetCurrentCombatBehaviorThread_dtor(ScopedBufferContext* context);
ObjectData* CombatPtr_GetObjectA(DataReference* reference);
void CombatBehaviorContextGrenade_ProcessEvent(ObjectData* object, LoadParameters* parameters);

void DataReference::CombatBehaviorEventSink_EvalBehaviorFunction(LoadParameters* parameters)
{
    ScopedBufferContext context;
    AutoSetCurrentCombatBehaviorThread_ctor(&context, buffer);
    CombatBehaviorContextGrenade_ProcessEvent(CombatPtr_GetObjectA(this), parameters);
    AutoSetCurrentCombatBehaviorThread_dtor(&context);
}
}   // namespace f4m_14088ca50

// @f4 0x14088caa0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Exit   combatbehaviortreenode.inl:297
namespace f4m_14088cab0 {
class CombatBehaviorContextBase;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorContextGrenade
{
public:
    ~CombatBehaviorContextGrenade();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x30;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14088cab0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextGrenade>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_14088cab0

// @f4 0x14088cc70
// CombatBehaviorContext<CombatBehaviorContextGrenade>::Fail   combatbehaviorcontext.inl:35
namespace f4m_14088cc80 {
struct ScrapStackEntry_14088cc80
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_14088cc80
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_14088cc80* heap;
        ScrapStackEntry_14088cc80 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_14088cc80* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_14088cc80& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_14088cc80
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_14088cc80 entries; // 010
};

__declspec(thread) extern ScrapStack_14088cc80* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_14088cc80* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_14088cc80* stack);
void CombatBehaviorThread_Abort(ScrapStack_14088cc80* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_14088cc80* stack = CombatBehaviorController_pCurrentThread;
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
}   // namespace f4m_14088cc80

// @f4 0x14088cce0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_14088ccf0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_14088ccf0

// @f4 0x14088cee0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.h:231
namespace f4m_14088cef0 {
extern int DAT_145a5ca58;
extern unsigned char DAT_145a5ca50[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145a5ca58 & 1) == 0)
    {
        DAT_145a5ca58 = DAT_145a5ca58 | 1;
        BSFixedString_ctor(DAT_145a5ca50, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145a5ca50;
}
}   // namespace f4m_14088cef0

// @f4 0x14088cfa0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14088cfb0 {
extern int DAT_145a5ca38;
extern unsigned char DAT_145a5ca30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145a5ca38 & 1) == 0)
    {
        DAT_145a5ca38 = DAT_145a5ca38 | 1;
        BSFixedString_ctor(DAT_145a5ca30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145a5ca30;
}
}   // namespace f4m_14088cfb0

// @f4 0x14088d000
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14088d010 {
struct FixedString;
extern FixedString DAT_145a5ca20;
extern uint32_t DAT_145a5ca28;
extern void GetClassType_2_destroy_type_4();

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());

const FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    const FixedString* result;
    if ((DAT_145a5ca28 & 1) == 0)
    {
        DAT_145a5ca28 |= 1;
        FixedString* typeName = &DAT_145a5ca20;
        BSFixedString_ctor(typeName, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
        result = typeName;
    }
    else
        result = &DAT_145a5ca20;
    return result;
}
}   // namespace f4m_14088d010

// @f4 0x14088d060
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14088d070 {
extern int DAT_145a5ca48;
extern unsigned char DAT_145a5ca40[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145a5ca48 & 1) == 0)
    {
        DAT_145a5ca48 = DAT_145a5ca48 | 1;
        BSFixedString_ctor(DAT_145a5ca40, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145a5ca40;
}
}   // namespace f4m_14088d070

// @f4 0x14088d1b0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_14088d1c0 {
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
}   // namespace f4m_14088d1c0

// @f4 0x14088d230
// CombatBehaviorContext<CombatBehaviorContextGrenade>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_14088d240 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_GetObjectExtraSize(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance(source)->size + 3) & ~3u;
}
}   // namespace f4m_14088d240

// @f4 0x14088d260
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.h:230
namespace f4m_14088d270 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145a5ca50;
extern uint32_t DAT_145a5ca58; // initialisation flags of the function-local name object

void BSFixedString_ctor(NodeName* name, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_6();

NodeName* CombatBehaviorTreeConditionalNode_GetType()
{
    if (!(DAT_145a5ca58 & 1))
    {
        DAT_145a5ca58 |= 1;
        BSFixedString_ctor(&DAT_145a5ca50, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return &DAT_145a5ca50;
}
}   // namespace f4m_14088d270

// @f4 0x14088d320
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetType   combatbehaviortreenode.h:91
namespace f4m_14088d330 {
extern int DAT_145a5ca38;
extern unsigned char DAT_145a5ca30[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145a5ca38 & 1) == 0)
    {
        DAT_145a5ca38 = DAT_145a5ca38 | 1;
        BSFixedString_ctor(DAT_145a5ca30, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145a5ca30;
}
}   // namespace f4m_14088d330

// @f4 0x14088d380
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetType   combatbehaviortreenode.h:91
namespace f4m_14088d390 {
extern int DAT_145a5ca28;
extern unsigned char DAT_145a5ca20[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145a5ca28 & 1) == 0)
    {
        DAT_145a5ca28 = DAT_145a5ca28 | 1;
        BSFixedString_ctor(DAT_145a5ca20, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145a5ca20;
}
}   // namespace f4m_14088d390

// @f4 0x14088d3e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetType   combatbehaviortreenode.h:91
namespace f4m_14088d3f0 {
extern int DAT_145a5ca48;
extern unsigned char DAT_145a5ca40[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145a5ca48 & 1) == 0)
    {
        DAT_145a5ca48 = DAT_145a5ca48 | 1;
        BSFixedString_ctor(DAT_145a5ca40, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145a5ca40;
}
}   // namespace f4m_14088d3f0

// @f4 0x14088d640
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14088d650 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d650

// @f4 0x14088d670
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14088d680 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_2(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d680

// @f4 0x14088d6a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14088d6b0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14088d6b0

// @f4 0x14088d830
// CombatBehaviorContextGrenade::QAimController   combatbehaviorrangedgrenade.h:58
namespace f4m_14088d840 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatBehaviorContextGrenade_QAimController(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_14088d840

// @f4 0x14088d8c0
// CombatBehaviorContextGrenade::QExplosionRadius   combatbehaviorrangedgrenade.h:59
namespace f4m_14088d8d0 {
// src: reasoned name. An object with a float field at +0x24.
struct FieldHolder_f32_24 {
    char unk00[0x24];
    float field;  // 24
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatBehaviorContextGrenade_QExplosionRadius(const FieldHolder_f32_24* holder)
{
    return holder->field;
}
}   // namespace f4m_14088d8d0

// @f4 0x14088d910
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_14088d920 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_14088d920 {
    SingletonArray_14088d920() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145a5c9f4;
extern uint32_t DAT_145a5ca18;
extern SingletonArray_14088d920 DAT_145a5c9f8;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_14088d920* GetSingletonArray_14088d920()
{
    long state = DAT_145a5c9f4;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145a5c9f4, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145a5c9f4;
            } while (state == 1);
        }
    }
    if (!(DAT_145a5ca18 & 1)) {
        DAT_145a5ca18 |= 1;
        DAT_145a5c9f8.SingletonArray_14088d920::SingletonArray_14088d920();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145a5c9f4 = 2;
    }
    return &DAT_145a5c9f8;
}
}   // namespace f4m_14088d920

// @f4 0x14088ddd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_14088dde0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorContextGrenade_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorContextGrenade_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_14088dde0

// @f4 0x14088ddf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14088de00 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_14088de00

// @f4 0x14088de00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14088de10 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_2()
{
}
}   // namespace f4m_14088de10

// @f4 0x14088de10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14088de20 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_3()
{
}
}   // namespace f4m_14088de20

// @f4 0x14088de20
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_14088de30 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_14088de30

// @f4 0x14088e1b0
// CombatBehaviorContext<CombatBehaviorContextGrenade>::Update   combatbehaviorcontext.h:55
namespace f4m_14088e1c0 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Update()
{
}
}   // namespace f4m_14088e1c0

// @f4 0x14088e1c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Update   combatbehaviortreenode.inl:38
namespace f4m_14088e1d0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1d0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1d0 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14088e1d0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1d0::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14088e1d0* thread)
{
    CombatBehaviorGrenadeThrow_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1d0

// @f4 0x14088e1d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Update   combatbehaviortreenode.inl:38
namespace f4m_14088e1e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1e0 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14088e1e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1e0::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14088e1e0* thread)
{
    CombatBehaviorGrenadeThrow_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1e0

// @f4 0x14088e1e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Update   combatbehaviortreenode.inl:38
namespace f4m_14088e1f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14088e1f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGrenadeThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14088e1f0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread14088e1f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14088e1f0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread14088e1f0* thread)
{
    CombatBehaviorGrenadeThrow_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14088e1f0

// @f4 0x14088e1f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_14088e200 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Grenade_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_14088e200

// @f4 0x14088e220
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Comb   combatbehaviortreenode.inl:231
namespace f4m_14088e230 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14088e230

// @f4 0x14088e240
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Validate   combatbehaviortreenode.inl:319
namespace f4m_14088e250 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_Validate(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_Validate(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14088e250

// @f4 0x14088e250
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Validate   combatbehaviortreenode.h:89
namespace f4m_14088e260 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_14088e260

// @f4 0x14088e260
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Validate   combatbehaviortreenode.h:89
namespace f4m_14088e270 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_2(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_14088e270

// @f4 0x14088e270
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Validate   combatbehaviortreenode.h:89
namespace f4m_14088e280 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_3(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace f4m_14088e280

// @f4 0x142bc52e0
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for
namespace f4m_142bc52f0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a5c9f8;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145a5c9f8.heap.data) {
        BSTArray_DestructItems_2(&DAT_145a5c9f8, 0, DAT_145a5c9f8.base.size);
        DAT_145a5c9f8.heap.Deallocate();
        DAT_145a5c9f8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a5c9f8.base);
    BSTArrayHeapAllocator_dtor(&DAT_145a5c9f8.heap);
}
}   // namespace f4m_142bc52f0

// @f4 0x142bc5360
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade,float (__cdecl Com
namespace f4m_142bc5370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca50;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145a5ca50); }
}   // namespace f4m_142bc5370

// @f4 0x142bc5380
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc5390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca30;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145a5ca30); }
}   // namespace f4m_142bc5390

// @f4 0x142bc5390
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc53a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca20;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145a5ca20); }
}   // namespace f4m_142bc53a0

// @f4 0x142bc53a0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bc53b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5ca40;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145a5ca40); }
}   // namespace f4m_142bc53b0
