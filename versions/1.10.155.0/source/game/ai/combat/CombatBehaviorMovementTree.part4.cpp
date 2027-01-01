#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x141184520
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_141184530 {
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
}   // namespace f4m_141184530

// @f4 0x141184560
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_141184570 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141184570

// @f4 0x141184570
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141184580 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141184580

// @f4 0x1411845c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411845d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411845d0

// @f4 0x141184650
// <lambda_1ec0991d7af8dead3d63d3407bfb566c>::operator()   aiprocess.h:1380
namespace f4m_141184660 {
void BSTArray_Add(void* target);

int32_t lambda_1ec0991d_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_141184660

// @f4 0x141184680
// <lambda_40449e887c95a1c130d6d4f0eaa41d3f>::operator()   aiprocess.h:1395
namespace f4m_141184690 {
void BSTArray_Add_2(void* target);

int32_t lambda_40449e88_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_141184690

// @f4 0x141184b10
// IsEquippingItem   combatbehaviormovementtree.cpp:95
namespace f4m_141184b20 {
struct AIProcess;
struct Actor;
bool AIProcess_IsItemQueued(AIProcess *);
bool AIProcess_CurrentlyLoadingWeaponSet(AIProcess *);
bool Actor_CanDrawWeapon(Actor *);

// src: CommonLibF4 Actor::currentProcess and ActorState::weaponState.
struct EquipActorView {
  uint8_t referenceAndActorInterfaces[0x128];
  const void *stateVtable;
  uint32_t movementFlags;
  uint32_t equipmentFlags;
  uint8_t eventInterfacesAndActorData[0x300 - 0x138];
  AIProcess *currentProcess;
  bool WantsToDraw() const { return (equipmentFlags & 0x0eu) == 2; }
};
static_assert(offsetof(EquipActorView, currentProcess) == 0x300,
              "Actor process");

// src: callback negated by the combat movement tree's Wait for Equip node.
bool ShouldWaitForEquip(Actor *actor) {
  const EquipActorView *state = reinterpret_cast<const EquipActorView *>(actor);
  return AIProcess_IsItemQueued(state->currentProcess) ||
         AIProcess_CurrentlyLoadingWeaponSet(state->currentProcess) ||
         (state->WantsToDraw() && Actor_CanDrawWeapon(actor));
}
}   // namespace f4m_141184b20

// @f4 0x141185c90
// <lambda_3f0b0e5ccca44f0ad3518dc1bdeeda1e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141185ca0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3f0b0e5c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141185ca0

// @f4 0x141185d10
// <lambda_12aaaba1b8cca517866fec52c6b735f9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141185d20 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_12aaaba1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141185d20

// @f4 0x141185da0
// <lambda_b7713add7231389e1d59c6f32359527d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141185db0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b7713add_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141185db0

// @f4 0x141185dc0
// <lambda_b7713add7231389e1d59c6f32359527d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141185dd0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_b7713add(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141185dd0

// @f4 0x141185e10
// <lambda_3ca133daa46de15335e812121ae4b075>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141185e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3ca133da_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141185e20

// @f4 0x141185e60
// <lambda_3ca133daa46de15335e812121ae4b075>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141185e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3ca133da(ManagedObject* const& object)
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
}   // namespace f4m_141185e70

// @f4 0x141185f00
// <lambda_e0529cda4bb92b8def9550272909413d>::operator()   aiprocess.h:1441
namespace f4m_141185f10 {
// src: modding community (TESForm_141185f10, formType at 0x1A)
struct TESForm_141185f10
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_141185f10* const& form);

struct FormTypeFilter_141185f10
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_e0529cda_op_call(const FormTypeFilter_141185f10* filter, TESForm_141185f10* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141185f10

// @f4 0x141185f40
// <lambda_aa75edd0559bfe97572d05ad6e29ad71>::operator()   aiprocess.h:1453
namespace f4m_141185f50 {
void BSTArray_Add_2(void* apArg1);

int lambda_aa75edd0_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141185f50

// @f4 0x141185f80
// <lambda_f086e32175bba51703b377d245b39bc0>::operator()   aiprocess.h:1441
namespace f4m_141185f90 {
struct Form_141185f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141185f90
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141185f90** form);

struct Functor_141185f90
{
    const uint8_t* formType;
    Collector_141185f90** collector;

    uint32_t operator()(Form_141185f90** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_f086e321_op_call(Functor_141185f90* self, Form_141185f90** form)
{
    return (*self)(form);
}
}   // namespace f4m_141185f90

// @f4 0x141185fe0
// CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const> >::operator!=<enum FLY_STATE>   combatbehaviorexpression.h:68
namespace f4m_141185ff0 {
enum FLY_STATE {
    kFlyStateNone = 0
};

struct MemberFuncExpr {
    void* pFunc;
};

struct BinaryExpr {
    MemberFuncExpr kLeft;
    FLY_STATE eRight;

    BinaryExpr(const MemberFuncExpr& arLeft, const FLY_STATE& arRight)
        : kLeft(arLeft), eRight(arRight) {}
};

struct BinaryExprWrapper {
    BinaryExpr kExpr;

    explicit BinaryExprWrapper(const BinaryExpr& arExpr) : kExpr(arExpr) {}
};

struct MemberExprWrapper {
    MemberFuncExpr kExpr;

    BinaryExprWrapper CombatBehaviorExpression_op_differs(const FLY_STATE& arValue) const;
};

BinaryExprWrapper MemberExprWrapper::CombatBehaviorExpression_op_differs(const FLY_STATE& arValue) const {
    return BinaryExprWrapper(BinaryExpr(kExpr, arValue));
}
}   // namespace f4m_141185ff0

// @f4 0x141186010
// CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE    combatbehaviorexpression.h:37
namespace f4m_141186020 {
class __single_inheritance ActorState
{
public:
    virtual ~ActorState();
};

class MagicTarget { public: virtual ~MagicTarget(); };
class __multiple_inheritance Actor : public TESObjectREFR, public MagicTarget, public ActorState {};

enum FLY_STATE
{
};

class CombatBehaviorController
{
protected:
    static Actor* GetCurrentAttacker();
    template <class T, class F> friend class CombatBehaviorMemberFunc;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    F func;
    template <class R>
    R Evaluate() const
    {
        return (CombatBehaviorController::GetCurrentAttacker()->*func)();
    }
};

template<> template<> inline FLY_STATE
CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>::Evaluate<FLY_STATE>() const
{
    Actor* actor = CombatBehaviorController::GetCurrentAttacker();
    ActorState* state = actor ? reinterpret_cast<ActorState*>(reinterpret_cast<char*>(actor) + 0x128) : 0;
    return (state->*func)();
}
struct OpNotEquals
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a != b; }
};

struct OpOr
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a || b; }
};

template <class L, class R, class Op>
class CombatBehaviorBinaryExpression
{
public:
    L left;
    R right;
    bool Evaluate() const { return Op::Eval(left, right); }
    template<class T> operator T() const { return static_cast<T>(Evaluate()); }
};

template <class E>
class CombatBehaviorExpression
{
public:
    E expr;
    template <class T>
    operator T() const { return (T)expr.Evaluate(); }
};

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals> > FlyExpr;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> > OrExpr;

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>::Evaluate() const
{
    return left.Evaluate<FLY_STATE>() != right;
}

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr>::Evaluate() const
{
    return left.Evaluate<bool>() || right.expr.Evaluate();
}

// src: PC_PDB_2019 0x141186020
typedef CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> OrNode;
template OrNode::operator unsigned int() const;
}   // namespace f4m_141186020

// @f4 0x141186070
// CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpNotEquals>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:37
namespace f4m_141186080 {
// Returns the current context.  src: reasoned name
extern "C" void* CombatBehaviorController_GetCurrentAttacker();

// The object.  src: reasoned name
struct Self
{
    int (*m_pfn0)(void* aArg);  // 0x00
    int m_u8;                   // 0x08
};

// Reports whether the call result differs from the stored value.
// src: reasoned name
int CombatBehaviorBinaryExpression_op_lessunsigned(Self* self)
{
    void* p = CombatBehaviorController_GetCurrentAttacker();
    void* arg = p != NULL ? (char*)p + 0x128 : NULL;
    int result = self->m_pfn0(arg);
    return result != self->m_u8;
}
}   // namespace f4m_141186080

// @f4 0x1411860e0
// CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const   combatbehaviorexpression.h:37
namespace f4m_1411860f0 {
class CombatState {};
class __multiple_inheritance Actor;

extern "C" CombatState* CombatBehaviorController_GetCurrentCombatState();

template <class Object, class Member>
class CombatBehaviorMemberFunc;

class CombatBehaviorController {
protected:
    static Actor* GetCurrentAttacker();

    template <class Object, class Member>
    friend class CombatBehaviorMemberFunc;
};

template <class Object, class Member>
class CombatBehaviorMemberFunc {
public:
    bool operator()() const
    {
        const Object* object = GetObject(static_cast<Object*>(0));
        return (object->*function)();
    }

private:
    static const CombatState* GetObject(CombatState*) { return CombatBehaviorController_GetCurrentCombatState(); }
    static const Actor* GetObject(Actor*) { return CombatBehaviorController::GetCurrentAttacker(); }

    Member function;
};

template <class Value>
class CombatBehaviorExpression {
public:
    bool operator()() const { return value(); }

private:
    Value value;
};

struct OpOr {
    template <class Result, class Left, class Right>
    static bool Apply(const Left& left, const Right& right)
    {
        return left() || right();
    }
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    template <class Result>
    operator Result() const;

private:
    Left left;
    Right right;
};

typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateMember;
typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorMember;
typedef CombatBehaviorBinaryExpression<StateMember, CombatBehaviorExpression<ActorMember>, OpOr> EitherPredicate;

// src: PC_PDB_2019 0x1411860f0
template <>
template <>
EitherPredicate::operator unsigned() const
{
    return OpOr::Apply<unsigned>(left, right);
}
}   // namespace f4m_1411860f0

// @f4 0x141186130
// CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberF   combatbehaviorexpression.h:63
namespace f4m_141186140 {
class __single_inheritance ActorState
{
public:
    virtual ~ActorState();
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    uint8_t referenceData[0x120];
};

class __multiple_inheritance Actor : public TESObjectREFR, public ActorState
{
};

enum FLY_STATE
{
};

class CombatBehaviorController
{
protected:
    static Actor* GetCurrentAttacker();
    template <class T, class F> friend class CombatBehaviorMemberFunc;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    F func;
    template <class R>
    R Evaluate() const
    {
        return (CombatBehaviorController::GetCurrentAttacker()->*func)();
    }
};

struct OpNotEquals
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a != b; }
};

struct OpOr
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a || b; }
};

template <class L, class R, class Op>
class CombatBehaviorBinaryExpression
{
public:
    L left;
    R right;
    bool Evaluate() const { return Op::Eval(left, right); }
};

template <class E>
class CombatBehaviorExpression
{
public:
    E expr;
    template <class T>
    operator T() const { return (T)expr.Evaluate(); }
};

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals> > FlyExpr;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> > OrExpr;

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>::Evaluate() const
{
    return left.Evaluate<FLY_STATE>() != right;
}

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr>::Evaluate() const
{
    return left.Evaluate<bool>() || right.expr.Evaluate();
}

// src: PC_PDB_2019 0x141186140
template OrExpr::operator unsigned int() const;
}   // namespace f4m_141186140

// @f4 0x141186190
// CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE,OpNotEquals> >::operator<unsigned int> unsigned   combatbehaviorexpression.h:63
namespace f4m_1411861a0 {
char *CombatBehaviorController_GetCurrentAttacker(void *object);

struct Handler {
  int32_t (*callback)(char *value);
  int32_t expected;
};

int32_t CombatBehaviorExpression_op_lessunsigned(Handler *object) {
  char *result = CombatBehaviorController_GetCurrentAttacker(object);
  char *value = result ? result + 0x128 : nullptr;
  return object->callback(value) != object->expected;
}
}   // namespace f4m_1411861a0

// @f4 0x141186200
// CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__c   combatbehaviorexpression.h:63
namespace f4m_141186210 {
struct Context;

Context* CombatBehaviorController_GetCurrentCombatState();
char* CombatBehaviorController_GetCurrentAttacker();

// A pair of predicates: the first is tested against the current context, the
// second against an object found at a stored offset from the current target.
struct Checker
{
    bool (*test)(Context*);
    bool (*testTarget)(void*);
    int targetOffset;

    int CombatBehaviorExpression_op_lessunsigned_3();
};

// Returns 1 when either predicate passes, 0 otherwise.
int Checker::CombatBehaviorExpression_op_lessunsigned_3()
{
    return (bool)((test(CombatBehaviorController_GetCurrentCombatState()) || testTarget(CombatBehaviorController_GetCurrentAttacker() + targetOffset)) ? 1 : 0);
}
}   // namespace f4m_141186210

// @f4 0x141186250
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_141186260 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct SubjectCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* subject);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorTree_CombatBehaviorAttacker_op_convert(owner + 8).
uint32_t CombatBehaviorExpression_op_lessunsigned_4(SubjectCallbackOwner* owner)
{
    return owner->test(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(owner->subject));
}
}   // namespace f4m_141186260

// @f4 0x141186270
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>,OpNot> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_141186280 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct NegatedSubjectOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* subject);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorTree_CombatBehaviorAttacker_op_convert(owner + 8), else 0.
uint32_t CombatBehaviorExpression_op_lessunsigned_5(NegatedSubjectOwner* owner)
{
    return owner->test(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(owner->subject)) ? 0 : 1;
}
}   // namespace f4m_141186280

// @f4 0x1411862a0
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,OpNot> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_1411862b0 {
// src: reasoned layout from this function: a test callback first, then the offset into CombatBehaviorController_GetCurrentAttacker's result it is given
struct NegatedOffsetOwner {
    bool (*test)(uint8_t* input);   // 00
    int32_t offset;                  // 08
};

uint8_t* CombatBehaviorController_GetCurrentAttacker(NegatedOffsetOwner* owner);   // the base the offset applies to

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorController_GetCurrentAttacker(owner) plus the
// owner's offset, else 0.
uint32_t CombatBehaviorExpression_op_lessunsigned_6(NegatedOffsetOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentAttacker(owner) + owner->offset) ? 0 : 1;
}
}   // namespace f4m_1411862b0

// @f4 0x1411862d0
// CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:99
namespace f4m_1411862e0 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct SubjectCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* subject);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorTree_CombatBehaviorAttacker_op_convert(owner + 8).
uint32_t CombatBehaviorFunc1_op_lessunsigned(SubjectCallbackOwner* owner)
{
    return owner->test(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(owner->subject));
}
}   // namespace f4m_1411862e0

// @f4 0x1411862f0
// CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>,OpNot>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:50
namespace f4m_141186300 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct NegatedSubjectOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* subject);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorTree_CombatBehaviorAttacker_op_convert(owner + 8), else 0.
uint32_t CombatBehaviorUnaryExpression_op_lessunsigned(NegatedSubjectOwner* owner)
{
    return owner->test(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(owner->subject)) ? 0 : 1;
}
}   // namespace f4m_141186300

// @f4 0x141186320
// CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,OpNot>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:50
namespace f4m_141186330 {
// src: reasoned layout from this function: a test callback first, then the offset into CombatBehaviorController_GetCurrentAttacker's result it is given
struct NegatedOffsetOwner {
    bool (*test)(uint8_t* input);   // 00
    int32_t offset;                  // 08
};

uint8_t* CombatBehaviorController_GetCurrentAttacker(NegatedOffsetOwner* owner);   // the base the offset applies to

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorController_GetCurrentAttacker(owner) plus the
// owner's offset, else 0.
uint32_t CombatBehaviorUnaryExpression_op_lessunsigned_2(NegatedOffsetOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentAttacker(owner) + owner->offset) ? 0 : 1;
}
}   // namespace f4m_141186330

// @f4 0x1411863f0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,CombatBehaviorExpression<CombatBehaviorBinar   combatbehaviortree.h:72
namespace f4m_141186400 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_141186400

// @f4 0x141186430
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,CombatBehaviorExpression<CombatB   combatbehaviortree.h:72
namespace f4m_141186440 {
void CombatBehaviorTree_AddValueNodeT_3(void* apThis);

void* CombatBehaviorTree_AddValueNode_3(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_3(apThis);
	return apThis;
}
}   // namespace f4m_141186440

// @f4 0x141186450
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >   combatbehaviortree.h:72
namespace f4m_141186460 {
void CombatBehaviorTree_AddValueNodeT_4(void* apThis);

void* CombatBehaviorTree_AddValueNode_4(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_4(apThis);
	return apThis;
}
}   // namespace f4m_141186460

// @f4 0x141186470
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>,OpNot> > >   combatbehaviortree.h:72
namespace f4m_141186480 {
void CombatBehaviorTree_AddValueNodeT_5(void* apThis);

void* CombatBehaviorTree_AddValueNode_5(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_5(apThis);
	return apThis;
}
}   // namespace f4m_141186480

// @f4 0x141186490
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,OpNot> > >   combatbehaviortree.h:72
namespace f4m_1411864a0 {
void CombatBehaviorTree_AddValueNodeT_6(void* apThis);

void* CombatBehaviorTree_AddValueNode_6(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_6(apThis);
	return apThis;
}
}   // namespace f4m_1411864a0

// @f4 0x141186c70
// OpOr::Apply<unsigned int,CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cde   combatbehaviorexpression.h:27
namespace f4m_141186c80 {
char* CombatBehaviorController_GetCurrentAttacker() throw();

struct Predicate_141186c80
{
    bool (*test)(void* target);     // 0x00
    int adjust;                     // 0x08

    bool OpOr_Apply(struct Compare_141186c80* other);
};

struct Compare_141186c80
{
    int (*get)(void* target);       // 0x00
    int expected;                   // 0x08
};

bool Predicate_141186c80::OpOr_Apply(Compare_141186c80* other)
{
    char* base = CombatBehaviorController_GetCurrentAttacker();
    if (!test(base + adjust))
    {
        char* actor = CombatBehaviorController_GetCurrentAttacker();
        void* target = actor ? actor + 0x128 : 0;
        if (other->get(target) == other->expected)
            return false;
    }
    return true;
}
}   // namespace f4m_141186c80

// @f4 0x141186cd0
// OpNotEquals::Apply<unsigned int,CombatBehaviorMemberFunc<Actor,enum FLY_STATE (__cdecl ActorState::*)(void)const>,enum FLY_STATE>   combatbehaviorexpression.h:23
namespace f4m_141186ce0 {
struct Data_141186ce0
{
    uint8_t unk000[0x128];
    uint8_t value[8]; // 0x128
};

struct Object_141186ce0;
Data_141186ce0* CombatBehaviorController_GetCurrentAttacker(Object_141186ce0* object, const int32_t* key);

// A predicate: compares a computed value against the key.
struct Object_141186ce0
{
    bool OpNotEquals_Apply(const int32_t* key);

    int32_t (*compute)(void* value); // 0x00
};

bool Object_141186ce0::OpNotEquals_Apply(const int32_t* key)
{
    Data_141186ce0* data = CombatBehaviorController_GetCurrentAttacker(this, key);
    return compute(data ? data->value : NULL) != *key;
}
}   // namespace f4m_141186ce0

// @f4 0x141186d50
// OpOr::Apply<unsigned int,CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const> > >   combatbehaviorexpression.h:27
namespace f4m_141186d60 {
class __single_inheritance FirstSource;
class __multiple_inheritance SecondSource;

typedef bool (FirstSource::*FirstPredicate)();
typedef bool (SecondSource::*SecondPredicate)();

FirstSource* CombatBehaviorController_GetCurrentCombatState();
SecondSource* CombatBehaviorController_GetCurrentAttacker();

bool OpOr_Apply_2(const FirstPredicate& first, const SecondPredicate& second)
{
    if ((CombatBehaviorController_GetCurrentCombatState()->*first)() || (CombatBehaviorController_GetCurrentAttacker()->*second)())
        return true;
    return false;
}
}   // namespace f4m_141186d60

// @f4 0x1411873f0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,CombatBehaviorExpression<CombatBeha   combatbehaviortreenode.h:281
namespace f4m_141187400 {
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

extern void* DAT_142d73d18[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d73d18;
	apThis->u30 = apArg1->u0;
	apThis->u38 = apArg1->u8;
	apThis->u40 = apArg1->u10;
	apThis->u48 = apArg1->u18;
	return apThis;
}
}   // namespace f4m_141187400

// @f4 0x1411874a0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,CombatBehaviorExpressio   combatbehaviortreenode.h:281
namespace f4m_1411874b0 {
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
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* DAT_142d73dd8[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor_2(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d73dd8;
	apThis->u30 = apArg1->u0;
	apThis->u38 = apArg1->u8;
	apThis->u40 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_1411874b0

// @f4 0x141187500
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::CombatBehaviorTreeValueNodeT<unsigned i   combatbehaviortreenode.h:281
namespace f4m_141187510 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_141187510 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d73d78[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_141187510* ConstructCombatBehaviorTreeValueNodeT_141187510(CombatBehaviorTreeValueNodeT_141187510* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d73d78;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141187510

// @f4 0x141187550
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>,OpNot> > >::Co   combatbehaviortreenode.h:281
namespace f4m_141187560 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_141187560 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d73c58[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorFunc1@P6A_NPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_141187560* ConstructCombatBehaviorTreeValueNodeT_141187560(CombatBehaviorTreeValueNodeT_141187560* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d73c58;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141187560

// @f4 0x1411875a0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,OpNot> > >::CombatBehaviorTreeValueN   combatbehaviortreenode.h:281
namespace f4m_1411875b0 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1411875b0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d73cb8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_1411875b0* ConstructCombatBehaviorTreeValueNodeT_1411875b0(CombatBehaviorTreeValueNodeT_1411875b0* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d73cb8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1411875b0

// @f4 0x141187630
// CombatBehaviorTreeMovement::CombatBehaviorTreeMovement   combatbehaviormovementtree.cpp:104
namespace f4m_141187640 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMovement (src: RTTI)
extern const void* const DAT_142d73920[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Movement": constructor of CombatBehaviorTreeMovement
CombatBehaviorTreeMovement* ConstructCombatBehaviorTreeMovement(CombatBehaviorTreeMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "Movement");
    tree->vtable = DAT_142d73920;
    return tree;
}
}   // namespace f4m_141187640

// @f4 0x1411879b0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,CombatBehaviorExpression<CombatBeha
namespace f4m_1411879c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class ActorState;

enum FLY_STATE : int;

struct OpNotEquals;

struct OpOr;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpNotEquals@@@@@@UOpOr@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>* object, unsigned int flags)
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
}   // namespace f4m_1411879c0

// @f4 0x141187a70
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,CombatBehaviorExpressio
namespace f4m_141187a80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class CombatState;

struct OpOr;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@@@UOpOr@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>* object, unsigned int flags)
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
}   // namespace f4m_141187a80

// @f4 0x141187ad0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::`scalar deleting destructor'
namespace f4m_141187ae0 {
// CombatBehaviorTreeValueNodeT_scalar_deleting_destructor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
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

class CombatValueNode
{
public:
    virtual CombatValueNode* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(unsigned int a_flags);

    void CombatBehaviorTreeNode_dtor();
};

CombatValueNode* CombatValueNode::CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(unsigned int a_flags)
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
}   // namespace f4m_141187ae0

// @f4 0x141187b30
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>,OpNot> > >::`s
namespace f4m_141187b40 {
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
}   // namespace f4m_141187b40

// @f4 0x141187b90
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,OpNot> > >::`scalar deleting destruc
namespace f4m_141187ba0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>* object, unsigned int flags)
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
}   // namespace f4m_141187ba0

// @f4 0x141187d40
// CombatBehaviorTreeNodeObject1<CombatBehaviorIdle,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >::Enter   combatbehaviortreenode.inl:107
namespace f4m_141187d50 {
// Appends the value produced by a node's expression to that node's value array.
// src: RTTI (CombatBehaviorTreeNodeObject1<CombatBehaviorIdle,
//   CombatBehaviorExpression<CombatBehaviorFunc1<SettingT<GameSettingCollection>*(void)>>>),
//   virtual slot 2
struct CombatBehaviorNode {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float (*const evaluate)(void* context); // 0x28
    void* const context;                    // 0x30
};

struct ValueArray {
    void* data;        // 0x00
    uint32_t capacity; // 0x08
    uint32_t size;     // 0x0c
};

extern "C" {
void CombatBehaviorStack_CheckBuffer(ValueArray* array, uint32_t needed);
void CombatBehaviorIdle_ctor(void* slot, float value);
}

void AppendEvaluatedValue(CombatBehaviorNode* self, ValueArray* array)
{
    uint32_t newSize = array->size + 8;
    CombatBehaviorStack_CheckBuffer(array, newSize);
    uint32_t index = array->size;
    array->size = newSize;
    void* slot = (char*)array->data + index;
    if (slot) {
        float value = self->evaluate(self->context);
        CombatBehaviorIdle_ctor(slot, value);
    }
}
}   // namespace f4m_141187d50

// @f4 0x141187ee0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode   combatbehaviorflowcontrol.inl:277
namespace f4m_141187ef0 {
class CombatBehaviorTreeNode;
class ConditionalChildSelector;
template <class T> class CombatBehaviorDynamicSelector {
public:
    static const CombatBehaviorTreeNode* GetSelectedNode();
};
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
struct NodeArray {
    void* first;
    void* second;
    unsigned int flags;
    CombatBehaviorTreeNode** nodes;
};
// src: PC_PDB_2019 0x141187ef0
template <> const CombatBehaviorTreeNode* CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode()
{
    char* context = static_cast<char*>(CombatBehaviorController_pCurrentThread);
    if (*reinterpret_cast<int*>(context + 0x190)) {
        NodeArray* array = *(*reinterpret_cast<unsigned*>(context + 0x168) & 0x80000000 ? reinterpret_cast<NodeArray**>(context + 0x170) : *reinterpret_cast<NodeArray***>(context + 0x170));
        return *(array->flags & 0x80000000 ? reinterpret_cast<CombatBehaviorTreeNode**>(&array->nodes) : array->nodes);
    }
    return 0;
}
}   // namespace f4m_141187ef0

// @f4 0x141188000
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,CombatBehaviorExpression<CombatBeha   combatbehaviortreenode.h:283
namespace f4m_141188010 {
// src: RTTI. Partial layout through the reference data preceding the Actor bases.
class TESObjectREFR : public TESForm
{
    uint64_t unknown20, unknown28, unknown30, unknown38;
    uint64_t unknown40, unknown48, unknown50, unknown58;
    uint64_t unknown60, unknown68, unknown70, unknown78;
    uint64_t unknown80, unknown88, unknown90, unknown98;
    uint64_t unknownA0, unknownA8, unknownB0, unknownB8;
    uint64_t unknownC0, unknownC8, unknownD0, unknownD8;
    uint64_t unknownE0, unknownE8, unknownF0, unknownF8;
    uint64_t unknown100, unknown108;
};

// src: RTTI. Partial base declarations for the Actor adjustment.
class MagicTarget
{
protected:
    virtual ~MagicTarget();
    uint64_t unknown08, unknown10;
};

class ActorState
{
protected:
    virtual ~ActorState();
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 0x1410c0ca0
class CombatBehaviorController
{
    template <class Object, class Member> friend class CombatBehaviorMemberFunc;

protected:
    static Actor* GetCurrentAttacker();
};

// src: PC_PDB_2019 0x141188010
enum FLY_STATE : int;
struct OpNotEquals {};
struct OpOr {};

template <class Object, class Member>
class CombatBehaviorMemberFunc;

template <class Object, class Result, class MemberClass>
class CombatBehaviorMemberFunc<Object, Result (MemberClass::*)() const>
{
public:
    Result (MemberClass::*function)() const; // src: reasoned from the stored member function call

    Result Evaluate() const // src: reasoned from evaluation against the current attacker
    {
        Object* attacker = CombatBehaviorController::GetCurrentAttacker();
        MemberClass* receiver = attacker ? &static_cast<MemberClass&>(*attacker) : nullptr;
        return (receiver->*function)();
    }
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression
{
public:
    Left left;   // src: reasoned from operand evaluation order
    Right right;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression; // src: reasoned from the stored expression type
};

// src: RTTI and the node's child and name lookup declarations.
template <class Item, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class CombatBehaviorTreeNode
{
protected:
    virtual ~CombatBehaviorTreeNode();

    CombatBehaviorTreeNode* parent;
    BSFixedString name;
    BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator> children;
};

template <class Value, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode
{
public:
    virtual Value GetValue() const;

private:
    Expression valueExpression; // src: reasoned from the expression stored on the node
};

typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> AttackerPredicate;
typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> AttackerFlyState;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<AttackerFlyState, FLY_STATE, OpNotEquals>> FlyStateComparison;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<AttackerPredicate, FlyStateComparison, OpOr>> MovementCondition;

// src: PC_PDB_2019 0x141188010
template <>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, MovementCondition>::GetValue() const
{
    const MovementCondition& condition = valueExpression;
    const AttackerPredicate& predicate = condition.expression.left;
    const FlyStateComparison& flyState = condition.expression.right;

    int result;
    if (predicate.Evaluate() || flyState.expression.left.Evaluate() != flyState.expression.right)
        result = 1;
    else
        result = 0;

    // Q14: The expression result is narrowed before conversion to the node's value type.
    return static_cast<uint8_t>(result);
}
}   // namespace f4m_141188010

// @f4 0x141188090
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,CombatBehaviorExpressio   combatbehaviortreenode.h:283
namespace f4m_1411880a0 {
class CombatState {};
class __multiple_inheritance Actor;

extern "C" CombatState* CombatBehaviorController_GetCurrentCombatState();

template <class Object, class Member>
class CombatBehaviorMemberFunc;

class CombatBehaviorController {
protected:
    static Actor* GetCurrentAttacker();

    template <class Object, class Member>
    friend class CombatBehaviorMemberFunc;
};

template <class Object, class Member>
class CombatBehaviorMemberFunc {
public:
    bool operator()() const
    {
        const Object* object = GetObject(static_cast<Object*>(0));
        return (object->*function)();
    }

private:
    static const CombatState* GetObject(CombatState*) { return CombatBehaviorController_GetCurrentCombatState(); }
    static const Actor* GetObject(Actor*) { return CombatBehaviorController::GetCurrentAttacker(); }

    Member function;
};

template <class Value>
class CombatBehaviorExpression {
public:
    bool operator()() const { return value(); }

private:
    Value value;
};

struct OpOr {
    template <class Result, class Left, class Right>
    static bool Apply(const Left& left, const Right& right)
    {
        return left() || right();
    }
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    bool operator()() const { return Operation::template Apply<unsigned>(left, right); }

private:
    Left left;
    Right right;
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();

private:
    char nodeData[0x20];
};

class CombatBehaviorTreeWrapperNode : public CombatBehaviorTreeNode {
    CombatBehaviorTreeNode* child;
};

template <class Result>
class CombatBehaviorTreeValueNode : public CombatBehaviorTreeWrapperNode {
public:
    virtual Result GetValue() const = 0;
};

template <class Result, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode<Result> {
public:
    Result GetValue() const override;

private:
    Expression expression;
};

typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateMember;
typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorMember;
typedef CombatBehaviorBinaryExpression<StateMember, CombatBehaviorExpression<ActorMember>, OpOr> EitherPredicate;
typedef CombatBehaviorExpression<EitherPredicate> EitherExpression;

// src: PC_PDB_2019 0x1411880a0
template <>
unsigned CombatBehaviorTreeValueNodeT<unsigned, EitherExpression>::GetValue() const
{
    return expression();
}
}   // namespace f4m_1411880a0

// @f4 0x1411880e0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_1411880f0 {
class __single_inheritance FUN_1411880f0_Target;
typedef bool (FUN_1411880f0_Target::*FUN_1411880f0_Method)();

struct FUN_1411880f0_Ref
{
    uint8_t data[8];
};
FUN_1411880f0_Target* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(FUN_1411880f0_Ref* ref);

// Reasoned: a bound member call; invokes the method (0x30) on the referenced target (0x38).
struct FUN_1411880f0_Call
{
    uint32_t CombatBehaviorTreeValueNodeT_GetValue_2();

    uint8_t              unk00[0x30];
    FUN_1411880f0_Method method; // 0x30
    FUN_1411880f0_Ref    target; // 0x38
};

uint32_t FUN_1411880f0_Call::CombatBehaviorTreeValueNodeT_GetValue_2()
{
    return (CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&target)->*method)();
}
}   // namespace f4m_1411880f0

// @f4 0x141188110
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker>,OpNot> > >::Ge   combatbehaviortreenode.h:283
namespace f4m_141188120 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

class Actor;

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        void* data;
    };
}

Actor* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(CombatBehaviorTree::CombatBehaviorAttacker* attacker);

struct OpNot;

template <class Function, class Argument>
class CombatBehaviorFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression, class Op>
class CombatBehaviorUnaryExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

struct ValueContext_141188120 { void* pad; };

template <class T, class Value>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    virtual ~CombatBehaviorTreeValueNodeT();
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual int CombatBehaviorTreeValueNodeT_GetValue_3();

    ValueContext_141188120* context;    // 0x28
    Value value;                        // 0x30
};

typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot> > NotExpression_141188120;

template <>
int CombatBehaviorTreeValueNodeT<bool, NotExpression_141188120>::CombatBehaviorTreeValueNodeT_GetValue_3()
{
    return !value.expression.expression.function(CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&value.expression.expression.argument));
}
}   // namespace f4m_141188120

// @f4 0x141188140
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl Actor::*)(void)const>,OpNot> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_141188150 {
// Returns the base address for the offset.  src: reasoned name
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* aSelf);

// The object being queried.  src: reasoned name
struct Self
{
    char pad000[0x30];
    bool (*m_pfn30)(void* aArg);  // 0x30
    int m_i38;                    // 0x38
};

// Reports whether the callback rejected the offset address.
// src: reasoned name
int CombatBehaviorTreeValueNodeT_GetValue_4(Self* self)
{
    void* base = CombatBehaviorController_GetCurrentAttacker(self);
    void* address = (char*)base + self->m_i38;
    bool ok = self->m_pfn30(address);
    return ok == 0;
}
}   // namespace f4m_141188150

// @f4 0x142abebb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abebc0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142abebc0

// @f4 0x142abebe0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abebf0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abebf0

// @f4 0x142abebf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abec00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abec00

// @f4 0x142abec00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abec10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abec10

// @f4 0x142abec10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abec20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abec20

// @f4 0x142abec20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abec30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abec30

// @f4 0x142abec30
// `dynamic initializer for 'CombatMovementResource''   combatbehaviormovementtree.cpp:29
namespace f4m_142abec40 {
class BSFixedString;

extern BSFixedString CombatMovementResource_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CombatMovementResource();

// src: The initializer's string literal supplies the name.
void InitializeMovementFixedString()
{
    BSFixedString_ctor(&CombatMovementResource_f, "Movement");
    atexit_f(destroy_CombatMovementResource);
}
}   // namespace f4m_142abec40

// @f4 0x142abec60
// `dynamic initializer for 'CombatOffNavmeshTimeStampKey''   combatbehaviormovementtree.cpp:31
namespace f4m_142abec70 {
extern char DAT_142d738d8;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatOffNavmeshTimeStampKey_f;
extern char DAT_142d0ce28;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatOffNavmeshTimeStampKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatOffNavmeshTimeStampKey() {
    CombatBlackboardMemberBase_ctor(&CombatOffNavmeshTimeStampKey_f, &DAT_142d738d8);
    CombatOffNavmeshTimeStampKey_f.vtable = &DAT_142d0ce28;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatOffNavmeshTimeStampKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CombatOffNavmeshTimeStampKey);
}
}   // namespace f4m_142abec70

// @f4 0x142abed20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abed30 {
extern char EmptyIdentifierSC_f;
void SubgraphIdentifier_ctor(void *object, int value);

void SubgraphDataUtils_init_EmptyIdentifierSC() { SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, 0); }
}   // namespace f4m_142abed30

// @f4 0x142abed30
// `dynamic initializer for 'MovementTree''   combatbehaviormovementtree.cpp:143
namespace f4m_142abed40 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMovement MovementTree_f;
// vtable of CombatBehaviorTreeMovement (src: RTTI)
extern const void* const DAT_142d73920[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_MovementTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Movement": dynamic initializer of the global CombatBehaviorTreeMovement
void InitCombatBehaviorTreeMovement()
{
    CombatBehaviorTree_ctor(&MovementTree_f, "Movement");
    MovementTree_f.vtable = DAT_142d73920;
    atexit_f(destroy_MovementTree);
}
}   // namespace f4m_142abed40

// @f4 0x142abed70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abed80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abed80

// @f4 0x142abed90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abeda0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abeda0

// @f4 0x142abedb0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142abedc0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142abedc0

// @f4 0x142abedd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abede0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abede0

// @f4 0x142abedf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abee00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abee00

// @f4 0x142abee10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abee20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9cf4;
extern float DAT_145ad9cf8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9cf4 = fBS2HkScaleSC_f;
	DAT_145ad9cf8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abee20

// @f4 0x142abee40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abee50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9ce4;
extern float DAT_145ad9ce8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9ce4 = fHk2BSScaleSC;
	DAT_145ad9ce8 = fHk2BSScaleSC;
}
}   // namespace f4m_142abee50

// @f4 0x142becd30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142becd40 {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot DAT_1438cd038[0x200000];

// Releases the global table's slots at exit, last to first.
void destroy_HandleEntries()
{
    int i = 0x1fffff;
    TableSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace f4m_142becd40

// @f4 0x142becd90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142becda0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142becda0

// @f4 0x142becda0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142becdb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142becdb0

// @f4 0x142becdb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142becdc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142becdc0

// @f4 0x142becdc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142becdd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142becdd0

// @f4 0x142becdd0
// `dynamic atexit destructor for 'CombatMovementResource''
namespace f4m_142becde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatMovementResource_f;
void BSFixedString_dtor(void *object);

void destroy_CombatMovementResource() { BSFixedString_dtor(&CombatMovementResource_f); }
}   // namespace f4m_142becde0

// @f4 0x142becde0
// `dynamic atexit destructor for 'CombatOffNavmeshTimeStampKey''
namespace f4m_142becdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatOffNavmeshTimeStampKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatOffNavmeshTimeStampKey() { CombatBlackboardMemberBase_dtor(&CombatOffNavmeshTimeStampKey_f); }
}   // namespace f4m_142becdf0

// @f4 0x142becdf0
// `dynamic atexit destructor for 'MovementTree''
namespace f4m_142bece00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_MovementTree_2() { CombatBehaviorTree_dtor(&MovementTree_f); }
}   // namespace f4m_142bece00

// @f4 0x142bece00
// `HasInvalidLocation'::`7'::`dynamic atexit destructor for 'findValidLocationLinkName''
namespace f4m_142bece10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char findValidLocationLinkName_f;
void BSFixedString_dtor(void *object);

void HasInvalidLocation_7_destroy_findValidLocationLinkName() { BSFixedString_dtor(&findValidLocationLinkName_f); }
}   // namespace f4m_142bece10

// @f4 0x142bece10
// `CheckShouldSearch'::`5'::`dynamic atexit destructor for 'searchLinkName''
namespace f4m_142bece20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char searchLinkName_f;
void BSFixedString_dtor(void *object);

void CheckShouldSearch_5_destroy_searchLinkName() { BSFixedString_dtor(&searchLinkName_f); }
}   // namespace f4m_142bece20
