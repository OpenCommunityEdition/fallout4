#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x14115cc70
// CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot>,CombatBehaviorExpression<CombatBehaviorBinaryExpressi   combatbehaviorexpression.h:37
namespace f4m_14115cc80 {
// src: PC_PDB_2019 0x14115cc80

class Actor;
class TESObjectREFR;
class CombatState
{
public:
    uint64_t uiStateFlags;
};

CombatState* CombatBehaviorController_GetCurrentCombatState();

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        uint8_t ucUnused;
        operator Actor*() const;
    };

    class CombatBehaviorTarget
    {
    public:
        uint8_t ucUnused;
        operator Actor*() const;
    };
}

struct OpNot
{
    template <class T>
    static T Apply(T aValue)
    {
        return !aValue;
    }
};

struct OpLessThan
{
    template <class L, class R>
    static bool Apply(const L& arLeft, const R& arRight)
    {
        return arLeft < arRight;
    }
};

struct OpAnd
{
    template <class L, class R>
    static bool Apply(const L& arLeft, const R& arRight)
    {
        return static_cast<bool>(arLeft) && static_cast<bool>(arRight);
    }
};

template <class Owner, class Func>
class CombatBehaviorMemberFunc
{
    public:
    Func pFunc;

    template <class T>
    operator T() const
    {
        return (CombatBehaviorController_GetCurrentCombatState()->*pFunc)();
    }
};

template <class Func, class Arg1, class Arg2>
class CombatBehaviorFunc2
{
    public:
    Func pFunc;
    Arg1 kArg1;
    Arg2 kArg2;

    template <class T>
    operator T() const
    {
        return pFunc(reinterpret_cast<const TESObjectREFR*>(static_cast<Actor*>(kArg1)), reinterpret_cast<const TESObjectREFR*>(static_cast<Actor*>(kArg2)));
    }
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
    public:
    Expr kExpr;

    template <class T>
    operator T() const
    {
        return Op::Apply<T>(static_cast<T>(kExpr));
    }
};

template <class Left, class Right, class Op>
class CombatBehaviorBinaryExpression
{
    public:
    Left kLeft;
    Right kRight;

    template <class T>
    operator T() const
    {
        return static_cast<T>(Op::Apply(kLeft, kRight));
    }
};

template <class Expr>
class CombatBehaviorExpression
{
    public:
    Expr kExpr;

    template <class T>
    operator T() const
    {
        return static_cast<T>(kExpr);
    }
};

template <class Left, class Op>
class CombatBehaviorBinaryExpression<Left, float, Op>
{
    public:
    Left kLeft;
    float fRight;

    template <class T>
    operator T() const
    {
        return static_cast<T>(Op::Apply(static_cast<float>(kLeft), fRight));
    }
};

typedef CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot> NotInState;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(const TESObjectREFR*, const TESObjectREFR*),
    CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan> > DistanceBelow;

class LowDistanceOutOfStateCheck : public CombatBehaviorBinaryExpression<NotInState, DistanceBelow, OpAnd>
{
public:
    unsigned int CombatBehaviorBinaryExpression_op_lessunsigned_2() const;
};

unsigned int LowDistanceOutOfStateCheck::CombatBehaviorBinaryExpression_op_lessunsigned_2() const
{
    return *this;
}
}   // namespace f4m_14115cc80

// @f4 0x14115cd10
// CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot>,CombatBehaviorExpression<Com   combatbehaviorexpression.h:63
namespace f4m_14115cd20 {
class CombatState { public: char pad; };

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        operator Actor*() const;
        char pad;
    };

    class CombatBehaviorTarget
    {
    public:
        operator Actor*() const;
        char pad;
    };
}

CombatState* CombatBehaviorController_GetCurrentCombatState();

struct OpNot {};
struct OpAnd {};
struct OpLessThan {};

typedef bool (CombatState::*CombatStateTest)() const;
typedef float (*ReferenceDistanceFunc)(const TESObjectREFR*, const TESObjectREFR*);

struct LowCombatExpression_14115cd20
{
    CombatStateTest pStateTest;                         // 0x00
    ReferenceDistanceFunc pFunc;                        // 0x08
    CombatBehaviorTree::CombatBehaviorAttacker Attacker; // 0x10
    CombatBehaviorTree::CombatBehaviorTarget Target;     // 0x11
    char pad12[6];
    float fValue;                                       // 0x18

    bool EvaluateNot() const { return !(CombatBehaviorController_GetCurrentCombatState()->*pStateTest)(); }
    float EvaluateFunc() const { return pFunc((Actor*)Attacker, (Actor*)Target); }
    bool EvaluateLess() const { return EvaluateFunc() < fValue; }
    bool Evaluate() const { return EvaluateNot() && EvaluateLess(); }

    unsigned int CombatBehaviorExpression_op_lessunsigned() const;
};

// src: PC_PDB_2019 0x14115cd20 (CombatBehaviorExpression<...OpAnd>::operator unsigned int)
unsigned int LowCombatExpression_14115cd20::CombatBehaviorExpression_op_lessunsigned() const
{
    return Evaluate();
}
}   // namespace f4m_14115cd20

// @f4 0x14115d620
// OpAnd::Apply<unsigned int,CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState,bool (__cdecl CombatState::*)(void)const>,OpNot>,CombatBehaviorExpression<CombatBehaviorBinaryExpression<Co   combatbehaviorexpression.h:26
namespace f4m_14115d630 {
struct Item_14115d630
{
    float (*score)(void* a, void* b);   // 0x00
    char data[0x8];                     // 0x08
    float threshold;                    // 0x10
};

struct Filter_14115d630
{
    bool (*reject)(void* value);        // 0x00
    bool OpAnd_Apply(Item_14115d630* item);
};

void* CombatBehaviorController_GetCurrentCombatState(Filter_14115d630* self);
void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(void* p);
void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(void* p);

bool Filter_14115d630::OpAnd_Apply(Item_14115d630* item)
{
    if (!reject(CombatBehaviorController_GetCurrentCombatState(this)))
    {
        void* b = CombatBehaviorTree_CombatBehaviorTarget_op_convert(&item->data[1]);
        void* a = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&item->data[0]);
        if (item->score(a, b) < item->threshold)
            return true;
    }
    return false;
}
}   // namespace f4m_14115d630
