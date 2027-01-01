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

// @f4 0x14115e600
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_14115e610 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_14115e610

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
