#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1424f6460
// MovementTweenerArbiter::MovementTweenerArbiter   movementtweenerarbiter.cpp:82
namespace f4m_1424f6470 {
extern char DAT_14302f5d8[];
extern char DAT_14302f670[];
extern char DAT_14302f698[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void MovementArbiter_ctor(void*);
void MovementCorrection_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void* BSTSingletonImplicit_QInstance();

struct State {
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
    float h;
    float i;
    volatile int j;
};

class MovementTweenerArbiter {
public:
    MovementTweenerArbiter();
};

MovementTweenerArbiter::MovementTweenerArbiter()
{
    MovementArbiter_ctor((void*)this);

    ((void**)this)[0] = (void*)DAT_14302f5d8;
    ((void**)this)[3] = (void*)DAT_14302f670;
    void* correction = (uint8_t*)this + 0x50;
    ((void**)this)[4] = (void*)DAT_14302f698;

    State* st = (State*)((uint8_t*)this + 0x28);
    st->a = NiPoint3_ZERO;
    st->b = DAT_145c08da4;
    st->c = DAT_145c08da8;
    st->d = NiPoint3_ZERO;
    st->e = DAT_145c08da4;
    st->f = DAT_145c08da8;
    st->g = NiPoint3_ZERO;
    st->h = DAT_145c08da4;
    st->i = DAT_145c08da8;
    st->j = 0;

    void* agents = (uint8_t*)this + 0xe8;

    MovementCorrection_ctor(correction);
    *(unsigned int*)((uint8_t*)this + 0xe0) = 0;
    BSTArrayHeapAllocator_ctor(agents);
    BSTArrayBase_ctor((uint8_t*)agents + 0x10);
    *(void**)((uint8_t*)this + 0x100) = 0;
    *(void**)((uint8_t*)this + 0x108) = BSTSingletonImplicit_QInstance();
}
}   // namespace f4m_1424f6470

// @f4 0x1424f6570
// MovementTweenerArbiter::~MovementTweenerArbiter   movementtweenerarbiter.cpp:88
namespace f4m_1424f6580 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_14302f568[];
extern uint8_t DAT_14302f5a8[];
extern uint8_t DAT_14302f5d8[];
extern uint8_t DAT_14302f670[];
extern uint8_t DAT_14302f698[];
extern uint8_t IMovementSetTweener_TypeString[];
extern uint8_t IMovementQueryTweener_TypeString[];
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void IMovementInterface_dtor(uint64_t);
extern void MovementCorrection_dtor(uint64_t);
extern void MovementArbiter_dtor(uint64_t);

void MovementTweenerArbiter_dtor(uint64_t *argument1)
{
  int64_t *value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_14302f5d8);
  argument1[3] = reinterpret_cast<uint64_t>(DAT_14302f670);
  argument1[4] = reinterpret_cast<uint64_t>(DAT_14302f698);
  value1 = (int64_t *)argument1[0x20];
  if (value1 != (int64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)(*value1 + 0x20)))((uint64_t)(value1), (uint64_t)(IMovementSetTweener_TypeString));
    ((Callback2V)(*(uint64_t *)(*(int64_t *)argument1[0x20] + 0x20)))((uint64_t)((int64_t *)argument1[0x20]), (uint64_t)(IMovementQueryTweener_TypeString));
    argument1[0x20] = 0;
  }
  if (argument1[0x1d] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x1d));
    *(uint32_t *)(argument1 + 0x1f) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x1f));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x1d));
  MovementCorrection_dtor((uint64_t)(argument1 + 10));
  argument1[4] = reinterpret_cast<uint64_t>(DAT_14302f568);
  IMovementInterface_dtor((uint64_t)(argument1 + 4));
  argument1[3] = reinterpret_cast<uint64_t>(DAT_14302f5a8);
  IMovementInterface_dtor((uint64_t)(argument1 + 3));
  MovementArbiter_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1424f6580

// @f4 0x1424f6670
// MovementTweenerArbiter::GetPipelineStage   movementtweenerarbiter.cpp:98
namespace f4m_1424f6680 {
extern char IMovementTweenerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementTweenerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementTweenerArbiter_GetPipelineStage() const
{
    return &IMovementTweenerAgent_StageString;
}
}   // namespace f4m_1424f6680

// @f4 0x1424f6680
// MovementTweenerArbiter::GetArbiterType   movementtweenerarbiter.cpp:108
namespace f4m_1424f6690 {
extern int DAT_146594760;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementTweenerArbiter_GetArbiterType()
{
    if ((DAT_146594760 & 1) == 0)
    {
        DAT_146594760 = DAT_146594760 | 1;
        BSFixedString_ctor(typeString_f, "Tweener Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1424f6690

// @f4 0x1424f66e0
// MovementTweenerArbiter::QClassArbiterType   movementtweenerarbiter.cpp:118
namespace f4m_1424f66f0 {
extern int DAT_146594760;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementTweenerArbiter_QClassArbiterType()
{
    if ((DAT_146594760 & 1) == 0)
    {
        DAT_146594760 = DAT_146594760 | 1;
        BSFixedString_ctor(typeString_f, "Tweener Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1424f66f0

// @f4 0x1424f6740
// MovementTweenerArbiter::GetArbiterSaveType   movementtweenerarbiter.cpp:127
namespace f4m_1424f6750 {
// MovementTweenerArbiter virtual slot 3: reports a fixed arbiter kind.
unsigned char MovementTweenerArbiter_GetArbiterSaveType()
{
    return 4;
}
}   // namespace f4m_1424f6750

// @f4 0x1424f6750
// MovementTweenerArbiter::QClassArbiterSaveType   movementtweenerarbiter.cpp:135
namespace f4m_1424f6760 {
uint8_t MovementTweenerArbiter_QClassArbiterSaveType()
{
    return 4;
}
}   // namespace f4m_1424f6760

// @f4 0x1424f6760
// MovementTweenerArbiter::RegisterWithController   movementtweenerarbiter.cpp:143
namespace f4m_1424f6770 {
extern "C" void* IMovementSetTweener_TypeString;
extern "C" void* IMovementQueryTweener_TypeString;

struct FUN_1424f6770_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
};

typedef void (*FUN_VTABLE_FUNC_1424f6770)(void*, void*, void*);

extern "C" void MovementTweenerArbiter_RegisterWithController(FUN_1424f6770_Struct* self, void* param_rdx)
{
    self->unk100 = (uint64_t)param_rdx;
    void** vtable = *(void***)param_rdx;
    FUN_VTABLE_FUNC_1424f6770 func = (FUN_VTABLE_FUNC_1424f6770)vtable[1];
    func(param_rdx, &IMovementSetTweener_TypeString, &self->unk18);
    void* obj = (void*)self->unk100;
    void** vtable2 = *(void***)obj;
    FUN_VTABLE_FUNC_1424f6770 func2 = (FUN_VTABLE_FUNC_1424f6770)vtable2[1];
    func2(obj, &IMovementQueryTweener_TypeString, &self->unk20);
}
}   // namespace f4m_1424f6770

// @f4 0x1424f67b0
// MovementTweenerArbiter::UnregisterWithController   movementtweenerarbiter.cpp:160
namespace f4m_1424f67c0 {
class MovementTweenerArbiter;

extern const void* IMovementSetTweener_TypeString;  // an interface id
extern const void* IMovementQueryTweener_TypeString;  // an interface id

struct Registry_1424f67c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementTweenerArbiter's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0x100 and forgets the registry.
void MovementTweenerArbiter_UnregisterWithController(MovementTweenerArbiter* object)
{
    Registry_1424f67c0*& registry = *reinterpret_cast<Registry_1424f67c0**>(reinterpret_cast<char*>(object) + 0x100);
    if (registry) {
        registry->Remove(&IMovementSetTweener_TypeString);
        registry->Remove(&IMovementQueryTweener_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_1424f67c0

// @f4 0x1424f6800
// MovementTweenerArbiter::Activate   movementtweenerarbiter.cpp:178
namespace f4m_1424f6810 {
class MovementTweenerArbiter;

struct Source_1424f6810 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0xE0.
void MovementTweenerArbiter_Activate(MovementTweenerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0xE0) = (*reinterpret_cast<Source_1424f6810**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424f6810

// @f4 0x1424f6830
// MovementTweenerArbiter::Init   movementtweenerarbiter.cpp:187
namespace f4m_1424f6840 {
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Cls_1424f6840 {
    uint8_t unk00[0x28];
    float f28;
    float f2c;
    float f30;
    float f34;
    float f38;
    float f3c;
};

extern "C" void MovementTweenerArbiter_Init(Cls_1424f6840* self)
{
    self->f28 = NiPoint3_ZERO;
    self->f2c = DAT_145c08da4;
    self->f30 = DAT_145c08da8;
    self->f34 = NiPoint3_ZERO;
    self->f38 = DAT_145c08da4;
    self->f3c = DAT_145c08da8;
}
}   // namespace f4m_1424f6840

// @f4 0x1424f6890
// MovementTweenerArbiter::UpdateSmallDelta   movementtweenerarbiter.cpp:228
namespace f4m_1424f68a0 {
class MovementTweenerArbiter;

void MovementTweenerArbiter_Update(MovementTweenerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementTweenerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0xF0 and +0x130) on to MovementTweenerArbiter_Update.
void MovementTweenerArbiter_UpdateSmallDelta(MovementTweenerArbiter* object, char* record)
{
    MovementTweenerArbiter_Update(object, record + 0xF0, record + 0x130);
}
}   // namespace f4m_1424f68a0

// @f4 0x1424f68b0
// MovementTweenerArbiter::UpdateLargeDelta   movementtweenerarbiter.cpp:237
namespace f4m_1424f68c0 {
class MovementTweenerArbiter;

void MovementTweenerArbiter_UpdateLargeDelta(MovementTweenerArbiter*)
{
}
}   // namespace f4m_1424f68c0

// @f4 0x1424f68c0
// MovementTweenerArbiter::SetupTweenerForNextAnim   movementtweenerarbiter.cpp:347
namespace f4m_1424f68d0 {
class MovementTweenerArbiter;

void MovementCorrection_op_assign(void* member);

// src: RTTI (slot 1 of MovementTweenerArbiter's vtable); the function's name is not known. Calls MovementCorrection_op_assign on the
// member at +0x38 and answers true.
bool MovementTweenerArbiter_SetupTweenerForNextAnim(MovementTweenerArbiter* object)
{
    MovementCorrection_op_assign(reinterpret_cast<char*>(object) + 0x38);
    return true;
}
}   // namespace f4m_1424f68d0

// @f4 0x1424f68e0
// MovementTweenerArbiter::ClearTweenerData   movementtweenerarbiter.cpp:356
namespace f4m_1424f68f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void MovementCorrection_ClearCorrection(void*);

void MovementTweenerArbiter_ClearTweenerData(Object* apArg1)
{
    MovementCorrection_ClearCorrection(&apArg1->m38);
}
}   // namespace f4m_1424f68f0

// @f4 0x1424f68f0
// MovementTweenerArbiter::InitTweeningCorrection   movementtweenerarbiter.cpp:196
namespace f4m_1424f6900 {
// src: reasoned layout from this function: a blackboard value (slot 1 takes the computed data)
class TweenerBlackboardValue {
public:
    virtual void v00();
    virtual void v01(void* data);
};

// src: reasoned layout from this function: the blackboard (slot 3 finds a key's value)
class TweenerBlackboard {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual TweenerBlackboardValue* v03(const void* key);
};

// src: RTTI (MovementTweenerArbiter's base); slot 2 is called at the end; fields from this function
class MovementTweenerArbiterView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();

    uint8_t unk08[0x30];
    uint8_t unk38[0xb0];              // 38
    TweenerBlackboard* blackboard;    // E8
};

extern bool DAT_1438a4d90;     // whether the tween data is published
extern uint8_t IMovementSetCorrectionData_TypeString;  // the blackboard key it is published under
bool MovementCorrection_ComputeCorrection(void* tweener, void* agent, void* data);   // computes the tween data

// src: RTTI (slot 3 of MovementTweenerArbiter's vtable); the function's name is not known. When enabled, computes the
// tween data for the owner (the pointer just before this base) and publishes it on the blackboard, then calls slot 2.
void MovementTweenerArbiter_InitTweeningCorrection(MovementTweenerArbiterView* arbiter)
{
    uint8_t data[0x80];
    if (DAT_1438a4d90) {
        if (MovementCorrection_ComputeCorrection(arbiter->unk38, reinterpret_cast<void**>(arbiter)[-1], data) && arbiter->blackboard) {
            TweenerBlackboardValue* value = arbiter->blackboard->v03(&IMovementSetCorrectionData_TypeString);
            if (value) {
                value->v01(data);
            }
        }
    }
    arbiter->v02();
}
}   // namespace f4m_1424f6900

// @f4 0x1424f6960
// MovementTweenerArbiter::GetTransform   movementtweenerarbiter.cpp:366
namespace f4m_1424f6970 {
extern "C" void NiMatrix3_FromEulerAnglesZXY(void* self, float xmm1, float xmm2, float xmm3);

struct Src_1424f6970 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct Dst_1424f6970 {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" bool MovementTweenerArbiter_GetTransform(Src_1424f6970* src, Dst_1424f6970* dst)
{
    dst->unk30 = src->unk08;
    dst->unk34 = src->unk0c;
    dst->unk38 = src->unk10;
    float f18 = *reinterpret_cast<float*>(&src->unk18);
    float f14 = *reinterpret_cast<float*>(&src->unk14);
    float f1c = *reinterpret_cast<float*>(&src->unk1c);
    NiMatrix3_FromEulerAnglesZXY(dst, f1c, f14, f18);
    dst->unk3c = 0x3F800000;
    return true;
}
}   // namespace f4m_1424f6970

// @f4 0x1424f69b0
// MovementTweenerArbiter::GetCCTransform   movementtweenerarbiter.cpp:378
namespace f4m_1424f69c0 {
namespace DirectX { void XMScalarSinCos(float* pSin, float* pCos, float Value); }

extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;

struct NiPoint3Local { float x, y, z; };

struct __declspec(align(16)) NiMatrix3 {
    __m128 row[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    float m_Translate_x, m_Translate_y, m_Translate_z;
    float m_fScale;
};

class MovementTweenerArbiter {
public:
    float posX, posY, posZ;
    float pad2, pad3;
    float heading;
    virtual void Slot0();
    virtual void Slot1();
    virtual bool GetCCTransform(NiTransform& arRetTransform) const;
};

// src: PC_PDB_2019 0x1424f69c0
bool MovementTweenerArbiter::GetCCTransform(NiTransform& arRetTransform) const
{
    arRetTransform.m_Translate_x = posX;
    arRetTransform.m_Translate_y = posY;
    arRetTransform.m_Translate_z = posZ;
    float cosA, sinA;
    DirectX::XMScalarSinCos(&sinA, &cosA, -heading);
    __m128 sc = _mm_unpacklo_ps(_mm_set_ss(cosA), _mm_set_ss(sinA));
    __m128 row1 = _mm_mul_ps(_mm_shuffle_ps(sc, sc, 0xe1), DirectX_g_XMNegateX);
    __m128 row2 = DirectX_g_XMIdentityR2;
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[0], sc);
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[1], row1);
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[2], row2);
    arRetTransform.m_fScale = 1.0f;
    return true;
}
}   // namespace f4m_1424f69c0

// @f4 0x1424f6a40
// MovementTweenerArbiter::GetSpeeds   movementtweenerarbiter.cpp:391
namespace f4m_1424f6a50 {
class MovementTweenerArbiter;

// src: RTTI (slot 3 of MovementTweenerArbiter's vtable); the function's name is not known. Copies the three values at
// +0x20 into the point it is given and the value at +0x2C into *heading; answers true.
bool MovementTweenerArbiter_GetSpeeds(MovementTweenerArbiter* object, uint32_t* point, uint32_t* heading)
{
    const uint32_t* fields = reinterpret_cast<const uint32_t*>(object);
    point[0] = fields[8];
    point[1] = fields[9];
    point[2] = fields[10];
    *heading = fields[11];
    return true;
}
}   // namespace f4m_1424f6a50

// @f4 0x1424f6a60
// MovementTweenerArbiter::GetCorrection   movementtweenerarbiter.cpp:401
namespace f4m_1424f6a70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* MovementTweenerArbiter_GetCorrection(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1424f6a70

// @f4 0x1424f6a70
// MovementTweenerArbiter::GetTweenerActive   movementtweenerarbiter.cpp:408
namespace f4m_1424f6a80 {
class MovementTweenerArbiter;

extern const void* IMovementQueryTweenerState_TypeString;  // an interface id

struct Tweener_1424f6a80 {
    virtual void Unused0();
    virtual bool IsActive();
};

struct Registry_1424f6a80 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual Tweener_1424f6a80* Find(const void* const* id);
};

// src: RTTI (slot 5 of MovementTweenerArbiter's vtable); the function's name is not known. Answers whether the tweener
// interface IMovementQueryTweenerState_TypeString of the registry at +0xE0 exists and reports itself active.
bool MovementTweenerArbiter_GetTweenerActive(MovementTweenerArbiter* object)
{
    Registry_1424f6a80* registry = *reinterpret_cast<Registry_1424f6a80**>(reinterpret_cast<char*>(object) + 0xE0);
    if (registry) {
        Tweener_1424f6a80* tweener = registry->Find(&IMovementQueryTweenerState_TypeString);
        if (tweener) {
            return tweener->IsActive();
        }
    }
    return false;
}
}   // namespace f4m_1424f6a80

// @f4 0x1424f6ab0
// MovementTweenerArbiter::GetTweenerTimeRemaining   movementtweenerarbiter.cpp:416
namespace f4m_1424f6ac0 {
// Interface id passed to the controller's interface lookup (name unknown).
extern const char IMovementQueryTweenerState_TypeString[];

// src: PC_PDB_2019 (IMovementQueryTweener, reduced)
class IMovementQueryTweener
{
public:
    virtual ~IMovementQueryTweener();
    virtual void Unk_01();
    virtual float GetTweenerTimeRemaining() const = 0;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface, reduced; slot 3 looks an interface up by its id)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void* QueryInterface(const void* apID);
};

// src: PC_PDB_2019 (MovementArbiter, reduced)
class MovementArbiter
{
public:
    virtual ~MovementArbiter();

    char unk08[0x18 - 0x08];
};

// src: PC_PDB_2019 (IMovementSetTweener, reduced)
class IMovementSetTweener
{
public:
    virtual ~IMovementSetTweener();
};

// src: PC_PDB_2019 (MovementCorrection, reduced; field names reasoned from use)
struct MovementCorrection
{
    int iCorrectionCount;           // 00
    char unk04[0x80 - 0x04];
    float fCorrectionTime;          // 80
    char unk84[0x88 - 0x84];
    float fMinimumTime;             // 88
    char unk8c[0x90 - 0x8c];
};

// src: PC_PDB_2019 (MovementTweenerArbiter, reduced)
class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener
{
public:
    virtual float GetTweenerTimeRemaining() const;

    char State[0x50 - 0x28];                                    // 28 StateData
    MovementCorrection ErrorCorrection;                         // 50
    unsigned int MyID;                                          // e0
    char pAgentsA[0x100 - 0xe8];                                // e8 BSTArray<IMovementTweenerAgent*>
    IMovementControllerRegisterInterface* pRegisterInterface;   // 100
};

// src: PC_PDB_2019 0x1424f6ac0
float MovementTweenerArbiter::GetTweenerTimeRemaining() const
{
    if (pRegisterInterface)
    {
        IMovementQueryTweener* pTweener = (IMovementQueryTweener*)pRegisterInterface->QueryInterface(IMovementQueryTweenerState_TypeString);
        if (pTweener)
            return pTweener->GetTweenerTimeRemaining();
    }
    if (ErrorCorrection.iCorrectionCount != 0)
    {
        float fResult = ErrorCorrection.fMinimumTime;
        if (ErrorCorrection.fCorrectionTime > fResult)
            fResult = ErrorCorrection.fCorrectionTime;
        return fResult;
    }
    return 0.0f;
}
}   // namespace f4m_1424f6ac0

// @f4 0x1424f6b20
// MovementTweenerArbiter::AddAgent   movementtweenerarbiter.cpp:426
namespace f4m_1424f6b30 {
// src: PC_PDB_2019 0x1424f6b30
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != nullptr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

struct IMovementTweenerAgent;

// src: RTTI for MovementAgent. The interface lookup uses the arbiter type as its key.
class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual const BSFixedString& GetAgentSaveType() const;
    virtual IMovementTweenerAgent* GetAgentInterface(const BSFixedString& arbiterType);
};

// src: PC_PDB_2019 0x1424f6b30
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;

private:
    std::aligned_storage<16, 8>::type arbiterData;
};

struct IMovementSetTweener {
    virtual ~IMovementSetTweener();
};

struct IMovementQueryTweener {
    virtual ~IMovementQueryTweener();
};

class MovementCorrection {
    std::aligned_storage<144, 8>::type correctionData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void PushBack(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX) {
            ::new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

struct IMovementControllerRegisterInterface;
struct MovementTweenerAgentOutputData;
template <class Agent, class Output> class IMovementAgentDataTracker;

// src: PC_PDB_2019 0x1424f6b30
class MovementTweenerArbiter : public MovementArbiter,
                              public IMovementSetTweener,
                              public IMovementQueryTweener {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

private:
    struct StateData {
        std::aligned_storage<40, 8>::type stateData;
    };

    StateData State;
    MovementCorrection ErrorCorrection;
    unsigned int MyID;
    BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;
};

// src: PC_PDB_2019 0x1424f6b30
bool MovementTweenerArbiter::AddAgent(
    const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool added = false;
    if (aspAgent) {
        IMovementTweenerAgent* tweener = aspAgent->GetAgentInterface(GetArbiterType());
        added = tweener != nullptr;
        if (added) {
            pAgentsA.PushBack(tweener);
        }
    }
    return added;
}
}   // namespace f4m_1424f6b30

// @f4 0x1424f6be0
// MovementTweenerArbiter::RemoveAgent   movementtweenerarbiter.cpp:453
namespace f4m_1424f6bf0 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetIndex(const T& aItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (((T*)data)[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiMove = size - auiIndex - auiCount < auiCount ? size - auiIndex - auiCount : auiCount;
        MoveItems(data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

class IMovementTweenerAgent;

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void* QInterface(void* apType);   // 18
    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual void* QInterfaceType();   // 08
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);
    uint64_t unk08;
    uint64_t unk10;
};

class MovementTweenerArbiter : public MovementArbiter
{
public:
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);
    uint64_t pIMovementSetTweener;     // 18
    uint64_t pIMovementQueryTweener;   // 20
    uint64_t State0, State8, State10, State18, State20;   // 28
    uint64_t ErrorCorrection0, ErrorCorrection8, ErrorCorrection10, ErrorCorrection18, ErrorCorrection20, ErrorCorrection28, ErrorCorrection30, ErrorCorrection38, ErrorCorrection40, ErrorCorrection48, ErrorCorrection50, ErrorCorrection58, ErrorCorrection60, ErrorCorrection68, ErrorCorrection70, ErrorCorrection78, ErrorCorrection80, ErrorCorrection88;   // 50
    unsigned int MyID;   // e0
    BSTArray<IMovementTweenerAgent*> pAgentsA;   // e8
};

// src: PC_PDB_2019 0x1424f6bf0
bool MovementTweenerArbiter::RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    if (aspAgent)
    {
        IMovementTweenerAgent* pAgent = (IMovementTweenerAgent*)aspAgent->QInterface(QInterfaceType());
        bool bResult = pAgent != 0;
        if (bResult)
            pAgentsA.RemoveFast(pAgentsA.GetIndex(pAgent));
        return bResult;
    }
    return false;
}
}   // namespace f4m_1424f6bf0

// @f4 0x1424f6cc0
// MovementTweenerArbiter::RemoveAllAgents   movementtweenerarbiter.cpp:478
namespace f4m_1424f6cd0 {
class MovementTweenerArbiter;

// src: RTTI (slot 17 of MovementTweenerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0xF8 when the pointer at +0xE8 is set.
void MovementTweenerArbiter_RemoveAllAgents(MovementTweenerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0xE8)) {
        *reinterpret_cast<unsigned int*>(bytes + 0xF8) = 0;
    }
}
}   // namespace f4m_1424f6cd0

// @f4 0x1424f6ce0
// MovementTweenerArbiter::SaveGame   movementtweenerarbiter.cpp:488
namespace f4m_1424f6cf0 {
class Stream_1424f6cf0
{
public:
    virtual void Unknown00();
    virtual void WriteFloat(float value);   // slot 1
};

void MovementCorrection_Write(void* self, Stream_1424f6cf0* stream);

class MovementTweenerArbiter
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void MovementTweenerArbiter_SaveGame(Stream_1424f6cf0* stream);   // slot 13

    uint8_t pad08[0x20];
    float v0, v1, v2, v3, v4, v5, v6, v7, v8, v9;
    uint8_t pad50[0x10];
};

void MovementTweenerArbiter::MovementTweenerArbiter_SaveGame(Stream_1424f6cf0* stream)
{
    MovementCorrection_Write(pad50, stream);
    stream->WriteFloat(v0);
    stream->WriteFloat(v1);
    stream->WriteFloat(v2);
    stream->WriteFloat(v3);
    stream->WriteFloat(v4);
    stream->WriteFloat(v5);
    stream->WriteFloat(v6);
    stream->WriteFloat(v7);
    stream->WriteFloat(v8);
    stream->WriteFloat(v9);
}
}   // namespace f4m_1424f6cf0

// @f4 0x1424f6da0
// MovementTweenerArbiter::LoadGame   movementtweenerarbiter.cpp:501
namespace f4m_1424f6db0 {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IMovementState;

// A part of a movement controller that decides on the movement.  src: PC_PDB_2019 MovementArbiter
class MovementArbiter : public BSIntrusiveRefCounted {
public:
    virtual ~MovementArbiter();
    virtual void LoadGame(BSPathingStreamRead& arStream);

    const IMovementState* pMovementState;
};

// The interface that sets the tweener.  src: RTTI (IMovementSetTweener)
class IMovementSetTweener {
public:
    virtual ~IMovementSetTweener();
};

// The interface that queries the tweener.  src: RTTI (IMovementQueryTweener)
class IMovementQueryTweener {
public:
    virtual ~IMovementQueryTweener();
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A correction applied to a movement over time.  src: PC_PDB_2019 MovementCorrection
class MovementCorrection {
public:
    enum CORRECTION_TYPE {
    };

    void Read(BSPathingStreamRead& arStream);

    CORRECTION_TYPE eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

class IMovementTweenerAgent;
class IMovementControllerRegisterInterface;
class MovementTweenerAgentOutputData;

// The data tracker of the tweener agents.  src: PC_PDB_2019 IMovementAgentDataTracker
template <class Agent, class Data>
class IMovementAgentDataTracker;

// A BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray layout
struct Unknown1424f6db0AgentArray {
    IMovementTweenerAgent** data;
    uint32_t capacity;
    uint32_t size;
    uint64_t pad10;
};

// The arbiter that blends the movement of the tweener agents.  src: PC_PDB_2019 MovementTweenerArbiter
class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener {
public:
    // src: PC_PDB_2019 MovementTweenerArbiter::StateData
    struct StateData {
        NiPoint3 AccumTranslation;
        NiPoint3 AccumRotation;
        NiPoint3 LastFrameSpeedVector;
        float fLastFrameRotationSpeed;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    MovementCorrection ErrorCorrection;
    uint32_t MyID;
    Unknown1424f6db0AgentArray pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;
};

// Reads the error correction and the accumulated movement state.  src: PC_PDB_2019 0x1424f6db0
void MovementTweenerArbiter::LoadGame(BSPathingStreamRead& arStream)
{
    ErrorCorrection.Read(arStream);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.AccumTranslation);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.AccumRotation);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.LastFrameSpeedVector);
    BSPathingStream::Trait<float>::Read(arStream, State.fLastFrameRotationSpeed);
}
}   // namespace f4m_1424f6db0

// @f4 0x1424f7320
// MovementTweenerAgent::MovementTweenerAgent   movementtweenerarbiter.cpp:37
namespace f4m_1424f7330 {
extern void* DAT_14302f6d8[];
extern void* DAT_14302f750[];
void MovementAgent_ctor(void* apThis);

void** MovementTweenerAgent_ctor(void** apThis)
{
	MovementAgent_ctor(apThis);
	apThis[0] = DAT_14302f6d8;
	apThis[3] = DAT_14302f750;
	return apThis;
}
}   // namespace f4m_1424f7330

// @f4 0x1424f7360
// MovementTweenerAgent::~MovementTweenerAgent   movementtweenerarbiter.cpp:42
namespace f4m_1424f7370 {
// IMovementTweenerAgent subobject of MovementTweenerAgent: only its vtable is touched here
struct MovementTweenerAgent_IMovementTweenerAgent {
    const void* const* vtable;
};

// MovementTweenerAgent: a MovementAgent (vtable at +0) implementing IMovementTweenerAgent (vtable at +0x18).  src: RTTI
struct MovementTweenerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementTweenerAgent_IMovementTweenerAgent iface;
};

// vtables of MovementTweenerAgent and of its IMovementTweenerAgent subobject (src: RTTI)
extern const void* const DAT_14302f6d8[];
extern const void* const DAT_14302f750[];
// IMovementTweenerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementTweenerAgent_IMovementTweenerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementTweenerAgent* agent);

// src: RTTI: destructor of MovementTweenerAgent
void DestroyMovementTweenerAgent(MovementTweenerAgent* agent)
{
    agent->vtable = DAT_14302f6d8;
    agent->iface.vtable = DAT_14302f750;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace f4m_1424f7370

// @f4 0x1424f73a0
// MovementTweenerAgent::GetPipelineStageInterface   movementtweenerarbiter.cpp:49
namespace f4m_1424f73b0 {
extern "C" {
    extern const void* IMovementTweenerAgent_StageString;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* MovementTweenerAgent_GetPipelineStageInterface(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == IMovementTweenerAgent_StageString)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace f4m_1424f73b0

// @f4 0x1424f73c0
// MovementTweenerAgent::GetTweenerAgentType   movementtweenerarbiter.cpp:56
namespace f4m_1424f73d0 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementTweenerAgent_GetTweenerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_1424f73d0

// @f4 0x1424f73d0
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::ConstructItems<IMovementTweenerAgent * const &>   bstarray.inl:1352
namespace f4m_1424f73e0 {
// Fills `count` pointer slots starting at slot `start` of the array's storage with the value given (placement copies).
void BSTArray_ConstructItems(void*** storage, uint32_t start, uint32_t count, void* const* value)
{
    void** slot = *storage + start;
    if (count) {
        size_t left = count;
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace f4m_1424f73e0

// @f4 0x1424f7400
// Find<IMovementTweenerAgent *,ArrayEqualFunctor<IMovementTweenerAgent *,IMovementTweenerAgent *>,BSTArrayHeapAllocator,IMovementTweenerAgent *>   bstarrayalg.h:197
namespace f4m_1424f7410 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424f7410

// @f4 0x1424f7450
// Find<IMovementTweenerAgent *,BSTArrayHeapAllocator,IMovementTweenerAgent *>   bstarrayalg.h:220
namespace f4m_1424f7460 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(IMovementTweenerAgentPtrArray& array, IMovementTweenerAgent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<IMovementTweenerAgent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424f7460

// @f4 0x1424f74a0
// AutoRegisterCreator<MovementTweenerArbiter,BSTCreateFactoryManager<BSFixedString,MovementArbiter,32> >::AutoRegisterCreator<MovementTweenerArbiter,BSTCreateFactoryManager<BSFixedString,MovementArbiter   bstcreatefactory.h:124
namespace f4m_1424f74b0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementTweenerArbiter;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace f4m_1424f74b0

// @f4 0x1424f74f0
// AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter,MovementArbiter>,BSTCreateFactoryManager<BSFixedString,MovementArbiter,32> >::AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter,   bstfactory.h:205
namespace f4m_1424f7500 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementTweenerArbiter;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1424f7500

// @f4 0x1424f7540
// AutoRegisterMovementArbiterCreator<MovementTweenerArbiter>::AutoRegisterMovementArbiterCreator<MovementTweenerArbiter>   movementarbiter.h:157
namespace f4m_1424f7550 {
// Vtables stored into the object during construction.
extern void* DAT_14302f7e0;
extern void* DAT_14302f820;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementArbiter_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementArbiterCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_14302f7e0;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_14302f820;
    MovementArbiter_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_1424f7550

// @f4 0x1424f75b0
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424f75c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1424f75c0

// @f4 0x1424f7750
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::~BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424f7760 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementTweenerAgentPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1424f7760

// @f4 0x1424f7850
// AutoRegisterCreator<MovementTweenerArbiter,BSTCreateFactoryManager<BSFixedString,MovementArbiter,32> >::`scalar deleting destructor'
namespace f4m_1424f7860 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f7860

// @f4 0x1424f78a0
// AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter,MovementArbiter>,BSTCreateFactoryManager<BSFixedString,MovementArbiter,32> >::`scalar deleting destructor'
namespace f4m_1424f78b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f78b0

// @f4 0x1424f78f0
// AutoRegisterMovementArbiterCreator<MovementTweenerArbiter>::`scalar deleting destructor'
namespace f4m_1424f7900 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f7900

// @f4 0x1424f7940
// BSTDerivedCreator<MovementTweenerArbiter,MovementArbiter>::`scalar deleting destructor'
namespace f4m_1424f7950 {
class MovementArbiter;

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
//   BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementTweenerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424f7950

// @f4 0x1424f7990
// IMovementAgentDataTracker<IMovementTweenerAgent,MovementTweenerAgentOutputData>::`scalar deleting destructor'
namespace f4m_1424f79a0 {
struct IMovementTweenerAgent;
struct MovementTweenerAgentOutputData;

// src: RTTI (??_7?$IMovementAgentDataTracker@UIMovementTweenerAgent@@UMovementTweenerAgentOutputData@@@@6B@)
template <class A, class B>
struct IMovementAgentDataTracker {
    virtual void tick();
};

extern "C" {
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

typedef IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> Tracker;

// src: RTTI, virtual function slot 0
Tracker* IMovementAgentDataTracker_scalar_deleting_destructor(Tracker* self, bool flag) {
    Tracker tmp;
    *(void**)self = *(void**)&tmp;
    if (flag & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1424f79a0

// @f4 0x1424f79e0
// MovementAgentNullTracker<IMovementTweenerAgent,MovementTweenerAgentOutputData>::`scalar deleting destructor'
namespace f4m_1424f79f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302f840[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14302f840;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424f79f0

// @f4 0x1424f7a30
// IMovementQueryTweener::`scalar deleting destructor'
namespace f4m_1424f7a40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryTweener, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryTweener
{
public:
	virtual ~IMovementQueryTweener() { IMovementInterface_dtor(this); }

	void* IMovementQueryTweener_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementQueryTweener::IMovementQueryTweener_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementQueryTweener::~IMovementQueryTweener();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f7a40

// @f4 0x1424f7a90
// IMovementSetTweener::`scalar deleting destructor'
namespace f4m_1424f7aa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetTweener, vtable slot 0 is its scalar deleting destructor)
class IMovementSetTweener
{
public:
	virtual ~IMovementSetTweener() { IMovementInterface_dtor(this); }

	void* IMovementSetTweener_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementSetTweener::IMovementSetTweener_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementSetTweener::~IMovementSetTweener();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f7aa0

// @f4 0x1424f7af0
// MovementTweenerAgent::`scalar deleting destructor'
namespace f4m_1424f7b00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementTweenerAgent (src: RTTI)
struct MovementTweenerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementTweenerAgent;
};

// src: RTTI vtable ??_7MovementTweenerAgent@@6B@
extern const void* const DAT_14302f6d8[];
// src: RTTI vtable ??_7MovementTweenerAgent@@6BIMovementTweenerAgent@@@
extern const void* const DAT_14302f750[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementTweenerAgent vtable)
MovementTweenerAgent* MovementTweenerAgent_ScalarDeletingDestructor(MovementTweenerAgent* object, uint32_t flags)
{
    object->vtable = DAT_14302f6d8;
    object->vtableIMovementTweenerAgent = DAT_14302f750;
    IPipelineStageInterface_dtor(&object->vtableIMovementTweenerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1424f7b00

// @f4 0x1424f7b70
// MovementTweenerArbiter::`scalar deleting destructor'
namespace f4m_1424f7b80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerArbiter_dtor(void*, int);

void* MovementTweenerArbiter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementTweenerArbiter_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424f7b80

// @f4 0x1424f7bd0
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424f7be0 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(IMovementTweenerAgent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t IMovementTweenerAgentPtrArray::Add(IMovementTweenerAgent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(IMovementTweenerAgent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<IMovementTweenerAgent**>(data)[index]) IMovementTweenerAgent*(item);
    }
    return index;
}
}   // namespace f4m_1424f7be0

// @f4 0x1424f7c30
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424f7c40 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementTweenerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementTweenerAgent*));
}
}   // namespace f4m_1424f7c40

// @f4 0x1424f7c70
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1424f7c80 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementTweenerAgentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424f7c80

// @f4 0x1424f7ca0
// BSTDerivedCreator<MovementTweenerArbiter,MovementArbiter>::Create   bstcreatefactory.h:110
namespace f4m_1424f7cb0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementTweenerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementTweenerArbiter_ctor(void* memory);  // MovementTweenerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x110, 0, false);
    if (memory) {
        return MovementTweenerArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_1424f7cb0

// @f4 0x1424f7cf0
// BSTDerivedCreator<MovementTweenerArbiter,MovementArbiter>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace f4m_1424f7d00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace f4m_1424f7d00
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x1424f7d10
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1424f7d20 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1424f7d20

// @f4 0x1424f7d20
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424f7d30 {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementTweenerAgentPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IMovementTweenerAgent*));
}
}   // namespace f4m_1424f7d30

// @f4 0x1424f7d90
// BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent,MovementTweenerAgentOutputData> >::QInstance   bstsingleton.h:412
namespace f4m_1424f7da0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_146594764;
extern uint32_t DAT_146594770;
extern StaticObject DAT_146594768;
extern char DAT_14302f858;
extern void QInstance_10_destroy_instance();

void atexit_f(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_QInstance()
{
    int state = BeginInit(&DAT_146594764);
    if ((DAT_146594770 & 1) == 0) {
        DAT_146594770 |= 1;
        DAT_146594768.vtable = &DAT_14302f858;
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_146594764 = 2;
    }
    return &DAT_146594768;
}










}   // namespace f4m_1424f7da0

// @f4 0x1424f7e40
// BSTArray<IMovementTweenerAgent *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424f7e50 {
struct ArrayItem8 {
    uint8_t data[8];
};

class ArrayItem8Array1424f7e50 {
public:
    void RemoveRangeUnordered(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

// src: reasoned name (BSTArray range erase that fills the hole with elements from the end)
void ArrayItem8Array1424f7e50::RemoveRangeUnordered(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t moved = tail < count ? tail : count;
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(ArrayItem8));
    base.size -= count;
}
}   // namespace f4m_1424f7e50

// @f4 0x1424f7ea0
// MovementAgentNullTracker<IMovementTweenerAgent,MovementTweenerAgentOutputData>::TrackAgentData   movementagentdatatracker.h:73
namespace f4m_1424f7eb0 {
struct IMovementTweenerAgent;
struct MovementTweenerAgentOutputData;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData(MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>*)
{
}
}   // namespace f4m_1424f7eb0

// @f4 0x142b3a050
// `dynamic initializer for 'IMovementTweenerAgent::StageString''   movementtweenerarbiter.cpp:63
namespace f4m_142b3a060 {
class BSFixedString;

extern BSFixedString IMovementTweenerAgent_StageString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StageString();
extern int atexit_f(void (*cleanup)());

void init_StageString()
{
    BSFixedString_ctor(&IMovementTweenerAgent_StageString, "Tweener Stage");
    atexit_f(destroy_StageString);
}
}   // namespace f4m_142b3a060

// @f4 0x142b3a080
// `dynamic initializer for 'IMovementQueryTweener::TypeString''   movementtweenerarbiter.cpp:62
namespace f4m_142b3a090 {
class BSFixedString;

extern BSFixedString IMovementQueryTweener_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryTweenerFixedString()
{
    BSFixedString_ctor(&IMovementQueryTweener_TypeString, "IMovementQueryTweener");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3a090

// @f4 0x142b3a0b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3a0c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3a0c0

// @f4 0x142b3a0d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3a0e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3a0e0

// @f4 0x142b3a210
// `anonymous namespace'::`dynamic initializer for 'bUseTweenedAnimationsSC''   movementtweenerarbiter.cpp:71
namespace f4m_142b3a220 {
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
extern Setting DAT_1438a4d88;   // INISetting "bUseTweenedAnimations:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseTweenedAnimationsSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTweenedAnimations:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTweenedAnimations:Pathfinding" (the key of the setting at DAT_1438a4d88)
void InitINISetting_bUseTweenedAnimations_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a4d88);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseTweenedAnimationsSC);
}
}   // namespace f4m_142b3a220

// @f4 0x142b3a270
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3a280 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3a280

// @f4 0x142b3a290
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3a2a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3a2a0

// @f4 0x142b3a2b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3a2c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3a2c0

// @f4 0x142c025a0
// `dynamic atexit destructor for 'IMovementTweenerAgent::StageString''
namespace f4m_142c025b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementTweenerAgent_StageString;
void BSFixedString_dtor(void *object);

void destroy_StageString() { BSFixedString_dtor(&IMovementTweenerAgent_StageString); }
}   // namespace f4m_142c025b0

// @f4 0x142c025b0
// `dynamic atexit destructor for 'IMovementQueryTweener::TypeString''
namespace f4m_142c025c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryTweener_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementQueryTweener_TypeString); }
}   // namespace f4m_142c025c0

// @f4 0x142c025c0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementTweenerArbiter''
namespace f4m_142c025d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ed88;
extern void* DAT_146594750;

void destroy_autoRegisterMovementTweenerArbiter()
{
    DAT_146594750 = &DAT_14302ed88;
}
}   // namespace f4m_142c025d0

// @f4 0x142c025d0
// `anonymous namespace'::`dynamic atexit destructor for 'bUseTweenedAnimationsSC''
namespace f4m_142c025e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a4d88;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseTweenedAnimations:Pathfinding" (the key of the setting at DAT_1438a4d88)
void DestroyINISetting_bUseTweenedAnimations_Pathfinding()
{
	DAT_1438a4d88 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a4d88));
	Setting_dtor(&DAT_1438a4d88);
}
}   // namespace f4m_142c025e0

// @f4 0x142c02610
// `BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent,MovementTweenerAgentOutputData> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142c02620 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302f840;
extern void* DAT_146594768;

void QInstance_10_destroy_instance_2()
{
    DAT_146594768 = &DAT_14302f840;
}
}   // namespace f4m_142c02620

// @f4 0x142c02620
// `MovementTweenerArbiter::QClassArbiterType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c02630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassArbiterType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c02630
