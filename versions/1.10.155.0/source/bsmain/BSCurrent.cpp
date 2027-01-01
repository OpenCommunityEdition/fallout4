#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x141ca8dd0
// BSCurrent::Velocities::SetVel   bscurrent_win32.cpp:87
namespace f4m_141ca8de0 {
extern const __m128 x0y0z0w1C;

// src: reasoned; keeps the masked lanes of *target and takes the others from *source (a lane select). Name unknown.
void BSCurrent_Velocities_SetVel(const __m128* source, __m128* target)
{
    *target = _mm_or_ps(_mm_andnot_ps(x0y0z0w1C, *source), _mm_and_ps(*target, x0y0z0w1C));
}
}   // namespace f4m_141ca8de0

// @f4 0x141ca8e00
// BSCurrent::Velocities::SetWAsFloat   bscurrent_win32.cpp:71
namespace f4m_141ca8e10 {
namespace BSCurrent {
class Velocities {
    __m128 Linear, Angular;
protected:
    static void SetWAsFloat(__m128& arDest, float afFloat);
};

// src: PC_PDB_2019 0x141ca8e10
void Velocities::SetWAsFloat(__m128& arDest, float afFloat)
{
    arDest = DirectX::XMVectorPermute(arDest, DirectX::XMLoadFloat(&afFloat), 0, 1, 2, 4);
}
}
}   // namespace f4m_141ca8e10

// @f4 0x141ca8e40
// BSCurrent::Point::Point   bscurrent_win32.cpp:112
namespace f4m_141ca8e50 {
extern "C" {
    extern __m128 x1y1z1w0C;
}

struct FUN_141ca8e50_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

extern "C" FUN_141ca8e50_Struct* BSCurrent_Point_ctor(FUN_141ca8e50_Struct* self, void* a2, const __m128* a3, const __m128* a4)
{
    __m128 v0 = *a3;
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v0);
    __m128 v1 = *a4;
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(a2));
    v2 = _mm_and_ps(v2, x1y1z1w0C);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v2);
    return self;
}
}   // namespace f4m_141ca8e50

// @f4 0x141ca8e70
// BSCurrent::Point::Finalize   bscurrent_win32.cpp:125
namespace f4m_141ca8e80 {
using namespace DirectX;
extern XMVECTORI32 ZeroC_f; // ZeroC

namespace BSCurrent {
class Velocities {
public:
    XMVECTOR Linear, Angular;
};
class Point {
    XMVECTOR Position, FinalLinear, FinalAngular;
public:
    void Finalize(bool abApplied, const Velocities& arVels);
};

// src: PC_PDB_2019 0x141ca8e80
void Point::Finalize(bool abApplied, const Velocities& arVels)
{
    if (abApplied) {
        XMVECTOR scale = XMVectorSplatW(FinalLinear);
        XMVECTOR linear = arVels.Linear;
        XMVECTOR angular = arVels.Angular;
        XMVECTOR linearZero = XMVectorEqual(linear, ZeroC_f);
        XMVECTOR angularZero = XMVectorEqual(angular, ZeroC_f);
        FinalLinear = XMVectorSelect(XMVectorMultiply(XMVectorSubtract(linear, FinalLinear), scale), ZeroC_f, linearZero);
        FinalAngular = XMVectorSelect(XMVectorMultiply(XMVectorSubtract(angular, FinalAngular), scale), ZeroC_f, angularZero);
    } else {
        FinalLinear = ZeroC_f;
        FinalAngular = ZeroC_f;
    }
}
}
}   // namespace f4m_141ca8e80

// @f4 0x141ca8f10
// BSCurrent::Action::Action   bscurrent.cpp:73
namespace f4m_141ca8f20 {
extern __m128 ZeroC_f;

namespace BSCurrent {
struct Velocities {
    __m128 linear; // +0x0
    __m128 angular; // +0x10
};
struct Params {
    uint32_t x; // +0x0
    uint32_t y; // +0x4
    uint32_t z; // +0x8
    volatile uint32_t w; // +0xc
    volatile __m128 home; // +0x10
};
struct Action {
    float base[8]; // +0x0
    __m128 ParamA; // +0x20
    Action* BSCurrent_Action_ctor(const Velocities& arVelocities);
};

Action* Action::BSCurrent_Action_ctor(const Velocities& arVelocities)
{
    uint32_t zeroBits = 0;
    __m128 first = (&arVelocities.linear)[0];
    _mm_storeu_ps(this->base, first);
    __m128 second = (&arVelocities.angular)[0];
    _mm_storeu_ps(this->base + 4, second);
    (&this->ParamA)[0] = ZeroC_f;
    __m128 z = _mm_load_ss((const float*)&zeroBits);
    Params p;
    _mm_store_ps((float*)&p.home, z);
    (&p.w)[0] = (uint32_t)_mm_cvtsi128_si32(_mm_castps_si128(z));
    (&p.x)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 0);
    (&p.y)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 4);
    (&p.z)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 8);
    (&this->ParamA)[0] = *(__m128*)&p;
    return this;
}
}
}   // namespace f4m_141ca8f20

// @f4 0x141ca8f70
// BSCurrent::Action::Action   bscurrent.cpp:85
namespace f4m_141ca8f80 {
namespace BSCurrent {
struct Velocities {
    __m128 linear;
    __m128 angular;
};
struct Params {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    volatile uint32_t w;
    volatile __m128 home;
};
struct Action {
    float base[8];
    __m128 ParamA;
    void* BSCurrent_Action_ctor_2(const Velocities& arVelocities, const __m128& arSphere);
};

void* Action::BSCurrent_Action_ctor_2(const Velocities& arVelocities, const __m128& arSphere)
{
    uint32_t oneBits = 1;
    __m128 first = (&arVelocities.linear)[0];
    _mm_storeu_ps(this->base, first);
    __m128 second = (&arVelocities.angular)[0];
    _mm_storeu_ps(this->base + 4, second);
    (&this->ParamA)[0] = (&arSphere)[0];
    __m128 z = _mm_load_ss((const float*)&oneBits);
    Params p;
    _mm_store_ps((float*)&p.home, z);
    (&p.w)[0] = (uint32_t)_mm_cvtsi128_si32(_mm_castps_si128(z));
    (&p.x)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 0);
    (&p.y)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 4);
    (&p.z)[0] = *(uint32_t*)((uint8_t*)&this->ParamA + 8);
    (&this->ParamA)[0] = *(__m128*)&p;
    return this;
}
}
}   // namespace f4m_141ca8f80

// @f4 0x141ca8fd0
// BSCurrent::Action::Action   bscurrent.cpp:97
namespace f4m_141ca8fe0 {
// DirectX::g_XMZero (XMVECTORI32 ZeroC)
extern const __m128 ZeroC_f;

// Returns V with its W lane replaced by the integer w: a permute of (V, w) picking x, y, z of V and w.
static __forceinline __m128 SetIntW(const __m128& V, unsigned int w)
{
    __m128 vW = _mm_load_ss(reinterpret_cast<const float*>(&w));
    const unsigned int* aPtr[2];
    aPtr[0] = reinterpret_cast<const unsigned int*>(&V);
    aPtr[1] = reinterpret_cast<const unsigned int*>(&vW);
    __m128 vResult;
    unsigned int* pResult = reinterpret_cast<unsigned int*>(&vResult);
    pResult[0] = aPtr[0][0];
    pResult[1] = aPtr[0][1];
    pResult[2] = aPtr[0][2];
    pResult[3] = aPtr[1][0];
    return vResult;
}

namespace BSCurrent {

// src: PC_PDB_2019 (BSCurrent::Velocities)
class Velocities
{
public:
    __m128 Linear;    // 00
    __m128 Angular;   // 10
};

// src: PC_PDB_2019 (BSCurrent::Action)
class Action : public Velocities
{
public:
    enum TYPE
    {
        TYPE_NONE,
        TYPE_ONE,
        TYPE_TWO,
        TYPE_THREE
    };

    Action(const Velocities& arVelocities, const __m128& arValue0, const __m128& arValue1, TYPE aeType);

    __m128 ParamA[2];   // 20
};

// src: PC_PDB_2019 0x141ca8fe0
Action::Action(const Velocities& arVelocities, const __m128& arValue0, const __m128& arValue1, TYPE aeType)
    : Velocities(arVelocities)
{
    switch (aeType)
    {
    case TYPE_NONE:
        ParamA[0] = ZeroC_f;
        break;
    case TYPE_ONE:
        ParamA[0] = arValue0;
        break;
    case TYPE_TWO:
        ParamA[0] = arValue0;
        ParamA[1] = arValue1;
        break;
    case TYPE_THREE:
        ParamA[0] = arValue0;
        ParamA[1] = arValue1;
        break;
    }

    ParamA[0] = SetIntW(ParamA[0], aeType);
}

}
}   // namespace f4m_141ca8fe0

// @f4 0x141ca90b0
// BSCurrent::Action::TestAndApply   bscurrent.cpp:145
namespace f4m_141ca90c0 {
namespace BSCurrent {

struct Velocities {
    __m128 Linear;
    __m128 Angular;
};

struct Point {
    __m128 Position;
    __m128 FinalLinear;
    __m128 FinalAngular;
};

struct Action : Velocities {
    __m128 ParamA[1];

    char TestAndApply(const Point* arPoint, Velocities* arAccum);
};

} // namespace BSCurrent

using namespace BSCurrent;

// BSCurrent::Action::Apply  // src: PDB 1.10.155
void BSCurrent_Action_Apply(Action*, Velocities*, __m128*);
// BSCurrent::Action::SphereVsPoint  // src: PDB 1.10.155
char BSCurrent_Action_SphereVsPoint(Action*, const Point*, __m128*);
// BSCurrent::Action::CapsuleVsPoint  // src: PDB 1.10.155
char BSCurrent_Action_CapsuleVsPoint(Action*, const Point*, __m128*);
// BSCurrent::Action::PlaneVsPoint  // src: PDB 1.10.155
char BSCurrent_Action_PlaneVsPoint(Action*, const Point*, __m128*);

// BSCurrent::Action::TestAndApply  // src: PDB 1.10.155
char Action::TestAndApply(const Point* arPoint, Velocities* arAccum)
{
    Action* thisAction = this;
    __m128 res;
    union ShapeBits {
        float asFloat;
        int asInt;
    };
    ShapeBits shapeBits;
    shapeBits.asFloat = thisAction->ParamA[0].m128_f32[3];
    int shape = shapeBits.asInt;
    char hit;
    switch (shape)
    {
    case 1:
        hit = BSCurrent_Action_SphereVsPoint(thisAction, arPoint, &res);
        break;
    case 2:
        hit = BSCurrent_Action_CapsuleVsPoint(thisAction, arPoint, &res);
        break;
    case 3:
        hit = BSCurrent_Action_PlaneVsPoint(thisAction, arPoint, &res);
        break;
    default:
    {
        __m128 angular = _mm_add_ps(thisAction->Angular, arAccum->Angular);
        arAccum->Linear = _mm_add_ps(arAccum->Linear, thisAction->Linear);
        arAccum->Angular = angular;
        return 1;
    }
    }
    char result = hit;
    if (hit)
        BSCurrent_Action_Apply(thisAction, arAccum, &res);
    return result;
}
}   // namespace f4m_141ca90c0

// @f4 0x141ca91a0
// BSCurrent::Action::SetType   bscurrent_win32.cpp:168
namespace f4m_141ca91b0 {
namespace BSCurrent {
class Velocities {
    __m128 Linear, Angular;
};
class Action : public Velocities {
    enum TYPE : int;
    __m128 ParamA[1];
    void SetType(TYPE aeType);
};

// src: PC_PDB_2019 0x141ca91b0
void Action::SetType(TYPE aeType)
{
    ParamA[0] = DirectX::XMVectorPermute(ParamA[0], DirectX::XMLoadInt(reinterpret_cast<const uint32_t*>(&aeType)), 0, 1, 2, 4);
}
}
}   // namespace f4m_141ca91b0

// @f4 0x141ca91e0
// BSCurrent::Action::Apply   bscurrent_win32.cpp:193
namespace f4m_141ca91f0 {
extern const __m128 NegYC;
extern const __m128 FullPercC;
extern const __m128 ZeroC_f;
extern const __m128 x1y1z0w0C_f;
extern const __m128i x0y0z1w0C_f;

namespace DirectX {

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

inline XMVECTOR XMVectorSwizzle(FXMVECTOR V, uint32_t E0, uint32_t E1, uint32_t E2, uint32_t E3)
{
    const uint32_t* aPtr = reinterpret_cast<const uint32_t*>(&V);
    XMVECTOR Result;
    uint32_t* pWork = reinterpret_cast<uint32_t*>(&Result);
    pWork[0] = aPtr[E0];
    pWork[1] = aPtr[E1];
    pWork[2] = aPtr[E2];
    pWork[3] = aPtr[E3];
    return Result;
}

inline XMVECTOR XMVectorSelect(FXMVECTOR V1, FXMVECTOR V2, FXMVECTOR Control)
{
    XMVECTOR vTemp1 = _mm_andnot_ps(Control, V1);
    XMVECTOR vTemp2 = _mm_and_ps(V2, Control);
    return _mm_or_ps(vTemp1, vTemp2);
}

inline XMVECTOR XMVectorLerpV(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR T)
{
    XMVECTOR Length = _mm_sub_ps(V1, V0);
    XMVECTOR Result = _mm_mul_ps(Length, T);
    return _mm_add_ps(Result, V0);
}

} // namespace DirectX

namespace BSCurrent {

class Velocities {
public:
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities {
public:
    __m128 ParamA;

private:
    void Apply(Velocities& arDest, const __m128& arRes) const;
};

} // namespace BSCurrent

// src: PC_PDB_2019 0x141ca91f0
void BSCurrent::Action::Apply(Velocities& arDest, const __m128& arRes) const
{
    using namespace DirectX;

    XMVECTOR ang = Angular;
    XMVECTOR lin = Linear;
    XMVECTOR xy = _mm_and_ps(arRes, x1y1z0w0C_f);
    XMVECTOR weight = _mm_shuffle_ps(ang, ang, 0xff);
    XMVECTOR swapped = XMVectorSwizzle(xy, 1, 0, 2, 3);

    XMVECTOR t = XMVectorLerpV(weight, FullPercC, arRes);
    t = _mm_shuffle_ps(t, t, 0xaa);
    XMVECTOR rest = _mm_sub_ps(FullPercC, t);

    XMVECTOR zeroW;
    _mm_store_ps(zeroW.m128_f32, _mm_cmpeq_ps(_mm_shuffle_ps(lin, lin, 0xff), ZeroC_f));
    XMVECTOR keep = _mm_castsi128_ps(_mm_or_si128(x0y0z1w0C_f, _mm_castps_si128(zeroW)));
    lin = _mm_mul_ps(lin, t);

    XMVECTOR rotated = _mm_mul_ps(swapped, NegYC);
    XMVECTOR sum = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(lin, lin, 0), rotated),
                              _mm_mul_ps(_mm_shuffle_ps(lin, lin, 0x55), xy));
    XMVECTOR selected = XMVectorSelect(sum, lin, keep);
    arDest.Linear = _mm_add_ps(selected, _mm_mul_ps(arDest.Linear, rest));
    arDest.Angular = _mm_add_ps(_mm_mul_ps(arDest.Angular, rest), _mm_mul_ps(t, ang));
}
}   // namespace f4m_141ca91f0

// @f4 0x141ca92f0
// BSCurrent::Action::SphereVsPoint   bscurrent_win32.cpp:278
namespace f4m_141ca9300 {
extern "C" {
extern const __m128 ZeroC_f;   // DirectX::XMVECTORI32 ZeroC
extern const __m128 x1y1z0w0C_f;   // DirectX::XMVECTORI32 x1y1z0w0C
extern const __m128 x0y0z1w0C_f;   // DirectX::XMVECTORI32 x0y0z1w0C
extern const __m128 DirectX_g_XMInfinity;   // infinity
extern const __m128 DirectX_g_XMOne;   // one
extern const __m128 DirectX_g_XMQNaN;   // quiet NaN
}

namespace BSCurrent {
class Point { public: __m128 Position, FinalLinear, FinalAngular; };
class Velocities { public: __m128 Linear, Angular; };   // field names are guesses: the symbols give only the 32-byte size
class Action : public Velocities {
public:
    __m128 ParamA;
private:
    bool SphereVsPoint(const Point& arPoint, __m128& arResult) const;
};
}

static __forceinline __m128 Vector2Dot(__m128 a, __m128 b)
{
    __m128 t = _mm_mul_ps(a, b);
    __m128 s = _mm_shuffle_ps(t, t, 0x55);
    t = _mm_add_ss(t, s);
    return _mm_shuffle_ps(t, t, 0);
}

static __forceinline uint32_t Vector4GreaterOrEqualR(__m128 a, __m128 b)
{
    int m = _mm_movemask_ps(_mm_cmpge_ps(a, b));
    uint32_t cr = 0;
    if (m == 0xf) cr = 0x80u;
    else if (!m) cr = 0x20u;
    return cr;
}

union VectorU32 { __m128 v; uint32_t u[4]; };

static __forceinline uint32_t GetIntZ(__m128 v) { return (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(_mm_castps_si128(v), 8)); }
static __forceinline __m128 SetIntW(const VectorU32& v, uint32_t w)
{
    VectorU32 r;
    r.u[0] = v.u[0];
    r.u[1] = v.u[1];
    r.u[2] = v.u[2];
    r.u[3] = w;
    return r.v;
}

static __forceinline __m128 Vector2Normalize(__m128 v)
{
    __m128 lenSq = Vector2Dot(v, v);
    __m128 len = _mm_sqrt_ps(lenSq);
    __m128 zero = _mm_setzero_ps();
    zero = _mm_cmpneq_ps(zero, len);
    __m128 infMask = _mm_cmpneq_ps(lenSq, DirectX_g_XMInfinity);
    __m128 r = _mm_div_ps(v, len);
    r = _mm_and_ps(r, zero);
    __m128 a = _mm_andnot_ps(infMask, DirectX_g_XMQNaN);
    r = _mm_and_ps(r, infMask);
    return _mm_or_ps(r, a);
}

// ?SphereVsPoint@Action@BSCurrent@@AEBA_NAEBVPoint@2@AEAT__m128@@@Z
// src: PC_PDB_2019 0x141ca9300
bool BSCurrent::Action::SphereVsPoint(const Point& arPoint, __m128& arResult) const
{
    __m128 delta = _mm_and_ps(_mm_sub_ps(arPoint.Position, ParamA), x1y1z0w0C_f);
    VectorU32 normal;
    normal.v = Vector2Normalize(delta);
    __m128 len = _mm_sqrt_ps(Vector2Dot(delta, delta));
    __m128 recip = _mm_div_ps(DirectX_g_XMOne, ParamA);
    __m128 diff = _mm_sub_ps(ParamA, len);
    diff = _mm_shuffle_ps(diff, diff, 0xaa);
    uint32_t cr = Vector4GreaterOrEqualR(diff, ZeroC_f);
    __m128 mask = _mm_cmpge_ps(diff, ZeroC_f);
    __m128 scaled = _mm_mul_ps(diff, recip);
    __m128 sel = _mm_or_ps(_mm_and_ps(mask, scaled), _mm_andnot_ps(mask, ZeroC_f));
    __m128 res = SetIntW(normal, GetIntZ(mask));
    arResult = _mm_or_ps(_mm_and_ps(sel, x0y0z1w0C_f), _mm_andnot_ps(x0y0z1w0C_f, res));
    return (cr & 0x80u) == 0x80u;
}
}   // namespace f4m_141ca9300

// @f4 0x141ca93f0
// BSCurrent::Action::CapsuleVsPoint   bscurrent_win32.cpp:336
namespace f4m_141ca9400 {
// Use the local vector constants recorded for this routine.
#define g_XMInfinity DirectX_g_XMInfinity
#define g_XMQNaN DirectX_g_XMQNaN
#define NDEBUG
#undef NDEBUG
#undef g_XMInfinity
#undef g_XMQNaN

extern "C" {
extern const DirectX::XMVECTORI32 ZeroC_f = {0, 0, 0, 0};  // ZeroC
extern const DirectX::XMVECTORI32 x1y1z0w0C_f = {-1, -1, 0, 0};  // x1y1z0w0C
extern const DirectX::XMVECTORI32 x0y0z1w0C_f = {0, 0, -1, 0};  // x0y0z1w0C
}

namespace BSCurrent
{
class Point
{
public:
    __m128 Position;
};

class Velocities
{
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities
{
    __m128 ParamA[1];  // variable-length parameter block; capsule end follows in the action buffer

    bool CapsuleVsPoint(const Point& arPoint, __m128& arResult) const;
};
}

// src: PC_PDB_2019 0x141ca9400
bool BSCurrent::Action::CapsuleVsPoint(const Point& arPoint, __m128& arResult) const
{
    using namespace DirectX;

    const __m128 start = ParamA[0];  // Q14: Keep the start vector in one register.
    const XMVECTOR axis = XMVectorAndInt(XMVectorSubtract(ParamA[1], start), x1y1z0w0C_f);
    const XMVECTOR pointProjection = XMVector2Dot(arPoint.Position, axis);
    const XMVECTOR startProjection = XMVector2Dot(axis, start);
    const XMVECTOR projection = XMVectorSubtract(pointProjection, startProjection);
    const XMVECTOR axisLengthSquared = XMVector2LengthSq(axis);

    const XMVECTOR fraction = XMVectorSelect(
        XMVectorMultiply(XMVectorReciprocal(axisLengthSquared), projection),
        ZeroC_f, XMVectorEqual(ZeroC_f, axisLengthSquared));
    XMVECTOR closest = XMVectorMultiplyAdd(fraction, axis, start);
    closest = XMVectorSelect(closest, start, XMVectorLess(projection, ZeroC_f));
    closest = XMVectorSelect(closest, ParamA[1], XMVectorLess(axisLengthSquared, projection));

    const XMVECTOR delta = XMVectorSubtract(arPoint.Position, XMVectorAndInt(closest, x1y1z0w0C_f));
    const XMVECTOR normal = XMVector2Normalize(delta);
    const XMVECTOR inverseRadius = XMVectorReciprocal(start);  // Q14: This placement preserves the reciprocal load order.
    const XMVECTOR reach = XMVectorSplatZ(XMVectorSubtract(start, XMVector2Length(delta)));

    uint32_t comparison;
    const XMVECTOR inside = XMVectorGreaterOrEqualR(&comparison, reach, ZeroC_f);
    const XMVECTOR strength = XMVectorSelect(ZeroC_f, XMVectorMultiply(reach, inverseRadius), inside);
    const XMVECTOR result = XMVectorPermute(normal, inside, 0, 1, 2, 6);
    arResult = XMVectorSelect(result, strength, x0y0z1w0C_f);
    return XMComparisonAllTrue(comparison);
}
}   // namespace f4m_141ca9400

// @f4 0x141ca95f0
// BSCurrent::Action::PlaneVsPoint   bscurrent_win32.cpp:428
namespace f4m_141ca9600 {
using namespace DirectX;

namespace BSCurrent
{
class Velocities
{
public:
    __m128 Linear;
    __m128 Angular;
};

class Point
{
public:
    __m128 Position;
    __m128 FinalLinear;
    __m128 FinalAngular;
};

class Action : Velocities
{
public:
    __m128 ParamA[2];

private:
    bool PlaneVsPoint(const Point& arPoint, __m128& arResult) const;
};

extern const XMVECTORF32 ZeroC_f;   // g_XMZero (folded)
extern const XMVECTORI32 DirectX_g_XMInfinity;   // g_XMInfinity
extern const XMVECTORI32 DirectX_g_XMQNaN;   // g_XMQNaN

// XMVector2Normalize (DirectXMath, SSE) with the game's copies of g_XMInfinity and g_XMQNaN (Q14: kept for the bytes)
static inline XMVECTOR Normalize2_141ca9600(const XMVECTOR V)
{
    XMVECTOR vLengthSq = _mm_mul_ps(V, V);
    XMVECTOR vTemp = XM_PERMUTE_PS(vLengthSq, _MM_SHUFFLE(1, 1, 1, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = XM_PERMUTE_PS(vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
    XMVECTOR vZeroMask = _mm_setzero_ps();
    vZeroMask = _mm_cmpneq_ps(vZeroMask, vResult);
    vLengthSq = _mm_cmpneq_ps(vLengthSq, DirectX_g_XMInfinity.v);
    vResult = _mm_div_ps(V, vResult);
    vResult = _mm_and_ps(vResult, vZeroMask);
    XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DirectX_g_XMQNaN.v);
    XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
    return _mm_or_ps(vTemp1, vTemp2);
}
}

// src: PC_PDB_2019 0x141ca9600
bool BSCurrent::Action::PlaneVsPoint(const Point& arPoint, __m128& arResult) const
{
    const __m128 plane = ParamA[1];
    const __m128 delta = _mm_sub_ps(arPoint.Position, ParamA[0]);
    const __m128 zero = ZeroC_f;   // Q14: one named zero for both compares and the select, kept for the bytes
    uint32_t uiSideCR;
    DirectX::XMVectorGreaterR(&uiSideCR, DirectX::XMVector3Dot(delta, plane), zero);
    const bool bSide = !DirectX::XMComparisonAllTrue(uiSideCR);
    if (bSide)
    {
        const __m128 normal = Normalize2_141ca9600(delta);
        const __m128 falloffLength = DirectX::XMVector2Length(delta);
        const __m128 invPlane = DirectX::XMVectorReciprocal(plane);
        const __m128 falloffNum = DirectX::XMVectorSplatW(DirectX::XMVectorSubtract(plane, falloffLength));
        uint32_t uiRangeCR;
        const __m128 inside = DirectX::XMVectorGreaterOrEqualR(&uiRangeCR, falloffNum, zero);
        const __m128 product = DirectX::XMVectorMultiply(falloffNum, invPlane);
        const __m128 result = DirectX::XMVectorPermute(normal, inside, DirectX::XM_PERMUTE_0X, DirectX::XM_PERMUTE_0Y, DirectX::XM_PERMUTE_0Z, DirectX::XM_PERMUTE_1Z);
        const __m128 falloff = DirectX::XMVectorSelect(zero, product, inside);
        arResult = product;   // Q14: overwritten by the permute below; the store is kept for the bytes
        arResult = DirectX::XMVectorPermute(result, falloff, DirectX::XM_PERMUTE_0X, DirectX::XM_PERMUTE_0Y, DirectX::XM_PERMUTE_1W, DirectX::XM_PERMUTE_0W);
        return DirectX::XMComparisonAllTrue(uiRangeCR);
    }
    return false;
}
}   // namespace f4m_141ca9600

// @f4 0x141ca9770
// BSCurrent::ActionArray::ActionArray   bscurrent.cpp:196
namespace f4m_141ca9780 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t BSCurrent_Action_Size;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141ca9780 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls_141ca9780* BSCurrent_ActionArray_ctor(Cls_141ca9780* self, uint32_t count)
{
    self->data = nullptr;
    uint32_t total = BSCurrent_Action_Size + count;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0xc) = 0;
    self->unk08 = total;
    uint32_t size = total << 4;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    self->data = MemoryManager_Allocate(&DAT_1438cc980, size, 0x10, true);
    return self;
}
}   // namespace f4m_141ca9780

// @f4 0x141ca97e0
// BSCurrent::ActionArray::ActionArray   bscurrent.cpp:230
namespace f4m_141ca97f0 {
using namespace DirectX;
extern unsigned BSCurrent_Action_Size[];

namespace BSCurrent {
class ActionArray {
    XMVECTOR* pBuffer;
    unsigned uiBufferSize, uiEffectiveSize, uiCount;
public:
    ActionArray(XMVECTOR* apBuffer, unsigned auiEffectiveSize, unsigned auiSize);
};

// src: PC_PDB_2019 0x141ca97f0
ActionArray::ActionArray(XMVECTOR* apBuffer, unsigned auiEffectiveSize, unsigned auiSize)
    : pBuffer(nullptr), uiBufferSize(auiSize + BSCurrent_Action_Size[0]), uiEffectiveSize(auiEffectiveSize), uiCount(0)
{
    unsigned capacityBytes = uiBufferSize * unsigned(sizeof(XMVECTOR));
    unsigned usedBytes = uiEffectiveSize * unsigned(sizeof(XMVECTOR));
    pBuffer = static_cast<XMVECTOR*>(MemoryManager::Instance().Allocate(capacityBytes, __alignof(XMVECTOR), true));
    memset(pBuffer, 0, capacityBytes);
    memcpy_s(pBuffer, capacityBytes, apBuffer, usedBytes);
    for (XMVECTOR* action = pBuffer; action;) {
        ++uiCount;
        int type;
        XMVectorGetWPtr(reinterpret_cast<float*>(&type), action[2]);
        XMVECTOR* next = action + BSCurrent_Action_Size[type];
        action = next < pBuffer + uiEffectiveSize ? next : nullptr;
    }
}
}
}   // namespace f4m_141ca97f0

// @f4 0x141ca99f0
// BSCurrent::ActionArray::~ActionArray   bscurrent.cpp:246
namespace f4m_141ca9a00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct AlignedBuffer
{
    void* allocation;

    void BSCurrent_ActionArray_dtor();
};

void AlignedBuffer::BSCurrent_ActionArray_dtor()
{
    void* buffer = allocation;
    if (buffer)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, buffer, true);
    }
}
}   // namespace f4m_141ca9a00

// @f4 0x141ca9a80
// BSCurrent::ActionArray::Add   bscurrent.cpp:272
namespace f4m_141ca9a90 {
using namespace DirectX;
extern XMVECTORI32 ZeroC_f; // ZeroC
extern unsigned BSCurrent_Action_Size[]; // buffer slots per action type

namespace BSCurrent {
class Velocities {
public:
    XMVECTOR Linear, Angular;
    Velocities(const XMVECTOR& linear, const XMVECTOR& angular) : Linear(linear), Angular(angular) {}
};
class Action : public Velocities {
    XMVECTOR ParamA[1];
    enum TYPE { kDefault };
    void SetType(TYPE type) {
        ParamA[0] = XMVectorPermute(ParamA[0], XMLoadInt(reinterpret_cast<const uint32_t*>(&type)), 0, 1, 2, 4);
    }
public:
    explicit Action(const Velocities& velocities) : Velocities(velocities) {
        ParamA[0] = ZeroC_f;
        SetType(kDefault);
    }
};
class ActionArray {
    XMVECTOR* pBuffer;
    unsigned uiBufferSize, uiEffectiveSize, uiCount;
public:
    Action* Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular);
};

// src: PC_PDB_2019 0x141ca9a90
Action* ActionArray::Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular)
{
    Action* result = nullptr;
    unsigned step = BSCurrent_Action_Size[0];
    unsigned end = uiEffectiveSize + step;
    if (end <= uiBufferSize + step) {
        result = reinterpret_cast<Action*>(pBuffer + uiEffectiveSize);
        uiEffectiveSize = end;
        ++uiCount;
        new (result) Action(Velocities(arLinear, arAngular));
    }
    return result;
}
}
}   // namespace f4m_141ca9a90

// @f4 0x141ca9b30
// BSCurrent::ActionArray::Add   bscurrent.cpp:292
namespace f4m_141ca9b40 {
using namespace DirectX;
extern unsigned BSCurrent_Action_Size[]; // buffer slots per action type

namespace BSCurrent {
class Velocities {
public:
    XMVECTOR Linear, Angular;
    Velocities(const XMVECTOR& linear, const XMVECTOR& angular) : Linear(linear), Angular(angular) {}
};
class Action : public Velocities {
    XMVECTOR ParamA[1];
    enum TYPE { kDefault, kSphere };
    void SetType(TYPE type) {
        ParamA[0] = XMVectorPermute(ParamA[0], XMLoadInt(reinterpret_cast<const uint32_t*>(&type)), 0, 1, 2, 4);
    }
public:
    Action(const Velocities& velocities, const XMVECTOR& sphere) : Velocities(velocities) {
        ParamA[0] = sphere;
        SetType(kSphere);
    }
};
class ActionArray {
    XMVECTOR* pBuffer;
    unsigned uiBufferSize, uiEffectiveSize, uiCount;
public:
    Action* Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular, const XMVECTOR& arSphere);
};

// src: PC_PDB_2019 0x141ca9b40
Action* ActionArray::Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular, const XMVECTOR& arSphere)
{
    Action* result = nullptr;
    unsigned end = uiEffectiveSize + BSCurrent_Action_Size[1];
    if (end <= uiBufferSize + BSCurrent_Action_Size[0]) {
        result = reinterpret_cast<Action*>(pBuffer + uiEffectiveSize);
        uiEffectiveSize = end;
        ++uiCount;
        new (result) Action(Velocities(arLinear, arAngular), arSphere);
    }
    return result;
}
}
}   // namespace f4m_141ca9b40

// @f4 0x141ca9bf0
// BSCurrent::ActionArray::Add   bscurrent.cpp:314
namespace f4m_141ca9c00 {
using namespace DirectX;
extern XMVECTORI32 ZeroC_f; // ZeroC
extern unsigned BSCurrent_Action_Size[]; // buffer slots per action type

namespace BSCurrent {
class Velocities {
public:
    XMVECTOR Linear, Angular;
    Velocities(const XMVECTOR& linear, const XMVECTOR& angular) : Linear(linear), Angular(angular) {}
};
class Action : public Velocities {
public:
    enum TYPE : int { kDefault, kSphere, kTwoValues, kTwoValuesAlt };
private:
    XMVECTOR ParamA[1];
    void SetType(TYPE type) {
        ParamA[0] = XMVectorPermute(ParamA[0], XMLoadInt(reinterpret_cast<const uint32_t*>(&type)), 0, 1, 2, 4);
    }
public:
    Action(const Velocities& velocities, const XMVECTOR& value0, const XMVECTOR& value1, TYPE type) : Velocities(velocities) {
        switch (type) {
        case kDefault: ParamA[0] = ZeroC_f; break;
        case kSphere: ParamA[0] = value0; break;
        case kTwoValues:
            ParamA[0] = value0;
            ParamA[1] = value1;
            break;
        case kTwoValuesAlt:
            ParamA[0] = value0;
            ParamA[1] = value1;
            break;
        }
        SetType(type);
    }
};
class ActionArray {
    XMVECTOR* pBuffer;
    unsigned uiBufferSize, uiEffectiveSize, uiCount;
public:
    Action* Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular, const XMVECTOR& arValue0, const XMVECTOR& arValue1, Action::TYPE aeType);
};

// src: PC_PDB_2019 0x141ca9c00
Action* ActionArray::Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular, const XMVECTOR& arValue0, const XMVECTOR& arValue1, Action::TYPE aeType)
{
    Action* result = nullptr;
    unsigned step = BSCurrent_Action_Size[aeType];
    if (uiEffectiveSize + step <= uiBufferSize + BSCurrent_Action_Size[0]) {
        result = reinterpret_cast<Action*>(pBuffer + uiEffectiveSize);
        uiEffectiveSize += step;
        ++uiCount;
        new (result) Action(Velocities(arLinear, arAngular), arValue0, arValue1, aeType);
    }
    return result;
}
}
}   // namespace f4m_141ca9c00

// @f4 0x141ca9cf0
// BSCurrent::ActionArray::GetIndex   bscurrent.cpp:411
namespace f4m_141ca9d00 {
extern "C" unsigned int BSCurrent_Action_Size[];

namespace BSCurrent
{
class Velocities
{
public:
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities
{
public:
    enum TYPE
    {
        kDefault = 0,
        kSphere = 1,
        kCapsule = 2,
        kPlane = 3
    };

    __m128 ParamA;

    TYPE GetType() const
    {
        int iType;
        _mm_store_ss(reinterpret_cast<float*>(&iType), _mm_load_ss(&ParamA.m128_f32[3]));
        return static_cast<TYPE>(iType);
    }

    unsigned int GetSize() const
    {
        return BSCurrent_Action_Size[GetType()];
    }
};

class ActionArray
{
public:
    __m128* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;

    Action* GetFirst() const
    {
        return uiEffectiveSize ? reinterpret_cast<Action*>(pBuffer) : nullptr;
    }

    Action* GetNext(Action* apAction) const
    {
        __m128* pNext = reinterpret_cast<__m128*>(apAction) + apAction->GetSize();
        __m128* pEnd = pBuffer + uiEffectiveSize;
        return (pNext < pEnd) ? reinterpret_cast<Action*>(pNext) : nullptr;
    }

    unsigned int GetIndex(Action* apAction) const;
};
}

// src: PC_PDB_2019 0x141ca9d00
unsigned int BSCurrent::ActionArray::GetIndex(BSCurrent::Action* apAction) const
{
    unsigned int uiIndex = 0;
    unsigned int uiResult = static_cast<unsigned int>(-1);
    Action* pCurr = GetFirst();
    while (pCurr != nullptr)
    {
        if (pCurr == apAction)
        {
            uiResult = uiIndex;
            break;
        }
        ++uiIndex;
        pCurr = GetNext(pCurr);
    }
    return uiResult;
}
}   // namespace f4m_141ca9d00

// @f4 0x141ca9d70
// BSCurrent::ActionArray::GetFirstActionOfType   bscurrent.cpp:440
namespace f4m_141ca9d80 {
// Size of each BSCurrent::Action::TYPE in __m128 units (initialized data: { 3, 3, 4, 4 }).
extern unsigned int BSCurrent_Action_Size[4];

namespace BSCurrent {

class Velocities {
public:
    __m128 vUnknown00;
    __m128 vUnknown10;
};

class Action : public Velocities {
public:
    enum TYPE {
    };

    TYPE GetType() const {
        float fW = ParamA.m128_f32[3];
        return *reinterpret_cast<const TYPE*>(&fW);
    }

    unsigned int GetSize() const {
        union {
            float f;
            TYPE e;
        } kW;
        kW.f = ParamA.m128_f32[3];
        return BSCurrent_Action_Size[kW.e];
    }

    __m128 ParamA;
};

class ActionArray {
public:
    Action* GetFirstActionOfType(Action::TYPE aeType, Action* apStartAt) const;

    Action* GetNext(Action* apAction) const {
        __m128* pNext = reinterpret_cast<__m128*>(apAction) + apAction->GetSize();
        return pNext < pBuffer + uiEffectiveSize ? reinterpret_cast<Action*>(pNext) : nullptr;
    }

    __m128* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;
};

// src: PC_PDB_2019 0x141ca9d80
Action* ActionArray::GetFirstActionOfType(Action::TYPE aeType, Action* apStartAt) const {
    Action* pFound = nullptr;
    Action* pAction = uiEffectiveSize ? (apStartAt ? apStartAt : reinterpret_cast<Action*>(pBuffer)) : nullptr;
    while (!pFound && pAction) {
        if (pAction->GetType() == aeType) {
            pFound = pAction;
        }
        pAction = GetNext(pAction);
    }
    return pFound;
}

} // namespace BSCurrent
}   // namespace f4m_141ca9d80

// @f4 0x141ca9e00
// BSCurrent::ActionArray::Remove   bscurrent.cpp:460
namespace f4m_141ca9e10 {
extern const __m128 ZeroC_f; // zero vector
extern unsigned int BSCurrent_Action_Size[]; // record length in 16-byte units, indexed by kind in ParamA.w

namespace BSCurrent {

class Velocities {
public:
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities {
public:
    __m128 ParamA;

    unsigned int Length() const
    {
        int iKind;
        _mm_store_ss(reinterpret_cast<float*>(&iKind), _mm_shuffle_ps(ParamA, ParamA, 0xff));
        return BSCurrent_Action_Size[iKind];
    }
};

class ActionArray {
public:
    void Remove(Action* apAction);

    __m128* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;

private:
    Action* Next(Action* apAction)
    {
        __m128* p = reinterpret_cast<__m128*>(apAction) + apAction->Length();
        return p < pBuffer + uiEffectiveSize ? reinterpret_cast<Action*>(p) : 0;
    }
};

} // namespace BSCurrent

// src: PC_PDB_2019 0x141ca9e10
void BSCurrent::ActionArray::Remove(Action* apAction)
{
    unsigned int uiLength = apAction->Length();
    Action* pNext = Next(apAction);
    while (pNext) {
        __m128* pEnd = pBuffer + uiEffectiveSize;
        __m128* pRaw = reinterpret_cast<__m128*>(pNext) + pNext->Length();
        *apAction = *pNext;
        apAction = Next(apAction);
        pNext = pRaw < pEnd ? reinterpret_cast<Action*>(pRaw) : 0;
    }
    apAction->Linear = ZeroC_f;
    apAction->Angular = ZeroC_f;
    apAction->ParamA = ZeroC_f;
    uiEffectiveSize -= uiLength;
    --uiCount;
}
}   // namespace f4m_141ca9e10

// @f4 0x141ca9f10
// BSCurrent::ActionArray::Do   bscurrent.cpp:334
namespace f4m_141ca9f20 {
extern unsigned BSCurrent_Action_Size[4];

extern const __m128 NegYC;
extern const __m128 FullPercC;
extern const __m128 ZeroC_f;
extern const __m128 x1y1z0w0C_f;
extern const __m128i x0y0z1w0C_f;

namespace DirectX {

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

inline XMVECTOR XMVectorSwizzle(FXMVECTOR V, uint32_t E0, uint32_t E1, uint32_t E2, uint32_t E3)
{
    const uint32_t* aPtr = reinterpret_cast<const uint32_t*>(&V);
    XMVECTOR Result;
    uint32_t* pWork = reinterpret_cast<uint32_t*>(&Result);
    pWork[0] = aPtr[E0];
    pWork[1] = aPtr[E1];
    pWork[2] = aPtr[E2];
    pWork[3] = aPtr[E3];
    return Result;
}

inline XMVECTOR XMVectorSelect(FXMVECTOR V1, FXMVECTOR V2, FXMVECTOR Control)
{
    XMVECTOR vTemp1 = _mm_andnot_ps(Control, V1);
    XMVECTOR vTemp2 = _mm_and_ps(V2, Control);
    return _mm_or_ps(vTemp1, vTemp2);
}

inline XMVECTOR XMVectorLerpV(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR T)
{
    XMVECTOR Length = _mm_sub_ps(V1, V0);
    XMVECTOR Result = _mm_mul_ps(Length, T);
    return _mm_add_ps(Result, V0);
}

}

namespace BSCurrent {

class Velocities {
public:
    __m128 Linear;
    __m128 Angular;
};

class Point {
public:
    __m128 Position;
    __m128 FinalLinear;
    __m128 FinalAngular;

    __forceinline void Finalize(bool abApplied, const Velocities& arVels) {
        using namespace DirectX;
        if (abApplied) {
            XMVECTOR rate = _mm_shuffle_ps(FinalLinear, FinalLinear, 255);
            XMVECTOR linearZero = _mm_cmpeq_ps(arVels.Linear, ZeroC_f);
            XMVECTOR angular;
            _mm_store_ps(angular.m128_f32, arVels.Angular);
            XMVECTOR angularZero = _mm_cmpeq_ps(angular, ZeroC_f);
            XMVECTOR linearDelta = _mm_mul_ps(_mm_sub_ps(arVels.Linear, FinalLinear), rate);
            _mm_store_ps(FinalLinear.m128_f32, XMVectorSelect(linearDelta, ZeroC_f, linearZero));
            XMVECTOR angularDelta = _mm_mul_ps(_mm_sub_ps(angular, FinalAngular), rate);
            _mm_store_ps(FinalAngular.m128_f32, XMVectorSelect(angularDelta, ZeroC_f, angularZero));
        } else {
            FinalLinear = ZeroC_f;
            FinalAngular = ZeroC_f;
        }
    }
};

class Action : public Velocities {
    __m128 ParamA[1];

    bool SphereVsPoint(const Point& arPoint, __m128& arResult) const;
    bool CapsuleVsPoint(const Point& arPoint, __m128& arResult) const;
    bool PlaneVsPoint(const Point& arPoint, __m128& arResult) const;

    __forceinline void Apply(Velocities& arDest, const __m128& arRes) const
    {
        using namespace DirectX;

        XMVECTOR ang = Angular;
        XMVECTOR lin = Linear;
        XMVECTOR xy = _mm_and_ps(arRes, x1y1z0w0C_f);
        XMVECTOR weight = _mm_shuffle_ps(ang, ang, 0xff);
        XMVECTOR swapped = XMVectorSwizzle(xy, 1, 0, 2, 3);

        XMVECTOR t = XMVectorLerpV(weight, FullPercC, arRes);
        t = _mm_shuffle_ps(t, t, 0xaa);
        XMVECTOR rest = _mm_sub_ps(FullPercC, t);

        XMVECTOR zeroW = _mm_cmpeq_ps(_mm_shuffle_ps(lin, lin, 0xff), ZeroC_f);
        XMVECTOR keep = _mm_castsi128_ps(_mm_or_si128(x0y0z1w0C_f, _mm_castps_si128(zeroW)));
        lin = _mm_mul_ps(lin, t);

        XMVECTOR rotated = _mm_mul_ps(swapped, NegYC);
        XMVECTOR sum = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(lin, lin, 0), rotated),
                                  _mm_mul_ps(_mm_shuffle_ps(lin, lin, 0x55), xy));
        XMVECTOR priorAngular;
        _mm_store_ps(priorAngular.m128_f32, arDest.Angular);
        XMVECTOR selected = XMVectorSelect(sum, lin, keep);
        arDest.Linear = _mm_add_ps(selected, _mm_mul_ps(arDest.Linear, rest));
        arDest.Angular = _mm_add_ps(_mm_mul_ps(priorAngular, rest), _mm_mul_ps(t, ang));
    }

public:
    int GetType() const {
        union {
            float component;
            int type;
        } value;
        value.component = ParamA[0].m128_f32[3];
        return value.type;
    }

    __forceinline bool TestAndApply(const Point& arPoint, Velocities& arAccum) const {
        __m128 res;
        bool applied;
        switch (GetType()) {
        case 1:
            applied = SphereVsPoint(arPoint, res);
            break;
        case 2:
            applied = CapsuleVsPoint(arPoint, res);
            break;
        case 3:
            applied = PlaneVsPoint(arPoint, res);
            break;
        default:
            arAccum.Linear = _mm_add_ps(arAccum.Linear, Linear);
            arAccum.Angular = _mm_add_ps(arAccum.Angular, Angular);
            return true;
        }
        if (applied)
            Apply(arAccum, res);
        return applied;
    }
};

class ActionArray {
    __m128* pBuffer;
    unsigned uiBufferSize;
    unsigned uiEffectiveSize;
    unsigned uiCount;

    const Action* Next(const Action* action) const {
        const __m128* next = reinterpret_cast<const __m128*>(action) + BSCurrent_Action_Size[action->GetType()];
        return next < pBuffer + uiEffectiveSize ? reinterpret_cast<const Action*>(next) : 0;
    }
public:
    bool Do(Point& arPoint) const;
};

// src: PC_PDB_2019 0x141ca9f20
bool ActionArray::Do(Point& arPoint) const
{
    Velocities accum;
    accum.Linear = ZeroC_f;
    accum.Angular = ZeroC_f;
    bool applied = false;
    const Action* action = reinterpret_cast<const Action*>(pBuffer);
    for (unsigned remaining = uiCount; remaining-- && action; action = Next(action))
        applied |= action->TestAndApply(arPoint, accum);
    arPoint.Finalize(applied, accum);
    return applied;
}
}
}   // namespace f4m_141ca9f20

// @f4 0x141caa480
// DirectX::XMVectorPermute   directxmathvector.inl:1294
namespace f4m_141caa490 {
// src: PC_PDB_2019 0x141caa490
// Out-of-line copy of the DirectXMath (Windows 8 SDK) portable permute path.

namespace DirectX {

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

XMVECTOR XMVectorPermute(FXMVECTOR V1, FXMVECTOR V2, uint32_t PermuteX, uint32_t PermuteY, uint32_t PermuteZ, uint32_t PermuteW)
{
    const uint32_t* aPtr[2];
    aPtr[0] = (const uint32_t*)(&V1);
    aPtr[1] = (const uint32_t*)(&V2);

    XMVECTOR Result;
    uint32_t* pWork = (uint32_t*)(&Result);

    const uint32_t i0 = PermuteX & 3;
    const uint32_t vi0 = PermuteX >> 2;
    pWork[0] = aPtr[vi0][i0];

    const uint32_t i1 = PermuteY & 3;
    const uint32_t vi1 = PermuteY >> 2;
    pWork[1] = aPtr[vi1][i1];

    const uint32_t i2 = PermuteZ & 3;
    const uint32_t vi2 = PermuteZ >> 2;
    pWork[2] = aPtr[vi2][i2];

    const uint32_t i3 = PermuteW & 3;
    const uint32_t vi3 = PermuteW >> 2;
    pWork[3] = aPtr[vi3][i3];

    return Result;
}

} // namespace DirectX
}   // namespace f4m_141caa490
