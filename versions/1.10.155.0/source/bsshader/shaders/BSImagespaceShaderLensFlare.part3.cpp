#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x142818b70
// BSImagespaceShaderLensFlare::SetupVisLightData   bsimagespaceshaderlensflare.cpp:412
namespace f4m_142818b80 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    float Length() const { return sqrtf(Dot(*this)); }
    float Unitize() {
        float length = Length();
        if (length > 1.0e-6f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};

struct NiPoint4 {
    float x, y, z, w;
};

struct NiTransform {
    NiPoint4 rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiCamera {
public:
    char pad[0x70];
    NiTransform world;
    bool WorldPtToScreenPt3(const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance) const;
};

class NiLight {
public:
    char pad[0x70];
    NiTransform world;
    char pad2[0x138 - 0xb0];
    float radius;
};

struct BSLensFlareRenderData {
    float radius;
};

class BSLight {
public:
    char pad[0xb8];
    NiLight* spLight;
    char pad2[0x164 - 0xc0];
    unsigned LensFlareLastFrame;
    unsigned LensFlareFrameCount;
    unsigned LensFlareIndex;
    char pad3[0x188 - 0x170];
    BSLensFlareRenderData* pLensFlare;
};

template <class T>
struct BSTArrayIterator {
    T* p;
    BSTArrayIterator(T* q) : p(q) {}
    T operator*() const { return *p; }
    void operator++() { ++p; }
    bool operator!=(const BSTArrayIterator& o) const { return p != o.p; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const {
        T* first = static_cast<T*>(this->data);
        if (!size)
            first = 0;
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(this->data) + size); }
};

extern void* BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
extern unsigned DAT_146722bd8;
extern unsigned DAT_146722bdc;
extern unsigned DAT_146722be0;
extern unsigned DAT_146722be4;
extern BSTArray<BSLight*, BSTArrayHeapAllocator> BSImagespaceShaderLensFlare_SceneLights;
extern NiPoint3 BSImagespaceShaderLensFlare_SunPos;
extern NiColorA DAT_146722c20[16];
extern float DAT_146722d2c;
extern unsigned DAT_146541f88;
extern NiColorA NiColorA_BLACK;
extern float DAT_1438c7b40;

class BSImagespaceShaderLensFlare {
public:
    static void SetupVisLightData(const NiCamera& arCamera);
};

// src: PC_PDB_2019 0x142818b80
void BSImagespaceShaderLensFlare::SetupVisLightData(const NiCamera& arCamera) {
    BSLight* pneedsfreeindex[16];
    NiColorA needsfreeindexcolor[16];
    bool usedIndex[16] = {};
    unsigned needsFreeIndexCount = 0;

    DAT_146722bd8 = 0;
    if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO) {
        NiPoint3 lensFlareOrigin;
        lensFlareOrigin = BSImagespaceShaderLensFlare_SunPos + arCamera.world.translate;
        NiColorA col = NiColorA_BLACK;
        if (DAT_146722d2c > 0.0f && arCamera.WorldPtToScreenPt3(lensFlareOrigin, col.r, col.g, col.b, 1.0e-5f)) {
            NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
            camDir.Unitize();
            NiPoint3 sunDir = BSImagespaceShaderLensFlare_SunPos;
            sunDir.Unitize();
            if (camDir.Dot(sunDir) > 0.0f) {
                col.b = 1.0f;
                col.g = 1.0f - col.g;
                if (DAT_146541f88 == DAT_146722be0 + 1) {
                    ++DAT_146722bdc;
                    usedIndex[DAT_146722be4] = true;
                    DAT_146722c20[DAT_146722be4] = col;
                } else {
                    DAT_146722bdc = 1;
                    pneedsfreeindex[needsFreeIndexCount] = 0;
                    needsfreeindexcolor[needsFreeIndexCount] = col;
                    ++needsFreeIndexCount;
                }
                DAT_146722be0 = DAT_146541f88;
                ++DAT_146722bd8;
            }
        }
    }

    for (BSLight* light : BSImagespaceShaderLensFlare_SceneLights) {
        if (needsFreeIndexCount < 15) {
            NiLight* nl = light->spLight;
            BSLensFlareRenderData* flare = light->pLensFlare;
            NiPoint3 lensFlareOrigin = nl->world.translate;
            NiColorA col = NiColorA_BLACK;
            if (arCamera.WorldPtToScreenPt3(lensFlareOrigin, col.r, col.g, col.b, 1.0e-5f)) {
                NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
                camDir.Unitize();
                NiPoint3 toLight = lensFlareOrigin - arCamera.world.translate;
                float distance = toLight.Length();
                float t = (distance - nl->radius * flare->radius);
                if (!(t > 0.0f))
                    t = 0.0f;
                t = t / DAT_1438c7b40;
                if (!(t < 1.0f))
                    t = 1.0f;
                float fade = 1.0f - t;
                toLight.Unitize();
                if (camDir.Dot(toLight) > 0.0f && fade > 0.0f) {
                    col.g = 1.0f - col.g;
                    if (DAT_146541f88 == light->LensFlareLastFrame + 1) {
                        ++light->LensFlareFrameCount;
                        usedIndex[light->LensFlareIndex] = true;
                        DAT_146722c20[light->LensFlareIndex] = col;
                    } else {
                        light->LensFlareFrameCount = 1;
                        needsfreeindexcolor[needsFreeIndexCount] = col;
                        pneedsfreeindex[needsFreeIndexCount] = light;
                        ++needsFreeIndexCount;
                    }
                    light->LensFlareLastFrame = DAT_146541f88;
                    if (++DAT_146722bd8 > 16)
                        break;
                }
            }
        }
    }

    unsigned freeIndex = 0;
    for (unsigned i = 0; i < needsFreeIndexCount; ++i) {
        unsigned slot;
        do {
            slot = freeIndex++;
        } while (usedIndex[slot] && freeIndex < 16);
        if (freeIndex < 16) {
            BSLight* light = pneedsfreeindex[i];
            if (light) {
                light->LensFlareIndex = freeIndex - 1;
                DAT_146722c20[freeIndex - 1] = needsfreeindexcolor[i];
            } else {
                DAT_146722be4 = freeIndex - 1;
                DAT_146722c20[freeIndex - 1] = needsfreeindexcolor[i];
            }
        } else {
            BSLight* light = pneedsfreeindex[i];
            if (light) {
                light->LensFlareFrameCount = 1;
                light->LensFlareLastFrame = DAT_146541f88 - 10;
            } else {
                DAT_146722bdc = 1;
                DAT_146722be0 = DAT_146541f88 - 10;
            }
        }
    }
}
}   // namespace f4m_142818b80

// @f4 0x142819550
// BSImagespaceShaderLensFlare::SetupLensFlare   bsimagespaceshaderlensflare.cpp:201
namespace f4m_142819560 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    float Length() const { return sqrtf(Dot(*this)); }
    float Unitize() {
        float length = Length();
        if (length > 1.0e-6f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

struct NiColor {
    float r, g, b;
    NiColor() {}
    NiColor(float ar, float ag, float ab) : r(ar), g(ag), b(ab) {}
    NiColor& operator+=(const NiColor& c) { r += c.r; g += c.g; b += c.b; return *this; }
    NiColor& operator-=(const NiColor& c) { r -= c.r; g -= c.g; b -= c.b; return *this; }
    NiColor& operator*=(float f) { r *= f; g *= f; b *= f; return *this; }
};

struct NiPoint4 {
    float x, y, z, w;
};

struct NiTransform {
    NiPoint4 rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiCamera {
public:
    char pad[0x70];
    NiTransform world;
    bool WorldPtToScreenPt3(const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance) const;
};

class NiLight {
public:
    char pad[0x70];
    NiTransform world;
    char pad2[0x12c - 0xb0];
    NiColor diffuse;
    float radius;
};

struct BSLensFlareRenderData {
    float radius;
    float colorLerp;
};

class BSLight {
public:
    char pad[0xa4];
    float spotFalloff;
    char pad1[0xb8 - 0xa8];
    NiLight* spLight;
    char pad2[0x180 - 0xc0];
    unsigned lightType;
    char pad3[0x188 - 0x184];
    BSLensFlareRenderData* pLensFlare;
};

struct SkyLike {
    char pad[0x1f8];
    BSLight* sunLight;
};

class ImageSpaceShaderParam {
public:
    char data[144];
    void SetVertexConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
};

extern BSLensFlareRenderData* BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
extern SkyLike* BSShaderManager_St;
extern NiPoint3 BSImagespaceShaderLensFlare_SunPos;
extern float DAT_146722d2c;
extern float DAT_1438c7a14;
extern float DAT_1438c7b40;
extern NiColor NiColor_WHITE;
extern NiColor DAT_146722d40;
extern unsigned DAT_146541f68;
extern unsigned DAT_146541f6c;

class BSImagespaceShaderLensFlare {
public:
    char pad[0x240];
    ImageSpaceShaderParam Param;
    char pad2[0x348 - 0x240 - 144];
    float fAngle;
    float fLensFlareAlignment;

    bool SetupLensFlare(const NiCamera& arCamera, const BSLight* apLight);
};

static inline NiColor Sub(const NiColor& a, const NiColor& b) {
    NiColor c = a;
    c -= b;
    return c;
}

static inline float Clamp01(float v) {
    if (v > 1.0f)
        v = 1.0f;
    else if (v < 0.0f)
        v = 0.0f;
    return v;
}

// src: PC_PDB_2019 0x142819560
bool BSImagespaceShaderLensFlare::SetupLensFlare(const NiCamera& arCamera, const BSLight* apLight) {
    BSLensFlareRenderData* lensFlare = apLight ? apLight->pLensFlare : BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
    if (!lensFlare)
        return false;

    bool bSun = !apLight;
    if (!apLight)
        apLight = BSShaderManager_St->sunLight;
    NiLight* nl = apLight->spLight;

    NiPoint3 lensFlareOrigin;
    if (bSun) {
        lensFlareOrigin = BSImagespaceShaderLensFlare_SunPos + arCamera.world.translate;
        DAT_1438c7a14 = DAT_146722d2c;
    } else {
        lensFlareOrigin = nl->world.translate;
        DAT_1438c7a14 = 1.0f;
    }

    NiColor kColor = apLight->spLight->diffuse;
    NiColor kDiff;
    kDiff = Sub(kColor, NiColor_WHITE);
    NiColor kRes;
    kRes = NiColor(NiColor_WHITE.r, NiColor_WHITE.g, NiColor_WHITE.b);
    kDiff *= lensFlare->colorLerp;
    kRes += kDiff;
    DAT_146722d40 = kRes;

    float fx, fy, fz;
    if (arCamera.WorldPtToScreenPt3(lensFlareOrigin, fx, fy, fz, 1.0e-5f)) {
        if (bSun)
            fz = 1.0f;

        NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
        camDir.Unitize();

        NiPoint3 dir = bSun ? BSImagespaceShaderLensFlare_SunPos : lensFlareOrigin - arCamera.world.translate;
        if (!bSun) {
            float distance = dir.Length();
            float t = distance - nl->radius * lensFlare->radius;
            if (!(t > 0.0f))
                t = 0.0f;
            t = t / DAT_1438c7b40;
            if (!(t < 1.0f))
                t = 1.0f;
            float fade = 1.0f - t;
            DAT_1438c7a14 = fade;
            if (apLight->lightType == 6) {
                NiPoint3 lightDir(-nl->world.rotate[0].x, -nl->world.rotate[0].y, -nl->world.rotate[0].z);
                dir.Unitize();
                float d = Clamp01(dir.Dot(lightDir));
                float a = Clamp01(apLight->spotFalloff);
                float f = 0.0f;
                if (a < 1.0f)
                    f = Clamp01((1.0f - d) / (1.0f - a));
                DAT_1438c7a14 *= 1.0f - f;
            }
        }

        dir.Unitize();
        float alignment = dir.Dot(camDir);
        fLensFlareAlignment = alignment;
        if (alignment > 0.0f && DAT_1438c7a14 > 0.0f) {
            Param.SetVertexConstant(1, fx, fy, fz, 0.0f);
            float aspect = (float)DAT_146541f68 / (float)DAT_146541f6c;
            fAngle = atan2f((fy - 0.5f) / aspect, fx - 0.5f);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142819560
