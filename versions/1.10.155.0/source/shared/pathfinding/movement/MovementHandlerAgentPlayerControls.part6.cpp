#include "f4_common.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140283590
// PlayerControlsMovementData::PlayerControlsMovementData   movementhandleragentplayercontrols.cpp:39
namespace f4m_1402835a0 {
extern float NiPoint3_ZERO;      // NiPoint3::ZERO.x
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct NiPoint3
{
    NiPoint3() throw() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

struct MovementData
{
    MovementData() throw() : Pad20(0) {}

    NiPoint3 Position;      // 0x00
    float pad0c;
    NiPoint3 Velocity;      // 0x10
    float pad1c;
    int Pad20;              // 0x20
    float pad24[3];
};

struct PlayerControlsMovementData : MovementData
{
    PlayerControlsMovementData() throw();
    NiPoint3 TargetAngle_WS;    // 0x30
    float pad3c;
};

// src: PC_PDB_2019 0x1402835a0
PlayerControlsMovementData::PlayerControlsMovementData() throw()
{
}
}   // namespace f4m_1402835a0

// @f4 0x140283620
// PlayerControlsMovementData::PlayerControlsMovementData   movementhandleragentplayercontrols.cpp:43
namespace f4m_140283630 {
struct Blk40 { __m128 a, b; uint32_t c; uint32_t pad[3]; __m128 d; };
Blk40* CopyVectorBlock_140283630(Blk40* dst, const Blk40* src) { _mm_store_ps((float*)&dst->a, _mm_load_ps((const float*)&src->a)); _mm_store_ps((float*)&dst->b, _mm_load_ps((const float*)&src->b)); dst->c = src->c; _mm_store_ps((float*)&dst->d, _mm_load_ps((const float*)&src->d)); return dst; }
}   // namespace f4m_140283630

// @f4 0x140283680
// PlayerControlsMovementData::Clear   movementhandleragentplayercontrols.cpp:54
namespace f4m_140283690 {
struct Point3 {
    float x, y, z;
    Point3 &operator=(const Point3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const Point3 NiPoint3_ZERO;

struct Frame_140283690 {
    Point3 a;           // 0x00
    float pad0c;
    Point3 b;           // 0x10
    float pad1c;
    uint32_t flags;     // 0x20
    char pad24[0xc];
    Point3 c;           // 0x30
    void PlayerControlsMovementData_Clear();
};

void Frame_140283690::PlayerControlsMovementData_Clear() {
    a = NiPoint3_ZERO;
    b = NiPoint3_ZERO;
    flags = 0;
    c = NiPoint3_ZERO;
}
}   // namespace f4m_140283690

// @f4 0x1402837d0
// MovementHandlerAgentPlayerControls::~MovementHandlerAgentPlayerControls   movementhandleragentplayercontrols.cpp:126
namespace f4m_1402837e0 {
uint64_t IPipelineStageInterface_dtor(uint64_t);
uint64_t IMovementQueryDesiredDeltas_dtor(uint64_t);
uint64_t IMovementInterface_dtor(uint64_t);
uint64_t MovementHandlerAgent_dtor(uint64_t);
class DispatchInterface1402837e0_61 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1402837e0_72 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142c69328[];
extern unsigned char DAT_142c693a0[];
extern unsigned char DAT_142c693c8[];
extern unsigned char DAT_142c693e0[];
extern unsigned char DAT_142c69408[];
extern unsigned char IMovementSetPlayerControls_TypeString[];
extern unsigned char IMovementQueryDesiredDeltas_TypeString[];

uint64_t MovementHandlerAgentPlayerControls_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c69328);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142c693a0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c693c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_142c693e0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142c69408);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (value6 == 0) {
        const uint64_t callResult1 = IPipelineStageInterface_dtor(arg1 + 0x30);
        const uint64_t callResult2 = IMovementQueryDesiredDeltas_dtor(arg1 + 0x28);
        const uint64_t callResult3 = IMovementInterface_dtor(arg1 + 0x20);
        return MovementHandlerAgent_dtor(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1402837e0_61*>(value6)->Invoke(reinterpret_cast<uintptr_t>(IMovementSetPlayerControls_TypeString));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1402837e0_72*>(value9)->Invoke(reinterpret_cast<uintptr_t>(IMovementQueryDesiredDeltas_TypeString));
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    const uint64_t callResult3 = IPipelineStageInterface_dtor(arg1 + 0x30);
    IMovementQueryDesiredDeltas_dtor(arg1 + 0x28);
    IMovementInterface_dtor(arg1 + 0x20);
    return MovementHandlerAgent_dtor(arg1);
}
}   // namespace f4m_1402837e0

// @f4 0x140283890
// MovementHandlerAgentPlayerControls::RegisterWithController   movementhandleragentplayercontrols.cpp:135
namespace f4m_1402838a0 {
extern "C" void* IMovementSetPlayerControls_TypeString;
extern "C" void* IMovementQueryDesiredDeltas_TypeString;

struct Vtbl_1402838a0 {
    void* unk00;
    void (*func08)(void* self, void* a, void* b);
};

struct Obj_1402838a0 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
    uint8_t unk28[0x30];
    void* unk58;
};

extern "C" void MovementHandlerAgentPlayerControls_RegisterWithController(Obj_1402838a0* self, void* arg)
{
    self->unk58 = arg;
    Vtbl_1402838a0* vtbl = *reinterpret_cast<Vtbl_1402838a0**>(arg);
    vtbl->func08(arg, &IMovementSetPlayerControls_TypeString, self->unk20);
    void* p = self->unk58;
    Vtbl_1402838a0* vtbl2 = *reinterpret_cast<Vtbl_1402838a0**>(p);
    vtbl2->func08(p, &IMovementQueryDesiredDeltas_TypeString, self->unk28);
}
}   // namespace f4m_1402838a0

// @f4 0x140283930
// MovementHandlerAgentPlayerControls::Activate   movementhandleragentplayercontrols.cpp:167
namespace f4m_140283940 {
extern float DAT_1436decb8;
extern float DAT_1436decd0;

struct Object_140283940
{
    uint8_t unk00[0x10];
    void* handle;               
    uint8_t unk18[0x84 - 0x18];
    float field84;              
    float field88;              
};

bool IMovementState_RequestedMoving(void* handle);

void MovementHandlerAgentPlayerControls_Activate(Object_140283940* object)
{
    object->field84 = IMovementState_RequestedMoving(object->handle) ? 0.0f : DAT_1436decb8;
    object->field88 = IMovementState_RequestedMoving(object->handle) ? 0.0f : DAT_1436decd0;
}
}   // namespace f4m_140283940

// @f4 0x1402839b0
// MovementHandlerAgentPlayerControls::Init   movementhandleragentplayercontrols.cpp:177
namespace f4m_1402839c0 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1402839c0
{
    explicit BSAutoWriteLock_1402839c0(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_1402839c0() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class Stream_1402839c0
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Read(uint32_t* out);      // 0x20
};

// Value read from the save stream on construction.
struct LoadedValue_1402839c0
{
    explicit LoadedValue_1402839c0(Stream_1402839c0* stream) { stream->Read(&value); }

    uint32_t value;
};

class MovementHandlerAgentPlayerControls
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void MovementHandlerAgentPlayerControls_Init(Stream_1402839c0* stream);     // 0x38

    void MovementHandlerAgentPlayerControls_CheckIdleState();

    void SetValue(const LoadedValue_1402839c0& loaded)
    {
        BSAutoWriteLock_1402839c0 guard(&lock);
        value = loaded.value;
    }

    char pad08[0x58];
    BSReadWriteLock lock;           // 0x60
    uint32_t value;                 // 0x68
};

void MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls_Init(Stream_1402839c0* stream)
{
    SetValue(LoadedValue_1402839c0(stream));
    MovementHandlerAgentPlayerControls_CheckIdleState();
}
}   // namespace f4m_1402839c0

// @f4 0x1402845b0
// MovementHandlerAgentPlayerControls::SaveGame   movementhandleragentplayercontrols.cpp:605
namespace f4m_1402845c0 {
struct VTable_1402845c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void*, uint32_t);
};

struct Obj_1402845c0 {
    uint8_t unk00[0x68];
    uint32_t unk68;
    uint8_t unk6c[0x8];
    float unk74;
};

extern "C" void MovementHandlerAgentPlayerControls_SaveGame(Obj_1402845c0* self, VTable_1402845c0** obj)
{
    VTable_1402845c0* vtable = *obj;
    vtable->unk20(obj, self->unk68);
    VTable_1402845c0* vtable2 = *obj;
    float value = self->unk74;
    typedef void (*Func08)(void*, float);
    Func08 func = reinterpret_cast<Func08>(vtable2->unk08);
    func(obj, value);
}
}   // namespace f4m_1402845c0

// @f4 0x1402845f0
// MovementHandlerAgentPlayerControls::LoadGame   movementhandleragentplayercontrols.cpp:612
namespace f4m_140284600 {
class DispatchInterface140284600_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140284600_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140284600_38 {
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
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140284600_55 {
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
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140284600_74 {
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
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140284600_8a {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140284600_6b {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t MovementHandlerAgentPlayerControls_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    uint32_t outputValue2;
    reinterpret_cast<DispatchInterface140284600_1b*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2));
    const uint32_t value301 = outputValue2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x68) = value301;
    reinterpret_cast<DispatchInterface140284600_2f*>(arg2)->Invoke(arg1 + 0x74);
    const uint64_t callResult561 = reinterpret_cast<DispatchInterface140284600_38*>(arg2)->Invoke();
    if (!(static_cast<uint32_t>(callResult561) >= 9)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x74) = 0x3f800000;
    }
    outputValue1 = 0;
    const uint64_t callResult851 = reinterpret_cast<DispatchInterface140284600_55*>(arg2)->Invoke();
    if (!(static_cast<uint32_t>(callResult851) >= 0x21)) {
        const uint64_t value961 = *reinterpret_cast<const uint64_t*>(arg2);
        reinterpret_cast<DispatchInterface140284600_6b*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t callResult1161 = reinterpret_cast<DispatchInterface140284600_74*>(arg2)->Invoke();
    if (static_cast<uint32_t>(callResult1161) >= 2) {
        return callResult1161;
    } else {
        const uint64_t value1271 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult1381 = reinterpret_cast<DispatchInterface140284600_8a*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult1381;
    }
}
}   // namespace f4m_140284600

// @f4 0x140284690
// MovementHandlerAgentPlayerControls::SetDampenAccelerationMultiplier   movementhandleragentplayercontrols.cpp:590
namespace f4m_1402846a0 {
// Stores a float in the object's field at offset 0x54.
void MovementHandlerAgentPlayerControls_SetDampenAccelerationMultiplier(void* self, float value)
{
    *(float*)((uint8_t*)self + 0x54) = value;
}
}   // namespace f4m_1402846a0

// @f4 0x1402846a0
// MovementHandlerAgentPlayerControls::SetInputType   movementhandleragentplayercontrols.cpp:598
namespace f4m_1402846b0 {
void BSReadWriteLock_LockForWrite(void* object);
void BSReadWriteLock_UnlockWrite(void* object);

// Takes the lock on construction and releases it on destruction.
struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Owner
{
    char pad00[0x60];
    void* unk60;        // 0x60 lock taken around the write
    int unk68;          // 0x68 value written under the lock
};

// Stores a value under the object's lock.
void MovementHandlerAgentPlayerControls_SetInputType(Owner* self, int value)
{
    ScopedLock lock((void*)&self->unk60);

    self->unk68 = value;
}
}   // namespace f4m_1402846b0

// @f4 0x1402846f0
// MovementHandlerAgentPlayerControls::GetDesiredMovementSpeed   movementhandleragentplayercontrols.cpp:650
namespace f4m_140284700 {
// The object the outer record points to (virtual 0x28).
class FUN_140284700_Target
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void  Unk02();
    virtual void  Unk03();
    virtual void  Unk04();
    virtual void* Get(); // 0x28
};

struct FUN_140284700_Inner;

// Reasoned: a record whose part at 0x18 forwards to the target the record holds.
struct FUN_140284700_Outer
{
    FUN_140284700_Target* target; // 0x00
    uint8_t               unk08[0x10];
};

struct FUN_140284700_Inner
{
    void* MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed();
};

void* FUN_140284700_Inner::MovementHandlerAgentPlayerControls_GetDesiredMovementSpeed()
{
    FUN_140284700_Outer* outer = reinterpret_cast<FUN_140284700_Outer*>(reinterpret_cast<char*>(this) - 0x18);
    return outer->target->Get();
}
}   // namespace f4m_140284700

// @f4 0x140284710
// MovementHandlerAgentPlayerControls::GetDesiredMovementAngle   movementhandleragentplayercontrols.cpp:656
namespace f4m_140284720 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
// src: RTTI MovementHandlerAgentPlayerControls; reasoned movement-vector query.
void QueryDefaultPlayerMovementVector(const void *component, NiPoint3 *result) {
  void *controller = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(component) - 0x18);
  result->x = NiPoint3_ZERO;
  result->y = DAT_145c08da4;
  result->z = DAT_145c08da8;
  typedef void (*Query)(void *, NiPoint3 *);
  reinterpret_cast<Query>((*static_cast<void ***>(controller))[9])(controller,
                                                                  result);
}
}   // namespace f4m_140284720

// @f4 0x140284ca0
// MovementHandlerAgentPlayerControls::CheckIdleState   movementhandleragentplayercontrols.cpp:670
namespace f4m_140284cb0 {
class IMovementIdleAnimation
{
public:
    virtual ~IMovementIdleAnimation();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void ResetIdleState();      // 0x28
    virtual bool IsIdlePlaying();       // 0x30
    virtual bool TrySelectIdle();       // 0x38
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual IMovementIdleAnimation* QueryInterface(const void* id);   // 0x18
};

extern const char IMovementSelectIdle_TypeString[];

class MovementHandlerAgentPlayerControls
{
public:
    bool CheckIdleState();

    char pad00[0x50];
    float NewIdleSelectionDelay;                                   // 0x50
    float DisableLargeDeltaTimer;                                  // 0x54
    IMovementControllerRegisterInterface* pRegisterInterface;      // 0x58
    char pad60[0x8c - 0x60];
    bool WaitingForAnimation;                                      // 0x8c
    bool LargeDeltaAnimFailed;                                     // 0x8d
};

template <class T> inline T* QueryMovementInterface(IMovementControllerRegisterInterface* reg)
{
    return static_cast<T*>(reg->QueryInterface(IMovementSelectIdle_TypeString));
}
// src: PC_PDB_2019 0x140284cb0
bool MovementHandlerAgentPlayerControls::CheckIdleState()
{
    bool result = false;
    if (pRegisterInterface)
    {
        IMovementIdleAnimation* idle = QueryMovementInterface<IMovementIdleAnimation>(pRegisterInterface);
        if (idle)
        {
            if (WaitingForAnimation && !idle->IsIdlePlaying())
            {
                WaitingForAnimation = false;
                idle->ResetIdleState();
                result = idle->TrySelectIdle();
                if (!result)
                {
                    NewIdleSelectionDelay = 0.01f;
                    LargeDeltaAnimFailed = true;
                }
            }
            else
            {
                result = idle->TrySelectIdle();
            }
        }
    }
    return result;
}
}   // namespace f4m_140284cb0

// @f4 0x140284d50
// MovementHandlerAgentPlayerControls::GetPipelineStageInterface   movementhandleragentplayercontrols.cpp:261
namespace f4m_140284d60 {
// Type tags for the two control schemes this handler recognises.
extern uint64_t IMovementHandlerAgent_StageString;
extern uint64_t IMovementTweenerAgent_StageString;

struct ControlDescriptor {
    uint64_t type;
};

struct MovementHandlerAgentPlayerControls {
    uint8_t pad00[0x18];
    uint8_t field18[0x18];
    uint8_t field30[1];
};

// Returns the sub-controller matching the descriptor's type tag, or null.
void* MovementHandlerAgentPlayerControls_GetPipelineStageInterface(MovementHandlerAgentPlayerControls* self, const ControlDescriptor* desc)
{
    uint64_t type = desc->type;
    if (type == IMovementHandlerAgent_StageString) {
        if (!self) return nullptr;
        return &self->field18;
    }
    if (type == IMovementTweenerAgent_StageString) {
        if (!self) return nullptr;
        return &self->field30;
    }
    return nullptr;
}
}   // namespace f4m_140284d60

// @f4 0x140284d90
// MovementHandlerAgentPlayerControls::GetTweenerAgentType   movementhandleragentplayercontrols.cpp:223
namespace f4m_140284da0 {
// An object with at least two virtual functions.
struct VirtualOwner {
    virtual void unk00();
    virtual void unk08();
};

// MovementHandlerAgentPlayerControls_GetTweenerAgentType: forwards to the object that contains this sub-object, 0x30 bytes before it.  src: reasoned name (placeholder kept)
void MovementHandlerAgentPlayerControls_GetTweenerAgentType(char* self)
{
    VirtualOwner* owner = (VirtualOwner*)(self - 0x30);
    owner->unk08();
}
}   // namespace f4m_140284da0

// @f4 0x140285240
// IdleSelectionMovementData::IdleSelectionMovementData   idleselectionmovementdata.h:71
namespace f4m_140285250 {
extern "C" {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

enum MOVEMENT_IDLE_TYPE : int32_t {
    MOVEMENT_IDLE_INVALID = -1
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
};

struct CurrentMovementData {
    NiPoint3A MovementSpeed;
    NiPoint3A RotationSpeed;
};

struct DesiredMovementData {
    NiPoint3A Position;
    NiPoint3A Orientation;
    NiPoint3A MovementSpeed;
    NiPoint3A RotationSpeed;
};

namespace Movement {
struct MaxSpeeds {
    float Speeds[7][4];
};
}

struct IdleSelectionMovementData {
    MOVEMENT_IDLE_TYPE eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
    Movement::MaxSpeeds Speeds;
    bool bRequestQuickTurn;
};

// IdleSelectionMovementData::IdleSelectionMovementData  // src: PDB 1.10.155
IdleSelectionMovementData* __fastcall IdleSelectionMovementData_ctor(IdleSelectionMovementData* thisPtr) {
    thisPtr->eType = MOVEMENT_IDLE_INVALID;
    thisPtr->CurrentMovement.MovementSpeed.x = NiPoint3_ZERO;
    thisPtr->CurrentMovement.MovementSpeed.y = DAT_145c08da4;
    thisPtr->CurrentMovement.MovementSpeed.z = DAT_145c08da8;
    thisPtr->CurrentMovement.RotationSpeed.x = NiPoint3_ZERO;
    thisPtr->CurrentMovement.RotationSpeed.y = DAT_145c08da4;
    thisPtr->CurrentMovement.RotationSpeed.z = DAT_145c08da8;
    thisPtr->DesiredMovement.Position.x = NiPoint3_ZERO;
    thisPtr->DesiredMovement.Position.y = DAT_145c08da4;
    thisPtr->DesiredMovement.Position.z = DAT_145c08da8;
    thisPtr->DesiredMovement.Orientation.x = NiPoint3_ZERO;
    thisPtr->DesiredMovement.Orientation.y = DAT_145c08da4;
    thisPtr->DesiredMovement.Orientation.z = DAT_145c08da8;
    thisPtr->DesiredMovement.MovementSpeed.x = NiPoint3_ZERO;
    thisPtr->DesiredMovement.MovementSpeed.y = DAT_145c08da4;
    thisPtr->DesiredMovement.MovementSpeed.z = DAT_145c08da8;
    thisPtr->DesiredMovement.RotationSpeed.x = NiPoint3_ZERO;
    thisPtr->DesiredMovement.RotationSpeed.y = DAT_145c08da4;
    thisPtr->DesiredMovement.RotationSpeed.z = DAT_145c08da8;
    float* p_Speeds = &thisPtr->Speeds.Speeds[0][0];
    for (int i = 28; i != 0; --i) {
        *p_Speeds++ = 0.0f;
    }
    thisPtr->bRequestQuickTurn = false;
    return thisPtr;
}
}   // namespace f4m_140285250

// @f4 0x1429beb90
// `dynamic initializer for 'IMovementPlayerControls::TypeString''   movementhandleragentplayercontrols.cpp:35
namespace f4m_1429beba0 {
class BSFixedString;

extern BSFixedString IMovementPlayerControls_TypeString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeString();
extern int atexit_f(void (*cleanup)());

void init_TypeString()
{
    BSFixedString_ctor(&IMovementPlayerControls_TypeString, "IMovementPlayerControls");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_1429beba0

// @f4 0x1429bebc0
// `dynamic initializer for 'IMovementPlayerControlsFilter::TypeString''   movementhandleragentplayercontrols.cpp:36
namespace f4m_1429bebd0 {
class BSFixedString;

extern BSFixedString IMovementPlayerControlsFilter_TypeString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeString_2();
extern int atexit_f(void (*cleanup)());

void init_TypeString_2()
{
    BSFixedString_ctor(&IMovementPlayerControlsFilter_TypeString, "IMovementPlayerControlsFilter");
    atexit_f(destroy_TypeString_2);
}
}   // namespace f4m_1429bebd0

// @f4 0x1429bebf0
// `dynamic initializer for 'IMovementSetPlayerControls::TypeString''   movementhandleragentplayercontrols.cpp:91
namespace f4m_1429bec00 {
class BSFixedString;

extern BSFixedString IMovementSetPlayerControls_TypeString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeString_3();
extern int atexit_f(void (*cleanup)());

void init_TypeString_3()
{
    BSFixedString_ctor(&IMovementSetPlayerControls_TypeString, "Set Player Controls");
    atexit_f(destroy_TypeString_3);
}
}   // namespace f4m_1429bec00

// @f4 0x142b618a0
// `dynamic atexit destructor for 'IMovementPlayerControls::TypeString''
namespace f4m_142b618b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlayerControls_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementPlayerControls_TypeString); }
}   // namespace f4m_142b618b0

// @f4 0x142b618b0
// `dynamic atexit destructor for 'IMovementPlayerControlsFilter::TypeString''
namespace f4m_142b618c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlayerControlsFilter_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString_2() { BSFixedString_dtor(&IMovementPlayerControlsFilter_TypeString); }
}   // namespace f4m_142b618c0

// @f4 0x142b618c0
// `dynamic atexit destructor for 'IMovementSetPlayerControls::TypeString''
namespace f4m_142b618d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetPlayerControls_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString_3() { BSFixedString_dtor(&IMovementSetPlayerControls_TypeString); }
}   // namespace f4m_142b618d0

// @f4 0x142b61950
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentPlayerControls''
namespace f4m_142b61960 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1458e1b28;

void destroy_autoRegisterMovementHandlerAgentPlayerControls()
{
    DAT_1458e1b28 = &DAT_142c69048;
}
}   // namespace f4m_142b61960
