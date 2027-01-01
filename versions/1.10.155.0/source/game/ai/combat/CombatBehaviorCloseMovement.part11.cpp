#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <type_traits>
#include "BSPathingLocation.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x1410fccf0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement,bool (__cdecl CombatBehaviorContextCloseMovement::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1410fcd00 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_1410fcd00

// @f4 0x1410fe970
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement,bool (__cdecl CombatBehaviorContextCloseMovement::*)(void)const> > >::Com   combatbehaviortreenode.h:281
namespace f4m_1410fe980 {
// CombatBehaviorTreeValueNodeT_ctor: CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<
// CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (...) const>>> constructor:
// builds the base node, stores the value and the expression.

class CombatBehaviorContextCloseMovement;

template <class Context, class Func>
class CombatBehaviorMemberFunc;

template <class Func>
class CombatBehaviorExpression;

typedef bool (CombatBehaviorContextCloseMovement::*CloseMovementPredicate)() const;

struct CombatBehaviorExpressionData
{
    void* data;
};

template <class T, class Expression>
class CombatBehaviorTreeValueNodeT
{
public:
    virtual ~CombatBehaviorTreeValueNodeT() {}

    CombatBehaviorTreeValueNodeT* CombatBehaviorTreeValueNodeT_ctor(const CombatBehaviorExpressionData* a_expression, void* a_value);
    void CombatBehaviorTreeNode_ctor();

    unsigned char pad08[0x20];
    void* value;
    void* expression;
};

typedef CombatBehaviorTreeValueNodeT<
    unsigned int,
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, CloseMovementPredicate> > >
    CloseMovementValueNode;

template <>
CloseMovementValueNode* CloseMovementValueNode::CombatBehaviorTreeValueNodeT_ctor(const CombatBehaviorExpressionData* a_expression,
                                                              void* a_value)
{
    CombatBehaviorTreeNode_ctor();
    value = a_value;
    this->CloseMovementValueNode::~CombatBehaviorTreeValueNodeT();
    expression = a_expression->data;
    return this;
}
}   // namespace f4m_1410fe980

// @f4 0x1410ffed0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement,bool (__cdecl CombatBehaviorContextCloseMovement::*)(void)const> > >::`sc
namespace f4m_1410ffee0 {
struct CombatBehaviorValueNode;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(CombatBehaviorValueNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

CombatBehaviorValueNode* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(CombatBehaviorValueNode* node, uint32_t deleteFlags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_1410ffee0
