#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <float.h>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"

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
