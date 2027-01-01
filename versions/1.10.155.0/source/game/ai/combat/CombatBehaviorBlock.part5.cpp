#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <type_traits>

// @f4 0x1410f2e40
// CombatBehaviorBash::Update   combatbehaviorblock.cpp:450
namespace f4m_1410f2e50 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;
class CombatBehaviorTreeNode;
class HandleManager;
template <int A, int B> class BSUntypedPointerHandle;
template <class T> class NiPointer;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    uint32_t iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();

    void DecRefHandle() throw()
    {
        if ((AtomicDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class Actor
{
public:
    uint32_t GetAttackState() const { return (uiActorStateFlags >> 25) & 7; }

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
    char pad30[0x130 - 0x30];
    uint32_t uiActorStateFlags;     // 0x130 (ActorState)
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

extern const ActorHandle BSUntypedPointerHandle_hNull;    // the null handle

// Actor source as held by the combat controller: the cached actor wins over the handle.
struct CombatActorSource_1410f2e50
{
    Actor* pCached;
    ActorHandle hActor;

    CombatActorSource_1410f2e50(Actor* apCached, ActorHandle ahActor)
        : pCached(apCached), hActor(apCached ? BSUntypedPointerHandle_hNull : ahActor) {}
};

struct CombatActorResolver_1410f2e50
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    void Resolve(const CombatActorSource_1410f2e50& arSource)
    {
        if (arSource.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = arSource.pCached;
        }
    }
};

class CombatController
{
public:
    char pad000[0x68];
    ActorHandle hAttacker;      // 0x68
    char pad06c[0x178 - 0x6c];
    Actor* pCachedAttacker;     // 0x178
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_1410f2e50
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

struct CombatBlackboard_1410f2e50
{
    char pad00[0x68];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                      // 0x000
    StackFrameArray_1410f2e50 StackFrameArray;      // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                           // 0x128
    char pad138[0x158 - 0x138];
    CombatBlackboard_1410f2e50* pBlackboard;        // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorBash
{
public:
    void Update();
};

// src: PC_PDB_2019 0x1410f2e50
void CombatBehaviorBash::Update()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pBlackboard->pCombatController;
    CombatActorSource_1410f2e50 source(controller->pCachedAttacker, controller->hAttacker);
    CombatActorResolver_1410f2e50 spattacker;
    spattacker.Resolve(source);
    Actor* held = spattacker.spActor.m_pObject;
    Actor* attacker = spattacker.pActor;
    if (attacker->GetAttackState() == 0)
        CombatBehaviorController_pCurrentThread->Ascend();
    if (held)
        held->handleRef.DecRefHandle();
}
}   // namespace f4m_1410f2e50

// @f4 0x1410f4180
// <lambda_2de2799d301001fc936437099a2214e4>::operator()   combatbehaviorblock.cpp:122
namespace f4m_1410f4190 {
// The object whose field is tested.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x08];
    void* m_pField08;   // +0x08
};

// The holder of the object pointer.  src: reasoned name
struct Self {
    Object* m_pObject;   // +0x00
};

// The comparison scale.  src: data in the executable
extern "C" float DEG_90_f;

// Reports whether the point is within the scaled limit.  src: traced callee
extern "C" bool Actor_IsPointInAimCone(void* pObject, void* pPoint, float fLimit);

// Tells whether the point is closer than the limit.  src: reasoned name
int lambda_2de2799d_op_call(Self* self, void* pPoint)
{
    Object* pObject = *(Object**)self;
    void* pField = pObject->m_pField08;
    return !Actor_IsPointInAimCone(pField, (char*)pPoint + 0x18, DEG_90_f);
}
}   // namespace f4m_1410f4190

// @f4 0x1410f4f50
// BSTArray<NiPointer<CombatThreat>,BSTArrayHeapAllocator>::ForEach<<lambda_2de2799d301001fc936437099a2214e4> >   bstarray.h:712
namespace f4m_1410f4f60 {
extern float DEG_90_f;

struct Element
{
    uint8_t unk00[0x18];
    float position[3];
};

struct Tester
{
    bool Actor_IsPointInAimCone(const float* position, float radius);
};

struct TestContext
{
    void* unk00;
    Tester* tester;

    Tester* GetTester() const { return tester; }
};

struct TestVisitor
{
    TestContext* context;
    int operator()(Element* element) const
    {
        return !context->GetTester()->Actor_IsPointInAimCone(element->position, DEG_90_f);
    }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Element** begin() { return size == 0 ? 0 : static_cast<Element**>(data); }
    Element** end() { return size == 0 ? 0 : static_cast<Element**>(data) + size; }

    int BSTArray_ForEach(const TestVisitor& visitor);
};

int ElementArray::BSTArray_ForEach(const TestVisitor& visitor)
{
    int result = 1;
    for (Element* element : *this)
    {
        result = visitor(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410f4f60
