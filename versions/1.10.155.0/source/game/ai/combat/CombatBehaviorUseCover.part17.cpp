#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"
#include <type_traits>
#include "BSFixedString.h"
#include <new>
#include <atomic>
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>
#include "BSPathingLocation.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1411c2b00
// <lambda_e689cc455f4042a3d9dd325b2d866fd1>::operator()   aiprocess.h:1380
namespace f4m_1411c2b10 {
void BSTArray_Add(void* target);

int32_t lambda_e689cc45_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_1411c2b10

// @f4 0x1411c2b30
// <lambda_89ff3d097c303e2baec9a7de39cbd0f2>::operator()   aiprocess.h:1395
namespace f4m_1411c2b40 {
void BSTArray_Add_2(void* target);

int32_t lambda_89ff3d09_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_1411c2b40

// @f4 0x1411c4bd0
// <lambda_75ca4eeab6a1591b074dc5ebedb7ac42>::operator()   aiprocess.h:1441
namespace f4m_1411c4be0 {
// src: modding community (TESForm_1411c4be0, formType at 0x1A)
struct TESForm_1411c4be0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_1411c4be0* const& form);

struct FormTypeFilter_1411c4be0
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_75ca4eea_op_call(const FormTypeFilter_1411c4be0* filter, TESForm_1411c4be0* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1411c4be0

// @f4 0x1411c4c10
// <lambda_bdea5f774f9044ce40f33b3ba51dd398>::operator()   aiprocess.h:1453
namespace f4m_1411c4c20 {
void BSTArray_Add_2(void* apArg1);

int lambda_bdea5f77_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1411c4c20

// @f4 0x1411c4d10
// <lambda_e08498161071a9855ea663ad5868ce3d>::operator()   aiprocess.h:1441
namespace f4m_1411c4d20 {
struct Form_1411c4d20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1411c4d20
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1411c4d20** form);

struct Functor_1411c4d20
{
    const uint8_t* formType;
    Collector_1411c4d20** collector;

    uint32_t operator()(Form_1411c4d20** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_e0849816_op_call(Functor_1411c4d20* self, Form_1411c4d20** form)
{
    return (*self)(form);
}
}   // namespace f4m_1411c4d20

// @f4 0x1411c5ad0
// CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<RandomChoiceChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_1411c5ae0 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* CombatBehaviorStack_Allocate(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace f4m_1411c5ae0

// @f4 0x1411c60f0
// CombatBehaviorStack::Allocate<CombatBehaviorIgnoreFailure>   combatbehaviorstack.inl:74
namespace f4m_1411c6100 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* CombatBehaviorStack_Allocate_12(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace f4m_1411c6100

// @f4 0x1411c6140
// CombatBehaviorStack::Allocate<CombatBehaviorLoop>   combatbehaviorstack.inl:74
namespace f4m_1411c6150 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that runs its children again and again.  src: RTTI (name); layout src: reasoned
class CombatBehaviorLoop {
public:
    CombatBehaviorLoop() : current(0) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t current;
};

// Makes room for a CombatBehaviorLoop on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoop>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorLoop) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorLoop;
    return object;
}
}   // namespace f4m_1411c6150

// @f4 0x1411c6f10
// CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >   combatbehaviortree.inl:100
namespace f4m_1411c6f20 {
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

// src: RTTI
class RandomChoiceChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Create();
}   // namespace f4m_1411c6f20

// @f4 0x1411c6f80
// CombatBehaviorTree::CreateObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >   combatbehaviortree.inl:100
namespace f4m_1411c6f90 {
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

// src: RTTI
class RandomChanceChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorFallbackSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::Create();
}   // namespace f4m_1411c6f90

// @f4 0x1411c74e0
// CombatBehaviorTree::CreateObject<CombatBehaviorIgnoreFailure>   combatbehaviortree.inl:100
namespace f4m_1411c74f0 {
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

class CombatBehaviorIgnoreFailure;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::Create();
}   // namespace f4m_1411c74f0

// @f4 0x1411c7550
// CombatBehaviorTree::CreateObject<CombatBehaviorLoop>   combatbehaviortree.inl:100
namespace f4m_1411c7560 {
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

class CombatBehaviorLoop;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::Create();
}   // namespace f4m_1411c7560

// @f4 0x1411c9dc0
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >
namespace f4m_1411c9dd0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d788f8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d788f8;
    return this;
}
}   // namespace f4m_1411c9dd0

// @f4 0x1411c9df0
// CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >
namespace f4m_1411c9e00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78d18[];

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
    vftable = DAT_142d78d18;
    return this;
}
}   // namespace f4m_1411c9e00

// @f4 0x1411ca000
// CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>
namespace f4m_1411ca010 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78b98[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_13();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_13()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78b98;
    return this;
}
}   // namespace f4m_1411ca010

// @f4 0x1411ca030
// CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::CombatBehaviorTreeNodeObject<CombatBehaviorLoop>
namespace f4m_1411ca040 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78718[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_14();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_14()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78718;
    return this;
}
}   // namespace f4m_1411ca040

// @f4 0x1411ca090
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >
namespace f4m_1411ca0a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78898[];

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
    vftable = DAT_142d78898;
    return this;
}
}   // namespace f4m_1411ca0a0

// @f4 0x1411ca0c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >
namespace f4m_1411ca0d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78cb8[];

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
    vftable = DAT_142d78cb8;
    return this;
}
}   // namespace f4m_1411ca0d0

// @f4 0x1411ca2d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>
namespace f4m_1411ca2e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78b38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_11();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_11()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78b38;
    return this;
}
}   // namespace f4m_1411ca2e0

// @f4 0x1411ca300
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>
namespace f4m_1411ca310 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d786b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_12();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_12()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d786b8;
    return this;
}
}   // namespace f4m_1411ca310

// @f4 0x1411ccc30
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::`scalar deleting destructor'
namespace f4m_1411ccc40 {
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void CombatBehaviorTreeNode_dtor(void* node);
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI RandomChoiceChildSelector; REASONED deleting destructor for its behavior tree node.
void* DeleteRandomChoiceChildSelectorNode(void* node, unsigned int flags) {
    CombatBehaviorTreeNode_dtor(node);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_1411ccc40

// @f4 0x1411ccc90
// CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::`scalar deleting destructor'
namespace f4m_1411ccca0 {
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
}   // namespace f4m_1411ccca0

// @f4 0x1411cd0b0
// CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::`scalar deleting destructor'
namespace f4m_1411cd0c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_12(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd0c0

// @f4 0x1411cd110
// CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::`scalar deleting destructor'
namespace f4m_1411cd120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_13(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd120

// @f4 0x1411cd1d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::`scalar deleting destructor'
namespace f4m_1411cd1e0 {
struct EffectController;
struct MemoryManager;

extern "C" {
    extern int32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;

    void CombatBehaviorTreeNode_dtor(EffectController*);
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

EffectController* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(EffectController* controller, unsigned flags)
{
    CombatBehaviorTreeNode_dtor(controller);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, controller, false);
    }
    return controller;
}
}   // namespace f4m_1411cd1e0

// @f4 0x1411cd230
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::`scalar deleting destructor'
namespace f4m_1411cd240 {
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
}   // namespace f4m_1411cd240

// @f4 0x1411cd650
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::`scalar deleting destructor'
namespace f4m_1411cd660 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_13(void* apArg1, int apArg2)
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
}   // namespace f4m_1411cd660

// @f4 0x1411cd6b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::`scalar deleting destructor'
namespace f4m_1411cd6c0 {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::`scalar deleting destructor'
// src: PDB 1.10.155

extern void CombatBehaviorTreeNode_dtor(void* obj);
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned int* state);
extern void MemoryManager_Deallocate(unsigned char* buffer, void* obj, bool release);
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_14(void* thisPtr, int flags)
{
    CombatBehaviorTreeNode_dtor(thisPtr);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1411cd6c0

// @f4 0x1411ce1b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce1c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class RandomChoiceChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce1c0

// @f4 0x1411ce1e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce1f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class RandomChanceChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce1f0

// @f4 0x1411ce3f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce400 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorIgnoreFailure;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce400

// @f4 0x1411ce420
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce430 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLoop;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce430

// @f4 0x1411d01d0
// AITimer::ElapsedTimePercent   aitimer.h:36
namespace f4m_1411d01e0 {
extern "C" float DAT_142c4b1f4;
extern "C" float AITimer_fTimer;

struct TargetStruct
{
    float val0;
    float val4;
};

extern "C" float AITimer_ElapsedTimePercent(TargetStruct* self)
{
    float threshold = DAT_142c4b1f4;
    float v1 = self->val4;

    if (v1 > threshold)
    {
        float v0 = self->val0;
        float v_const = AITimer_fTimer;
        return (v_const - v0) / v1;
    }

    return 0.0f;
}
}   // namespace f4m_1411d01e0

// @f4 0x1411d0200
// CombatBehaviorChildSelector<RandomChoiceChildSelector>::Enter   combatbehaviorflowcontrol.inl:29
namespace f4m_1411d0210 {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext1411d0210 {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext1411d0210* CombatBehaviorController_pCurrentThread; // current thread's context

int RandomChoiceChildSelector_SelectChild(const char* name, void* table, int length);
void CombatBehaviorThread_Descend(ThreadContext1411d0210* context, int index);
void CombatBehaviorThread_SetFailed(ThreadContext1411d0210* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext1411d0210* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void CombatBehaviorChildSelector_Enter(const char* prefixedName)
{
    void* table = CombatBehaviorController_pCurrentThread->nameTable;
    int index = RandomChoiceChildSelector_SelectChild(prefixedName + 1, table, -1);
    if (index != -1) {
        CombatBehaviorThread_Descend(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411d0210

// @f4 0x1411d0260
// CombatBehaviorFallbackSelector<RandomChanceChildSelector>::Enter   combatbehaviorflowcontrol.inl:79
namespace f4m_1411d0270 {
struct BehaviorThreadContext_1411d0270 {
    char pad000[0x138];
    void* data;                 // 0x138
};

struct Node_1411d0270 {
    uint32_t pad00;
    uint32_t key[1];            // 0x04
    uint32_t index;             // 0x08

    void CombatBehaviorFallbackSelector_Enter();
};

extern __declspec(thread) BehaviorThreadContext_1411d0270* CombatBehaviorController_pCurrentThread;

uint32_t RandomChanceChildSelector_SelectChild(void* key, void* data, uint32_t index);
void CombatBehaviorThread_Descend(void* context, uint32_t index);
void CombatBehaviorThread_SetFailed(void* context, bool failed);
void CombatBehaviorThread_Ascend(void* context);

void Node_1411d0270::CombatBehaviorFallbackSelector_Enter()
{
    uint32_t i = index;
    void* data = CombatBehaviorController_pCurrentThread->data;
    index = RandomChanceChildSelector_SelectChild(key, data, i);
    if (index != 0xffffffff) {
        CombatBehaviorThread_Descend(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411d0270

// @f4 0x1411d0680
// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0690 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class CombatBehaviorTreeNode;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
    uint8_t pad124[0x14];
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (the node that is running)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The empty first base of a behavior (the selector sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Picks which child of a node runs next.  src: modding community (Buffout 4 PDB)
class RandomChoiceChildSelector {
public:
    // RandomChoiceChildSelector::SelectChild(CombatBehaviorTreeNode*,uint)  // src: modding community (Buffout 4 PDB)
    uint32_t RandomChoiceChildSelector_SelectChild(CombatBehaviorTreeNode* node, uint32_t previous);
    uint32_t SelectChild(CombatBehaviorTreeNode* node, uint32_t previous) { return RandomChoiceChildSelector_SelectChild(node, previous); }
};

// A behavior that runs the child its selector picks; it fails when there is none.  src: RTTI
template <class Selector>
class CombatBehaviorChildSelector : public CombatBehaviorBase, public Selector {
public:
    // Picks a child and enters it, or fails.  src: reasoned
    void Enter()
    {
        uint32_t child = SelectChild(CombatBehaviorController_pCurrentThread->activeNode, 0xFFFFFFFF);
        if (child != 0xFFFFFFFF) {
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Descend(child);
        } else {
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_SetFailed(true);
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Ascend();
        }
    }
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChildSelector<RandomChoiceChildSelector>))) CombatBehaviorChildSelector<RandomChoiceChildSelector>;
    thread->GetObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>()->Enter();
}
}   // namespace f4m_1411d0690

// @f4 0x1411d0bb0
// CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0bc0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSequence_Enter(void* self);

struct FUN_1411d0bc0_Struct {
    uint8_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_8(FUN_1411d0bc0_Struct* self, FUN_1411d0bc0_Struct* other)
{
    uint32_t newSize = other->unk0c + 4;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldOffset = other->unk0c;
    other->unk0c = newSize;
    uint32_t* slot = reinterpret_cast<uint32_t*>(other->data + oldOffset);
    if (slot != nullptr) {
        *slot = 0;
    }
    void* target = other->data + other->unk120;
    CombatBehaviorSequence_Enter(target);
}
}   // namespace f4m_1411d0bc0

// @f4 0x1411d0f10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d0f20 {
// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase (a CombatBehavior child selector):
// decrement the signed child counter held at +0xC of the node it is given by 4.
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1411d0f20

// @f4 0x1411d0f20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d0f30 {
// The node stack a combat behavior tree pops from: a base pointer and a byte offset.
struct CombatBehaviorNodeStack {
    void* base;        // 0x00
    uint32_t unk08;    // 0x08
    uint32_t unk0C;    // 0x0c
};

class RandomChanceChildSelector;
template <class T> class CombatBehaviorFallbackSelector;

template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void CombatBehaviorTreeNodeObjectBase_Exit_2(CombatBehaviorNodeStack* stack);
};

// src: RTTI (virtual slot 3). Drops this node's bytes from the stack's byte offset.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::CombatBehaviorTreeNodeObjectBase_Exit_2(CombatBehaviorNodeStack* stack)
{
    stack->unk0C -= 12;
}
}   // namespace f4m_1411d0f30

// @f4 0x1411d1210
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d1220 {
class CombatBehaviorIgnoreFailure;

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
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>:
// shrinks the child counter of the given node data by four.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::AdjustChildCount(void* node)
{
    static_cast<CombatBehaviorNodeData*>(node)->childCount -= 4;
}
}   // namespace f4m_1411d1220

// @f4 0x1411d1220
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d1230 {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<VCombatBehaviorLoop> (RTTI):
// decreases the signed 32-bit counter at +0x0C of the node it is given by 4.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_8(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_8(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1411d1230

// @f4 0x1411d15f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1600 {
extern int DAT_145ada380;
extern unsigned char DAT_145ada378[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ada380 & 1) == 0)
    {
        DAT_145ada380 = DAT_145ada380 | 1;
        BSFixedString_ctor(DAT_145ada378, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ada378;
}
}   // namespace f4m_1411d1600

// @f4 0x1411d1650
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1660 {
extern int DAT_145ada3e0;
extern unsigned char DAT_145ada3d8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ada3e0 & 1) == 0)
    {
        DAT_145ada3e0 = DAT_145ada3e0 | 1;
        BSFixedString_ctor(DAT_145ada3d8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ada3d8;
}
}   // namespace f4m_1411d1660

// @f4 0x1411d1a70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1a80 {
extern int DAT_145ada3c0;
extern unsigned char DAT_145ada3b8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_17();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_13()
{
    if ((DAT_145ada3c0 & 1) == 0)
    {
        DAT_145ada3c0 = DAT_145ada3c0 | 1;
        BSFixedString_ctor(DAT_145ada3b8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_17);
    }
    return DAT_145ada3b8;
}
}   // namespace f4m_1411d1a80

// @f4 0x1411d1ad0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1ae0 {
extern int DAT_145ada360;
extern unsigned char DAT_145ada358[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_18();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_14()
{
    if ((DAT_145ada360 & 1) == 0)
    {
        DAT_145ada360 = DAT_145ada360 | 1;
        BSFixedString_ctor(DAT_145ada358, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_18);
    }
    return DAT_145ada358;
}
}   // namespace f4m_1411d1ae0

// @f4 0x1411d3650
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3660 {
extern int DAT_145ada380;
extern unsigned char DAT_145ada378[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ada380 & 1) == 0)
    {
        DAT_145ada380 = DAT_145ada380 | 1;
        BSFixedString_ctor(DAT_145ada378, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ada378;
}
}   // namespace f4m_1411d3660

// @f4 0x1411d36b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d36c0 {
extern int DAT_145ada3e0;
extern unsigned char DAT_145ada3d8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ada3e0 & 1) == 0)
    {
        DAT_145ada3e0 = DAT_145ada3e0 | 1;
        BSFixedString_ctor(DAT_145ada3d8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ada3d8;
}
}   // namespace f4m_1411d36c0

// @f4 0x1411d3ad0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3ae0 {
extern int DAT_145ada3c0;
extern unsigned char DAT_145ada3b8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_17();

void* CombatBehaviorTreeNodeObjectBase_GetType_13()
{
    if ((DAT_145ada3c0 & 1) == 0)
    {
        DAT_145ada3c0 = DAT_145ada3c0 | 1;
        BSFixedString_ctor(DAT_145ada3b8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_17);
    }
    return DAT_145ada3b8;
}
}   // namespace f4m_1411d3ae0

// @f4 0x1411d3b30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3b40 {
extern int DAT_145ada360;
extern unsigned char DAT_145ada358[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_18();

void* CombatBehaviorTreeNodeObjectBase_GetType_14()
{
    if ((DAT_145ada360 & 1) == 0)
    {
        DAT_145ada360 = DAT_145ada360 | 1;
        BSFixedString_ctor(DAT_145ada358, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_18);
    }
    return DAT_145ada358;
}
}   // namespace f4m_1411d3b40

// @f4 0x1411d3ea0
// CombatBehaviorFallbackSelector<RandomChanceChildSelector>::LoadGame   combatbehaviorflowcontrol.inl:124
namespace f4m_1411d3eb0 {
extern "C" void RandomChanceChildSelector_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void CombatBehaviorFallbackSelector_LoadGame(void* self, void* dst)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    RandomChanceChildSelector_LoadGame(p + 4);
    BGSLoadGameBuffer_LoadDataEndian(dst, p + 8, 4, 4);
}
}   // namespace f4m_1411d3eb0

// @f4 0x1411d45b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d45c0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_12(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1411d45c0

// @f4 0x1411d45e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d45f0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSequence_LoadGame(void* self, void* arg);

struct Cls_1411d45f0 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_13(Cls_1411d45f0* self, Cls_1411d45f0* other, void* arg)
{
    uint32_t newSize = other->size + 4;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    uint32_t* slot = reinterpret_cast<uint32_t*>(other->data + oldSize);
    if (slot != nullptr) {
        *slot = 0;
    }
    void* target = other->data + other->offset120;
    CombatBehaviorSequence_LoadGame(target, arg);
}
}   // namespace f4m_1411d45f0

// @f4 0x1411d5410
// CombatBehaviorFallbackSelector<RandomChanceChildSelector>::SaveGame   combatbehaviorflowcontrol.inl:113
namespace f4m_1411d5420 {
extern "C" void RandomChanceChildSelector_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_1411d5420 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Buf_1411d5420 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" void CombatBehaviorFallbackSelector_SaveGame(Cls_1411d5420* self, Buf_1411d5420* buf)
{
    RandomChanceChildSelector_SaveGame(&self->unk04);
    uint32_t value = self->unk08;
    uint32_t newCount = buf->unk14 + 4;
    if (newCount > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newCount);
    }
    uint32_t pos = buf->unk14;
    uint8_t* data = buf->data;
    *reinterpret_cast<uint32_t*>(data + pos) = value;
    buf->unk14 = newCount;
}
}   // namespace f4m_1411d5420

// @f4 0x1411d54a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d54b0 {
extern "C" void RandomChanceChildSelector_SaveGame(void* self, void* src);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_14115b450 {
    uint8_t unk00[0x08];
    void* data;
    uint32_t unk10;
    uint32_t size;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* self, Cls_14115b450* src, Cls_14115b450* dst)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x120);
    uint8_t* base = static_cast<uint8_t*>(*reinterpret_cast<void**>(src)) + offset;
    RandomChanceChildSelector_SaveGame(base + 4, dst);
    uint32_t value = *reinterpret_cast<uint32_t*>(base + 8);
    uint32_t newSize = dst->size + 4;
    if (newSize > dst->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(dst, newSize);
    }
    uint32_t pos = dst->size;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(dst->data) + pos) = value;
    dst->size = newSize;
}
}   // namespace f4m_1411d54b0

// @f4 0x1411d56e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d56f0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_11()
{
}
}   // namespace f4m_1411d56f0

// @f4 0x1411d56f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d5700 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorSequence_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_12(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorSequence_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d5700

// @f4 0x1411d6a40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6a50 {
struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Makes the current node's parent the running thread's current node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent.
void CombatBehaviorTreeNodeObjectBase_Update(void* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411d6a50

// @f4 0x1411d6bb0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6bc0 {
void CombatBehaviorLoop_Update(void *adjusted);

void CombatBehaviorTreeNodeObjectBase_Update_14(void *, void *object) {
  char *bytes = static_cast<char *>(object);
  uint32_t offset = *reinterpret_cast<const uint32_t *>(bytes + 0x120);
  char *base = static_cast<char *>(*reinterpret_cast<void **>(object));
  CombatBehaviorLoop_Update(base + offset);
}
}   // namespace f4m_1411d6bc0

// @f4 0x1411d7100
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d7110 {
class CombatBehaviorIgnoreFailure;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_13(CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_1411d7110

// @f4 0x1411d7110
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d7120 {
class CombatBehaviorLoop;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_14(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorNode_Validate(thread);
}
}   // namespace f4m_1411d7120

// @f4 0x142abfaa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abfab0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abfab0

// @f4 0x142abfae0
// `dynamic initializer for 'CombatEventT<CombatMovementEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142abfaf0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t CombatEventT_uiEventID_3;

extern "C" uint32_t init_uiEventID_2()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID_3 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abfaf0

// @f4 0x142bed450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bed460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bed460

// @f4 0x142bed5b0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada378;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145ada378); }
}   // namespace f4m_142bed5c0

// @f4 0x142bed5c0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3d8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ada3d8); }
}   // namespace f4m_142bed5d0

// @f4 0x142bed670
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3b8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_17() { BSFixedString_dtor(&DAT_145ada3b8); }
}   // namespace f4m_142bed680

// @f4 0x142bed680
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada358;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_18() { BSFixedString_dtor(&DAT_145ada358); }
}   // namespace f4m_142bed690
