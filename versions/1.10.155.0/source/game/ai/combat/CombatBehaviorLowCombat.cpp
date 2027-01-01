#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <float.h>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14115bba0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14115bbb0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14115bbb0

// @f4 0x14115bbc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14115bbd0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14115bbd0

// @f4 0x14115bc00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14115bc10 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14115bc10

// @f4 0x14115bc10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14115bc20 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14115bc20

// @f4 0x14115bc60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14115bc70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14115bc70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14115bc70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14115bc70* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14115bc70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry14115bc70** item)
{
    EntryManager14115bc70* manager = DAT_1458cd0a0;
    Entry14115bc70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14115bc70

// @f4 0x14115c030
// CombatBehaviorPursueTarget::Update   combatbehaviorlowcombat.cpp:80
namespace f4m_14115c040 {
struct CombatBehaviorThread;

// src: PDB 1.10.155 (CombatBehaviorThread::Ascend)
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

struct CombatPath
{
	virtual void VFunc00();
	virtual void VFunc08();
	virtual void VFunc10();
	virtual void VFunc18();
	virtual void VFunc20();
	virtual void Update(); // 0x28
	char pad08[0x0C];
	int eState; // 0x14
};

struct CombatBehaviorPursueTarget
{
	CombatPath* path; // NiPointer<CombatPath> spPath, src: PDB 1.10.155
};

// src: PDB 1.10.155 (CombatBehaviorPursueTarget::Update)
void CombatBehaviorPursueTarget_Update(CombatBehaviorPursueTarget* self)
{
	self->path->Update();
	if ((unsigned int)(self->path->eState - 1) > 3)
	{
		extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
		CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
	}
}
}   // namespace f4m_14115c040

// @f4 0x14115c0b0
// CombatBehaviorPursueTarget::LoadGame   combatbehaviorlowcombat.cpp:99
namespace f4m_14115c0c0 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res14115c0c0 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder14115c0c0 {
    Res14115c0c0* ptr;       // +0x00
};

extern "C" Res14115c0c0* CombatObjectT_Load(Res14115c0c0*);

void CombatBehaviorPursueTarget_LoadGame(Holder14115c0c0* self, Res14115c0c0* p)
{
    Res14115c0c0* np = CombatObjectT_Load(p);
    Res14115c0c0* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_14115c0c0

// @f4 0x14115c140
// <lambda_e0e23801d16c659495f7ad6ca16c3da0>::operator()   combatpathingrequest.h:70
namespace f4m_14115c150 {
struct Node_14115c150
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14115c150* a_node, Node_14115c150* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_14115c150
{
    Node_14115c150* node;
};

uint32_t lambda_e0e23801_op_call(NodeRef_14115c150* a_this, Node_14115c150* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14115c150

// @f4 0x14115c1b0
// <lambda_c48594d84ea1cfe973892e98eea48fda>::operator()   combatpathingrequest.h:71
namespace f4m_14115c1c0 {
struct Node_14115c1c0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14115c1c0* a_node, Node_14115c1c0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_14115c1c0
{
    Node_14115c1c0* node;
};

uint32_t lambda_c48594d8_op_call(NodeRef_14115c1c0* a_this, Node_14115c1c0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14115c1c0

// @f4 0x14115c220
// <lambda_9bdb7ca2132e98641595284467a626f7>::operator()   combatpathingrequest.h:72
namespace f4m_14115c230 {
struct Node_14115c230 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_14115c230)(Node_14115c230*, Node_14115c230*);
extern PredFn_14115c230** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_9bdb7ca2_op_call(Node_14115c230** a, Node_14115c230* b) {
    if ((b->flags & 0x80) != 0) {
        Node_14115c230* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14115c230

// @f4 0x14115c9d0
// <lambda_c7c7943047f8a39c97d6c0d0ea6b70a7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14115c9e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c7c79430_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14115c9e0

// @f4 0x14115ca50
// <lambda_6e8edd801ad6ad29935512c0988c9224>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14115ca60 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6e8edd80_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14115ca60

// @f4 0x14115cae0
// <lambda_5ae8a7b069c80e152ed606e802452b14>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14115caf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5ae8a7b0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14115caf0

// @f4 0x14115cb00
// <lambda_5ae8a7b069c80e152ed606e802452b14>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14115cb10 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_5ae8a7b0(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14115cb10

// @f4 0x14115cb50
// <lambda_1a5629dd7809af71778579f092c3152f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14115cb60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1a5629dd_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14115cb60

// @f4 0x14115cba0
// <lambda_1a5629dd7809af71778579f092c3152f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14115cbb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1a5629dd(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14115cbb0

// @f4 0x14115ccd0
// CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (__cdecl*)(TESObjectREFR const *,TESObjectREFR const *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree:   combatbehaviorexpression.h:63
namespace f4m_14115cce0 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* aSub);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* aSub);

struct Self
{
    float (*m_pfn0)(void* a1, void* a2);
    char m_sub8[0x08];
    float m_f10;
};

int CombatBehaviorExpression_op_lessunsigned(Self* self)
{
    void* a = CombatBehaviorTree_CombatBehaviorTarget_op_convert((char*)self + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_op_convert((char*)self + 8);
    float r = self->m_pfn0(b, a);
    return !(r >= self->m_f10);
}
}   // namespace f4m_14115cce0

// @f4 0x14115cd70
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup,bool (__cdecl CombatGroup::*)(void)const> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_14115cd80 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatGroup(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorController_GetCurrentCombatGroup(owner).
uint32_t CombatBehaviorExpression_op_lessunsigned_2(OwnerCallbackHolder* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatGroup(owner));
}
}   // namespace f4m_14115cd80

// @f4 0x14115cd90
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_14115cda0 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorController_GetCurrentCombatState(owner).
uint32_t CombatBehaviorExpression_op_lessunsigned_3(OwnerCallbackHolder* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner));
}
}   // namespace f4m_14115cda0

// @f4 0x14115cdb0
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController,bool (__cdecl CombatController::*)(Actor *)const,CombatBehaviorTree::CombatBehaviorAttacker>,OpNot> >:   combatbehaviorexpression.h:63
namespace f4m_14115cdc0 {
uint64_t CombatBehaviorController_GetCurrentCombatController();
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_op_convert(uint64_t);
typedef uint64_t (*MemberCallback14115cdc0_24)(uint64_t, uint64_t);

uint32_t CombatBehaviorExpression_op_lessunsigned_4(uint64_t arg1)
{
    const uint64_t callResult131 = CombatBehaviorController_GetCurrentCombatController();
    const uint64_t callResult251 = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14115cdc0_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace f4m_14115cdc0

// @f4 0x14115cdf0
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_14115ce00 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct NegatedCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(NegatedCallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorController_GetCurrentCombatState(owner), else 0.
uint32_t CombatBehaviorExpression_op_lessunsigned_5(NegatedCallbackOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner)) ? 0 : 1;
}
}   // namespace f4m_14115ce00

// @f4 0x14115ce20
// CombatBehaviorMemberFunc1<CombatController,bool (__cdecl CombatController::*)(Actor *)const,CombatBehaviorTree::CombatBehaviorAttacker>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:157
namespace f4m_14115ce30 {
uint64_t CombatBehaviorController_GetCurrentCombatController();
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_op_convert(uint64_t);
typedef uint64_t (*MemberCallback14115ce30_24)(uint64_t, uint64_t);

uint32_t CombatBehaviorMemberFunc1_op_lessunsigned(uint64_t arg1)
{
    const uint64_t callResult131 = CombatBehaviorController_GetCurrentCombatController();
    const uint64_t callResult251 = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14115ce30_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(callResult361));
}
}   // namespace f4m_14115ce30

// @f4 0x14115ce60
// CombatBehaviorMemberFunc<CombatGroup,bool (__cdecl CombatGroup::*)(void)const>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_14115ce70 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatGroup(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorController_GetCurrentCombatGroup(owner).
uint32_t CombatBehaviorMemberFunc_op_lessunsigned(OwnerCallbackHolder* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatGroup(owner));
}
}   // namespace f4m_14115ce70

// @f4 0x14115ce80
// CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_14115ce90 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorController_GetCurrentCombatState(owner).
uint32_t CombatBehaviorMemberFunc_op_lessunsigned_2(OwnerCallbackHolder* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner));
}
}   // namespace f4m_14115ce90

// @f4 0x14115cea0
// CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController,bool (__cdecl CombatController::*)(Actor *)const,CombatBehaviorTree::CombatBehaviorAttacker>,OpNot>::operator<unsigned int> uns   combatbehaviorexpression.h:50
namespace f4m_14115ceb0 {
uint64_t CombatBehaviorController_GetCurrentCombatController();
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_op_convert(uint64_t);
typedef uint64_t (*MemberCallback14115ceb0_24)(uint64_t, uint64_t);

uint32_t CombatBehaviorUnaryExpression_op_lessunsigned(uint64_t arg1)
{
    const uint64_t callResult131 = CombatBehaviorController_GetCurrentCombatController();
    const uint64_t callResult251 = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14115ceb0_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace f4m_14115ceb0

// @f4 0x14115cee0
// CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:50
namespace f4m_14115cef0 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct NegatedCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(NegatedCallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorController_GetCurrentCombatState(owner), else 0.
uint32_t CombatBehaviorUnaryExpression_op_lessunsigned_2(NegatedCallbackOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner)) ? 0 : 1;
}
}   // namespace f4m_14115cef0

// @f4 0x14115cf10
// CombatBehaviorFunc2<float (__cdecl*)(TESObjectREFR const *,TESObjectREFR const *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget>::operator<float> float   combatbehaviorexpression.h:113
namespace f4m_14115cf20 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* self);

extern "C" void CombatBehaviorFunc2_op_lessfloat(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = CombatBehaviorTree_CombatBehaviorTarget_op_convert(p + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace f4m_14115cf20

// @f4 0x14115cf50
// CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(TESObjectREFR const *,TESObjectREFR const *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget> >::opera   combatbehaviorexpression.h:69
namespace f4m_14115cf60 {
class Actor;
class TESObjectREFR;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

struct OpLessThan;

template <class Function, class First, class Second>
class CombatBehaviorFunc2 {
    Function function;
    First first;
    Second second;
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const Left& left, const Right& right) : left(left), right(right) {}

private:
    Left left;
    Right right;
};

template <class Value>
class CombatBehaviorExpression {
public:
    explicit CombatBehaviorExpression(const Value& value) : value(value) {}

    template <class Right>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<Value, Right, OpLessThan> >
    operator<(const Right& arValue1);

private:
    Value value;
};

typedef float (*ReferenceDistance)(const TESObjectREFR*, const TESObjectREFR*);
typedef CombatBehaviorFunc2<ReferenceDistance, CombatBehaviorTree::CombatBehaviorAttacker,
                            CombatBehaviorTree::CombatBehaviorTarget> DistanceFunction;
typedef CombatBehaviorBinaryExpression<DistanceFunction, float, OpLessThan> DistanceComparison;

// src: PC_PDB_2019 0x14115cf60
template <>
template <>
CombatBehaviorExpression<DistanceComparison>
CombatBehaviorExpression<DistanceFunction>::operator< <float>(const float& arValue1)
{
    return CombatBehaviorExpression<DistanceComparison>(DistanceComparison(value, arValue1));
}
}   // namespace f4m_14115cf60

// @f4 0x14115cfb0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,Op   combatbehaviortree.h:72
namespace f4m_14115cfc0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_14115cfc0

// @f4 0x14115cfd0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup,bool (__cdecl CombatGroup::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_14115cfe0 {
void CombatBehaviorTree_AddValueNodeT_2(void* apThis);

void* CombatBehaviorTree_AddValueNode_2(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_2(apThis);
	return apThis;
}
}   // namespace f4m_14115cfe0

// @f4 0x14115cff0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_14115d000 {
void CombatBehaviorTree_AddValueNodeT_3(void* apThis);

void* CombatBehaviorTree_AddValueNode_3(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_3(apThis);
	return apThis;
}
}   // namespace f4m_14115d000

// @f4 0x14115d010
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController,bool (__cdecl CombatController::*)(Actor *)const,CombatBehaviorTree::   combatbehaviortree.h:72
namespace f4m_14115d020 {
void CombatBehaviorTree_AddValueNodeT_4(void* apThis);

void* CombatBehaviorTree_AddValueNode_4(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_4(apThis);
	return apThis;
}
}   // namespace f4m_14115d020

// @f4 0x14115d030
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot> > >   combatbehaviortree.h:72
namespace f4m_14115d040 {
void CombatBehaviorTree_AddValueNodeT_5(void* apThis);

void* CombatBehaviorTree_AddValueNode_5(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_5(apThis);
	return apThis;
}
}   // namespace f4m_14115d040

// @f4 0x14115d160
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup,bool (__cdecl CombatGroup::*)(void)const> > >   combatbehaviortree.inl:86
namespace f4m_14115d170 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d70c28;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_2(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d70c28;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_14115d170

// @f4 0x14115d250
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const> > >   combatbehaviortree.inl:86
namespace f4m_14115d260 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d70aa8;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_3(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d70aa8;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_14115d260

// @f4 0x14115d440
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot> > >   combatbehaviortree.inl:86
namespace f4m_14115d450 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d70bc8;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_5(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d70bc8;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_14115d450

// @f4 0x14115d530
// CombatBehaviorStack::Allocate<CombatBehaviorAttackLow>   combatbehaviorstack.inl:74
namespace f4m_14115d540 {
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
}   // namespace f4m_14115d540

// @f4 0x14115d580
// CombatBehaviorStack::Allocate<CombatBehaviorPursueTarget>   combatbehaviorstack.inl:74
namespace f4m_14115d590 {
struct Elem8_14115d590 { uint64_t unk00_64; };

struct Iter_14115d590 {
    void* arr;
    uint32_t off;
    Iter_14115d590(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_14115d590 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter_14115d590 CombatBehaviorStack_Allocate_2();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_14115d590 Arr_14115d590::CombatBehaviorStack_Allocate_2() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_14115d590 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_14115d590* p = reinterpret_cast<Elem8_14115d590*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_14115d590

// @f4 0x14115d680
// CombatBehaviorTree::CreateExpression<float (__cdecl*)(TESObjectREFR const *,TESObjectREFR const *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBehaviorTarget>   combatbehaviortree.inl:287
namespace f4m_14115d690 {
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_14115d690

// @f4 0x14115d6a0
// CombatBehaviorTree::CreateExpression<CombatController,bool (__cdecl CombatController::*)(Actor *)const,CombatBehaviorTree::CombatBehaviorAttacker>   combatbehaviortree.inl:235
namespace f4m_14115d6b0 {
// A saved pair of 64-bit values copied around by the engine.  src: reasoned name
// (the two-word payload and the "return the destination" convention identify it).
struct SavedPair {
    uint64_t first;
    uint64_t second;

    SavedPair(uint64_t initialFirst) : first(initialFirst) {}
};

// Copies the saved pair into the destination object and returns that object.
SavedPair* CopySavedPair(SavedPair* self, uint64_t value) {
    SavedPair saved(value);
    self->first = saved.first;
    self->second = saved.second;
    return self;
}
}   // namespace f4m_14115d6b0

// @f4 0x14115d6e0
// CombatBehaviorTree::CreateObject<CombatBehaviorAttackLow>   combatbehaviortree.inl:100
namespace f4m_14115d6f0 {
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

class CombatBehaviorAttackLow;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::Create();
}   // namespace f4m_14115d6f0

// @f4 0x14115d750
// CombatBehaviorTree::CreateObject<CombatBehaviorPursueTarget>   combatbehaviortree.inl:100
namespace f4m_14115d760 {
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

class CombatBehaviorPursueTarget;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::Create();
}   // namespace f4m_14115d760

// @f4 0x14115d7d0
// CombatBehaviorStack::Deallocate<CombatBehaviorPursueTarget>   combatbehaviorstack.inl:138
namespace f4m_14115d7e0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_14115d7e0

// @f4 0x14115d9f0
// CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>
namespace f4m_14115da00 {
struct DispatchObject14115da00 { const void* dispatch; };
extern const char DAT_142d70988[];
void CombatBehaviorTreeNode_ctor(DispatchObject14115da00* self);

DispatchObject14115da00* CombatBehaviorTreeNodeObject_ctor(DispatchObject14115da00* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d70988;
    return self;
}
}   // namespace f4m_14115da00

// @f4 0x14115da20
// CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>
namespace f4m_14115da30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70a48[];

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
    vftable = DAT_142d70a48;
    return this;
}
}   // namespace f4m_14115da30

// @f4 0x14115da50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>
namespace f4m_14115da60 {
struct DispatchObject14115da60 { const void* dispatch; };
extern const char DAT_142d70928[];
void CombatBehaviorTreeNode_ctor(DispatchObject14115da60* self);

DispatchObject14115da60* CombatBehaviorTreeNodeObjectBase_ctor(DispatchObject14115da60* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d70928;
    return self;
}
}   // namespace f4m_14115da60

// @f4 0x14115da80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>
namespace f4m_14115da90 {
struct DispatchObject14115da90 { const void* dispatch; };
extern const char DAT_142d709e8[];
void CombatBehaviorTreeNode_ctor(DispatchObject14115da90* self);

DispatchObject14115da90* CombatBehaviorTreeNodeObjectBase_ctor_2(DispatchObject14115da90* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d709e8;
    return self;
}
}   // namespace f4m_14115da90

// @f4 0x14115dab0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)   combatbehaviortreenode.h:281
namespace f4m_14115dac0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

extern void* DAT_142d70b68[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d70b68;
	apThis->u30 = apArg1->u0;
	apThis->u38 = apArg1->u8;
	apThis->u40 = apArg1->u10;
	apThis->u48 = apArg1->u18;
	return apThis;
}
}   // namespace f4m_14115dac0

// @f4 0x14115db10
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup,bool (__cdecl CombatGroup::*)(void)const> > >::CombatBehaviorTreeValueNodeT<unsigned int,CombatB   combatbehaviortreenode.h:281
namespace f4m_14115db20 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115db20 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70c28[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatGroup@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115db20* ConstructCombatBehaviorTreeValueNodeT_14115db20(CombatBehaviorTreeValueNodeT_14115db20* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d70c28;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14115db20

// @f4 0x14115db60
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const> > >::CombatBehaviorTreeValueNodeT<unsigned int,CombatB   combatbehaviortreenode.h:281
namespace f4m_14115db70 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115db70 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70aa8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115db70* ConstructCombatBehaviorTreeValueNodeT_14115db70(CombatBehaviorTreeValueNodeT_14115db70* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d70aa8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14115db70

// @f4 0x14115dbb0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController,bool (__cdecl CombatController::*)(Actor *)const,CombatBehav   combatbehaviortreenode.h:281
namespace f4m_14115dbc0 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_14115dbc0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70b08[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc1@VCombatController@@P81@EBA_NPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115dbc0* ConstructCombatBehaviorTreeValueNodeT_14115dbc0(CombatBehaviorTreeValueNodeT_14115dbc0* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d70b08;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14115dbc0

// @f4 0x14115dc00
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot> > >::CombatBehavi   combatbehaviortreenode.h:281
namespace f4m_14115dc10 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115dc10 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70bc8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115dc10* ConstructCombatBehaviorTreeValueNodeT_14115dc10(CombatBehaviorTreeValueNodeT_14115dc10* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d70bc8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14115dc10

// @f4 0x14115dc90
// CombatBehaviorTreeLowCombat::CombatBehaviorTreeLowCombat   combatbehaviorlowcombat.cpp:28
namespace f4m_14115dca0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeLowCombat {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeLowCombat (src: RTTI)
extern const void* const DAT_142d70890[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "LowCombat": constructor of CombatBehaviorTreeLowCombat
CombatBehaviorTreeLowCombat* ConstructCombatBehaviorTreeLowCombat(CombatBehaviorTreeLowCombat* tree)
{
    CombatBehaviorTree_ctor(tree, "LowCombat");
    tree->vtable = DAT_142d70890;
    return tree;
}
}   // namespace f4m_14115dca0

// @f4 0x14115ddb0
// CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::`scalar deleting destructor'
namespace f4m_14115ddc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttackLow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>* object, unsigned int flags)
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
}   // namespace f4m_14115ddc0

// @f4 0x14115de10
// CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::`scalar deleting destructor'
namespace f4m_14115de20 {
struct MemoryManager;
struct CombatPursueTargetNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(CombatPursueTargetNode* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct CombatPursueTargetNode
{
    CombatPursueTargetNode* CombatBehaviorTreeNodeObject_scalar_deleting_destructor(uint32_t flags);
};

CombatPursueTargetNode* CombatPursueTargetNode::CombatBehaviorTreeNodeObject_scalar_deleting_destructor(uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14115de20

// @f4 0x14115de70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::`scalar deleting destructor'
namespace f4m_14115de80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttackLow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* object, unsigned int flags)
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
}   // namespace f4m_14115de80

// @f4 0x14115ded0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::`scalar deleting destructor'
namespace f4m_14115dee0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPursueTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* object, unsigned int flags)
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
}   // namespace f4m_14115dee0

// @f4 0x14115df30
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)
namespace f4m_14115df40 {
struct CombatObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(CombatObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

CombatObject* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(CombatObject* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14115df40

// @f4 0x14115df90
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup,bool (__cdecl CombatGroup::*)(void)const> > >::`scalar deleting destructor'
namespace f4m_14115dfa0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatGroup;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatGroup@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_14115dfa0

// @f4 0x14115dff0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const> > >::`scalar deleting destructor'
namespace f4m_14115e000 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatState;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_14115e000

// @f4 0x14115e050
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController,bool (__cdecl CombatController::*)(Actor *)const,CombatBehav
namespace f4m_14115e060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_14115e060

// @f4 0x14115e0b0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot> > >::`scalar dele
namespace f4m_14115e0c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatState;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>* object, unsigned int flags)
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
}   // namespace f4m_14115e0c0

// @f4 0x14115e110
// CombatBehaviorPursueTarget::`scalar deleting destructor'
namespace f4m_14115e120 {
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

void* CombatBehaviorPursueTarget_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14115e120

// @f4 0x14115e180
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14115e190 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14115e190

// @f4 0x14115e1b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14115e1c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14115e1c0

// @f4 0x14115e1e0
// CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14115e1f0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObject_Enter(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14115e1f0

// @f4 0x14115e210
// CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14115e220 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorPursueTarget_Enter(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_2(void* unused_rcx, Target_140885b10* self)
{
    uint32_t newSize = self->size + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    CombatBehaviorPursueTarget_Enter(tail);
}
}   // namespace f4m_14115e220

// @f4 0x14115e260
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115e270 {
// Virtual function slot 3 of ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttackLow
// (RTTI): lowers the signed counter at +0x0C of the node it is given by four.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_14115e270

// @f4 0x14115e270
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14115e280 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_Exit_2(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_14115e280

// @f4 0x14115e2b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115e2c0 {
extern int DAT_145ad98e8;
extern unsigned char DAT_145ad98e0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad98e8 & 1) == 0)
    {
        DAT_145ad98e8 = DAT_145ad98e8 | 1;
        BSFixedString_ctor(DAT_145ad98e0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad98e0;
}
}   // namespace f4m_14115e2c0

// @f4 0x14115e310
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_14115e320 {
extern int DAT_145ad98f8;
extern unsigned char DAT_145ad98f0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad98f8 & 1) == 0)
    {
        DAT_145ad98f8 = DAT_145ad98f8 | 1;
        BSFixedString_ctor(DAT_145ad98f0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad98f0;
}
}   // namespace f4m_14115e320

// @f4 0x14115e370
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115e380 {
extern int DAT_145ad98e8;
extern unsigned char DAT_145ad98e0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad98e8 & 1) == 0)
    {
        DAT_145ad98e8 = DAT_145ad98e8 | 1;
        BSFixedString_ctor(DAT_145ad98e0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad98e0;
}
}   // namespace f4m_14115e380

// @f4 0x14115e3d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::GetType   combatbehaviortreenode.h:91
namespace f4m_14115e3e0 {
extern int DAT_145ad98f8;
extern unsigned char DAT_145ad98f0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad98f8 & 1) == 0)
    {
        DAT_145ad98f8 = DAT_145ad98f8 | 1;
        BSFixedString_ctor(DAT_145ad98f0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad98f0;
}
}   // namespace f4m_14115e3e0

// @f4 0x14115e430
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)   combatbehaviortreenode.h:283
namespace f4m_14115e440 {
// src: RTTI
class Actor;

namespace CombatBehaviorTree
{
	// src: PC_PDB_2019 0x1410c97a0
	class CombatBehaviorAttacker
	{
	public:
		operator Actor*() const;  // src: PC_PDB_2019 0x1410c97a0
	};

	// src: PC_PDB_2019 0x1410c9860
	class CombatBehaviorTarget
	{
	public:
		operator Actor*() const;  // src: PC_PDB_2019 0x1410c9860
	};
}

// src: PC_PDB_2019 0x14115e440
class CombatState
{
public:
	bool IsFlagSet() const;
};

CombatState* CombatBehaviorController_GetCurrentCombatState();

struct Func2_14115e440
{
	float (*m_func)(const Actor*, const Actor*);
	CombatBehaviorTree::CombatBehaviorAttacker m_attacker;
	CombatBehaviorTree::CombatBehaviorTarget m_target;
};

struct Node_14115e440
{
	void* m_vtable;
	unsigned char m_base[0x28];
	bool (CombatState::*m_stateFunc)() const;
	Func2_14115e440 m_measure;
	float m_value;
};

// Behaviour node value: true when the combat state check fails and the
// attacker-to-target measure is below the node's threshold.
static bool Evaluate_14115e440(const Node_14115e440* node)
{
	return !(CombatBehaviorController_GetCurrentCombatState()->*node->m_stateFunc)() && !(node->m_measure.m_func(node->m_measure.m_attacker, node->m_measure.m_target) >= node->m_value);
}

unsigned int CombatBehaviorTreeValueNodeT_GetValue(const Node_14115e440* node)
{
	return Evaluate_14115e440(node);
}
}   // namespace f4m_14115e440

// @f4 0x14115e490
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup,bool (__cdecl CombatGroup::*)(void)const> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_14115e4a0 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback at +0x30
struct CallbackOwner {
    uint8_t unk00[0x30];
    bool (*test)(CallbackInput* input);   // 30
};

CallbackInput* CombatBehaviorController_GetCurrentCombatGroup(CallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's +0x30 callback applied to CombatBehaviorController_GetCurrentCombatGroup(owner).
uint32_t CombatBehaviorTreeValueNodeT_GetValue_2(CallbackOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatGroup(owner));
}
}   // namespace f4m_14115e4a0

// @f4 0x14115e4b0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_14115e4c0 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback at +0x30
struct CallbackOwner {
    uint8_t unk00[0x30];
    bool (*test)(CallbackInput* input);   // 30
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(CallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's +0x30 callback applied to CombatBehaviorController_GetCurrentCombatState(owner).
uint32_t CombatBehaviorTreeValueNodeT_GetValue_3(CallbackOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner));
}
}   // namespace f4m_14115e4c0

// @f4 0x14115e4d0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController,bool (__cdecl CombatController::*)(Actor *)const,CombatBehav   combatbehaviortreenode.h:283
namespace f4m_14115e4e0 {
uint64_t CombatBehaviorController_GetCurrentCombatController();
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_op_convert(uint64_t);
typedef uint64_t (*MemberCallback14115e4e0_24)(uint64_t, uint64_t);

uint32_t CombatBehaviorTreeValueNodeT_GetValue_4(uint64_t arg1)
{
    const uint64_t callResult131 = CombatBehaviorController_GetCurrentCombatController();
    const uint64_t callResult251 = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(arg1 + 0x38);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14115e4e0_24*>(arg1 + 0x30))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace f4m_14115e4e0

// @f4 0x14115e510
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_14115e520 {
class __single_inheritance FUN_14115e520_Target;
typedef bool (FUN_14115e520_Target::*FUN_14115e520_Method)();

struct FUN_14115e520_Call;
FUN_14115e520_Target* CombatBehaviorController_GetCurrentCombatState(FUN_14115e520_Call* call);

// Reasoned: a negated bound member call (method at 0x30).
struct FUN_14115e520_Call
{
    uint32_t CombatBehaviorTreeValueNodeT_GetValue_5();

    uint8_t              unk00[0x30];
    FUN_14115e520_Method method; // 0x30
};

uint32_t FUN_14115e520_Call::CombatBehaviorTreeValueNodeT_GetValue_5()
{
    return !(CombatBehaviorController_GetCurrentCombatState(this)->*method)();
}
}   // namespace f4m_14115e520

// @f4 0x14115e540
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115e550 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14115e550

// @f4 0x14115e570
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_14115e580 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load(void* self);

struct Cls_14115e580 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115e580 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_2(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115e580*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115e580*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace f4m_14115e580

// @f4 0x14115e5f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115e600 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_14115e600

// @f4 0x14115e600
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115e610 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_14115e610

// @f4 0x14115e620
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115e630 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115e630 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAttackLow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115e630 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14115e630* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115e630::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread14115e630* thread)
{
    CombatBehaviorAttackLow_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115e630

// @f4 0x14115e630
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115e640 {
class CombatBehaviorPursueTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Update();

    uint8_t unknown08[0xc];
    uint32_t state;
};

// The behavior thread's node-object storage: each running node's object lives at an offset from the base.
struct CombatBehaviorThread {
    char* objectBase;
    uint8_t unknown008[0x118];
    uint32_t objectOffset;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread; // current combat behavior thread

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

class CombatBehaviorPursueTargetNode {
public:
    void UpdateObject(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget> vtable slot 4); reasoned name
void CombatBehaviorPursueTargetNode::UpdateObject(CombatBehaviorThread* thread)
{
    CombatBehaviorPursueTarget** slot =
        reinterpret_cast<CombatBehaviorPursueTarget**>(thread->objectBase + thread->objectOffset);
    (*slot)->Update();
    if ((*slot)->state - 1 > 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14115e640

// @f4 0x14115e690
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115e6a0 {
class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115e6a0

// @f4 0x14115e6a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::Validate   combatbehaviortreenode.h:89
namespace f4m_14115e6b0 {
class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_14115e6b0

// @f4 0x142abe050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abe060 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142abe060

// @f4 0x142abe080
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abe090 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abe090

// @f4 0x142abe090
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abe0a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abe0a0

// @f4 0x142abe0a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abe0b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abe0b0

// @f4 0x142abe0b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abe0c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abe0c0

// @f4 0x142abe0c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abe0d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abe0d0

// @f4 0x142abe0e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abe0f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abe0f0

// @f4 0x142abe100
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abe110 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abe110

// @f4 0x142abe110
// `dynamic initializer for 'LowCombatTree''   combatbehaviorlowcombat.cpp:48
namespace f4m_142abe120 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeLowCombat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeLowCombat LowCombatTree_f;
// vtable of CombatBehaviorTreeLowCombat (src: RTTI)
extern const void* const DAT_142d70890[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_LowCombatTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "LowCombat": dynamic initializer of the global CombatBehaviorTreeLowCombat
void InitCombatBehaviorTreeLowCombat()
{
    CombatBehaviorTree_ctor(&LowCombatTree_f, "LowCombat");
    LowCombatTree_f.vtable = DAT_142d70890;
    atexit_f(destroy_LowCombatTree);
}
}   // namespace f4m_142abe120

// @f4 0x142abe150
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abe160 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abe160

// @f4 0x142abe170
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abe180 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abe180

// @f4 0x142abe190
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abe1a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abe1a0

// @f4 0x142abe1b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abe1c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abe1c0

// @f4 0x142abe1d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abe1e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad98d4;
extern float DAT_145ad98d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad98d4 = fBS2HkScaleSC_f;
	DAT_145ad98d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abe1e0

// @f4 0x142abe200
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abe210 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad98c4;
extern float DAT_145ad98c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad98c4 = fHk2BSScaleSC;
	DAT_145ad98c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142abe210

// @f4 0x142bec830
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bec840 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bec840() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bec840

// @f4 0x142bec890
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bec8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bec8a0

// @f4 0x142bec8a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bec8b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bec8b0

// @f4 0x142bec8b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bec8c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bec8c0

// @f4 0x142bec8c0
// `dynamic atexit destructor for 'LowCombatTree''
namespace f4m_142bec8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LowCombatTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_LowCombatTree_2() { CombatBehaviorTree_dtor(&LowCombatTree_f); }
}   // namespace f4m_142bec8d0

// @f4 0x142bec8d0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad98e0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad98e0); }
}   // namespace f4m_142bec8e0

// @f4 0x142bec8e0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad98f0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad98f0); }
}   // namespace f4m_142bec8f0
