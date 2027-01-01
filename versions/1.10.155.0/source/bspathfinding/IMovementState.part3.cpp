#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>

// @f4 0x1424cb2b0
// IMovementState::GetDirectionAngles   imovementstate.cpp:90
namespace f4m_1424cb2c0 {
struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct PackedBasis {
  PackedRow x, y, z;
};
struct MatrixRow {
  float x, y, z, w;
};
struct __declspec(align(16)) NiMatrix3 {
  MatrixRow rows[3];
  bool NiMatrix3_ToEulerAnglesZXY(float &, float &, float &) const;
  void NiMatrix3_FromEulerAnglesZXY(float z, float x, float y);
  PackedBasis multiply(const NiMatrix3 &base) const {
    PackedBasis result;
    PackedRow baseX = _mm_load_ps(&base.rows[0].x);
    PackedRow baseY = _mm_load_ps(&base.rows[1].x);
    PackedRow baseZ = _mm_load_ps(&base.rows[2].x);
    PackedRow rowX = _mm_load_ps(&rows[0].x);
    PackedRow rowY = _mm_load_ps(&rows[1].x);
    PackedRow splatxx = rowX.splat<0>();
    PackedRow splatxy = rowX.splat<1>();
    PackedRow splatxz = rowX.splat<2>();
    PackedRow xx = baseX * splatxx;
    PackedRow xy = baseY * splatxy;
    PackedRow xz = baseZ * splatxz;
    result.x = _mm_add_ps(_mm_add_ps(xx.lanes, xy.lanes), xz.lanes);
    PackedRow yx = baseX * rowY.splat<0>();
    PackedRow yy = baseY * rowY.splat<1>();
    PackedRow yz = baseZ * rowY.splat<2>();
    result.y = _mm_add_ps(_mm_add_ps(yx.lanes, yy.lanes), yz.lanes);
    PackedRow rowZ = _mm_load_ps(&rows[2].x);
    PackedRow zx = baseX * rowZ.splat<0>();
    PackedRow zy = baseY * rowZ.splat<1>();
    PackedRow zz = baseZ * rowZ.splat<2>();
    result.z = _mm_add_ps(_mm_add_ps(zx.lanes, zy.lanes), zz.lanes);
    return result;
  }
  void set(const PackedBasis &basis) {
    rows[0].x = basis.x.lanes.m128_f32[0];
    rows[0].y = basis.x.lanes.m128_f32[1];
    rows[0].z = basis.x.lanes.m128_f32[2];
    rows[0].w = basis.x.lanes.m128_f32[3];
    rows[1].x = basis.y.lanes.m128_f32[0];
    rows[1].y = basis.y.lanes.m128_f32[1];
    rows[1].z = basis.y.lanes.m128_f32[2];
    rows[1].w = basis.y.lanes.m128_f32[3];
    rows[2].x = basis.z.lanes.m128_f32[0];
    rows[2].y = basis.z.lanes.m128_f32[1];
    rows[2].z = basis.z.lanes.m128_f32[2];
    rows[2].w = basis.z.lanes.m128_f32[3];
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct BSPathingLocation;
struct IMovementState {
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
  virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
  virtual float DoGetMovementSpeed() const = 0;
  virtual float DoGetAnimationSpeed() const = 0;
  virtual float DoGetCurrentSpeed() const = 0;
  virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
  virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
};
void IMovementState_GetDirectionAngles(const IMovementState *state, NiPoint3 &angles,
                   bool yawOnly) {
  angles = NiPoint3_ZERO;
  NiPoint3 orientation = NiPoint3_ZERO;
  state->DoGetEulerAngles(orientation);
  NiPoint3 movement = NiPoint3_ZERO;
  if (!yawOnly || state->DoGetMovementSpeed() >= 5.0f)
    state->DoGetMovementRotation(movement);
  if (yawOnly) {
    angles.z = orientation.z + movement.z;
  } else {
    NiMatrix3 basis, offset, combined;
    basis.NiMatrix3_FromEulerAnglesZXY(orientation.z, orientation.x, orientation.y);
    offset.NiMatrix3_FromEulerAnglesZXY(movement.z, movement.x, movement.y);
    combined.set(offset.multiply(basis));
    combined.NiMatrix3_ToEulerAnglesZXY(angles.z, angles.x, angles.y);
  }
}
}   // namespace f4m_1424cb2c0

// @f4 0x1424cb520
// IMovementState::GetMovementHeading   imovementstate.cpp:113
namespace f4m_1424cb530 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vec3_1424cb530 {
    float x;
    float y;
    float z;
};

struct Obj_1424cb530 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(Vec3_1424cb530*);
    virtual float v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(Vec3_1424cb530*);
};

float IMovementState_GetMovementHeading(Obj_1424cb530* pThis) {
    Vec3_1424cb530 a;
    a.x = NiPoint3_ZERO;
    a.y = DAT_145c08da4;
    a.z = DAT_145c08da8;
    if (pThis->v5() >= 5.0f) {
        pThis->v9(&a);
    }
    Vec3_1424cb530 b;
    pThis->v4(&b);
    return b.z + a.z;
}
}   // namespace f4m_1424cb530

// @f4 0x1424cb640
// IMovementState::GetCCRotation   imovementstate.cpp:53
namespace f4m_1424cb650 {
extern const __m128 DAT_142c49190;   // -0.0f in every lane
extern const __m128 DirectX_g_XMIdentityR2;   // (0.0f, 0.0f, 1.0f, 0.0f)
extern const __m128 DirectX_g_XMNegateX;   // (-1.0f, 1.0f, 1.0f, 1.0f)

namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// The movement state's vtable as this function dispatches it; slot 4 (+0x20) is DoGetEulerAngles.
// src: PDB 1.10.155
struct IMovementStateVtbl
{
    virtual ~IMovementStateVtbl();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void DoGetEulerAngles(NiPoint3& arEulerAngles) const;
};


// src: PC_PDB_2019 0x1424cb650
void IMovementState_GetCCRotation(const IMovementStateVtbl* thisPtr, NiMatrix3& arRetRotation)
{
    NiPoint3 euler;
    thisPtr->DoGetEulerAngles(euler);

    float fSinZ;
    float fCosZ;
    DirectX::XMScalarSinCos(&fSinZ, &fCosZ, -euler.z);

    __m128 kRow0 = _mm_unpacklo_ps(_mm_set_ss(fCosZ), _mm_set_ss(fSinZ));
    __m128 kRow1 = _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0xE1), DirectX_g_XMNegateX);
    __m128 kRow2 = DirectX_g_XMIdentityR2;

    _mm_store_ps(&arRetRotation.m_pEntry[0].x, kRow0);
    _mm_store_ps(&arRetRotation.m_pEntry[1].x, kRow1);
    _mm_store_ps(&arRetRotation.m_pEntry[2].x, kRow2);
}
}   // namespace f4m_1424cb650

// @f4 0x1424cba50
// IMovementState::CanStrafe   imovementstate.cpp:260
namespace f4m_1424cba60 {
// src: reasoned name (Havok behavior predicate wrapper); lets the object fill
// a value buffer, then validates that value against a reference.

extern "C" bool MovementUtils_CanStrafe(const void* value);

struct ValueOwner
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual bool Check(void* value) const;  // 0x50
};

bool IMovementState_CanStrafe(ValueOwner* self)
{
    unsigned long buffer[0x1c];
    __stosd(buffer, 0, 0x1c);
    if (self->Check(buffer) && MovementUtils_CanStrafe(buffer))
        return true;
    return false;
}
}   // namespace f4m_1424cba60

// @f4 0x1424cbc20
// IMovementState::DenormalizeSpeed   imovementstate.cpp:320
namespace f4m_1424cbc30 {
// IMovementState_DenormalizeSpeed: evaluates a value at a_time from the object's curve: fills a zeroed curve
// description (slot 10) and, when that succeeds, samples it with the object's mode flag
// (slot 31); returns 0 otherwise.

struct CurveInfo
{
    unsigned int data[0x1c];
};

float MovementUtils_DenormalizeSpeed(float a_time, CurveInfo* a_info, bool a_mode);

class CurveSource
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual bool GetCurveInfo(CurveInfo* a_info);
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual bool GetMode();

    float IMovementState_DenormalizeSpeed(float a_time);
};

float CurveSource::IMovementState_DenormalizeSpeed(float a_time)
{
    CurveInfo info;
    __stosd(reinterpret_cast<unsigned long*>(info.data), 0, 0x1c);
    float value;
    if (GetCurveInfo(&info)) {
        value = MovementUtils_DenormalizeSpeed(a_time, &info, GetMode());
    } else {
        value = 0.0f;
    }
    return value;
}
}   // namespace f4m_1424cbc30

// @f4 0x1424cc030
// NullMovementState::DoGetDefaultMovementParameters   imovementstate.cpp:533
namespace f4m_1424cc040 {
extern int DAT_146593f10;
extern int DAT_146593f18;
extern int DAT_146593f1c;
extern int DAT_146593f20;
extern int DAT_146593f24;
extern int DAT_146593f28;
extern int DAT_146593f2c;
extern int DAT_146593f30;
extern int DAT_146593f38;
extern unsigned char DAT_142c4ad08[];
extern void* defaultMovementParametersS_f;
void* atexit_f(void (*)());
void DoGetDefaultMovementParameters_2_destroy_defaultMovementParametersS();

void* NullMovementState_DoGetDefaultMovementParameters()
{
    if ((DAT_146593f38 & 1) == 0)
    {
        DAT_146593f10 = 0;
        DAT_146593f38 = DAT_146593f38 | 1;
        DAT_146593f18 = 0x3f800000;
        DAT_146593f1c = 0x3f800000;
        DAT_146593f20 = 0x3f800000;
        DAT_146593f24 = 0x3f800000;
        defaultMovementParametersS_f = DAT_142c4ad08;
        DAT_146593f28 = 0x3f800000;
        DAT_146593f2c = 0x3f800000;
        DAT_146593f30 = 0x3f800000;
        atexit_f(DoGetDefaultMovementParameters_2_destroy_defaultMovementParametersS);
    }
    return &defaultMovementParametersS_f;
}
}   // namespace f4m_1424cc040

// @f4 0x1424cc320
// MovementStateTransformOverride::DoGetPathingRadius   imovementstate.cpp:703
namespace f4m_1424cc330 {
struct Result_1424cc330 {
	virtual void R0();
	virtual void R1();
	virtual void R2();
	virtual void R3();
	virtual void R4();
	virtual void R5();
	virtual void R6();
	virtual void R7();
	virtual void R8();
	virtual void R9();
	virtual void R10();
	virtual void R11();
	virtual void R12();
	virtual void R13();
	virtual void R14();
	virtual void R15();
	virtual void R16();
	virtual void* Forward();
};

struct Target_1424cc330 {
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void* V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual Result_1424cc330* V33();

	void* MovementStateTransformOverride_DoGetPathingRadius();
};

void* Target_1424cc330::MovementStateTransformOverride_DoGetPathingRadius()
{
	Result_1424cc330* r = V33();
	return r->Forward();
}
}   // namespace f4m_1424cc330

// @f4 0x1424cc440
// MovementStateTransformOverride::DoGetPathingLocation   imovementstate.cpp:743
namespace f4m_1424cc450 {
struct Position {
    float x;
    float y;
    float z;
};

struct Location;
struct SpatialObject;

struct LocationProvider {
    virtual void Destroy();
    virtual void Reset();
    virtual void Describe(Location* location);
};

struct SpatialDispatch {
    void* objectMethods[3];
    void (*readPosition)(SpatialObject*, Position*);
    void* geometryMethods[29];
    LocationProvider* (*getLocationProvider)(SpatialObject*);
};

struct SpatialObject {
    const SpatialDispatch* dispatch;
};

void BSPathingLocation_SetLocation(Location*, const Position*);

void MovementStateTransformOverride_DoGetPathingLocation(SpatialObject* object, Location* location)
{
    LocationProvider* provider = object->dispatch->getLocationProvider(object);
    provider->Describe(location);
    Position position;
    object->dispatch->readPosition(object, &position);
    BSPathingLocation_SetLocation(location, &position);
}
}   // namespace f4m_1424cc450

// @f4 0x1424cc5a0
// MovementStateTransformOverride::DoShouldDecelerateToStop   imovementstate.cpp:793
namespace f4m_1424cc5b0 {
struct MovementStateTarget_1424cc5b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Forward(float value, void* argument);
};

struct MovementState_1424cc5b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc5b0* GetTarget();
};

// src: RTTI (slot 28 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call with its float and pointer arguments to virtual function 28 of
// the object the state's virtual function 33 returns.
void MovementStateTransformOverride_DoShouldDecelerateToStop(MovementState_1424cc5b0* state, float value, void* argument)
{
    state->GetTarget()->Forward(value, argument);
}
}   // namespace f4m_1424cc5b0

// @f4 0x142c021b0
// `NullMovementState::DoGetDefaultMovementParameters'::`2'::`dynamic atexit destructor for 'defaultMovementParametersS''
namespace f4m_142c021c0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142c4a978[];
extern unsigned char DAT_146593f10[];
extern void* defaultMovementParametersS_f;
void BSIntrusiveRefCounted_dtor(void*);

void DoGetDefaultMovementParameters_2_destroy_defaultMovementParametersS()
{
    defaultMovementParametersS_f = DAT_142c4a978;
    BSIntrusiveRefCounted_dtor(DAT_146593f10);
}
}   // namespace f4m_142c021c0
