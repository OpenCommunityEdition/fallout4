#pragma once
#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include <directxmath.h>
#include <float.h>

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiPoint4.h"

class NiPoint4 {
public:
    struct NiPoint4Struct {
        float x;
        float y;
        float z;
        float w;
    };
    NiPoint4(const NiPoint4 &arRhs) { Set(arRhs.v.x, arRhs.v.y, arRhs.v.z, arRhs.v.w); }
    NiPoint4(__m128 arRhs) { _mm_store_ps(m_pt, arRhs); }
    NiPoint4(const NiPoint3 &pt, float fW);
    NiPoint4(float fX, float fY, float fZ, float fW);
    NiPoint4() {}
    bool operator==(const NiPoint4 &pt) const;
    void MakeZero();
    void Set(const NiPoint3 &, float);
    void Set(float fX, float fY, float fZ, float fW);
    bool CloseEnough(const NiPoint4 &aptOther, float afDelta) const {
        return fabsf(v.x - aptOther.v.x) < afDelta && fabsf(v.y - aptOther.v.y) < afDelta && fabsf(v.z - aptOther.v.z) < afDelta &&
               fabsf(v.w - aptOther.v.w) < afDelta;
    }
    void SetVector(float fX, float fY, float fZ);
    void SetVector(const NiPoint3 &pt);
    void SetX(float fX);
    void SetY(float fY);
    void SetZ(float fZ);
    void SetW(float fW);
    float X() const;
    float Y() const;
    float Z() const;
    float W() const;
#ifdef BETAVERSION
    __declspec(noinline) bool IsGood() const { return _finite(v.x) && _finite(v.y) && _finite(v.z) && _finite(v.w); }
#endif
    __m128 QXMVector() const { return _mm_load_ps(m_pt); }
    void SetXMVector(const __m128 &arVector) { _mm_store_ps(m_pt, arVector); }
    operator __m128() const { return _mm_load_ps(m_pt); }
    const NiPoint4 &operator=(const NiPoint4 &arRhs) {
        Set(arRhs.v.x, arRhs.v.y, arRhs.v.z, arRhs.v.w);
        return *this;
    }
    const NiPoint4 &operator=(__m128 arRhs) {
        _mm_store_ps(m_pt, arRhs);
        return *this;
    }

    float &operator[](unsigned int auiIndex) {
        BSASSERT(115, auiIndex < 4, "NiPoint4 index out of range.");
        return m_pt[auiIndex];
    }

    const float &operator[](unsigned int auiIndex) const {
        BSASSERT(108, auiIndex < 4, "NiPoint4 index out of range.");
        return m_pt[auiIndex];
    }

    NiPoint4 operator+(const NiPoint4 &) const;
    NiPoint4 operator-(const NiPoint4 &) const;
    NiPoint4 operator*=(float);
    NiPoint4 operator-=(NiPoint4 &);
    NiPoint4 operator*(float) const;
    static void UnitizeVectors(NiPoint4 *, unsigned int, NiPoint3 *);
    static const NiPoint4 ZERO;
    union {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

#include "gamebryo/corelibs/nimain/nipoint4.inl"
