#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include <cmath>

// @f4 0x141d216e0
// BSGraphics::State::CalculateCameraViewProj   bsgraphicsstate.cpp:306
namespace f4m_141d216f0 {
class NiFrustum {
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    union {
        __m128 r[4];
        float m[4][4];
    };
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixMultiply(const XMMATRIX &M1, const XMMATRIX &M2);
}

namespace BSGraphics {
class State {
public:
    void CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat,
                                 DirectX::XMMATRIX &aViewProjMat, const NiPoint3 &kWorldDir,
                                 const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                                 const NiFrustum &kFrustum) const;
};

// src: PC_PDB_2019 0x141d216f0
void State::CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat,
                                    DirectX::XMMATRIX &aViewProjMat, const NiPoint3 &kWorldDir,
                                    const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                                    const NiFrustum &kFrustum) const {
    aViewMat.m[0][0] = kWorldRight.x;
    aViewMat.m[0][1] = kWorldUp.x;
    aViewMat.m[0][2] = kWorldDir.x;
    aViewMat.m[0][3] = 0.0f;
    aViewMat.m[1][0] = kWorldRight.y;
    aViewMat.m[1][1] = kWorldUp.y;
    aViewMat.m[1][2] = kWorldDir.y;
    aViewMat.m[1][3] = 0.0f;
    aViewMat.m[2][0] = kWorldRight.z;
    aViewMat.m[2][1] = kWorldUp.z;
    aViewMat.m[2][2] = kWorldDir.z;
    aViewMat.m[2][3] = 0.0f;
    aViewMat.m[3][0] = 0.0f;
    aViewMat.m[3][1] = 0.0f;
    aViewMat.m[3][2] = 0.0f;
    aViewMat.m[3][3] = 1.0f;

    float fRmL = kFrustum.m_fRight - kFrustum.m_fLeft;
    float fRpL = kFrustum.m_fRight + kFrustum.m_fLeft;
    float fTmB = kFrustum.m_fTop - kFrustum.m_fBottom;
    float fTpB = kFrustum.m_fTop + kFrustum.m_fBottom;
    float fInvFmN = 1.0f / (kFrustum.m_fFar - kFrustum.m_fNear);

    if (kFrustum.m_bOrtho) {
        aProjMat.m[0][0] = 2.0f / fRmL;
        aProjMat.m[1][0] = 0.0f;
        aProjMat.m[2][0] = 0.0f;
        aProjMat.m[3][0] = -fRpL / fRmL;
        aProjMat.m[0][1] = 0.0f;
        aProjMat.m[1][1] = 2.0f / fTmB;
        aProjMat.m[2][1] = 0.0f;
        aProjMat.m[3][1] = -fTpB / fTmB;
        aProjMat.m[0][2] = 0.0f;
        aProjMat.m[1][2] = 0.0f;
        aProjMat.m[2][2] = fInvFmN;
        aProjMat.m[3][2] = -(kFrustum.m_fNear * fInvFmN);
        aProjMat.m[0][3] = 0.0f;
        aProjMat.m[1][3] = 0.0f;
        aProjMat.m[2][3] = 0.0f;
        aProjMat.m[3][3] = 1.0f;
    } else {
        aProjMat.m[0][0] = 2.0f / fRmL;
        aProjMat.m[1][0] = 0.0f;
        aProjMat.m[2][0] = -fRpL / fRmL;
        aProjMat.m[3][0] = 0.0f;
        aProjMat.m[0][1] = 0.0f;
        aProjMat.m[1][1] = 2.0f / fTmB;
        aProjMat.m[2][1] = -fTpB / fTmB;
        aProjMat.m[3][1] = 0.0f;
        aProjMat.m[0][2] = 0.0f;
        aProjMat.m[1][2] = 0.0f;
        aProjMat.m[2][2] = kFrustum.m_fFar * fInvFmN;
        aProjMat.m[3][2] = -(kFrustum.m_fNear * kFrustum.m_fFar * fInvFmN);
        aProjMat.m[0][3] = 0.0f;
        aProjMat.m[1][3] = 0.0f;
        aProjMat.m[2][3] = 1.0f;
        aProjMat.m[3][3] = 0.0f;
    }

    aViewProjMat = DirectX::XMMatrixMultiply(aViewMat, aProjMat);
}
}
}   // namespace f4m_141d216f0

// @f4 0x141d22ae0
// BSGraphics::State::Halton   bsgraphicsstate.cpp:475
namespace f4m_141d22af0 {
// Radical inverse (van der Corput) of index in the given base.
float BSGraphics_State_Halton(float base, float index)
{
    float result = 0.0f;
    float step = 1.0f / base;
    float scale = step;
    while (index > 0.0f)
    {
        result += fmodf(index, base) * scale;
        index = floorf(index * step);
        scale *= step;
    }
    return result;
}
}   // namespace f4m_141d22af0

// @f4 0x141d22bc0
// BSGraphics::State::BuildCameraStateData   bsgraphicsstate.cpp:178
namespace f4m_141d22bd0 {
struct CameraPoint {
    float x, y, z;
    CameraPoint& operator=(const CameraPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct CameraAxis {
    float x, y, z, w;
    CameraPoint point() const {
        CameraPoint result = {x, y, z};
        return result;
    }
    __m128 direction() const { return _mm_setr_ps(x, y, z, 0.0f); }
};
struct CameraFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool orthographic;
};
struct Camera {
    char nodeState[0x70];
    CameraAxis rotation[3];
    CameraPoint position;
    char transformState[0x160 - 0xac];
    CameraFrustum frustum;
};
struct Matrix {
    __m128 row[4];
    Matrix& operator=(const Matrix& other) {
        row[0] = other.row[0];
        row[1] = other.row[1];
        row[2] = other.row[2];
        row[3] = other.row[3];
        return *this;
    }
};
struct CameraState {
    float viewport[4], depthRange[2];
    __m128 up, right, direction;
    Matrix view, projection, viewProjection, unjittered;
    Matrix currentUnjittered, previousUnjittered, inverseFirstPerson;
    CameraPoint posAdjust, currentPosAdjust, previousPosAdjust;
    const Camera* referenceCamera;
    bool useJitter;
};
struct GraphicsState {
    unsigned frame;
    float offsetX, offsetY;
    char frameState[0x78 - 12];
    unsigned width, height;
    char screenState[0xa8 - 0x80];
    unsigned taaState;
};
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
extern float DAT_143850cb8, DAT_143850cbc;
extern Matrix DirectX_XMMatrixMultiply(const Matrix&, const Matrix&);
extern void BSGraphics_State_CalculateCameraViewProj(GraphicsState*, Matrix&, Matrix&, Matrix&, const CameraPoint&,
                          const CameraPoint&, const CameraPoint&, const CameraFrustum&);

// src: reasoned from the graphics camera state fields and temporal jitter update.
void UpdateCameraState(GraphicsState* state, CameraState& output, const Camera& camera, bool useJitter) {
    output.up = camera.rotation[1].direction();
    output.right = camera.rotation[2].direction();
    output.direction = camera.rotation[0].direction();
    BSGraphics_State_CalculateCameraViewProj(state, output.view, output.projection, output.viewProjection,
                  camera.rotation[0].point(), camera.rotation[1].point(),
                  camera.rotation[2].point(), camera.frustum);
    output.unjittered = output.viewProjection;
    if (state->taaState && useJitter) {
        Matrix shift = {{DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2,
                         _mm_set_ps(1.0f, 0.0f,
                                    (float(state->height) / floorf(float(state->height) * DAT_143850cbc)) * state->offsetY,
                                    (float(state->width) / floorf(float(state->width) * DAT_143850cb8)) * state->offsetX)}};
        output.projection = DirectX_XMMatrixMultiply(output.projection, shift);
        output.viewProjection = DirectX_XMMatrixMultiply(output.view, output.projection);
    }
    output.posAdjust = camera.position;
    output.referenceCamera = &camera;
    output.useJitter = useJitter;
}
}   // namespace f4m_141d22bd0

// @f4 0x142af67d0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af67e0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af67e0

// @f4 0x142af67f0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af6800 {
extern float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    const float exponentBase = 0.9590659737586975f;
    const float scale = 1.000311017036438f;
    ISQRT_FACTOR_f = (-0.5f / (sqrtf(exponentBase) * exponentBase)) * scale;
}
}   // namespace f4m_142af6800
