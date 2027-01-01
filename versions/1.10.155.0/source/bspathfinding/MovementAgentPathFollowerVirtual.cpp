#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1425426a0
// MovementAgentPathFollowerVirtual::MovementAgentPathFollowerVirtual   movementagentpathfollowervirtual.cpp:51
namespace f4m_1425426b0 {
class MovementAgent {
public:
    MovementAgent() throw();
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementPlannerAgent {
public:
    virtual void Plan() = 0;
};

class __declspec(novtable) IMovementPathManagerAgent {
public:
    virtual void UpdatePath() = 0;
};

class __declspec(novtable) IMovementQueryPathFollowing {
public:
    virtual void QueryFollowing() = 0;
};

class __declspec(novtable) IMovementSetPathFollowing {
public:
    virtual void SetFollowing() = 0;
};

// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_FUN_141b10910 : BSSpinLock
{
    BSSpinLock_FUN_141b10910() throw();
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing { // src: named vtables
public:
    MovementAgentPathFollowerVirtual() throw();
    virtual void Update();
    virtual void Plan();
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();

private:
    BSSpinLock_FUN_141b10910 lock;
    uint32_t field40;
    void* field48;
    void* field50;
    void* field58;
};

MovementAgentPathFollowerVirtual::MovementAgentPathFollowerVirtual() throw()
{
    field40 = 0;
    field48 = 0;
    field50 = 0;
    field58 = 0;
}
}   // namespace f4m_1425426b0

// @f4 0x142542710
// MovementAgentPathFollowerVirtual::~MovementAgentPathFollowerVirtual   movementagentpathfollowervirtual.cpp:57
namespace f4m_142542720 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x10];
    Object4* m48; // +0x48
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_143030748[];
extern unsigned char DAT_143033fc8[];
extern unsigned char DAT_143034040[];
extern unsigned char DAT_143034068[];
extern unsigned char DAT_1430340a8[];
extern unsigned char DAT_143034198[];
extern unsigned char DAT_1438cc980[];
extern unsigned char IMovementSetPathFollowing_TypeString[];
extern unsigned char IMovementQueryPathFollowing_TypeString[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingSolution_dtor(void*);
void MovementAgent_dtor(void*);
void* IMovementInterface_dtor(void*);
void* IPipelineStageInterface_dtor(void*);
void* IMovementQueryPathFollowing_dtor(void*);

void MovementAgentPathFollowerVirtual_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_143033fc8;
    apArg1->m18 = DAT_143034040;
    apArg1->m20 = DAT_143034068;
    apArg1->m28 = DAT_1430340a8;
    apArg1->m30 = DAT_143034198;
    if (apArg1->m58 != 0)
    {
        apArg1->m58->vf4(IMovementQueryPathFollowing_TypeString);
        apArg1->m58->vf4(IMovementSetPathFollowing_TypeString);
        apArg1->m58 = 0;
    }
    void* value7 = apArg1->m50;
    if (apArg1->m50 != 0)
    {
        void* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m0) == 0)
        {
            BSPathingSolution_dtor(value3);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
        }
        value7 = value3;
    }
    if (apArg1->m48 != 0)
    {
        Object4* value8 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value8->vf0(1);
        }
    }
    apArg1->m30 = DAT_143030748;
    IMovementInterface_dtor(&apArg1->m30);
    IMovementQueryPathFollowing_dtor(&apArg1->m28);
    IPipelineStageInterface_dtor(&apArg1->m20);
    IPipelineStageInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace f4m_142542720

// @f4 0x142542850
// MovementAgentPathFollowerVirtual::GetPipelineStageInterface   movementagentpathfollowervirtual.cpp:67
namespace f4m_142542860 {
class MovementAgentPathFollowerVirtual;

extern void* IMovementPathManagerAgent_StageString;  // an interface id
extern void* IMovementPlannerAgent_StageString;  // an interface id

// src: RTTI (slot 3 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x20 for IMovementPathManagerAgent_StageString, +0x18 for IMovementPlannerAgent_StageString, otherwise null.
void* MovementAgentPathFollowerVirtual_GetPipelineStageInterface(MovementAgentPathFollowerVirtual* object, void* const* id)
{
    void* key = *id;
    if (key == IMovementPathManagerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    if (key == IMovementPlannerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    return 0;
}
}   // namespace f4m_142542860

// @f4 0x142542890
// MovementAgentPathFollowerVirtual::Activate   movementagentpathfollowervirtual.cpp:80
namespace f4m_1425428a0 {
class MovementAgentPathFollowerVirtual;

void MovementAgentPathFollowerVirtual_Activate(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace f4m_1425428a0

// @f4 0x1425428a0
// MovementAgentPathFollowerVirtual::Init   movementagentpathfollowervirtual.cpp:87
namespace f4m_1425428b0 {
class MovementAgentPathFollowerVirtual;

void MovementAgentPathFollowerVirtual_Init(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace f4m_1425428b0

// @f4 0x1425428b0
// MovementAgentPathFollowerVirtual::RegisterWithController   movementagentpathfollowervirtual.cpp:96
namespace f4m_1425428c0 {
class MovementAgentPathFollowerVirtual;

extern const void* IMovementQueryPathFollowing_TypeString;  // an interface id
extern const void* IMovementSetPathFollowing_TypeString;  // an interface id

struct Registry_1425428c0 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Keeps the
// registry at +0x58 and asks it for its two interfaces, stored at +0x28 and +0x30.
void MovementAgentPathFollowerVirtual_RegisterWithController(MovementAgentPathFollowerVirtual* object, Registry_1425428c0* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_1425428c0**>(bytes + 0x58) = registry;
    registry->Find(&IMovementQueryPathFollowing_TypeString, bytes + 0x28);
    (*reinterpret_cast<Registry_1425428c0**>(bytes + 0x58))->Find(&IMovementSetPathFollowing_TypeString, bytes + 0x30);
}
}   // namespace f4m_1425428c0

// @f4 0x142542900
// MovementAgentPathFollowerVirtual::UnregisterWithController   movementagentpathfollowervirtual.cpp:116
namespace f4m_142542910 {
class MovementAgentPathFollowerVirtual;

extern const void* IMovementQueryPathFollowing_TypeString;  // an interface id
extern const void* IMovementSetPathFollowing_TypeString;  // an interface id

struct Registry_142542910 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Withdraws its
// two interfaces from the registry kept at +0x58 and forgets the registry.
void MovementAgentPathFollowerVirtual_UnregisterWithController(MovementAgentPathFollowerVirtual* object)
{
    Registry_142542910*& registry = *reinterpret_cast<Registry_142542910**>(reinterpret_cast<char*>(object) + 0x58);
    if (registry) {
        registry->Remove(&IMovementQueryPathFollowing_TypeString);
        registry->Remove(&IMovementSetPathFollowing_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_142542910

// @f4 0x142542950
// MovementAgentPathFollowerVirtual::GetAgentType   movementagentpathfollowervirtual.cpp:137
namespace f4m_142542960 {
extern int DAT_146594d20;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementAgentPathFollowerVirtual_GetAgentType()
{
    if ((DAT_146594d20 & 1) == 0)
    {
        DAT_146594d20 = DAT_146594d20 | 1;
        BSFixedString_ctor(typeString_f, "Virtual Path Follower");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142542960

// @f4 0x1425429b0
// MovementAgentPathFollowerVirtual::QClassAgentType   movementagentpathfollowervirtual.cpp:147
namespace f4m_1425429c0 {
extern int DAT_146594d20;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementAgentPathFollowerVirtual_QClassAgentType()
{
    if ((DAT_146594d20 & 1) == 0)
    {
        DAT_146594d20 = DAT_146594d20 | 1;
        BSFixedString_ctor(typeString_f, "Virtual Path Follower");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1425429c0

// @f4 0x142542a10
// MovementAgentPathFollowerVirtual::GetAgentSaveType   movementagentpathfollowervirtual.cpp:156
namespace f4m_142542a20 {
// Returns a fixed byte-sized constant.
unsigned char MovementAgentPathFollowerVirtual_GetAgentSaveType() { return 14; }
}   // namespace f4m_142542a20

// @f4 0x142542a20
// MovementAgentPathFollowerVirtual::QClassAgentSaveType   movementagentpathfollowervirtual.cpp:164
namespace f4m_142542a30 {
// Returns a fixed byte-sized constant.
unsigned char MovementAgentPathFollowerVirtual_QClassAgentSaveType() { return 14; }
}   // namespace f4m_142542a30

// @f4 0x142542a30
// MovementAgentPathFollowerVirtual::GetPlannerAgentType   movementagentpathfollowervirtual.cpp:171
namespace f4m_142542a40 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementAgentPathFollowerVirtual_GetPlannerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_142542a40

// @f4 0x142542a50
// MovementAgentPathFollowerVirtual::GetPathManagerAgentType   movementagentpathfollowervirtual.cpp:178
namespace f4m_142542a60 {
struct BSTArray_142542a60
{
    void* vftable; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
};

void MovementAgentPathFollowerVirtual_GetPathManagerAgentType(BSTArray_142542a60* self)
{
    BSTArray_142542a60* other = (BSTArray_142542a60*)((uint8_t*)self - 0x20);
    ((void (**)(BSTArray_142542a60*))other->vftable)[1](other);
}
}   // namespace f4m_142542a60

// @f4 0x142542a70
// MovementAgentPathFollowerVirtual::UpdateSmallDelta   movementagentpathfollowervirtual.cpp:187
namespace f4m_142542a80 {
class MovementAgentPathFollowerVirtual;

void MovementAgentPathFollowerVirtual_UpdateSmallDelta(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace f4m_142542a80

// @f4 0x142542a80
// MovementAgentPathFollowerVirtual::UpdateLargeDelta   movementagentpathfollowervirtual.cpp:196
namespace f4m_142542a90 {
struct MovementPlannerUpdateDataLargeDelta
{
    float fTimeDelta;
};

class MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementPlannerAgent {
public:
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData) = 0;
};

class __declspec(novtable) IMovementPathManagerAgent {
public:
    virtual void UpdatePath() = 0;
};

class __declspec(novtable) IMovementQueryPathFollowing {
public:
    virtual void QueryFollowing() = 0;
};

class __declspec(novtable) IMovementSetPathFollowing {
public:
    virtual void SetFollowing() = 0;
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing {
public:
    enum PATH_FOLLOWER_STATE { STATE_IDLE = 0, STATE_FOLLOWING = 1 };
    enum PROCESS_STATE_RESULT { RESULT_NONE = -1 };

    virtual void Update();
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData);
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();

private:
    PROCESS_STATE_RESULT ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta& arUpdateData);

    BSSpinLock lock;
    uint32_t eState;
    void* spRequest;
    void* spPath;
    void* pRegisterInterface;
};

// src: PC_PDB_2019 0x142542a90
void MovementAgentPathFollowerVirtual::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData)
{
    int result = -1;
    do
    {
        switch (eState)
        {
        case 0:
        case 2:
        case 3:
            return;
        case 1:
            result = ProcessFollowingVirtualPath(arUpdateData);
            break;
        }
    } while (result == 1);
}
}   // namespace f4m_142542a90

// @f4 0x142542ad0
// MovementAgentPathFollowerVirtual::SetNewPath   movementagentpathfollowervirtual.cpp:473
namespace f4m_142542ae0 {
struct BSPathingRequest;
struct BSPathingSolution;
struct IMovementParameters;

template <class T>
struct BSTSmartPointer
{
    T* pPtr;
};

struct BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lock;
};

struct LockHolder { BSReadWriteLock* p; };

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
extern "C" void BSTSmartPointer_op_assign(BSTSmartPointer<BSPathingSolution>* dst, const BSTSmartPointer<BSPathingSolution>* src);

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct IMovementState
{
    void** __vftable;
};

struct BSPathingRequest
{
    void** __vftable;
    long uiRefCount;
    char pad0c[0xf4];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
};

struct IMovementParameters
{
    void** __vftable;
    long uiRefCount;
};

struct MovementAgent : BSIntrusiveRefCounted
{
    virtual ~MovementAgent();
    IMovementState* pMovementState;
};

struct IPipelineStageInterface
{
    virtual ~IPipelineStageInterface();
};

struct IMovementPlannerAgent : IPipelineStageInterface
{
    virtual void GetPlannerAgentType();
    virtual void UpdateSmallDelta();
    virtual void UpdateLargeDelta();
};

struct IMovementPathManagerAgent : IPipelineStageInterface
{
    virtual void GetPathManagerAgentType();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>* aspRequest, const BSTSmartPointer<BSPathingSolution>* aspSolution);
    virtual void PathManagerUpdate();
    virtual void ClearPath();
    virtual void AddRestrictionsForRepath();
    virtual void UpdateRestrictions();
};

struct IMovementInterface
{
    virtual ~IMovementInterface();
};

struct IMovementQueryPathFollowing : IMovementInterface
{
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual void QCurrentPathParameter();
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius();
};

struct IMovementSetPathFollowing : IMovementInterface
{
    virtual void StopMoving();
};

struct MovementAgentPathFollowerVirtual : MovementAgent, IMovementPlannerAgent, IMovementPathManagerAgent, IMovementQueryPathFollowing, IMovementSetPathFollowing
{
    BSReadWriteLock Lock;
    uint32_t eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    void* pRegisterInterface;

    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>* aspRequest, const BSTSmartPointer<BSPathingSolution>* aspSolution) override;
};

// src: PC_PDB_2019 0x142542ae0
void MovementAgentPathFollowerVirtual::SetNewPath(
    const BSTSmartPointer<BSPathingRequest>* aspRequest,
    const BSTSmartPointer<BSPathingSolution>* aspSolution)
{
    LockHolder lh;
    lh.p = &Lock;
    BSReadWriteLock_LockForWrite(lh.p);

    if (aspSolution->pPtr != spPath.pPtr)
    {
        BSPathingRequest* newRequest = aspRequest->pPtr;
        BSPathingRequest* oldRequest = spRequest.pPtr;
        if (newRequest != oldRequest)
        {
            if (newRequest != nullptr)
                _InterlockedIncrement(&newRequest->uiRefCount);
            spRequest.pPtr = newRequest;
            if (oldRequest != nullptr && _InterlockedDecrement(&oldRequest->uiRefCount) == 0)
                ((void (__fastcall*)(BSPathingRequest*, __int64))oldRequest->__vftable[0])(oldRequest, 1);
        }
        BSTSmartPointer_op_assign(&spPath, aspSolution);

        if (spRequest.pPtr->spDefaultParameters.pPtr == nullptr)
        {
            IMovementState* controller = ((MovementAgent*)this)->pMovementState;
            BSTSmartPointer<IMovementParameters> spmovementParameters;
            spmovementParameters.pPtr = nullptr;
            ((void (__fastcall*)(IMovementState*, BSTSmartPointer<IMovementParameters>*))controller->__vftable[0x90 / 8])(
                controller, &spmovementParameters);

            BSPathingRequest* request = spRequest.pPtr;
            uintptr_t newParams = (uintptr_t)spmovementParameters.pPtr;
            IMovementParameters* oldParams = request->spDefaultParameters.pPtr;
            if (newParams != (uintptr_t)oldParams)
            {
                IMovementParameters* newPtr = (IMovementParameters*)newParams;
                if (newPtr != nullptr)
                    _InterlockedIncrement(&newPtr->uiRefCount);
                request->spDefaultParameters.pPtr = newPtr;
                if (oldParams != nullptr && _InterlockedDecrement(&oldParams->uiRefCount) == 0)
                    ((void (__fastcall*)(IMovementParameters*, __int64))oldParams->__vftable[0])(oldParams, 1);
                newParams = (uintptr_t)spmovementParameters.pPtr;
            }
            IMovementParameters* newPtr = (IMovementParameters*)newParams;
            if (newPtr != nullptr && _InterlockedDecrement(&newPtr->uiRefCount) == 0)
                ((void (__fastcall*)(IMovementParameters*, __int64))newPtr->__vftable[0])(newPtr, 1);
        }
        eState = 1;
    }

    if (lh.p != nullptr)
        BSReadWriteLock_UnlockWrite(lh.p);
}
}   // namespace f4m_142542ae0

// @f4 0x142542bf0
// MovementAgentPathFollowerVirtual::PathManagerUpdate   movementagentpathfollowervirtual.cpp:503
namespace f4m_142542c00 {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedLock_142542c00
{
    ScopedLock_142542c00(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock_142542c00()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct Owner_142542c00
{
    char pad00[0x18];
    void* lock;
    uint32_t unk20;
    uint32_t unk24;
};

void MovementAgentPathFollowerVirtual_PathManagerUpdate(Owner_142542c00* self, uint32_t* result, uint32_t* out)
{
    ScopedLock_142542c00 guard(&self->lock);

    *out = 0;
    if (self->unk20 == 3)
        *out = 4;
}
}   // namespace f4m_142542c00

// @f4 0x142542c50
// MovementAgentPathFollowerVirtual::AddRestrictionsForRepath   movementagentpathfollowervirtual.cpp:522
namespace f4m_142542c60 {
class MovementAgentPathFollowerVirtual;

void MovementAgentPathFollowerVirtual_AddRestrictionsForRepath(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace f4m_142542c60

// @f4 0x142542c60
// MovementAgentPathFollowerVirtual::ClearPath   movementagentpathfollowervirtual.cpp:528
namespace f4m_142542c70 {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_142542c70
{
    explicit BSAutoWriteLock_142542c70(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock_142542c70() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
protected:
    static void UpdateInitState(char*, unsigned int*) throw();
    friend struct SmartPtrSolution;
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class BSPathingRequest
{
public:
    virtual void* Delete(uint32_t) throw();
    volatile long refCount;
};

class BSPathingSolution
{
public:
    ~BSPathingSolution() throw();
    volatile long refCount;
};

// BSTSmartPointer<BSPathingRequest>
struct SmartPtrRequest
{
    BSPathingRequest* p;
    void Reset() throw()
    {
        BSPathingRequest* o = p;
        if (o)
        {
            p = 0;
            if (_InterlockedDecrement(&o->refCount) == 0)
                o->Delete(1);
        }
    }
};

// BSTSmartPointer<BSPathingSolution>
struct SmartPtrSolution
{
    BSPathingSolution* p;
    void Reset() throw()
    {
        BSPathingSolution* o = p;
        if (o)
        {
            p = 0;
            if (_InterlockedDecrement(&o->refCount) == 0)
            {
                o->~BSPathingSolution();
                if (DAT_1438cce00 != 2)
                    MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(o, false);
            }
        }
    }
};

class MovementAgentPathFollowerVirtual
{
public:
    enum PATH_FOLLOWER_STATE { STATE_IDLE = 0, STATE_A = 1, STATE_B = 2, STATE_C = 3 };
    virtual void ClearPath();

    char pad08[0x10];
    BSReadWriteLock Lock;           // 0x18
    PATH_FOLLOWER_STATE eState;     // 0x20
    char pad24[4];
    SmartPtrRequest spRequest;      // 0x28
    SmartPtrSolution spPath;        // 0x30
};

// src: PC_PDB_2019 0x142542c70
void MovementAgentPathFollowerVirtual::ClearPath()
{
    BSAutoWriteLock_142542c70 guard(&Lock);
    spRequest.Reset();
    spPath.Reset();
    switch (eState)
    {
    case STATE_IDLE:
        return;
    case STATE_A:
        eState = STATE_C;
        break;
    case STATE_B:
        eState = STATE_IDLE;
        break;
    }
}
}   // namespace f4m_142542c70

// @f4 0x142542d40
// MovementAgentPathFollowerVirtual::QLastGoalReached   movementagentpathfollowervirtual.cpp:559
namespace f4m_142542d50 {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 1 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read
// lock at +0x10, answers whether the state at +0x18 is 0 or 2.
bool MovementAgentPathFollowerVirtual_QLastGoalReached(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    uint32_t state = *reinterpret_cast<uint32_t*>(bytes + 0x18);
    return state == 0 || state == 2;
}
}   // namespace f4m_142542d50

// @f4 0x142542d90
// MovementAgentPathFollowerVirtual::QLastPathInterrupted   movementagentpathfollowervirtual.cpp:572
namespace f4m_142542da0 {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 2 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read lock at +0x10,
// answers whether the state at +0x18 is 3.
bool MovementAgentPathFollowerVirtual_QLastPathInterrupted(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    return *reinterpret_cast<uint32_t*>(bytes + 0x18) == 3;
}
}   // namespace f4m_142542da0

// @f4 0x142542de0
// MovementAgentPathFollowerVirtual::QCurrentPathParameter   movementagentpathfollowervirtual.cpp:583
namespace f4m_142542df0 {
float MovementAgentPathFollowerVirtual_QCurrentPathParameter()
{
    return 0.0f;
}
}   // namespace f4m_142542df0

// @f4 0x142542df0
// MovementAgentPathFollowerVirtual::IsPathing   movementagentpathfollowervirtual.cpp:590
namespace f4m_142542e00 {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 4 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read lock at +0x10,
// answers whether the state at +0x18 is 1.
bool MovementAgentPathFollowerVirtual_IsPathing(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    return *reinterpret_cast<uint32_t*>(bytes + 0x18) == 1;
}
}   // namespace f4m_142542e00

// @f4 0x142542e40
// MovementAgentPathFollowerVirtual::IsMoving   movementagentpathfollowervirtual.cpp:601
namespace f4m_142542e50 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void MovementAgentPathFollowerVirtual_IsMoving(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_142542e50

// @f4 0x142542e50
// MovementAgentPathFollowerVirtual::GetCurrentRequest   movementagentpathfollowervirtual.cpp:609
namespace f4m_142542e60 {
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

void BSReadWriteLock_LockForRead(BSSpinLock* lock);  // BSReadWriteLock::LockForRead  // src: PDB 1.10.155
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);  // BSReadWriteLock::UnlockRead  // src: PDB 1.10.155

// BSPathingRequest as this unit uses it: vftable, then the intrusive reference count.  // src: PDB 1.10.155
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    long refCount;  // +0x08
};

// The members of MovementAgentPathFollowerVirtual this function touches.  // src: PDB 1.10.155
struct MovementAgentPathFollowerVirtual {
    char pad0[0x10];
    BSSpinLock Lock;                // +0x10
    char pad18[0x8];                // eState
    BSPathingRequest* spRequest;    // +0x20
};

// Takes the lock for reading and keeps its address for the matching unlock.
struct ReadLockScope {
    BSSpinLock* lock;
    ReadLockScope(BSSpinLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
};

// MovementAgentPathFollowerVirtual::GetCurrentRequest  // src: PDB 1.10.155
// Copies the current pathing request into the caller's smart pointer under a read lock and
// reports whether one is set.
bool MovementAgentPathFollowerVirtual_GetCurrentRequest(MovementAgentPathFollowerVirtual* thisPtr, BSPathingRequest** arspRetRequest)
{
    ReadLockScope guard(&thisPtr->Lock);
    BSPathingRequest* pRequest = thisPtr->spRequest;
    BSPathingRequest* pPrevious = *arspRetRequest;
    if (pRequest != pPrevious) {
        if (pRequest != nullptr) {
            _InterlockedIncrement(&pRequest->refCount);
        }
        *arspRetRequest = pRequest;
        if (pPrevious != nullptr && _InterlockedDecrement(&pPrevious->refCount) == 0) {
            delete pPrevious;
        }
    }
    bool bHasRequest = thisPtr->spRequest != nullptr;
    if (guard.lock != nullptr) {
        BSReadWriteLock_UnlockRead(guard.lock);
    }
    return bHasRequest;
}
}   // namespace f4m_142542e60

// @f4 0x142542ee0
// MovementAgentPathFollowerVirtual::GetCurrentPath   movementagentpathfollowervirtual.cpp:619
namespace f4m_142542ef0 {
struct BSReadWriteLock
{
	void BSReadWriteLock_LockForRead() throw();  // lock for read
	void BSReadWriteLock_UnlockRead() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSAutoReadLock
{
	explicit BSAutoReadLock(BSReadWriteLock* a_lock) : lock(a_lock) { lock->BSReadWriteLock_LockForRead(); }
	~BSAutoReadLock()
	{
		if (lock)
			lock->BSReadWriteLock_UnlockRead();
	}

	BSReadWriteLock* lock;
};

struct SharedHandle
{
	void* ptr;  // 00
};

struct HandleOut
{
	void BSTSmartPointer_op_assign(const SharedHandle* a_source) throw();  // assign
};

class LockedHandleOwner
{
public:
	bool MovementAgentPathFollowerVirtual_GetCurrentPath(HandleOut& a_out);

	uint8_t         unk00[0x10];
	BSReadWriteLock lock;    // 10
	uint8_t         unk18[0x10];
	SharedHandle    handle;  // 28
};

bool LockedHandleOwner::MovementAgentPathFollowerVirtual_GetCurrentPath(HandleOut& a_out)
{
	BSAutoReadLock guard(&lock);
	a_out.BSTSmartPointer_op_assign(&handle);
	return handle.ptr != 0;
}
}   // namespace f4m_142542ef0

// @f4 0x142542f40
// MovementAgentPathFollowerVirtual::GetCurrentGoalAndRadius   movementagentpathfollowervirtual.cpp:630
namespace f4m_142542f50 {
class MovementAgentPathFollowerVirtual;

bool MovementAgentPathFollowerVirtual_GetCurrentGoalAndRadius(const MovementAgentPathFollowerVirtual*)
{
    return false;
}
}   // namespace f4m_142542f50

// @f4 0x142542f50
// MovementAgentPathFollowerVirtual::GetDistanceToCurrentGoal   movementagentpathfollowervirtual.cpp:639
namespace f4m_142542f60 {
class MovementAgentPathFollowerVirtual;

bool MovementAgentPathFollowerVirtual_GetDistanceToCurrentGoal(const MovementAgentPathFollowerVirtual*)
{
    return false;
}
}   // namespace f4m_142542f60

// @f4 0x142543030
// MovementAgentPathFollowerVirtual::SaveGame   movementagentpathfollowervirtual.cpp:672
namespace f4m_142543040 {
class MovementAgentPathFollowerVirtual;

struct Stream_142543040 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void WriteFirst(void* value);
    virtual void WriteSecond(void* value);
};

// src: RTTI (slot 11 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Writes the 32-bit
// value at +0x40 and the members at +0x48 and +0x50 to the stream.
void MovementAgentPathFollowerVirtual_SaveGame(MovementAgentPathFollowerVirtual* object, Stream_142543040* stream)
{
    char* bytes = reinterpret_cast<char*>(object);
    stream->WriteUInt32(*reinterpret_cast<uint32_t*>(bytes + 0x40));
    stream->WriteFirst(bytes + 0x48);
    stream->WriteSecond(bytes + 0x50);
}
}   // namespace f4m_142543040

// @f4 0x142543080
// MovementAgentPathFollowerVirtual::LoadGame   movementagentpathfollowervirtual.cpp:683
namespace f4m_142543090 {
class DispatchInterface142543090_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface142543090_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface142543090_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t BSPathingSolution_IsValid(uint64_t);
typedef uint64_t (*MemberCallback142543090_5e)(uint64_t);

uint64_t MovementAgentPathFollowerVirtual_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface142543090_20*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value351 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value351;
    reinterpret_cast<DispatchInterface142543090_34*>(arg2)->Invoke(arg1 + 0x48);
    const uint64_t callResult651 = reinterpret_cast<DispatchInterface142543090_41*>(arg2)->Invoke(arg1 + 0x50);
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value681 == 0) {
        return callResult651;
    } else {
        const uint64_t callResult771 = BSPathingSolution_IsValid(value681);
        if (static_cast<uint8_t>(callResult771) != 0) {
            return callResult771;
        } else {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
            const uint64_t callResult941 = (*reinterpret_cast<const MemberCallback142543090_5e*>(value861 + 0x30))(arg1 + 0x20);
            return callResult941;
        }
    }
}
}   // namespace f4m_142543090

// @f4 0x142543750
// BSPathingStreamRead::ReadEnum<enum MovementAgentPathFollowerVirtual::PATH_FOLLOWER_STATE>   bspathingstream.h:142
namespace f4m_142543760 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142543760 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source142543760* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142543760

// @f4 0x142543780
// AutoRegisterCreator<MovementAgentPathFollowerVirtual,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementAgentPathFollowerVirtual,BSTCreateFactoryManager<BSFixedStri   bstcreatefactory.h:124
namespace f4m_142543790 {
extern const unsigned char DAT_1430341d0[];
extern const unsigned char DAT_1430341f0[];

extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BSTScatterTableBase_SetAtImpl(void* table, const void* key, void** value);

// src: PDB 1.10.155
struct AutoRegisterCreator {
    const void* vftable;
};

// src: PDB 1.10.155
struct FactoryManager {
    char reserved[8];
    void* factories;
};

// AutoRegisterCreator<MovementAgentPathFollowerVirtual,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> > constructor // src: PDB 1.10.155
AutoRegisterCreator* AutoRegisterCreator_ctor(AutoRegisterCreator* thisPtr, const void* arIdentifier)
{
    thisPtr->vftable = DAT_1430341d0;
    AutoRegisterCreator* thisa = thisPtr;
    FactoryManager* manager = (FactoryManager*)BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(&manager->factories, arIdentifier, (void**)&thisa);
    thisPtr->vftable = DAT_1430341f0;
    return thisPtr;
}
}   // namespace f4m_142543790

// @f4 0x1425437d0
// AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementAgentPath   bstfactory.h:205
namespace f4m_1425437e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerVirtual;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1425437e0

// @f4 0x142543820
// AutoRegisterMovementAgentCreator<MovementAgentPathFollowerVirtual>::AutoRegisterMovementAgentCreator<MovementAgentPathFollowerVirtual>   movementagent.h:166
namespace f4m_142543830 {
// Vtables stored into the object during construction.
extern void* DAT_1430341d0;
extern void* DAT_143034210;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430341d0;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_143034210;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_142543830

// @f4 0x142543910
// AutoRegisterCreator<MovementAgentPathFollowerVirtual,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142543920 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementAgentPathFollowerVirtual, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementAgentPathFollowerVirtual_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142543920

// @f4 0x142543960
// AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142543970 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142543970

// @f4 0x1425439b0
// AutoRegisterMovementAgentCreator<MovementAgentPathFollowerVirtual>::`scalar deleting destructor'
namespace f4m_1425439c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425439c0

// @f4 0x142543a00
// BSTDerivedCreator<MovementAgentPathFollowerVirtual,MovementAgent>::`scalar deleting destructor'
namespace f4m_142543a10 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentPathFollowerVirtual_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142543a10

// @f4 0x142543a50
// MovementAgentPathFollowerVirtual::`scalar deleting destructor'
namespace f4m_142543a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgentPathFollowerVirtual_dtor(void*, int);

void* MovementAgentPathFollowerVirtual_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementAgentPathFollowerVirtual_dtor(apArg1, apArg2);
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
}   // namespace f4m_142543a60

// @f4 0x142543ab0
// BSTDerivedCreator<MovementAgentPathFollowerVirtual,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142543ac0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentPathFollowerVirtual;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementAgentPathFollowerVirtual_ctor(void* memory);  // MovementAgentPathFollowerVirtual's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentPathFollowerVirtual on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x60, 0, false);
    if (memory) {
        return MovementAgentPathFollowerVirtual_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_142543ac0

// @f4 0x142543b00
// BSTDerivedCreator<MovementAgentPathFollowerVirtual,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142543b10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142543b10
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142543b20
// BSPathingRequest::GetWaitIfPlayerWaits   bspathingrequest.h:227
namespace f4m_142543b30 {
struct Obj {
    char m_pad_0x0[0xd8];
    unsigned m_value;
};

unsigned BSPathingRequest_GetWaitIfPlayerWaits(Obj* self) { return (self->m_value >> 7) & 1; }
}   // namespace f4m_142543b30

// @f4 0x142543b30
// BSPathingActorAttributes::QFlag   bspathingactorattributes.h:165
namespace f4m_142543b40 {
struct Record_142543b40
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
};
bool BSPathingActorAttributes_QFlag(const Record_142543b40* record, unsigned int mask)
{
    return (record->unk18 & mask) != 0;
}
}   // namespace f4m_142543b40

// @f4 0x142b3d630
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3d640 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3d640

// @f4 0x142b3d650
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3d660 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3d660

// @f4 0x142b3d790
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3d7a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3d7a0

// @f4 0x142b3d7b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3d7c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3d7c0

// @f4 0x142b3d7d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3d7e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3d7e0

// @f4 0x142c03620
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementAgentPathFollowerVirtual''
namespace f4m_142c03630 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594d10;

void destroy_autoRegisterMovementAgentPathFollowerVirtual()
{
    DAT_146594d10 = &DAT_142c69048;
}
}   // namespace f4m_142c03630

// @f4 0x142c03630
// `MovementAgentPathFollowerVirtual::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03640
