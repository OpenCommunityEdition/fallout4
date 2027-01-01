#include "f4_common.h"
#include <float.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141169050
// BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>::Add<CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase>,AITi   bstarray.inl:629
namespace f4m_141169060 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_141169060

// @f4 0x1411690b0
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::Add<CombatAttackData *,float>   bstarray.inl:641
namespace f4m_1411690c0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte entry: an object pointer and a float weight.
struct WeightedEntry_1411690c0 {
    void* m_object;
    float m_weight;

    WeightedEntry_1411690c0(void* a_object, float a_weight) :
        m_object(a_object),
        m_weight(a_weight)
    {}
};

// A scrap array of such entries.
struct WeightedEntryArray_1411690c0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_3(void* a_object, float a_weight);
};

// Appends an entry built from a_object and a_weight (the array grows through the scrap allocator's functor) and
// returns its index; nothing is built when the array could not grow (index -1).
uint32_t WeightedEntryArray_1411690c0::BSTArray_Add_3(void* a_object, float a_weight)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(WeightedEntry_1411690c0));
    if (index != 0xFFFFFFFF)
        new (&static_cast<WeightedEntry_1411690c0*>(data)[index]) WeightedEntry_1411690c0(a_object, a_weight);
    return index;
}
}   // namespace f4m_1411690c0

// @f4 0x1411691f0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::AddMember<AITimer>   combatblackboard.inl:541
namespace f4m_141169200 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
	char pad14[0x4];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Elem2_0
{
	Arg1* p0;
};



void CombatStaticBlackboardMemberArray_AddMember(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->u18 + (unsigned int)auiArg2;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	apArg1->u10 = (v0 + 3) & 0xfffffffc;
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, apThis->k0.capacity, 8);
	Elem2_0* v3;
	v3 = (Elem2_0*)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)((Elem2_0*)apThis->k0.data);
	Elem2_0* v2 = (Elem2_0*)&v1[(unsigned __int64)((unsigned int)r0)];
	if (v2)
	{
	v2->p0 = apArg1;
	}
	v3 = (Elem2_0*)v1;
	}
	apThis->u18 = apThis->u18 + ((((v0 + 3) & 0xfffffffc) - v0) + 8);
}
}   // namespace f4m_141169200

// @f4 0x1411694a0
// CombatBehaviorStack::Allocate<CombatBehaviorSpecialAttack>   combatbehaviorstack.inl:74
namespace f4m_1411694b0 {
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
}   // namespace f4m_1411694b0

// @f4 0x141169810
// CombatBehaviorTree::CreateContext<CombatBehaviorContextMelee,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavior   combatbehaviortree.inl:205
namespace f4m_141169820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d71858[];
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
        *(void**)rbx = (void*)DAT_142d71858;
        *(void**)((char*)rbx + 0x28) = *(void**)apArg1;
        *(int*)((char*)rbx + 0x30) = *(int*)apArg2;
        return rbx;
    }
    return rbx;
}
}   // namespace f4m_141169820

// @f4 0x1411698a0
// CombatBehaviorTree::CreateObject<CombatBehaviorAttack>   combatbehaviortree.inl:100
namespace f4m_1411698b0 {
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

class CombatBehaviorAttack;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAttack>::Create();
}   // namespace f4m_1411698b0

// @f4 0x141169910
// CombatBehaviorTree::CreateObject<CombatBehaviorRetargetAttack>   combatbehaviortree.inl:100
namespace f4m_141169920 {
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

class CombatBehaviorRetargetAttack;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>::Create();
}   // namespace f4m_141169920

// @f4 0x141169980
// CombatBehaviorTree::CreateObject<CombatBehaviorSpecialAttack>   combatbehaviortree.inl:100
namespace f4m_141169990 {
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

class CombatBehaviorSpecialAttack;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::Create();
}   // namespace f4m_141169990

// @f4 0x1411699f0
// CombatBehaviorStack::Deallocate<CombatBehaviorAttack>   combatbehaviorstack.inl:138
namespace f4m_141169a00 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorAttack_scalar_deleting_destructor(uint8_t* data, uint8_t flag);

void CombatBehaviorStack_Deallocate(Object* object)
{
    CombatBehaviorAttack_scalar_deleting_destructor(object->data + (object->count - 0x18), 0);
    object->count += -0x18;
}
}   // namespace f4m_141169a00

// @f4 0x141169a20
// CombatBehaviorStack::Deallocate<CombatBehaviorContextMelee>   combatbehaviorstack.inl:138
namespace f4m_141169a30 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" void CombatBehaviorContextMelee_dtor(void* ptr);

extern "C" void CombatBehaviorStack_Deallocate_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = BSTSingletonImplicit_QInstance(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x70;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    CombatBehaviorContextMelee_dtor(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}
}   // namespace f4m_141169a30

// @f4 0x141169a60
// CombatBehaviorStack::Deallocate<CombatBehaviorRetargetAttack>   combatbehaviorstack.inl:138
namespace f4m_141169a70 {
// Byte-addressed stack of 0x18-byte records.
struct RecordStack
{
    char* data;
    uint32_t capacity;
    uint32_t used;

    void CombatBehaviorStack_Deallocate_3();
};

void CombatBehaviorRetargetAttack_scalar_deleting_destructor(void* record, int flags);

// Destroys the top record and pops it off the stack.
void RecordStack::CombatBehaviorStack_Deallocate_3()
{
    CombatBehaviorRetargetAttack_scalar_deleting_destructor(data + (used - 0x18), 0);
    used -= 0x18;
}
}   // namespace f4m_141169a70

// @f4 0x141169f90
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextMelee>   combatbehaviorstack.h:97
namespace f4m_141169fa0 {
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
}   // namespace f4m_141169fa0

// @f4 0x141169fb0
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextMelee>   combatbehaviorstack.h:50
namespace f4m_141169fc0 {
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
}   // namespace f4m_141169fc0

// @f4 0x14116a190
// AutoRegisterCreator<CombatMeleeDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatMeleeDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,51   bstcreatefactory.h:124
namespace f4m_14116a1a0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14116a1a0

// @f4 0x14116a1e0
// AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData,Co   bstfactory.h:205
namespace f4m_14116a1f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_14116a1f0

// @f4 0x14116a230
// BSScrapArray<BSTTuple<CombatAttackData *,float> >::BSScrapArray<BSTTuple<CombatAttackData *,float> >   bsscraparray.inl:35
namespace f4m_14116a240 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<CombatAttackData*,float>>: a BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>.
class BSTTupleCombatAttackDataFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatAttackDataFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatAttackDataFloatScrapArray* BSTTupleCombatAttackDataFloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
    return this;
}
}   // namespace f4m_14116a240

// @f4 0x14116a2a0
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14116a2b0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>
class BSTTupleCombatAttackDataFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatAttackDataFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatAttackDataFloatScrapBSTArray* BSTTupleCombatAttackDataFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
    return this;
}
}   // namespace f4m_14116a2b0

// @f4 0x14116a310
// BSTArray<CombatMeleeDebugData::AttackData,BSTArrayHeapAllocator>::BSTArray<CombatMeleeDebugData::AttackData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14116a320 {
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
}   // namespace f4m_14116a320

// @f4 0x14116a330
// BSTArray<CombatAttackData,BSTArrayHeapAllocator>::BSTArray<CombatAttackData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14116a340 {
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
}   // namespace f4m_14116a340

// @f4 0x14116a390
// CombatBehaviorContext<CombatBehaviorContextMelee>::CombatBehaviorContext<CombatBehaviorContextMelee>
namespace f4m_14116a3a0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14116a3a0

// @f4 0x14116a3b0
// CombatBehaviorEventSink<CombatBehaviorAttack,CombatMotionStateChangeEvent>::CombatBehaviorEventSink<CombatBehaviorAttack,CombatMotionStateChangeEvent>   combatbehaviorflowcontrol.inl:336
namespace f4m_14116a3c0 {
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
}   // namespace f4m_14116a3c0

// @f4 0x14116a430
// CombatBehaviorStaticBlackboard<CombatBehaviorContextMelee,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextMelee,CombatBehaviorContextBase>
namespace f4m_14116a440 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14116a440

// @f4 0x14116a450
// CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextMelee,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav   combatbehaviortreenode.h:363
namespace f4m_14116a460 {
// The vftable of the melee context-node specialization (src: RTTI).
extern "C" char DAT_142d71858[];

// Base constructor of CombatBehaviorTreeNode (src: RTTI); it ignores the two context arguments.
void CombatBehaviorTreeNode_ctor(void* self, void* source, void* context);

// CombatBehaviorTreeCreateContextNode2<...> layout (src: RTTI).
struct ContextNode {
    void* vtable;                    // +0x00
    unsigned char inherited[0x20];   // +0x08
    uint64_t sourceValue;            // +0x28
    uint32_t contextValue;           // +0x30
};

// Constructor of the melee context-node: install its vftable and copy the two context fields.
ContextNode* CombatBehaviorTreeCreateContextNode2_ctor(ContextNode* self, void* source, void* context) {
    CombatBehaviorTreeNode_ctor(self, source, context);
    self->vtable = DAT_142d71858;
    self->sourceValue = *(uint64_t*)source;
    self->contextValue = *(uint32_t*)context;
    return self;
}
}   // namespace f4m_14116a460

// @f4 0x14116a4a0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>
namespace f4m_14116a4b0 {
struct DispatchObject14116a4b0 { const void* dispatch; };
extern const char DAT_142d717f8[];
void CombatBehaviorTreeNode_ctor(DispatchObject14116a4b0* self);

DispatchObject14116a4b0* CombatBehaviorTreeCreateContextNode_ctor(DispatchObject14116a4b0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d717f8;
    return self;
}
}   // namespace f4m_14116a4b0

// @f4 0x14116a4d0
// CombatBehaviorTreeNodeObject<CombatBehaviorAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorAttack>
namespace f4m_14116a4e0 {
struct DispatchObject14116a4e0 { const void* dispatch; };
extern const char DAT_142d719d8[];
void CombatBehaviorTreeNode_ctor(DispatchObject14116a4e0* self);

DispatchObject14116a4e0* CombatBehaviorTreeNodeObject_ctor(DispatchObject14116a4e0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d719d8;
    return self;
}
}   // namespace f4m_14116a4e0

// @f4 0x14116a500
// CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>
namespace f4m_14116a510 {
struct DispatchObject14116a510 { const void* dispatch; };
extern const char DAT_142d71a98[];
void CombatBehaviorTreeNode_ctor(DispatchObject14116a510* self);

DispatchObject14116a510* CombatBehaviorTreeNodeObject_ctor_2(DispatchObject14116a510* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d71a98;
    return self;
}
}   // namespace f4m_14116a510

// @f4 0x14116a530
// CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>
namespace f4m_14116a540 {
// Constructor of CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>: runs the base constructor, installs the
// derived vtable in the object and returns the object.

extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d71918;

void* CombatBehaviorTreeNodeObject_ctor_3(void* self)
{
    CombatBehaviorTreeNode_ctor(self);
    *static_cast<void**>(self) = &DAT_142d71918;
    return self;
}
}   // namespace f4m_14116a540

// @f4 0x14116a560
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>
namespace f4m_14116a570 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d71978[];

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
    vftable = DAT_142d71978;
    return this;
}
}   // namespace f4m_14116a570

// @f4 0x14116a590
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>
namespace f4m_14116a5a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d71a38[];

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
    vftable = DAT_142d71a38;
    return this;
}
}   // namespace f4m_14116a5a0

// @f4 0x14116a5c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>
namespace f4m_14116a5d0 {
struct DispatchObject14116a5d0 { const void* dispatch; };
extern const char DAT_142d718b8[];
void CombatBehaviorTreeNode_ctor(DispatchObject14116a5d0* self);

DispatchObject14116a5d0* CombatBehaviorTreeNodeObjectBase_ctor_3(DispatchObject14116a5d0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d718b8;
    return self;
}
}   // namespace f4m_14116a5d0

// @f4 0x14116a880
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14116a890 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14116a890

// @f4 0x14116a8b0
// BSTArray<CombatMeleeDebugData::AttackData,BSTArrayHeapAllocator>::~BSTArray<CombatMeleeDebugData::AttackData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14116a8c0 {
struct FixedString
{
    const char* value;
};

struct NamedEntry
{
    FixedString name;
    uint8_t entryData[0x30];
};

struct NamedEntryArray
{
    NamedEntry* entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t size;
};

void BSFixedString_dtor(FixedString* name);
void BSTArrayHeapAllocator_Deallocate(NamedEntryArray* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(NamedEntryArray* array);

void BSTArray_dtor_2(NamedEntryArray* array)
{
    NamedEntry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->size;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_14116a8c0

// @f4 0x14116a990
// CombatBehaviorContext<CombatBehaviorContextMelee>::~CombatBehaviorContext<CombatBehaviorContextMelee>
namespace f4m_14116a9a0 {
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
}   // namespace f4m_14116a9a0

// @f4 0x14116a9f0
// CombatBehaviorEventSink<CombatBehaviorAttack,CombatMotionStateChangeEvent>::~CombatBehaviorEventSink<CombatBehaviorAttack,CombatMotionStateChangeEvent>   combatbehaviorflowcontrol.inl:349
namespace f4m_14116aa00 {
struct CombatState_14116aa00
{
    char pad00[0x68];
    void* dispatcher;               // 0x68
};

struct BehaviorContext_14116aa00
{
    char pad000[0x158];
    CombatState_14116aa00* state;   // 0x158
};

extern __declspec(thread) BehaviorContext_14116aa00* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_uiEventID;      // the event id

// The waiter's tag byte and its event sink (the sink sits at +1, so converting back subtracts 1).
struct WaiterTag_14116aa00
{
    char tag;
};

class EventSink_14116aa00
{
public:
    char sinkData;
};

class EventWaiter_14116aa00 : public WaiterTag_14116aa00, public EventSink_14116aa00
{
};

// A two-pointer handle (non-trivial, so it is returned through a hidden pointer).
class EventHandle_14116aa00
{
public:
    EventHandle_14116aa00(const EventHandle_14116aa00& other) : data(other.data), extra(other.extra) {}

    void* data;
    void* extra;
};

EventHandle_14116aa00 CombatPtr_ctor(BehaviorContext_14116aa00* context, EventWaiter_14116aa00* waiter);
void CombatEventSource_Unregister(void* dispatcher, uint32_t eventID, const EventHandle_14116aa00& handle);

// Registers the sink's waiter for the event with the thread's combat dispatcher.
void CombatBehaviorEventSink_dtor(EventSink_14116aa00* sink)
{
    BehaviorContext_14116aa00* context = CombatBehaviorController_pCurrentThread;
    EventWaiter_14116aa00* waiter = static_cast<EventWaiter_14116aa00*>(sink);
    void* dispatcher = context->state->dispatcher;
    CombatEventSource_Unregister(dispatcher, CombatEventT_uiEventID, CombatPtr_ctor(context, waiter));
}
}   // namespace f4m_14116aa00

// @f4 0x14116aa50
// CombatBehaviorStaticBlackboard<CombatBehaviorContextMelee,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextMelee,CombatBehaviorContextBase>
namespace f4m_14116aa60 {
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
}   // namespace f4m_14116aa60

// @f4 0x14116ab40
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee   combatblackboard.inl:601
namespace f4m_14116ab50 {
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

void CombatStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14116ab50

// @f4 0x14116abe0
// CombatBehaviorAttack::~CombatBehaviorAttack
namespace f4m_14116abf0 {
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
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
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
void CombatBehaviorAttack_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_14116abf0

// @f4 0x14116ac40
// CombatBehaviorRetargetAttack::~CombatBehaviorRetargetAttack
namespace f4m_14116ac50 {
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
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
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
void CombatBehaviorRetargetAttack_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_14116ac50

// @f4 0x14116aed0
// AutoRegisterCreator<CombatMeleeDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_14116aee0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116aee0

// @f4 0x14116af20
// AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_14116af30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116af30

// @f4 0x14116af70
// BSTDerivedCreator<CombatMeleeDebugData,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_14116af80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116af80

// @f4 0x14116afc0
// CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextMelee,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav
namespace f4m_14116afd0 {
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
}   // namespace f4m_14116afd0

// @f4 0x14116b020
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::`scalar deleting destructor'
namespace f4m_14116b030 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextMelee;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextMelee@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>* object, unsigned int flags)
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
}   // namespace f4m_14116b030

// @f4 0x14116b080
// CombatBehaviorTreeNodeObject<CombatBehaviorAttack>::`scalar deleting destructor'
namespace f4m_14116b090 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAttack>* object, unsigned int flags)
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
}   // namespace f4m_14116b090

// @f4 0x14116b0e0
// CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>::`scalar deleting destructor'
namespace f4m_14116b0f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorRetargetAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>* object, unsigned int flags)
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
}   // namespace f4m_14116b0f0

// @f4 0x14116b140
// CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::`scalar deleting destructor'
namespace f4m_14116b150 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorSpecialAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>* object, unsigned int flags)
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
}   // namespace f4m_14116b150

// @f4 0x14116b1a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::`scalar deleting destructor'
namespace f4m_14116b1b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* object, unsigned int flags)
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
}   // namespace f4m_14116b1b0

// @f4 0x14116b200
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::`scalar deleting destructor'
namespace f4m_14116b210 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorRetargetAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* object, unsigned int flags)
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
}   // namespace f4m_14116b210

// @f4 0x14116b260
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::`scalar deleting destructor'
namespace f4m_14116b270 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSpecialAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* object, unsigned int flags)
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
}   // namespace f4m_14116b270

// @f4 0x14116b380
// CombatMeleeDebugData::AttackData::`scalar deleting destructor'
namespace f4m_14116b390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* CombatMeleeDebugData_AttackData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14116b390

// @f4 0x14116b430
// CombatBehaviorAttack::`scalar deleting destructor'
namespace f4m_14116b440 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int CombatEventT_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorAttack;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct AttackListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct AttackListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct AttackContext {};
struct AttackListener
{
    ~AttackListener();
};

class CombatBehaviorAttack : public AttackContext, public AttackListener
{
public:
    void* CombatBehaviorAttack_scalar_deleting_destructor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorAttack* behavior);

inline AttackListener::~AttackListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorAttack* behavior = static_cast<CombatBehaviorAttack*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor(&listener, thread, behavior);
    source->Unregister(CombatEventT_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x14116b440 (scalar deleting destructor)
void* CombatBehaviorAttack::CombatBehaviorAttack_scalar_deleting_destructor(unsigned int flags)
{
    this->~CombatBehaviorAttack();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14116b440

// @f4 0x14116b4e0
// CombatBehaviorContextMelee::`scalar deleting destructor'
namespace f4m_14116b4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextMelee_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextMelee_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_14116b4f0

// @f4 0x14116b540
// CombatBehaviorRetargetAttack::`scalar deleting destructor'
namespace f4m_14116b550 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int CombatEventT_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorRetargetAttack;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct RetargetAttackListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct RetargetAttackListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct RetargetAttackContext {};
struct RetargetAttackListener
{
    ~RetargetAttackListener();
};

class CombatBehaviorRetargetAttack : public RetargetAttackContext, public RetargetAttackListener
{
public:
    void* CombatBehaviorRetargetAttack_scalar_deleting_destructor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorRetargetAttack* behavior);

inline RetargetAttackListener::~RetargetAttackListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorRetargetAttack* behavior = static_cast<CombatBehaviorRetargetAttack*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor(&listener, thread, behavior);
    source->Unregister(CombatEventT_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x14116b550 (scalar deleting destructor)
void* CombatBehaviorRetargetAttack::CombatBehaviorRetargetAttack_scalar_deleting_destructor(unsigned int flags)
{
    this->~CombatBehaviorRetargetAttack();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14116b550

// @f4 0x14116b6b0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Abort   combatbehaviortreenode.inl:287
namespace f4m_14116b6c0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14116b6c0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14116b6c0 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread14116b6c0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14116b6c0::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread14116b6c0* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14116b6c0

// @f4 0x14116b6c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14116b6d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14116b6d0

// @f4 0x14116b6f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14116b700 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14116b700

// @f4 0x14116b720
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14116b730 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14116b730

// @f4 0x14116b7a0
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14116b7b0 {
struct BSTTupleCombatAttackDataFloat;  // BSTTuple<CombatAttackData*,float>
class ScrapHeap;

// BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>
struct BSTTupleCombatAttackDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCombatAttackDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
}
}   // namespace f4m_14116b7b0

// @f4 0x14116b7e0
// BSTArray<CombatAttackData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14116b7f0 {
struct CombatAttackData;  // CombatAttackData

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatAttackDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CombatAttackData) */);
}
}   // namespace f4m_14116b7f0

// @f4 0x14116b870
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14116b880 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14116b880

// @f4 0x14116b8a0
// BSTArray<CombatMeleeDebugData::AttackData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14116b8b0 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_14116b8b0

// @f4 0x14116ba70
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase>::DeallocateBuffer   combatblackboard.inl:706
namespace f4m_14116ba80 {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer()
{
}
}   // namespace f4m_14116ba80

// @f4 0x14116ba80
// BSTDerivedCreator<CombatMeleeDebugData,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14116ba90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14116ba90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14116bab0
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14116bac0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14116bac0

// @f4 0x14116bac0
// BSTArray<CombatMeleeDebugData::AttackData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14116bad0 {
// CombatMeleeDebugData::AttackData (56 bytes)
struct CombatMeleeDebugData_AttackData {
    // CombatMeleeDebugData::AttackData::~AttackData  // src: modding community (Buffout 4 PDB)
    void BSFixedString_dtor();

    uint8_t bytes[56];
};

// BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>
struct CombatMeleeDebugData_AttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void CombatMeleeDebugData_AttackDataArray::DestructItems(uint32_t start, uint32_t count)
{
    CombatMeleeDebugData_AttackData* item = &static_cast<CombatMeleeDebugData_AttackData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSFixedString_dtor();
        ++item;
    }
}
}   // namespace f4m_14116bad0

// @f4 0x14116bd90
// CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14116bda0 {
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
void CombatBehaviorSpecialAttack_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorSpecialAttack_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_Enter_3(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    CombatBehaviorStack_CheckBuffer(stack, size);
    stack->size = size;
    CombatBehaviorSpecialAttack_Enter(stack->data + stack->frame);
}
}   // namespace f4m_14116bda0

// @f4 0x14116be80
// CombatBehaviorEventSink<CombatBehaviorAttack,CombatMotionStateChangeEvent>::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_14116be90 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorAttack_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorAttack_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace f4m_14116be90

// @f4 0x14116bed0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Exit   combatbehaviortreenode.inl:297
namespace f4m_14116bee0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Exit in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Exit)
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
}   // namespace f4m_14116bee0

// @f4 0x14116bf50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14116bf60 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack24 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void CombatBehaviorAttack_Exit(void* frame);                  // handles the current frame
void CombatBehaviorAttack_scalar_deleting_destructor(void* element, uint32_t flags);   // destroys a 24-byte element

// src: the function's name is not known. Runs CombatBehaviorAttack_Exit on the current frame, then pops the stack's last 24-byte
// element.
void CombatBehaviorTreeNodeObjectBase_Exit(void* owner, FramePopStack24* stack)
{
    CombatBehaviorAttack_Exit(stack->data + stack->frame);
    CombatBehaviorAttack_scalar_deleting_destructor(stack->data + static_cast<uint32_t>(stack->size - 0x18), 0);
    stack->size -= 0x18;
}
}   // namespace f4m_14116bf60

// @f4 0x14116bf90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14116bfa0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack24 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void CombatBehaviorAttack_Exit(void* frame);                  // handles the current frame
void CombatBehaviorRetargetAttack_scalar_deleting_destructor(void* element, uint32_t flags);   // destroys a 24-byte element

// src: the function's name is not known. Runs CombatBehaviorAttack_Exit on the current frame, then pops the stack's last 24-byte
// element.
void CombatBehaviorTreeNodeObjectBase_Exit_2(void* owner, FramePopStack24* stack)
{
    CombatBehaviorAttack_Exit(stack->data + stack->frame);
    CombatBehaviorRetargetAttack_scalar_deleting_destructor(stack->data + static_cast<uint32_t>(stack->size - 0x18), 0);
    stack->size -= 0x18;
}
}   // namespace f4m_14116bfa0

// @f4 0x14116bfd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14116bfe0 {
// src: RTTI - virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>.
// The class is not in include/ yet, so this unit declares only what this slot needs.

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();

    // Shrinks the node's 32-bit child counter (offset +0x0C) by four.
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_3(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_3(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_14116bfe0

// @f4 0x14116bfe0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_14116bff0 {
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
}   // namespace f4m_14116bff0

// @f4 0x14116c080
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14116c090 {
extern const char DAT_142d0bd58[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char DAT_145ad9a78[];
extern unsigned DAT_145ad9a80;

extern void BSFixedString_ctor(void* aString, const void* aSource);
extern void atexit_f(void (*aFunc)());
extern void GetClassType_2_destroy_type();  // dynamic atexit destructor for type  // src: PDB 1.10.155

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::GetClassType  // src: PDB 1.10.155
void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    unsigned guard = DAT_145ad9a80;
    if ((guard & 1) == 0) {
        DAT_145ad9a80 = guard | 1;
        BSFixedString_ctor(DAT_145ad9a78, DAT_142d0bd58);
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad9a78;
}
}   // namespace f4m_14116c090

// @f4 0x14116c0e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14116c0f0 {
extern int DAT_145ad9a90;
extern unsigned char DAT_145ad9a88[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad9a90 & 1) == 0)
    {
        DAT_145ad9a90 = DAT_145ad9a90 | 1;
        BSFixedString_ctor(DAT_145ad9a88, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad9a88;
}
}   // namespace f4m_14116c0f0

// @f4 0x14116c140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14116c150 {
extern int DAT_145ad9a70;
extern unsigned char DAT_145ad9a68[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad9a70 & 1) == 0)
    {
        DAT_145ad9a70 = DAT_145ad9a70 | 1;
        BSFixedString_ctor(DAT_145ad9a68, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad9a68;
}
}   // namespace f4m_14116c150

// @f4 0x14116c300
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_14116c310 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145ad9a78;
extern uint32_t DAT_145ad9a80;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());
void GetClassType_2_destroy_type();

const FixedString* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad9a80 & 1) == 0)
    {
        DAT_145ad9a80 |= 1;
        BSFixedString_ctor(&DAT_145ad9a78, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return &DAT_145ad9a78;
}
}   // namespace f4m_14116c310

// @f4 0x14116c360
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_14116c370 {
extern int DAT_145ad9a90;
extern unsigned char DAT_145ad9a88[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad9a90 & 1) == 0)
    {
        DAT_145ad9a90 = DAT_145ad9a90 | 1;
        BSFixedString_ctor(DAT_145ad9a88, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad9a88;
}
}   // namespace f4m_14116c370

// @f4 0x14116c3c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::GetType   combatbehaviortreenode.h:91
namespace f4m_14116c3d0 {
extern int DAT_145ad9a70;
extern unsigned char DAT_145ad9a68[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad9a70 & 1) == 0)
    {
        DAT_145ad9a70 = DAT_145ad9a70 | 1;
        BSFixedString_ctor(DAT_145ad9a68, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad9a68;
}
}   // namespace f4m_14116c3d0

// @f4 0x14116c420
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14116c430 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_14116c430

// @f4 0x14116c630
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14116c640 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14116c640

// @f4 0x14116c7b0
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14116c7c0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_14116c7c0

// @f4 0x14116c8c0
// BSTArray<BSTTuple<CombatAttackData *,float>,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14116c8d0 {
void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace f4m_14116c8d0

// @f4 0x14116c930
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_14116c940 {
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
}   // namespace f4m_14116c940

// @f4 0x14116c950
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14116c960 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorAttack_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorAttack_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_14116c960

// @f4 0x14116c970
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14116c980 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorAttack_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_2(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorAttack_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_14116c980

// @f4 0x14116c990
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14116c9a0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_3()
{
}
}   // namespace f4m_14116c9a0

// @f4 0x14116c9a0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_14116c9b0 {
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
}   // namespace f4m_14116c9b0

// @f4 0x14116ca80
// BSTArray<CombatMeleeDebugData::AttackData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14116ca90 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_2(void*, uint32_t, uint32_t);
void __fastcall BSFixedString_dtor(void*);
}

struct ArrElem {
    uint8_t data[0x38];
    __forceinline ~ArrElem() {
        BSFixedString_dtor(this);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x14116ca90
    bool BSTArray_SetSize(uint32_t newSize);
};

bool DynArray::BSTArray_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_2(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_14116ca90

// @f4 0x14116cb70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_14116cb80 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14116cb80 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14116cb80 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14116cb80* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14116cb80::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14116cb80* thread)
{
    CombatBehaviorAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14116cb80

// @f4 0x14116cb80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_14116cb90 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14116cb90 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14116cb90 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14116cb90* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14116cb90::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread14116cb90* thread)
{
    CombatBehaviorAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14116cb90

// @f4 0x14116cb90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::Update   combatbehaviortreenode.inl:38
namespace f4m_14116cba0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14116cba0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSpecialAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14116cba0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread14116cba0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14116cba0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread14116cba0* thread)
{
    CombatBehaviorSpecialAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14116cba0

// @f4 0x14116cba0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_14116cbb0 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Melee_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_14116cbb0

// @f4 0x14116cbd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Validate   combatbehaviortreenode.inl:319
namespace f4m_14116cbe0 {
// CombatBehaviorTreeCreateContextNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14116cbe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14116cbe0 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_Validate(const Other_14116cbe0* a_other);
};

bool Object_14116cbe0::CombatBehaviorTreeCreateContextNode_Validate(const Other_14116cbe0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14116cbe0

// @f4 0x14116cbe0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_14116cbf0 {
class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14116cbf0

// @f4 0x14116cbf0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_14116cc00 {
class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14116cc00

// @f4 0x14116cc00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::Validate   combatbehaviortreenode.h:89
namespace f4m_14116cc10 {
class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14116cc10

// @f4 0x14116cc10
// BSTArray<CombatAttackData,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_14116cc20 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_14116cc20 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin(Source_14116cc20* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_14116cc20

// @f4 0x14116cc30
// BSTArray<CombatAttackData,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_14116cc40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset << 4);
    }

    return dest;
}
}   // namespace f4m_14116cc40

// @f4 0x142becb30
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142becb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9a78;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad9a78); }
}   // namespace f4m_142becb40

// @f4 0x142becb40
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142becb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9a88;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad9a88); }
}   // namespace f4m_142becb50

// @f4 0x142becb50
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142becb60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9a68;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145ad9a68); }
}   // namespace f4m_142becb60
