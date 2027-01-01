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

// @f4 0x140283650
// PlayerControlsMovementData::operator=   movementhandleragentplayercontrols.cpp:48
namespace f4m_140283660 {
struct FUN_140283660_Struct {
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint8_t unk24[0x0c];
    __m128 unk30;
};

extern "C" FUN_140283660_Struct* PlayerControlsMovementData_op_assign(FUN_140283660_Struct* self, FUN_140283660_Struct* src) {
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk00));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk10));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v1);
    self->unk20 = src->unk20;
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk30));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v2);
    return self;
}
}   // namespace f4m_140283660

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

// @f4 0x140283710
// MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls   movementhandleragentplayercontrols.cpp:120
namespace f4m_140283720 {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementHandlerAgent {
public:
    virtual void Handle() = 0;
};

class __declspec(novtable) IMovementSetPlayerControls {
public:
    virtual void SetControls() = 0;
};

class __declspec(novtable) IMovementQueryDesiredDeltas {
public:
    virtual void QueryDeltas() = 0;
};

class __declspec(novtable) IMovementTweenerAgent {
public:
    virtual void Tween() = 0;
};

class __declspec(novtable) HandlerBase_FUN_1424e8480
    : public MovementAgent, public IMovementHandlerAgent, public IMovementSetPlayerControls,
      public IMovementQueryDesiredDeltas, public IMovementTweenerAgent {
public:
    HandlerBase_FUN_1424e8480() throw();
};

struct BSSpinLock_FUN_141b10910 : BSSpinLock {
    BSSpinLock_FUN_141b10910() throw();
};

struct Slots_140283720 {
    Slots_140283720() throw() : slot38(0), slot40(0), slot48(0), slot50(0), slot58(0) {}
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
};

extern const float DAT_1436decb8, DAT_1436decd0;

class MovementHandlerAgentPlayerControls : public HandlerBase_FUN_1424e8480 { // src: named vtables
public:
    MovementHandlerAgentPlayerControls();
    virtual void Update();
    virtual void Handle();
    virtual void SetControls();
    virtual void QueryDeltas();
    virtual void Tween();

private:
    Slots_140283720 slots;
    BSSpinLock_FUN_141b10910 lock;
    void* pointer68;
    uint8_t flag70;
    float scale74;
    float zero78;
    float zero7c;
    float zero80;
    float value84;
    float value88;
    uint16_t word8c;
};

MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls() {
    pointer68 = 0;
    flag70 = 0;
    scale74 = 1.0f;
    zero78 = 0.0f;
    zero7c = 0.0f;
    zero80 = 0.0f;
    value84 = DAT_1436decb8;
    value88 = DAT_1436decd0;
    word8c = 0;
}
}   // namespace f4m_140283720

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

// @f4 0x1402838e0
// MovementHandlerAgentPlayerControls::UnregisterWithController   movementhandleragentplayercontrols.cpp:150
namespace f4m_1402838f0 {
extern "C" void* IMovementSetPlayerControls_TypeString;
extern "C" void* IMovementQueryDesiredDeltas_TypeString;

struct FUN_1402838f0_Obj {
    uint64_t unk00[11];
    void* unk58;
};

extern "C" void MovementHandlerAgentPlayerControls_UnregisterWithController(FUN_1402838f0_Obj* self)
{
    void* p = self->unk58;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, void*);
        reinterpret_cast<Fn>(vtable[4])(p, &IMovementSetPlayerControls_TypeString);
        void* q = self->unk58;
        void** vtable2 = *reinterpret_cast<void***>(q);
        reinterpret_cast<Fn>(vtable2[4])(q, &IMovementQueryDesiredDeltas_TypeString);
        self->unk58 = nullptr;
    }
}
}   // namespace f4m_1402838f0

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

// @f4 0x140283a10
// MovementHandlerAgentPlayerControls::GetAgentType   movementhandleragentplayercontrols.cpp:191
namespace f4m_140283a20 {
extern int DAT_1458e1b38;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentPlayerControls_GetAgentType()
{
    if ((DAT_1458e1b38 & 1) == 0)
    {
        DAT_1458e1b38 = DAT_1458e1b38 | 1;
        BSFixedString_ctor(typeString_f, "Player Controls");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140283a20

// @f4 0x140283a70
// MovementHandlerAgentPlayerControls::QClassAgentType   movementhandleragentplayercontrols.cpp:199
namespace f4m_140283a80 {
extern int DAT_1458e1b38;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentPlayerControls_QClassAgentType()
{
    if ((DAT_1458e1b38 & 1) == 0)
    {
        DAT_1458e1b38 = DAT_1458e1b38 | 1;
        BSFixedString_ctor(typeString_f, "Player Controls");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140283a80

// @f4 0x140283ad0
// MovementHandlerAgentPlayerControls::GetAgentSaveType   movementhandleragentplayercontrols.cpp:208
namespace f4m_140283ae0 {
// MovementHandlerAgentPlayerControls, virtual slot 2 (RTTI): returns a fixed flag byte.
unsigned char MovementHandlerAgentPlayerControls_GetAgentSaveType()
{
    return 0x80;
}
}   // namespace f4m_140283ae0

// @f4 0x140283ae0
// MovementHandlerAgentPlayerControls::QClassAgentSaveType   movementhandleragentplayercontrols.cpp:216
namespace f4m_140283af0 {
// MovementHandlerAgentPlayerControls_QClassAgentSaveType: 3 bytes.
unsigned char MovementHandlerAgentPlayerControls_QClassAgentSaveType() { return 0x80; }
}   // namespace f4m_140283af0

// @f4 0x1402845a0
// MovementHandlerAgentPlayerControls::UpdateLargeDelta   movementhandleragentplayercontrols.cpp:582
namespace f4m_1402845b0 {
// Does nothing (an empty override or callback).
void MovementHandlerAgentPlayerControls_UpdateLargeDelta()
{
}
}   // namespace f4m_1402845b0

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

// @f4 0x140284750
// MovementHandlerAgentPlayerControls::GetDesiredAngle   movementhandleragentplayercontrols.cpp:663
namespace f4m_140284760 {
struct Arg1;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void MovementHandlerAgentPlayerControls_GetDesiredAngle(void*, Arg1* apArg1)
{
	apArg1->f0 = NiPoint3_ZERO;
	apArg1->f4 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apArg1->f8 = v0;
}
}   // namespace f4m_140284760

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

// @f4 0x140284f70
// BSPathingStreamRead::ReadEnum<enum IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT>   bspathingstream.h:142
namespace f4m_140284f80 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140284f80 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source140284f80* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140284f80

// @f4 0x140284fa0
// AutoRegisterCreator<MovementHandlerAgentPlayerControls,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentPlayerControls,BSTCreateFactoryManager<BSFixed   bstcreatefactory.h:124
namespace f4m_140284fb0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c695d8;
// vtable of AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c695f8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the MovementAgent
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_MovementHandlerAgentPlayerControls(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c695d8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c695f8;
    return creator;
}
}   // namespace f4m_140284fb0

// @f4 0x140284ff0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHandler   bstfactory.h:205
namespace f4m_140285000 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c695d8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentPlayerControls(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c695d8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_140285000

// @f4 0x140285040
// AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>::AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>   movementagent.h:166
namespace f4m_140285050 {
// Vtables stored into the object during construction.
extern void* DAT_142c695d8;
extern void* DAT_142c69618;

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
    object->vtable = &DAT_142c695d8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_142c69618;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_140285050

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

// @f4 0x140285360
// Movement::MaxSpeeds::MaxSpeeds   movementdefines.h:87
namespace f4m_140285370 {
struct Block_140285370
{
    uint32_t words[28];
};

Block_140285370* Movement_MaxSpeeds_ctor(Block_140285370* self)
{
    for (int i = 0; i < 28; ++i) self->words[i] = 0;
    return self;
}
}   // namespace f4m_140285370

// @f4 0x140285550
// AutoRegisterCreator<MovementHandlerAgentPlayerControls,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140285560 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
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
//   AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentPlayerControls_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140285560

// @f4 0x1402855a0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1402855b0 {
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
//   AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterFactory_BSTDerivedCreator_MovementHandlerAgentPlayerControls_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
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
}   // namespace f4m_1402855b0

// @f4 0x1402855f0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>::`scalar deleting destructor'
namespace f4m_140285600 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69048;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69048;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140285600

// @f4 0x140285640
// BSTDerivedCreator<MovementHandlerAgentPlayerControls,MovementAgent>::`scalar deleting destructor'
namespace f4m_140285650 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentPlayerControls_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140285650

// @f4 0x140285690
// IMovementInterface::`scalar deleting destructor'
namespace f4m_1402856a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IMovementInterface_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IMovementInterface_scalar_deleting_destructor(void* object, uint32_t flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402856a0

// @f4 0x1402856f0
// IMovementQueryDesiredDeltas::`scalar deleting destructor'
namespace f4m_140285700 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IMovementQueryDesiredDeltas_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IMovementQueryDesiredDeltas_scalar_deleting_destructor(void* object, uint32_t flags)
{
    IMovementQueryDesiredDeltas_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140285700

// @f4 0x140285750
// IMovementSetPlayerControls::`scalar deleting destructor'
namespace f4m_140285760 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IMovementInterface_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IMovementSetPlayerControls_scalar_deleting_destructor(void* object, uint32_t flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140285760

// @f4 0x1402857b0
// IMovementTweenerAgent::`scalar deleting destructor'
namespace f4m_1402857c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IPipelineStageInterface_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IMovementTweenerAgent_scalar_deleting_destructor(void* object, uint32_t flags)
{
    IPipelineStageInterface_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402857c0

// @f4 0x140285810
// IPipelineStageInterface::`scalar deleting destructor'
namespace f4m_140285820 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IPipelineStageInterface_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* IPipelineStageInterface_scalar_deleting_destructor(void* object, uint32_t flags)
{
    IPipelineStageInterface_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140285820

// @f4 0x140285870
// MovementHandlerAgentPlayerControls::`scalar deleting destructor'
namespace f4m_140285880 {
// src: RTTI (??_7MovementHandlerAgentPlayerControls@@6B@), virtual function slot 0:
// the deleting destructor of MovementHandlerAgentPlayerControls. It releases the
// controller's engine side through the agent base, then, when asked to, detaches
// the object from the manager that owns it before reporting it as freed.
class MovementHandlerAgentPlayerControls {
public:
    MovementHandlerAgentPlayerControls* MovementHandlerAgentPlayerControls_scalar_deleting_destructor(int flags);
};

// The manager that owns the controller, and the state word of its one-time setup.
extern char DAT_1438cc980[];
extern int32_t DAT_1438cce00;

// Tears down the agent half of the controller (vtable and owned members).
void MovementHandlerAgentPlayerControls_dtor(void* self);
// Takes the manager's setup guard once before it is used.
void MemoryManager_UpdateInitState(void* manager, int32_t* guardState);
// Detaches an object from the manager.
void MemoryManager_Deallocate(void* manager, void* object, bool remove);

MovementHandlerAgentPlayerControls* MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls_scalar_deleting_destructor(int flags)
{
    MovementHandlerAgentPlayerControls_dtor(this);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140285880

// @f4 0x140285930
// BSTDerivedCreator<MovementHandlerAgentPlayerControls,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140285940 {
class MovementAgent;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
MovementAgent* MovementHandlerAgentPlayerControls_ctor(void* memory);

class PlayerControlsAgentCreator
{
public:
    MovementAgent* BSTDerivedCreator_Create() const;
};

MovementAgent* PlayerControlsAgentCreator::BSTDerivedCreator_Create() const
{
    const size_t playerControlsAgentSize = 0x90;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, playerControlsAgentSize, 0, false);
    return memory ? MovementHandlerAgentPlayerControls_ctor(memory) : 0;
}
}   // namespace f4m_140285940

// @f4 0x140285980
// BSTDerivedCreator<MovementHandlerAgentPlayerControls,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_140285990 {
class MovementHandlerAgentPlayerControls
{
public:
    virtual ~MovementHandlerAgentPlayerControls();
};

class MovementHandlerAgentPlayerControlsCreator
{
public:
    void BSTDerivedCreator_Destroy(MovementHandlerAgentPlayerControls* agent);
};

void MovementHandlerAgentPlayerControlsCreator::BSTDerivedCreator_Destroy(MovementHandlerAgentPlayerControls* agent)
{
    delete agent;
}
}   // namespace f4m_140285990

// @f4 0x1402859a0
// IMovementState::GetCurrentMaxSpeeds   imovementstate.h:100
namespace f4m_1402859b0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void IMovementState_GetCurrentMaxSpeeds(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace f4m_1402859b0

// @f4 0x1402859b0
// IMovementState::GetEulerAngles   imovementstate.h:94
namespace f4m_1402859c0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void IMovementState_GetEulerAngles(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1402859c0

// @f4 0x1402859c0
// IMovementState::GetSprinting   imovementstate.h:112
namespace f4m_1402859d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
};


void IMovementState_GetSprinting(Object* apArg1)
{
    apArg1->vf31();
}
}   // namespace f4m_1402859d0

// @f4 0x1402859d0
// IMovementMessageInterface::QClassType   imovementmessageinterface.h:45
namespace f4m_1402859e0 {
// src: reasoned name

extern unsigned char IMovementMessageInterface_TypeString[];

void* IMovementMessageInterface_QClassType()
{
    return IMovementMessageInterface_TypeString;
}
}   // namespace f4m_1402859e0

// @f4 0x1402859e0
// IMovementPlayerControls::QClassType   imovementplayercontrols.h:49
namespace f4m_1402859f0 {
// src: reasoned name

extern unsigned char IMovementPlayerControls_TypeString[];

void* IMovementPlayerControls_QClassType()
{
    return IMovementPlayerControls_TypeString;
}
}   // namespace f4m_1402859f0

// @f4 0x1402859f0
// IMovementPlayerControlsFilter::QClassType   imovementplayercontrols.h:62
namespace f4m_140285a00 {
// src: reasoned name

extern unsigned char IMovementPlayerControlsFilter_TypeString[];

void* IMovementPlayerControlsFilter_QClassType()
{
    return IMovementPlayerControlsFilter_TypeString;
}
}   // namespace f4m_140285a00

// @f4 0x140285a00
// IMovementQueryDesiredDeltas::QClassType   imovementquerydesireddeltas.h:44
namespace f4m_140285a10 {
// src: reasoned name

extern unsigned char IMovementQueryDesiredDeltas_TypeString[];

void* IMovementQueryDesiredDeltas_QClassType()
{
    return IMovementQueryDesiredDeltas_TypeString;
}
}   // namespace f4m_140285a10

// @f4 0x140285a10
// IMovementSelectIdle::QClassType   imovementselectidle.h:126
namespace f4m_140285a20 {
// src: reasoned name

extern unsigned char IMovementSelectIdle_TypeString[];

void* IMovementSelectIdle_QClassType()
{
    return IMovementSelectIdle_TypeString;
}
}   // namespace f4m_140285a20

// @f4 0x140285a20
// IMovementSetPlayerControls::QClassType   imovementplayercontrols.h:102
namespace f4m_140285a30 {
// src: reasoned name

extern unsigned char IMovementSetPlayerControls_TypeString[];

void* IMovementSetPlayerControls_QClassType()
{
    return IMovementSetPlayerControls_TypeString;
}
}   // namespace f4m_140285a30

// @f4 0x140285a30
// MovementLargeDelta::IdleSelectionData::QHasChange   movementlargedelta.h:211
namespace f4m_140285a40 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" bool MovementLargeDelta_IdleSelectionData_QHasChange(TargetStruct* self)
{
    if (self->unk00 == self->unk08)
    {
        if (self->unk04 == self->unk0c)
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_140285a40

// @f4 0x140285a50
// IMovementHandlerAgent::QPipelineStage   imovementhandleragent.h:51
namespace f4m_140285a60 {
extern char IMovementHandlerAgent_StageString;

void *IMovementHandlerAgent_QPipelineStage()
{
    return &IMovementHandlerAgent_StageString;
}
}   // namespace f4m_140285a60

// @f4 0x140285a60
// IMovementTweenerAgent::QPipelineStage   imovementtweeneragent.h:47
namespace f4m_140285a70 {
// src: reasoned name

extern unsigned char IMovementTweenerAgent_StageString[];

void* IMovementTweenerAgent_QPipelineStage()
{
    return IMovementTweenerAgent_StageString;
}
}   // namespace f4m_140285a70

// @f4 0x140285a70
// BSPathingStream::Trait<bool>::Read   bspathingstream.h:260
namespace f4m_140285a80 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void BSPathingStream_Trait_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace f4m_140285a80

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

// @f4 0x1429bec20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429bec30 {
extern float DEG_1_f;
extern float DEG_15_f;

void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429bec30

// @f4 0x1429bec40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429bec50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429bec50

// @f4 0x1429bec60
// `anonymous namespace'::`dynamic initializer for 'ThirdPersonAngularAccelerationMultSC''   movementhandleragentplayercontrols.cpp:69
namespace f4m_1429bec70 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436decf8;
void DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls();
int atexit_f(void (*apFunc)());

// src: STRING "fThirdPersonAngularAccelerationMult:Controls"
void InitINISetting_fThirdPersonAngularAccelerationMult_Controls()
{
    INISettingCollection::Register(&DAT_1436decf8, 1.5f);
    atexit_f(DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls);
}
}   // namespace f4m_1429bec70

// @f4 0x1429becd0
// `anonymous namespace'::`dynamic initializer for 'ThirdPersonTransitionExtraAngularSpeed''   movementhandleragentplayercontrols.cpp:70
namespace f4m_1429bece0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436ded10;
void DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed();
int atexit_f(void (*apFunc)());

// src: STRING "fThirdPersonTransitionExtraAngularSpeed"
void InitINISetting_fThirdPersonTransitionExtraAngularSpeed()
{
    INISettingCollection::Register(&DAT_1436ded10, 90.0f);
    atexit_f(DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed);
}
}   // namespace f4m_1429bece0

// @f4 0x1429bee60
// `anonymous namespace'::`dynamic initializer for 'bDoPlayerControlsPickIdleSC''   movementhandleragentplayercontrols.cpp:63
namespace f4m_1429bee70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1436dec68;   // INISetting "bDoPlayerControlsPickIdle:Controls"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDoPlayerControlsPickIdleSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoPlayerControlsPickIdle:Controls": registers it with the INISettingCollection.
// src: STRING "bDoPlayerControlsPickIdle:Controls" (the key of the setting at DAT_1436dec68)
void InitINISetting_bDoPlayerControlsPickIdle_Controls()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1436dec68);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDoPlayerControlsPickIdleSC);
}
}   // namespace f4m_1429bee70

// @f4 0x1429beec0
// `anonymous namespace'::`dynamic initializer for 'fDefaultAngleThresholdSC''   movementhandleragentplayercontrols.cpp:64
namespace f4m_1429beed0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436dec80;
void DestroyINISetting_fDefaultAngleThreshold_Controls();
int atexit_f(void (*apFunc)());

// src: STRING "fDefaultAngleThreshold:Controls"
void InitINISetting_fDefaultAngleThreshold_Controls()
{
    INISettingCollection::Register(&DAT_1436dec80, 60.0f);
    atexit_f(DestroyINISetting_fDefaultAngleThreshold_Controls);
}
}   // namespace f4m_1429beed0

// @f4 0x1429bef30
// `anonymous namespace'::`dynamic initializer for 'fDefaultWalkSpeedPercentageThresholdSC''   movementhandleragentplayercontrols.cpp:65
namespace f4m_1429bef40 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436dec98;
void DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls();
int atexit_f(void (*apFunc)());

// src: STRING "fDefaultWalkSpeedPercentageThreshold:Controls"
void InitINISetting_fDefaultWalkSpeedPercentageThreshold_Controls()
{
    INISettingCollection::Register(&DAT_1436dec98, 0.4f);
    atexit_f(DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls);
}
}   // namespace f4m_1429bef40

// @f4 0x1429befa0
// `anonymous namespace'::`dynamic initializer for 'fLockCooldownFromRunTimeSC''   movementhandleragentplayercontrols.cpp:67
namespace f4m_1429befb0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436decc8;
void DestroyINISetting_fLockCooldownFromRunTime_Controls();
int atexit_f(void (*apFunc)());

// src: STRING "fLockCooldownFromRunTime:Controls"
void InitINISetting_fLockCooldownFromRunTime_Controls()
{
    INISettingCollection::Register(&DAT_1436decc8, 0.1f);
    atexit_f(DestroyINISetting_fLockCooldownFromRunTime_Controls);
}
}   // namespace f4m_1429befb0

// @f4 0x1429bf010
// `anonymous namespace'::`dynamic initializer for 'fLockToWalkTimeSC''   movementhandleragentplayercontrols.cpp:66
namespace f4m_1429bf020 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436decb0;
void DestroyINISetting_fLockToWalkTime_Controls();
int atexit_f(void (*apFunc)());

// src: STRING "fLockToWalkTime:Controls"
void InitINISetting_fLockToWalkTime_Controls()
{
    INISettingCollection::Register(&DAT_1436decb0, 0.5f);
    atexit_f(DestroyINISetting_fLockToWalkTime_Controls);
}
}   // namespace f4m_1429bf020

// @f4 0x1429bf080
// `anonymous namespace'::`dynamic initializer for 'fLockedWalkAccelerationMultSC''   movementhandleragentplayercontrols.cpp:68
namespace f4m_1429bf090 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436dece0;
void DestroyINISetting_fAccelerationDampeningMult_Controls();
int atexit_f(void (*apFunc)());

// src: STRING "fAccelerationDampeningMult:Controls"
void InitINISetting_fAccelerationDampeningMult_Controls()
{
    INISettingCollection::Register(&DAT_1436dece0, 1.0f);
    atexit_f(DestroyINISetting_fAccelerationDampeningMult_Controls);
}
}   // namespace f4m_1429bf090

// @f4 0x1429bf0f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429bf100 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429bf100

// @f4 0x1429bf110
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429bf120 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429bf120

// @f4 0x1429bf130
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429bf140 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429bf140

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

// @f4 0x142b618d0
// `anonymous namespace'::`dynamic atexit destructor for 'ThirdPersonAngularAccelerationMultSC''
namespace f4m_142b618e0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fThirdPersonAngularAccelerationMult:Controls".
extern SettingT<INISettingCollection> DAT_1436decf8;

// Exit-time destructor of the INI setting "fThirdPersonAngularAccelerationMult:Controls".  src: STRING "fThirdPersonAngularAccelerationMult:Controls" (the setting's key)
void DestroyINISetting_fThirdPersonAngularAccelerationMult_Controls()
{
    DAT_1436decf8.~SettingT();
}
}   // namespace f4m_142b618e0

// @f4 0x142b61910
// `anonymous namespace'::`dynamic atexit destructor for 'ThirdPersonTransitionExtraAngularSpeed''
namespace f4m_142b61920 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fThirdPersonTransitionExtraAngularSpeed".
extern SettingT<INISettingCollection> DAT_1436ded10;

// Exit-time destructor of the INI setting "fThirdPersonTransitionExtraAngularSpeed".  src: STRING "fThirdPersonTransitionExtraAngularSpeed" (the setting's key)
void DestroyINISetting_fThirdPersonTransitionExtraAngularSpeed()
{
    DAT_1436ded10.~SettingT();
}
}   // namespace f4m_142b61920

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

// @f4 0x142b61960
// `anonymous namespace'::`dynamic atexit destructor for 'bDoPlayerControlsPickIdleSC''
namespace f4m_142b61970 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDoPlayerControlsPickIdle:Controls".
extern SettingT<INISettingCollection> DAT_1436dec68;

// Exit-time destructor of the INI setting "bDoPlayerControlsPickIdle:Controls".  src: STRING "bDoPlayerControlsPickIdle:Controls" (the setting's key)
void DestroyINISetting_bDoPlayerControlsPickIdle_Controls()
{
    DAT_1436dec68.~SettingT();
}
}   // namespace f4m_142b61970

// @f4 0x142b619a0
// `anonymous namespace'::`dynamic atexit destructor for 'fDefaultAngleThresholdSC''
namespace f4m_142b619b0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDefaultAngleThreshold:Controls".
extern SettingT<INISettingCollection> DAT_1436dec80;

// Exit-time destructor of the INI setting "fDefaultAngleThreshold:Controls".  src: STRING "fDefaultAngleThreshold:Controls" (the setting's key)
void DestroyINISetting_fDefaultAngleThreshold_Controls()
{
    DAT_1436dec80.~SettingT();
}
}   // namespace f4m_142b619b0

// @f4 0x142b619e0
// `anonymous namespace'::`dynamic atexit destructor for 'fDefaultWalkSpeedPercentageThresholdSC''
namespace f4m_142b619f0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDefaultWalkSpeedPercentageThreshold:Controls".
extern SettingT<INISettingCollection> DAT_1436dec98;

// Exit-time destructor of the INI setting "fDefaultWalkSpeedPercentageThreshold:Controls".  src: STRING "fDefaultWalkSpeedPercentageThreshold:Controls" (the setting's key)
void DestroyINISetting_fDefaultWalkSpeedPercentageThreshold_Controls()
{
    DAT_1436dec98.~SettingT();
}
}   // namespace f4m_142b619f0

// @f4 0x142b61a20
// `anonymous namespace'::`dynamic atexit destructor for 'fLockCooldownFromRunTimeSC''
namespace f4m_142b61a30 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLockCooldownFromRunTime:Controls".
extern SettingT<INISettingCollection> DAT_1436decc8;

// Exit-time destructor of the INI setting "fLockCooldownFromRunTime:Controls".  src: STRING "fLockCooldownFromRunTime:Controls" (the setting's key)
void DestroyINISetting_fLockCooldownFromRunTime_Controls()
{
    DAT_1436decc8.~SettingT();
}
}   // namespace f4m_142b61a30

// @f4 0x142b61a60
// `anonymous namespace'::`dynamic atexit destructor for 'fLockToWalkTimeSC''
namespace f4m_142b61a70 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLockToWalkTime:Controls".
extern SettingT<INISettingCollection> DAT_1436decb0;

// Exit-time destructor of the INI setting "fLockToWalkTime:Controls".  src: STRING "fLockToWalkTime:Controls" (the setting's key)
void DestroyINISetting_fLockToWalkTime_Controls()
{
    DAT_1436decb0.~SettingT();
}
}   // namespace f4m_142b61a70

// @f4 0x142b61aa0
// `anonymous namespace'::`dynamic atexit destructor for 'fLockedWalkAccelerationMultSC''
namespace f4m_142b61ab0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fAccelerationDampeningMult:Controls".
extern SettingT<INISettingCollection> DAT_1436dece0;

// Exit-time destructor of the INI setting "fAccelerationDampeningMult:Controls".  src: STRING "fAccelerationDampeningMult:Controls" (the setting's key)
void DestroyINISetting_fAccelerationDampeningMult_Controls()
{
    DAT_1436dece0.~SettingT();
}
}   // namespace f4m_142b61ab0

// @f4 0x142b61ae0
// `MovementHandlerAgentPlayerControls::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142b61af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142b61af0
