#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include <string.h>
#include <cstdint>
#include <atomic>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x14110ffd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Abort   combatbehaviortreenode.inl:48
namespace f4m_14110ffe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14110ffe0

// @f4 0x141112320
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141112330 {
class CombatBehaviorSetBlackboardData;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>:
// shrinks the child counter of the given node data by four.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::AdjustChildCount(void* node)
{
    static_cast<CombatBehaviorNodeData*>(node)->childCount -= 4;
}
}   // namespace f4m_141112330

// @f4 0x141112690
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411126a0 {
extern int DAT_145ad9220;
extern unsigned char DAT_145ad9218[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad9220 & 1) == 0)
    {
        DAT_145ad9220 = DAT_145ad9220 | 1;
        BSFixedString_ctor(DAT_145ad9218, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad9218;
}
}   // namespace f4m_1411126a0

// @f4 0x141114050
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::GetType   combatbehaviortreenode.h:91
namespace f4m_141114060 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad9220;
extern FixedString DAT_145ad9218;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_7();

// Combat behavior tree node object (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData...>).
struct CombatBehaviorNodeObject
{
    void* vtable;

    const FixedString* CombatBehaviorTreeNodeObjectBase_GetType_5() const;
};

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorNodeObject::CombatBehaviorTreeNodeObjectBase_GetType_5() const
{
    if (!(DAT_145ad9220 & 1))
    {
        DAT_145ad9220 |= 1;
        BSFixedString_ctor(&DAT_145ad9218, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return &DAT_145ad9218;
}
}   // namespace f4m_141114060

// @f4 0x141115b40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141115b50 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_2()
{
}
}   // namespace f4m_141115b50

// @f4 0x141116ee0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Update   combatbehaviortreenode.inl:38
namespace f4m_141116ef0 {
struct CombatBehaviorThread;

class CombatBehaviorTreeNodeObjectBase;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_5(CombatBehaviorTreeNodeObjectBase* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141116ef0

// @f4 0x141117050
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::Validate   combatbehaviortreenode.h:89
namespace f4m_141117060 {
class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_141117060
