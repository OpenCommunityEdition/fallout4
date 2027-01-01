#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>

// @f4 0x1424cb1f0
// IMovementState::GetDirectionVector   imovementstate.cpp:78
namespace f4m_1424cb200 {
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" void MovementUtils_ComputeDirectionVector(void* a, void* b, void* c, uint8_t d);

struct Cls_1424cb200 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20(void* out);
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48(void* out);
};

extern "C" void IMovementState_GetDirectionVector(Cls_1424cb200* self, void* arg, uint8_t flag)
{
    float a = NiPoint3_ZERO;
    float b = DAT_145c08da4;
    float c = DAT_145c08da8;
    float out1[3];
    out1[0] = a;
    out1[1] = b;
    out1[2] = c;
    self->vf20(out1);

    float a2 = NiPoint3_ZERO;
    float b2 = DAT_145c08da4;
    float c2 = DAT_145c08da8;
    float out2[3];
    out2[0] = a2;
    out2[1] = b2;
    out2[2] = c2;
    self->vf48(out2);

    MovementUtils_ComputeDirectionVector(out1, out2, arg, flag);
}
}   // namespace f4m_1424cb200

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

// @f4 0x1424cb5a0
// IMovementState::GetRotation   imovementstate.cpp:30
namespace f4m_1424cb5b0 {
struct Point_1424cb5b0 {
    float x;
    float y;
    float z;
};

struct Self_1424cb5b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void GetPoint(Point_1424cb5b0* point);
};

void MovementUtils_ComputeRotationFromEulerAngles(float z, float x, float y, void* target);

// Reads the object's point (its fifth virtual function) and hands z, x and y with the target to MovementUtils_ComputeRotationFromEulerAngles.
void IMovementState_GetRotation(Self_1424cb5b0* object, void* target)
{
    Point_1424cb5b0 point;
    object->GetPoint(&point);
    MovementUtils_ComputeRotationFromEulerAngles(point.z, point.x, point.y, target);
}
}   // namespace f4m_1424cb5b0

// @f4 0x1424cb5e0
// IMovementState::GetTransform   imovementstate.cpp:40
namespace f4m_1424cb5f0 {
// Interface whose first three virtual slots are not used by this function.
class VectorSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void FillPosition(float* vector);
    virtual void FillDirection(float* vector);
};

struct VectorTarget {
    unsigned char prefix[0x30];
    float position[3];
    float field_3c;
};

void MovementUtils_ComputeRotationFromEulerAngles(float first, float second, float third, VectorTarget* target);

// Reads the position into the target, takes the direction from the source, passes both on, and sets the target's scale to one.
void IMovementState_GetTransform(VectorSource* source, VectorTarget* target)
{
    float direction[3];
    source->FillPosition(target->position);
    source->FillDirection(direction);
    MovementUtils_ComputeRotationFromEulerAngles(direction[2], direction[0], direction[1], target);
    target->field_3c = 1.0f;
}
}   // namespace f4m_1424cb5f0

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

// @f4 0x1424cb6c0
// IMovementState::GetCCTransform   imovementstate.cpp:64
namespace f4m_1424cb6d0 {
struct Self_1424cb6d0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Fill(void* target);
};

void IMovementState_GetCCRotation(Self_1424cb6d0* object, void* record);

// Lets the object fill the record's part at +0x30, completes the record with IMovementState_GetCCRotation and sets its float at
// +0x3C to 1.
void IMovementState_GetCCTransform(Self_1424cb6d0* object, char* record)
{
    object->Fill(record + 0x30);
    IMovementState_GetCCRotation(object, record);
    *reinterpret_cast<float*>(record + 0x3C) = 1.0f;
}
}   // namespace f4m_1424cb6d0

// @f4 0x1424cb700
// IMovementState::GetMinSpeed   imovementstate.cpp:125
namespace f4m_1424cb710 {
struct MovementSpeedData {
    float speeds[28];

    MovementSpeedData() {
        for (int i = 0; i < 28; ++i) {
            speeds[i] = 0.0f;
        }
    }
};

struct IMovementState {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual bool DoGetMovementSpeeds(MovementSpeedData& outData) const;

    float GetMinSpeed() const;
};

// src: PC_PDB_2019 0x1424cb710
float IMovementState::GetMinSpeed() const
{
    MovementSpeedData data;
    if (DoGetMovementSpeeds(data)) {
        return data.speeds[9];
    }
    return 0.0f;
}
}   // namespace f4m_1424cb710

// @f4 0x1424cb750
// IMovementState::GetMaxSpeed   imovementstate.cpp:139
namespace f4m_1424cb760 {
struct MovementSpeeds
{
    float values[28];
    MovementSpeeds() { for (int i = 0; i < 28; i++) values[i] = 0.0f; }
};

class IMovementInterface
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual bool GetMaxSpeeds(MovementSpeeds& speeds) const;   // 0x50
};

struct IMovementState : IMovementInterface
{
    float GetMaxSpeed() const;
};

// src: PC_PDB_2019 0x1424cb760
float IMovementState::GetMaxSpeed() const
{
    MovementSpeeds maxSpeeds;
    if (GetMaxSpeeds(maxSpeeds))
        return maxSpeeds.values[10];
    return 0.0f;
}
}   // namespace f4m_1424cb760

// @f4 0x1424cb7a0
// IMovementState::GetMaxRotationSpeed   imovementstate.cpp:152
namespace f4m_1424cb7b0 {
struct Color
{
    float red;
    float green;
    float blue;
};

struct ColorChannel
{
    float samples[4];
};

struct ColorRamp
{
    static const size_t channelsOffset = 0x40;

    const ColorChannel* Channels() const
    {
        return reinterpret_cast<const ColorChannel*>(reinterpret_cast<const char*>(this) + channelsOffset);
    }

    void Sample(uint32_t index, Color& color) const
    {
        const ColorChannel* channels = Channels();
        memcpy(&color.red, &channels[0].samples[index], sizeof(float));
        memcpy(&color.green, &channels[1].samples[index], sizeof(float));
        memcpy(&color.blue, &channels[2].samples[index], sizeof(float));
    }
};

struct ColorSource
{
    typedef bool (*EndpointQuery)(const ColorSource*);
    typedef float (*ValueQuery)(const ColorSource*);
    static const size_t endpointSlot = 31;
    static const size_t valueSlot = 5;

    const void* const* dispatch;

    float Value() const
    {
        return reinterpret_cast<ValueQuery>(dispatch[valueSlot])(this);
    }

    void IMovementState_GetMaxRotationSpeed(const ColorRamp& ramp, Color& output) const;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void MovementUtils_GetMaxRotationSpeedFromSpeed(float value, const ColorRamp& ramp, Color& output);

void ColorSource::IMovementState_GetMaxRotationSpeed(const ColorRamp& ramp, Color& output) const
{
    const void* const* operations = dispatch;
    output.red = NiPoint3_ZERO;
    output.green = DAT_145c08da4;
    output.blue = DAT_145c08da8;
    if (reinterpret_cast<EndpointQuery>(operations[endpointSlot])(this))
        ramp.Sample(3, output);
    else if (Value() >= 5.0f)
        return MovementUtils_GetMaxRotationSpeedFromSpeed(Value(), ramp, output);
    else
        ramp.Sample(0, output);
}
}   // namespace f4m_1424cb7b0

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

// @f4 0x1424cbab0
// IMovementState::RequestedMoving   imovementstate.cpp:267
namespace f4m_1424cbac0 {
extern const float DAT_142c4b1b8;  // a float threshold

struct Self_1424cbac0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual float GetValue();
};

// Answers whether the value the object reports (its virtual function at +0x28) reaches the threshold DAT_142c4b1b8.
bool IMovementState_RequestedMoving(Self_1424cbac0* object)
{
    return object->GetValue() >= DAT_142c4b1b8;
}
}   // namespace f4m_1424cbac0

// @f4 0x1424cbad0
// IMovementState::CurrentlyMoving   imovementstate.cpp:273
namespace f4m_1424cbae0 {
extern const float DAT_142c4b1b8;  // a float threshold

struct Self_1424cbae0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual float GetValue();
};

// Answers whether the value the object reports (its virtual function at +0x38) reaches the threshold DAT_142c4b1b8.
bool IMovementState_CurrentlyMoving(Self_1424cbae0* object)
{
    return object->GetValue() >= DAT_142c4b1b8;
}
}   // namespace f4m_1424cbae0

// @f4 0x1424cbaf0
// IMovementState::CanMoveBackwards   imovementstate.cpp:280
namespace f4m_1424cbb00 {
namespace Movement {
    // LoadMaxSpeeds reads seven groups of four floats. ModifyRunTranslationSpeeds
    // uses columns 1 and 2 for walk and run in the four translation directions.
    struct MaxSpeeds {
        enum { backwards = 3, walk = 1, run = 2 };
        MaxSpeeds() {
            for (unsigned direction = 0; direction < 7; ++direction)
                for (unsigned gait = 0; gait < 4; ++gait)
                    speed[direction][gait] = 0.0f;
        }
        float speed[7][4];
    };
}

class NiPoint3;
class BSPathingLocation;

struct IMovementInterface {
    virtual ~IMovementInterface();
};

// The Actor and MovementStateTweener interface tables establish the order.
// The two scalar query names below give their slot rather than guessing units.
struct IMovementState : IMovementInterface {
    virtual uint32_t QueryFormID() const = 0;
    virtual void QueryPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float QueryScalar06() const = 0;
    virtual float QueryScalar07() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds&) const = 0;

    bool CanMoveBackwards() const;
};

// src: PC_PDB_2019 0x1424cbb00
bool IMovementState::CanMoveBackwards() const
{
    Movement::MaxSpeeds speeds;
    return DoGetCurrentMaxSpeeds(speeds) &&
        (speeds.speed[Movement::MaxSpeeds::backwards][Movement::MaxSpeeds::walk] >= 5.0f ||
         speeds.speed[Movement::MaxSpeeds::backwards][Movement::MaxSpeeds::run] >= 5.0f);
}
}   // namespace f4m_1424cbb00

// @f4 0x1424cbb60
// IMovementState::IsCharacterStateGroundBased   imovementstate.cpp:295
namespace f4m_1424cbb70 {
struct Self_1424cbb70 {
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
    virtual uint32_t GetState();
};

// Answers whether the state the object reports (its virtual function at +0xA8) is at most 2.
bool IMovementState_IsCharacterStateGroundBased(Self_1424cbb70* object)
{
    return object->GetState() <= 2;
}
}   // namespace f4m_1424cbb70

// @f4 0x1424cbb80
// IMovementState::CanMoveVertical   imovementstate.cpp:288
namespace f4m_1424cbb90 {
struct Self_1424cbb90 {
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
    virtual int32_t GetState();
};

// Answers whether the state the object reports (its virtual function at +0xA8) is between 3 and 6.
bool IMovementState_CanMoveVertical(Self_1424cbb90* object)
{
    int32_t state = object->GetState();
    return state >= 3 && state <= 6;
}
}   // namespace f4m_1424cbb90

// @f4 0x1424cbbb0
// IMovementState::NormalizeSpeed   imovementstate.cpp:305
namespace f4m_1424cbbc0 {
struct ProbeResult_1424cbbc0 {
    uint32_t unk00[0x1c];
};

struct ProbeSource_1424cbbc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool unk50(ProbeResult_1424cbbc0* result);
};

float MovementUtils_NormalizeSpeed(float value, ProbeResult_1424cbbc0* result);

float IMovementState_NormalizeSpeed(ProbeSource_1424cbbc0* source, float value)
{
    ProbeResult_1424cbbc0 result;
    for (uint32_t i = 0; i < 0x1c; ++i)
        result.unk00[i] = 0;

    if (source->unk50(&result))
        return MovementUtils_NormalizeSpeed(value, &result);
    return 0.0f;
}
}   // namespace f4m_1424cbbc0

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

// @f4 0x1424cbca0
// IMovementState::DenormalizeMaxRotationSpeed   imovementstate.cpp:331
namespace f4m_1424cbcb0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Obj {
    void** vtable;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Scratch {
    uint32_t data[28];
};

void MovementUtils_GetMaxRotationSpeedFromNormalizedSpeed(float value, Scratch* scratch, Vec3* out);

void IMovementState_DenormalizeMaxRotationSpeed(Obj* self, float value, Vec3* out)
{
    Scratch scratch;
    for (int i = 0; i < 28; i++) {
        scratch.data[i] = 0;
    }
    out->x = NiPoint3_ZERO;
    out->y = DAT_145c08da4;
    out->z = DAT_145c08da8;
    bool ok = ((bool (*)(Obj*, Scratch*))self->vtable[10])(self, &scratch);
    if (ok) {
        MovementUtils_GetMaxRotationSpeedFromNormalizedSpeed(value, &scratch, out);
    }
}
}   // namespace f4m_1424cbcb0

// @f4 0x1424cbd40
// IMovementState::DenormalizeAcceleration   imovementstate.cpp:343
namespace f4m_1424cbd50 {
struct ProbeResult_1424cbd50 {
    uint32_t unk00[0x1c];
};

struct ProbeSource_1424cbd50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool unk50(ProbeResult_1424cbd50* result);
};

float MovementUtils_DenormalizeAcceleration(float value, ProbeResult_1424cbd50* result);

float IMovementState_DenormalizeAcceleration(ProbeSource_1424cbd50* source, float value)
{
    ProbeResult_1424cbd50 result;
    for (uint32_t i = 0; i < 0x1c; ++i)
        result.unk00[i] = 0;

    if (source->unk50(&result))
        return MovementUtils_DenormalizeAcceleration(value, &result);
    return 0.0f;
}
}   // namespace f4m_1424cbd50

// @f4 0x1424cbdb0
// IMovementState::NormalizeAngleAcceleration   imovementstate.cpp:358
namespace f4m_1424cbdc0 {
struct Data_1424cbdc0
{
    uint32_t words[28];
};

struct Target_1424cbdc0;

float MovementUtils_NormalizeAngleAcceleration(float first, float value, Data_1424cbdc0* data);

class Owner_1424cbdc0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual float GetTarget();      // slot 5 (+0x28)
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual bool Fill(Data_1424cbdc0* data);    // slot 10 (+0x50)

    float IMovementState_NormalizeAngleAcceleration(float value);
};

float Owner_1424cbdc0::IMovementState_NormalizeAngleAcceleration(float value)
{
    Data_1424cbdc0 data;
    for (int i = 0; i < 28; ++i) data.words[i] = 0;
    if (Fill(&data))
        return MovementUtils_NormalizeAngleAcceleration(GetTarget(), value, &data);
    return 0.0f;
}
}   // namespace f4m_1424cbdc0

// @f4 0x1424cbe30
// IMovementState::DenormalizeAngleAcceleration   imovementstate.cpp:373
namespace f4m_1424cbe40 {
namespace Movement
{
struct MaxSpeeds
{
    float values[28];
    MaxSpeeds() { for (int i = 0; i < 28; i++) values[i] = 0.0f; }
};
}

namespace MovementUtils
{
float DenormalizeAngleAcceleration(float afValue, float afAcceleration, const Movement::MaxSpeeds& maxSpeeds);
}

class IMovementInterface
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual float GetAngleValue() const;   // 0x28
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& speeds) const;   // 0x50
};

struct IMovementState : IMovementInterface
{
    float DenormalizeAngleAcceleration(float afAcceleration) const;
};

// src: PC_PDB_2019 0x1424cbe40
float IMovementState::DenormalizeAngleAcceleration(float afAcceleration) const
{
    Movement::MaxSpeeds maxSpeeds;
    if (GetMaxSpeeds(maxSpeeds))
        return MovementUtils::DenormalizeAngleAcceleration(GetAngleValue(), afAcceleration, maxSpeeds);
    return 0.0f;
}
}   // namespace f4m_1424cbe40

// @f4 0x1424cbeb0
// NullMovementState::DoGetNumericID   imovementstate.cpp:389
namespace f4m_1424cbec0 {
class NullMovementState;

int NullMovementState_DoGetNumericID(const NullMovementState*)
{
    return 0;
}
}   // namespace f4m_1424cbec0

// @f4 0x1424cbec0
// NullMovementState::DoGetPathingLocation   imovementstate.cpp:397
namespace f4m_1424cbed0 {
struct NullMovementState;

// src: RTTI (slot 2 of NullMovementState's vtable); the function's name is not known. It does nothing (an empty virtual function).
void NullMovementState_DoGetPathingLocation(NullMovementState* object)
{
}
}   // namespace f4m_1424cbed0

// @f4 0x1424cbed0
// NullMovementState::DoGetLocation   imovementstate.cpp:404
namespace f4m_1424cbee0 {
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

void NullMovementState_DoGetLocation(void* unused_rcx, float* out_ptr)
{
    float val0 = NiPoint3_ZERO;
    out_ptr[0] = val0;
    float val1 = DAT_145c08da4;
    out_ptr[1] = val1;
    float val2 = DAT_145c08da8;
    out_ptr[2] = val2;
}
}   // namespace f4m_1424cbee0

// @f4 0x1424cbf00
// NullMovementState::DoGetEulerAngles   imovementstate.cpp:412
namespace f4m_1424cbf10 {
// src: RTTI
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO; // the stored point

struct Object_1424cbf10
{
    void NullMovementState_DoGetEulerAngles(NiPoint3& point) const;
};

// Copies the stored point out.
void Object_1424cbf10::NullMovementState_DoGetEulerAngles(NiPoint3& point) const
{
    point = NiPoint3_ZERO;
}
}   // namespace f4m_1424cbf10

// @f4 0x1424cbf30
// NullMovementState::DoGetMovementSpeed   imovementstate.cpp:420
namespace f4m_1424cbf40 {
float NullMovementState_DoGetMovementSpeed()
{
    return 0.0f;
}
}   // namespace f4m_1424cbf40

// @f4 0x1424cbf40
// NullMovementState::DoGetAnimationSpeed   imovementstate.cpp:428
namespace f4m_1424cbf50 {
// Always returns zero.
float NullMovementState_DoGetAnimationSpeed()
{
    return 0.0f;
}
}   // namespace f4m_1424cbf50

// @f4 0x1424cbf50
// NullMovementState::DoGetCurrentSpeed   imovementstate.cpp:436
namespace f4m_1424cbf60 {
float NullMovementState_DoGetCurrentSpeed()
{
    return 0.0f;
}
}   // namespace f4m_1424cbf60

// @f4 0x1424cbf60
// NullMovementState::DoGetRotationSpeed   imovementstate.cpp:444
namespace f4m_1424cbf70 {
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

void NullMovementState_DoGetRotationSpeed(void* unused_rcx, float* out_ptr)
{
    float val0 = NiPoint3_ZERO;
    out_ptr[0] = val0;
    float val1 = DAT_145c08da4;
    out_ptr[1] = val1;
    float val2 = DAT_145c08da8;
    out_ptr[2] = val2;
}
}   // namespace f4m_1424cbf70

// @f4 0x1424cbf90
// NullMovementState::DoGetMovementRotation   imovementstate.cpp:452
namespace f4m_1424cbfa0 {
struct NullMovementState;

// src: RTTI (slot 9 of NullMovementState's vtable); the function's name is not known. It does nothing (an empty virtual function).
void NullMovementState_DoGetMovementRotation(NullMovementState* object)
{
}
}   // namespace f4m_1424cbfa0

// @f4 0x1424cbfa0
// NullMovementState::DoGetCurrentMaxSpeeds   imovementstate.cpp:460
namespace f4m_1424cbfb0 {
class NullMovementState;

bool NullMovementState_DoGetCurrentMaxSpeeds(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cbfb0

// @f4 0x1424cbfb0
// NullMovementState::DoGetMovementRadius   imovementstate.cpp:468
namespace f4m_1424cbfc0 {
float NullMovementState_DoGetMovementRadius()
{
    return 0.0f;
}
}   // namespace f4m_1424cbfc0

// @f4 0x1424cbfc0
// NullMovementState::DoGetMovementWidth   imovementstate.cpp:476
namespace f4m_1424cbfd0 {
float NullMovementState_DoGetMovementWidth()
{
    return 0.0f;
}
}   // namespace f4m_1424cbfd0

// @f4 0x1424cbfd0
// NullMovementState::DoGetMovementLength   imovementstate.cpp:484
namespace f4m_1424cbfe0 {
// Always returns zero.
float NullMovementState_DoGetMovementLength()
{
    return 0.0f;
}
}   // namespace f4m_1424cbfe0

// @f4 0x1424cbfe0
// NullMovementState::DoGetMovementHeight   imovementstate.cpp:492
namespace f4m_1424cbff0 {
float NullMovementState_DoGetMovementHeight()
{
    return 0.0f;
}
}   // namespace f4m_1424cbff0

// @f4 0x1424cbff0
// NullMovementState::DoGetMovementPitch   imovementstate.cpp:500
namespace f4m_1424cc000 {
float NullMovementState_DoGetMovementPitch()
{
    return 0.0f;
}
}   // namespace f4m_1424cc000

// @f4 0x1424cc000
// NullMovementState::DoGetLookingHeight   imovementstate.cpp:508
namespace f4m_1424cc010 {
float NullMovementState_DoGetLookingHeight()
{
    return 0.0f;
}
}   // namespace f4m_1424cc010

// @f4 0x1424cc010
// NullMovementState::DoGetPathingRadius   imovementstate.cpp:516
namespace f4m_1424cc020 {
// Always returns zero.
float NullMovementState_DoGetPathingRadius()
{
    return 0.0f;
}
}   // namespace f4m_1424cc020

// @f4 0x1424cc020
// NullMovementState::DoMakeDefaultMovementParameters   imovementstate.cpp:525
namespace f4m_1424cc030 {
class NullMovementState;

bool NullMovementState_DoMakeDefaultMovementParameters(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc030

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

// @f4 0x1424cc0d0
// NullMovementState::DoGetFlightAngleGain   imovementstate.cpp:542
namespace f4m_1424cc0e0 {
float NullMovementState_DoGetFlightAngleGain()
{
    return 0.0f;
}
}   // namespace f4m_1424cc0e0

// @f4 0x1424cc0e0
// NullMovementState::DoGetCharacterState   imovementstate.cpp:549
namespace f4m_1424cc0f0 {
class NullMovementState;

int NullMovementState_DoGetCharacterState(const NullMovementState*)
{
    return 0;
}
}   // namespace f4m_1424cc0f0

// @f4 0x1424cc0f0
// NullMovementState::DoGetUseVelocityObstacles   imovementstate.cpp:556
namespace f4m_1424cc100 {
class NullMovementState;

bool NullMovementState_DoGetUseVelocityObstacles(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc100

// @f4 0x1424cc100
// NullMovementState::DoGetCollisionFilter   imovementstate.cpp:563
namespace f4m_1424cc110 {
class NullMovementState;

int NullMovementState_DoGetCollisionFilter(const NullMovementState*)
{
    return 0;
}
}   // namespace f4m_1424cc110

// @f4 0x1424cc110
// NullMovementState::DoCanRotate   imovementstate.cpp:571
namespace f4m_1424cc120 {
class NullMovementState;

bool NullMovementState_DoCanRotate(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc120

// @f4 0x1424cc120
// NullMovementState::DoUpdatePathingRequest   imovementstate.cpp:580
namespace f4m_1424cc130 {
class NullMovementState;

bool NullMovementState_DoUpdatePathingRequest(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc130

// @f4 0x1424cc130
// NullMovementState::DoGetFaceTargetSource   imovementstate.cpp:589
namespace f4m_1424cc140 {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetFaceTargetSource(NiPoint3& location, NiPoint3& orientation) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetFaceTargetSource(NiPoint3& location, NiPoint3& orientation) const
{
}
}   // namespace f4m_1424cc140

// @f4 0x1424cc140
// NullMovementState::DoGetFaceTargetAllowRoll   imovementstate.cpp:596
namespace f4m_1424cc150 {
class NullMovementState;

bool NullMovementState_DoGetFaceTargetAllowRoll(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc150

// @f4 0x1424cc150
// NullMovementState::DoShouldDecelerateToStop   imovementstate.cpp:605
namespace f4m_1424cc160 {
class NullMovementState;

bool NullMovementState_DoShouldDecelerateToStop(const NullMovementState*)
{
    return true;
}
}   // namespace f4m_1424cc160

// @f4 0x1424cc160
// NullMovementState::DoGetMaxAngles   imovementstate.cpp:613
namespace f4m_1424cc170 {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetMaxAngles(NiPoint3& maxAngles) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetMaxAngles(NiPoint3& maxAngles) const
{
}
}   // namespace f4m_1424cc170

// @f4 0x1424cc170
// NullMovementState::DoGetLookingLocation   imovementstate.cpp:620
namespace f4m_1424cc180 {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetLookingLocation(NiPoint3& location) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetLookingLocation(NiPoint3& location) const
{
}
}   // namespace f4m_1424cc180

// @f4 0x1424cc180
// NullMovementState::DoGetSprinting   imovementstate.cpp:627
namespace f4m_1424cc190 {
class NullMovementState;

bool NullMovementState_DoGetSprinting(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc190

// @f4 0x1424cc190
// NullMovementState::DoIsHovering   imovementstate.cpp:635
namespace f4m_1424cc1a0 {
class NullMovementState;

bool NullMovementState_DoIsHovering(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc1a0

// @f4 0x1424cc1a0
// MovementStateTransformOverride::DoGetNumericID   imovementstate.cpp:646
namespace f4m_1424cc1b0 {
struct MovementStateTarget_1424cc1b0;

struct MovementStateTarget_1424cc1b0 {
    virtual void Unused0();
    virtual void Forward();
};

struct MovementState_1424cc1b0 {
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
    virtual MovementStateTarget_1424cc1b0* GetTarget();
};

// src: RTTI (slot 1 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 1 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetNumericID(MovementState_1424cc1b0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc1b0

// @f4 0x1424cc1d0
// MovementStateTransformOverride::DoGetCurrentMaxSpeeds   imovementstate.cpp:654
namespace f4m_1424cc1e0 {
struct MovementStateTarget_1424cc1e0 {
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
    virtual void Forward(void* argument);
};

struct MovementState_1424cc1e0 {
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
    virtual MovementStateTarget_1424cc1e0* GetTarget();
};

// src: RTTI (slot 10 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 10 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetCurrentMaxSpeeds(MovementState_1424cc1e0* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc1e0

// @f4 0x1424cc200
// MovementStateTransformOverride::DoGetMovementRadius   imovementstate.cpp:661
namespace f4m_1424cc210 {
struct MovementStateTarget_1424cc210;

struct MovementStateTarget_1424cc210 {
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
    virtual void Forward();
};

struct MovementState_1424cc210 {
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
    virtual MovementStateTarget_1424cc210* GetTarget();
};

// src: RTTI (slot 11 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 11 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementRadius(MovementState_1424cc210* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc210

// @f4 0x1424cc230
// MovementStateTransformOverride::DoGetMovementWidth   imovementstate.cpp:668
namespace f4m_1424cc240 {
struct MovementStateTarget_1424cc240;

struct MovementStateTarget_1424cc240 {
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
    virtual void Forward();
};

struct MovementState_1424cc240 {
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
    virtual MovementStateTarget_1424cc240* GetTarget();
};

// src: RTTI (slot 12 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 12 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementWidth(MovementState_1424cc240* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc240

// @f4 0x1424cc260
// MovementStateTransformOverride::DoGetMovementLength   imovementstate.cpp:675
namespace f4m_1424cc270 {
struct MovementStateTarget_1424cc270;

struct MovementStateTarget_1424cc270 {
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
    virtual void Forward();
};

struct MovementState_1424cc270 {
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
    virtual MovementStateTarget_1424cc270* GetTarget();
};

// src: RTTI (slot 13 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 13 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementLength(MovementState_1424cc270* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc270

// @f4 0x1424cc290
// MovementStateTransformOverride::DoGetMovementHeight   imovementstate.cpp:682
namespace f4m_1424cc2a0 {
struct MovementStateTarget_1424cc2a0;

struct MovementStateTarget_1424cc2a0 {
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
    virtual void Forward();
};

struct MovementState_1424cc2a0 {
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
    virtual MovementStateTarget_1424cc2a0* GetTarget();
};

// src: RTTI (slot 14 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 14 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementHeight(MovementState_1424cc2a0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc2a0

// @f4 0x1424cc2c0
// MovementStateTransformOverride::DoGetMovementPitch   imovementstate.cpp:689
namespace f4m_1424cc2d0 {
struct MovementStateTarget_1424cc2d0;

struct MovementStateTarget_1424cc2d0 {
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
    virtual void Forward();
};

struct MovementState_1424cc2d0 {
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
    virtual MovementStateTarget_1424cc2d0* GetTarget();
};

// src: RTTI (slot 15 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 15 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementPitch(MovementState_1424cc2d0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc2d0

// @f4 0x1424cc2f0
// MovementStateTransformOverride::DoGetLookingHeight   imovementstate.cpp:696
namespace f4m_1424cc300 {
struct MovementStateTarget_1424cc300 {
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
    virtual void Forward();
};

struct MovementState_1424cc300 {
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
    virtual MovementStateTarget_1424cc300* GetTarget();
};

// src: RTTI (slot 16 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 16 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetLookingHeight(MovementState_1424cc300* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc300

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

// @f4 0x1424cc350
// MovementStateTransformOverride::DoMakeDefaultMovementParameters   imovementstate.cpp:711
namespace f4m_1424cc360 {
struct MovementStateTarget_1424cc360 {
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
    virtual void Forward(void* argument);
};

struct MovementState_1424cc360 {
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
    virtual MovementStateTarget_1424cc360* GetTarget();
};

// src: RTTI (slot 18 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 18 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoMakeDefaultMovementParameters(MovementState_1424cc360* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc360

// @f4 0x1424cc380
// MovementStateTransformOverride::DoGetDefaultMovementParameters   imovementstate.cpp:718
namespace f4m_1424cc390 {
struct MovementStateTarget_1424cc390 {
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
    virtual void Forward();
};

struct MovementState_1424cc390 {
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
    virtual MovementStateTarget_1424cc390* GetTarget();
};

// src: RTTI (slot 19 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 19 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetDefaultMovementParameters(MovementState_1424cc390* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc390

// @f4 0x1424cc3b0
// MovementStateTransformOverride::DoGetFlightAngleGain   imovementstate.cpp:725
namespace f4m_1424cc3c0 {
struct MovementStateTarget_1424cc3c0 {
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
    virtual void Forward();
};

struct MovementState_1424cc3c0 {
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
    virtual MovementStateTarget_1424cc3c0* GetTarget();
};

// src: RTTI (slot 20 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 20 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetFlightAngleGain(MovementState_1424cc3c0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc3c0

// @f4 0x1424cc3e0
// MovementStateTransformOverride::DoGetCharacterState   imovementstate.cpp:731
namespace f4m_1424cc3f0 {
struct MovementStateTarget_1424cc3f0 {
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
    virtual void Forward();
};

struct MovementState_1424cc3f0 {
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
    virtual MovementStateTarget_1424cc3f0* GetTarget();
};

// src: RTTI (slot 21 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 21 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetCharacterState(MovementState_1424cc3f0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc3f0

// @f4 0x1424cc410
// MovementStateTransformOverride::DoGetUseVelocityObstacles   imovementstate.cpp:737
namespace f4m_1424cc420 {
struct MovementStateTarget_1424cc420 {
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
    virtual void Forward();
};

struct MovementState_1424cc420 {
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
    virtual MovementStateTarget_1424cc420* GetTarget();
};

// src: RTTI (slot 22 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 22 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetUseVelocityObstacles(MovementState_1424cc420* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc420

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

// @f4 0x1424cc4a0
// MovementStateTransformOverride::DoGetCollisionFilter   imovementstate.cpp:755
namespace f4m_1424cc4b0 {
struct MovementStateTarget_1424cc4b0 {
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
    virtual void Forward();
};

struct MovementState_1424cc4b0 {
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
    virtual MovementStateTarget_1424cc4b0* GetTarget();
};

// src: RTTI (slot 23 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 23 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetCollisionFilter(MovementState_1424cc4b0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc4b0

// @f4 0x1424cc4d0
// MovementStateTransformOverride::DoCanRotate   imovementstate.cpp:762
namespace f4m_1424cc4e0 {
struct MovementStateTarget_1424cc4e0 {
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
    virtual void Forward();
};

struct MovementState_1424cc4e0 {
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
    virtual MovementStateTarget_1424cc4e0* GetTarget();
};

// src: RTTI (slot 24 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 24 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoCanRotate(MovementState_1424cc4e0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc4e0

// @f4 0x1424cc500
// MovementStateTransformOverride::DoUpdatePathingRequest   imovementstate.cpp:770
namespace f4m_1424cc510 {
struct MovementStateTarget_1424cc510 {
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
    virtual void Forward(void* argument);
};

struct MovementState_1424cc510 {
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
    virtual MovementStateTarget_1424cc510* GetTarget();
};

// src: RTTI (slot 25 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 25 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoUpdatePathingRequest(MovementState_1424cc510* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc510

// @f4 0x1424cc530
// MovementStateTransformOverride::DoGetFaceTargetSource   imovementstate.cpp:778
namespace f4m_1424cc540 {
struct MovementStateTarget_1424cc540 {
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
    virtual void Forward(void* first, void* second);
};

struct MovementState_1424cc540 {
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
    virtual MovementStateTarget_1424cc540* GetTarget();
};

// src: RTTI (slot 26 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its two arguments to virtual function 26 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetFaceTargetSource(MovementState_1424cc540* state, void* first, void* second)
{
    state->GetTarget()->Forward(first, second);
}
}   // namespace f4m_1424cc540

// @f4 0x1424cc570
// MovementStateTransformOverride::DoGetFaceTargetAllowRoll   imovementstate.cpp:785
namespace f4m_1424cc580 {
struct MovementStateTarget_1424cc580 {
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
    virtual void Forward();
};

struct MovementState_1424cc580 {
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
    virtual MovementStateTarget_1424cc580* GetTarget();
};

// src: RTTI (slot 27 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 27 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetFaceTargetAllowRoll(MovementState_1424cc580* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc580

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

// @f4 0x1424cc5e0
// MovementStateTransformOverride::DoGetMaxAngles   imovementstate.cpp:800
namespace f4m_1424cc5f0 {
struct MovementStateTarget_1424cc5f0 {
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
    virtual void Forward(void* argument);
};

struct MovementState_1424cc5f0 {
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
    virtual MovementStateTarget_1424cc5f0* GetTarget();
};

// src: RTTI (slot 29 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 29 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetMaxAngles(MovementState_1424cc5f0* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc5f0

// @f4 0x1424cc610
// MovementStateTransformOverride::DoGetLookingLocation   imovementstate.cpp:806
namespace f4m_1424cc620 {
struct MovementStateTarget_1424cc620 {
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
    virtual void Forward(void* argument);
};

struct MovementState_1424cc620 {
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
    virtual MovementStateTarget_1424cc620* GetTarget();
};

// src: RTTI (slot 30 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 30 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetLookingLocation(MovementState_1424cc620* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc620

// @f4 0x1424cc640
// MovementStateTransformOverride::DoGetSprinting   imovementstate.cpp:813
namespace f4m_1424cc650 {
struct MovementStateTarget_1424cc650 {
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
    virtual void Forward();
};

struct MovementState_1424cc650 {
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
    virtual MovementStateTarget_1424cc650* GetTarget();
};

// src: RTTI (slot 31 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 31 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetSprinting(MovementState_1424cc650* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc650

// @f4 0x1424cc670
// MovementStateTransformOverride::DoIsHovering   imovementstate.cpp:820
namespace f4m_1424cc680 {
struct MovementStateTarget_1424cc680 {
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
    virtual void Forward();
};

struct MovementState_1424cc680 {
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
    virtual MovementStateTarget_1424cc680* GetTarget();
};

// src: RTTI (slot 32 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 32 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoIsHovering(MovementState_1424cc680* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc680

// @f4 0x142b391b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b391c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b391c0

// @f4 0x142b391d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b391e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b391e0

// @f4 0x142b391f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b39200 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b39200

// @f4 0x142b39210
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b39220 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b39220

// @f4 0x142b39230
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b39240 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b39240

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
