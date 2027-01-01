#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f3a9e0
// MovementHandlerAgentStairsHelper::Activate   movementhandleragentstairshelper.cpp:99
namespace f4m_140f3a9f0 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls_140f3a9f0 {
    uint8_t unk00[0x10];
    void* obj10;
    uint8_t unk18[0x8];
    void* result20;
};

extern "C" void MovementHandlerAgentStairsHelper_Activate(Cls_140f3a9f0* self)
{
    void* obj = self->obj10;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef uint32_t(__fastcall* Fn)(void*);
    uint32_t id = reinterpret_cast<Fn>(vtable[1])(obj);
    void* result = TESForm_GetFormByNumericID(id);
    if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x41) {
        self->result20 = result;
    } else {
        self->result20 = nullptr;
    }
}
}   // namespace f4m_140f3a9f0

// @f4 0x140f3aa30
// MovementHandlerAgentStairsHelper::UpdateSmallDelta   movementhandleragentstairshelper.cpp:112
namespace f4m_140f3aa40 {
extern char IMovementSetStaticAvoider_TypeString;
extern char IMovementQueryStaticAvoider_TypeString;
extern float DAT_1437995e8;
extern float DAT_142c4b1b8;

class Interface_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual bool Query();               // +0x10
};

class Interface2_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual void SetFlag(bool flag);    // +0x10
};

class Owner_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* GetInterface(const char* id);   // +0x18
};

struct Data_140f3aa40
{
    char pad00[0x90];
    float f90;                          // 0x90
    char pad94[0xb4 - 0x94];
    float fb4;                          // 0xb4
};

struct Actor_140f3aa40
{
    char pad00[0x41c];
    uint32_t id;                        // 0x41c
};

struct Target_140f3aa40
{
    char pad00;
};

Actor_140f3aa40* Actor_GetCharController(Target_140f3aa40* target);
bool bhkUtilFunctions_GetMaterialIsStairs(uint32_t id);

class MovementHandlerAgentStairsHelper
{
public:
    virtual void v00();
    virtual void v01();
    virtual void MovementHandlerAgentStairsHelper_UpdateSmallDelta(Data_140f3aa40** data);

    bool IsActive()
    {
        if (target)
        {
            Actor_140f3aa40* actor = Actor_GetCharController(target);
            if (actor && bhkUtilFunctions_GetMaterialIsStairs(actor->id))
                return true;
        }
        return false;
    }

    Target_140f3aa40* target;           // 0x08
    Owner_140f3aa40* owner;             // 0x10
};

void MovementHandlerAgentStairsHelper::MovementHandlerAgentStairsHelper_UpdateSmallDelta(Data_140f3aa40** data)
{
    bool active = IsActive();
    if (owner)
    {
        Interface2_140f3aa40* a = (Interface2_140f3aa40*)owner->GetInterface(&IMovementSetStaticAvoider_TypeString);
        if (a)
            a->SetFlag(!active);
    }
    if (active)
    {
        float limit = DAT_1437995e8;
        float v = (*data)->f90;
        if (v >= DAT_142c4b1b8 && !(v >= limit))
            (*data)->f90 = limit;
        if (owner)
        {
            Interface_140f3aa40* b = (Interface_140f3aa40*)owner->GetInterface(&IMovementQueryStaticAvoider_TypeString);
            if (b && b->Query())
            {
                if (limit > (*data)->fb4)
                    (*data)->fb4 = limit;
            }
        }
    }
}
}   // namespace f4m_140f3aa40

// @f4 0x140f3b090
// BSTDerivedCreator<MovementHandlerAgentStairsHelper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140f3b0a0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern uint8_t DAT_142d48380[]; // the helper's default settings

class MovementHandlerAgentStairsHelper;
void MovementHandlerAgent_ctor(MovementHandlerAgentStairsHelper* helper) throw(); // base class constructor

// src: RTTI
class MovementHandlerAgentStairsHelper
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and members.
    MovementHandlerAgentStairsHelper()
    {
        stairs = NULL;
        settings = DAT_142d48380;
    }
    virtual void unk00();

    uint8_t unk08[0x10];
    void*   settings; // 0x18
    void*   stairs;   // 0x20
    uint64_t unk28;
};

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>)
struct StairsHelperCreator_140f3b0a0
{
    virtual void Unk00();
    virtual MovementHandlerAgentStairsHelper* Create(); // slot 1
};

// Virtual slot 1: creates a stairs helper.
MovementHandlerAgentStairsHelper* StairsHelperCreator_140f3b0a0::Create()
{
    MovementHandlerAgentStairsHelper* helper =
        static_cast<MovementHandlerAgentStairsHelper*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(MovementHandlerAgentStairsHelper), 0, false));
    if (helper)
    {
        MovementHandlerAgent_ctor(helper);
        helper->MovementHandlerAgentStairsHelper::MovementHandlerAgentStairsHelper();
        return helper;
    }
    return NULL;
}
}   // namespace f4m_140f3b0a0

// @f4 0x142aaf320
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aaf330 {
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
}   // namespace f4m_142aaf330

// @f4 0x142aaf350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aaf360 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aaf360

// @f4 0x142be53b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be53c0 {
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
void DestroyNiPtrArray_142be53c0() {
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
}   // namespace f4m_142be53c0

// @f4 0x142be5440
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentStairsHelper''
namespace f4m_142be5450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3ac0;

void destroy_autoRegisterMovementHandlerAgentStairsHelper()
{
    DAT_145ad3ac0 = &DAT_142c69048;
}
}   // namespace f4m_142be5450
