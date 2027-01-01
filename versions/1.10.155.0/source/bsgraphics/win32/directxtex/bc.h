#pragma once
#include <algorithm>
#include <directxmath.h>
#include <directxpackedvector.h>
#include <float.h>

// The block compression of DirectXTex.
namespace DirectX {

const size_t NUM_PIXELS_PER_BLOCK = 16;

const unsigned short F16S_MASK = 0x8000;
const unsigned short F16EM_MASK = 0x7fff;
const unsigned short F16MAX = 0x7bff;

#define SIGN_EXTEND(x, nb) ((((x) & (1 << ((nb)-1))) ? ((~0) << (nb)) : 0) | (x))

const int BC67_WEIGHT_MAX = 64;
const unsigned int BC67_WEIGHT_SHIFT = 6;
const int BC67_WEIGHT_ROUND = 32;

extern const int g_aWeights2[4];
extern const int g_aWeights3[8];
extern const int g_aWeights4[16];

enum BC_FLAGS {
    BC_FLAGS_NONE,
    BC_FLAGS_DITHER_RGB = 0x10000,
    BC_FLAGS_DITHER_A = 0x20000,
    BC_FLAGS_UNIFORM = 0x40000,
};

class LDRColorA {
public:
    unsigned char r, g, b, a;

    LDRColorA() {}
    LDRColorA(unsigned char _r, unsigned char _g, unsigned char _b, unsigned char _a) : r(_r), g(_g), b(_b), a(_a) {}

    const unsigned char &operator[](size_t uElement) const {
        switch (uElement) {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    unsigned char &operator[](size_t uElement) {
        switch (uElement) {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    static void InterpolateRGB(const LDRColorA &c0, const LDRColorA &c1, size_t wc, size_t wcprec, LDRColorA &out) {
        const int *aWeights = nullptr;
        switch (wcprec) {
        case 2: aWeights = g_aWeights2; break;
        case 3: aWeights = g_aWeights3; break;
        case 4: aWeights = g_aWeights4; break;
        default: out.r = out.g = out.b = 0; return;
        }
        out.r = (unsigned char)((unsigned int(c0.r) * unsigned int(BC67_WEIGHT_MAX - aWeights[wc]) +
                                 unsigned int(c1.r) * unsigned int(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
        out.g = (unsigned char)((unsigned int(c0.g) * unsigned int(BC67_WEIGHT_MAX - aWeights[wc]) +
                                 unsigned int(c1.g) * unsigned int(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
        out.b = (unsigned char)((unsigned int(c0.b) * unsigned int(BC67_WEIGHT_MAX - aWeights[wc]) +
                                 unsigned int(c1.b) * unsigned int(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    }

    static void InterpolateA(const LDRColorA &c0, const LDRColorA &c1, size_t wa, size_t waprec, LDRColorA &out) {
        const int *aWeights = nullptr;
        switch (waprec) {
        case 2: aWeights = g_aWeights2; break;
        case 3: aWeights = g_aWeights3; break;
        case 4: aWeights = g_aWeights4; break;
        default: out.a = 0; return;
        }
        out.a = (unsigned char)((unsigned int(c0.a) * unsigned int(BC67_WEIGHT_MAX - aWeights[wa]) +
                                 unsigned int(c1.a) * unsigned int(aWeights[wa]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    }

    static void Interpolate(const LDRColorA &c0, const LDRColorA &c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA &out) {
        InterpolateRGB(c0, c1, wc, wcprec, out);
        InterpolateA(c0, c1, wa, waprec, out);
    }
};

class HDRColorA {
public:
    float r, g, b, a;

    HDRColorA() {}
    HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
    HDRColorA(const HDRColorA &c) : r(c.r), g(c.g), b(c.b), a(c.a) {}
    HDRColorA(const LDRColorA &c) {
        r = float(c.r) * (1.0f / 255.0f);
        g = float(c.g) * (1.0f / 255.0f);
        b = float(c.b) * (1.0f / 255.0f);
        a = float(c.a) * (1.0f / 255.0f);
    }

    HDRColorA operator+(const HDRColorA &c) const { return HDRColorA(r + c.r, g + c.g, b + c.b, a + c.a); }
    HDRColorA operator-(const HDRColorA &c) const { return HDRColorA(r - c.r, g - c.g, b - c.b, a - c.a); }
    HDRColorA operator*(float f) const { return HDRColorA(r * f, g * f, b * f, a * f); }
    HDRColorA operator/(float f) const {
        float fInv = 1.0f / f;
        return HDRColorA(r * fInv, g * fInv, b * fInv, a * fInv);
    }
    float operator*(const HDRColorA &c) const { return r * c.r + g * c.g + b * c.b + a * c.a; }

    HDRColorA &operator+=(const HDRColorA &c) {
        r += c.r;
        g += c.g;
        b += c.b;
        a += c.a;
        return *this;
    }

    HDRColorA &operator-=(const HDRColorA &c) {
        r -= c.r;
        g -= c.g;
        b -= c.b;
        a -= c.a;
        return *this;
    }

    HDRColorA &operator*=(float f) {
        r *= f;
        g *= f;
        b *= f;
        a *= f;
        return *this;
    }

    HDRColorA &operator/=(float f) {
        float fInv = 1.0f / f;
        r *= fInv;
        g *= fInv;
        b *= fInv;
        a *= fInv;
        return *this;
    }

    HDRColorA &Clamp(float fMin, float fMax) {
        r = std::min<float>(fMax, std::max<float>(fMin, r));
        g = std::min<float>(fMax, std::max<float>(fMin, g));
        b = std::min<float>(fMax, std::max<float>(fMin, b));
        a = std::min<float>(fMax, std::max<float>(fMin, a));
        return *this;
    }

    LDRColorA ToLDRColorA() const {
        return LDRColorA((unsigned char)(r + 0.01f), (unsigned char)(g + 0.01f), (unsigned char)(b + 0.01f), (unsigned char)(a + 0.01f));
    }
};

inline HDRColorA *HDRColorALerp(HDRColorA *pOut, const HDRColorA *pC1, const HDRColorA *pC2, float s) {
    pOut->r = pC1->r + s * (pC2->r - pC1->r);
    pOut->g = pC1->g + s * (pC2->g - pC1->g);
    pOut->b = pC1->b + s * (pC2->b - pC1->b);
    pOut->a = pC1->a + s * (pC2->a - pC1->a);
    return pOut;
}

struct LDREndPntPair {
    LDRColorA A;
    LDRColorA B;
};

struct D3DX_BC1 {
    unsigned short rgb[2];
    unsigned int bitmap;
};

struct D3DX_BC2 {
    unsigned int bitmap[2];
    D3DX_BC1 bc1;
};

struct D3DX_BC3 {
    unsigned char alpha[2];
    unsigned char bitmap[6];
    D3DX_BC1 bc1;
};

class INTColor {
public:
    int r, g, b;

    INTColor() {}
    INTColor(int nr, int ng, int nb) : r(nr), g(ng), b(nb) {}
    INTColor(const INTColor &c) : r(c.r), g(c.g), b(c.b) {}

    INTColor operator-(const INTColor &c) const { return INTColor(r - c.r, g - c.g, b - c.b); }

    INTColor &operator+=(const INTColor &c) {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }

    INTColor &operator-=(const INTColor &c) {
        r -= c.r;
        g -= c.g;
        b -= c.b;
        return *this;
    }

    INTColor &operator&=(const INTColor &c) {
        r &= c.r;
        g &= c.g;
        b &= c.b;
        return *this;
    }

    int &operator[](unsigned char i) { return ((int *)this)[i]; }

    void Set(const HDRColorA &c, bool bSigned) {
        PackedVector::XMHALF4 aF16;
        XMVECTOR v = XMLoadFloat4((const XMFLOAT4 *)&c);
        XMStoreHalf4(&aF16, v);
        r = F16ToINT(aF16.x, bSigned);
        g = F16ToINT(aF16.y, bSigned);
        b = F16ToINT(aF16.z, bSigned);
    }

    INTColor &Clamp(int iMin, int iMax) {
        r = std::min<int>(iMax, std::max<int>(iMin, r));
        g = std::min<int>(iMax, std::max<int>(iMin, g));
        b = std::min<int>(iMax, std::max<int>(iMin, b));
        return *this;
    }

    INTColor &SignExtend(const LDRColorA &Prec) {
        r = SIGN_EXTEND(r, Prec.r);
        g = SIGN_EXTEND(g, Prec.g);
        b = SIGN_EXTEND(b, Prec.b);
        return *this;
    }

    void ToF16(PackedVector::HALF aF16[3], bool bSigned) const {
        aF16[0] = INT2F16(r, bSigned);
        aF16[1] = INT2F16(g, bSigned);
        aF16[2] = INT2F16(b, bSigned);
    }

private:
    static int F16ToINT(const PackedVector::HALF &f, bool bSigned) {
        unsigned short input = *((const unsigned short *)&f);
        int out, s;
        if (bSigned) {
            s = input & F16S_MASK;
            input &= F16EM_MASK;
            if (input > F16MAX)
                out = F16MAX;
            else
                out = input;
            out = s ? -out : out;
        } else {
            if (input & F16S_MASK)
                out = 0;
            else
                out = input;
        }
        return out;
    }

    static PackedVector::HALF INT2F16(int input, bool bSigned) {
        PackedVector::HALF h;
        unsigned short out;
        if (bSigned) {
            int s = 0;
            if (input < 0) {
                s = F16S_MASK;
                input = -input;
            }
            out = (unsigned short)(s | input);
        } else {
            out = (unsigned short)input;
        }
        *((unsigned short *)&h) = out;
        return h;
    }
};

struct INTEndPntPair {
    INTColor A;
    INTColor B;
};

// A block as a string of bits.
template <size_t SizeInBytes>
class CBits {
public:
    unsigned char GetBit(size_t &uStartBit) const {
        size_t uIndex = uStartBit >> 3;
        unsigned char ret = (m_uBits[uIndex] >> (uStartBit - (uIndex << 3))) & 0x01;
        uStartBit++;
        return ret;
    }

    unsigned char GetBits(size_t &uStartBit, size_t uNumBits) const {
        if (uNumBits == 0)
            return 0;
        unsigned char ret;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if (uBase + uNumBits > 8) {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            ret = (m_uBits[uIndex] >> uBase) | ((m_uBits[uIndex + 1] & ((1 << uNextIndexBits) - 1)) << uFirstIndexBits);
        } else {
            ret = (m_uBits[uIndex] >> uBase) & ((1 << uNumBits) - 1);
        }
        uStartBit += uNumBits;
        return ret;
    }

    void SetBit(size_t &uStartBit, unsigned char uValue) {
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        m_uBits[uIndex] &= ~(1 << uBase);
        m_uBits[uIndex] |= uValue << uBase;
        uStartBit++;
    }

    void SetBits(size_t &uStartBit, size_t uNumBits, unsigned char uValue) {
        if (uNumBits == 0)
            return;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if (uBase + uNumBits > 8) {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            m_uBits[uIndex] &= ~(((1 << uFirstIndexBits) - 1) << uBase);
            m_uBits[uIndex] |= uValue << uBase;
            m_uBits[uIndex + 1] &= ~((1 << uNextIndexBits) - 1);
            m_uBits[uIndex + 1] |= uValue >> uFirstIndexBits;
        } else {
            m_uBits[uIndex] &= ~(((1 << uNumBits) - 1) << uBase);
            m_uBits[uIndex] |= uValue << uBase;
        }
        uStartBit += uNumBits;
    }

private:
    unsigned char m_uBits[SizeInBytes];
};

class D3DX_BC6H : private CBits<16> {
public:
    enum EField : unsigned char {
        NA,
        M,
        D,
        RW,
        RX,
        RY,
        RZ,
        GW,
        GX,
        GY,
        GZ,
        BW,
        BX,
        BY,
        BZ,
    };
    struct ModeDescriptor {
        D3DX_BC6H::EField m_eField;
        unsigned char m_uBit;
    };
    struct ModeInfo {
        unsigned char uMode;
        unsigned char uPartitions;
        bool bTransformed;
        unsigned char uIndexPrec;
        LDRColorA RGBAPrec[2][2];
    };
    struct EncodeParams {
        EncodeParams(const HDRColorA *const aOriginal, bool bSignedFormat)
            : aHDRPixels(aOriginal), fBestErr(FLT_MAX), bSigned(bSignedFormat) {
            for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
                aIPixels[i].Set(aOriginal[i], bSigned);
        }
        float fBestErr;
        const bool bSigned;
        unsigned char uMode;
        unsigned char uShape;
        const HDRColorA *const aHDRPixels;
        INTEndPntPair aUnqEndPts[32][2];
        INTColor aIPixels[16];
    };
    void Decode(bool bSigned, HDRColorA *pOut) const;
    void Encode(bool bSigned, const HDRColorA *const pIn);
private:
    static int Quantize(int iValue, int prec, bool bSigned);
    static int Unquantize(int comp, unsigned char uBitsPerComp, bool bSigned);
    static int FinishUnquantize(int comp, bool bSigned);
    static bool EndPointsFit(const D3DX_BC6H::EncodeParams *pEP, const INTEndPntPair *aEndPts);
    void GeneratePaletteQuantized(const D3DX_BC6H::EncodeParams *pEP, const INTEndPntPair &endPts, INTColor *aPalette) const;
    float MapColorsQuantized(const D3DX_BC6H::EncodeParams *pEP, const INTColor *aColors, size_t np, const INTEndPntPair &endPts) const;
    float PerturbOne(const D3DX_BC6H::EncodeParams *pEP, const INTColor *aColors, size_t np, unsigned char ch,
                     const INTEndPntPair &oldEndPts, INTEndPntPair &newEndPts, float fOldErr, int do_b) const;
    void OptimizeOne(const D3DX_BC6H::EncodeParams *pEP, const INTColor *aColors, size_t np, float aOrgErr,
                     const INTEndPntPair &aOrgEndPts, INTEndPntPair &aOptEndPts) const;
    void OptimizeEndPoints(const D3DX_BC6H::EncodeParams *pEP, const float *aOrgErr, const INTEndPntPair *aOrgEndPts,
                           INTEndPntPair *aOptEndPts) const;
    static void SwapIndices(const D3DX_BC6H::EncodeParams *pEP, INTEndPntPair *aEndPts, size_t *aIndices);
    void AssignIndices(const D3DX_BC6H::EncodeParams *pEP, const INTEndPntPair *aEndPts, size_t *aIndices, float *aTotErr) const;
    void QuantizeEndPts(const D3DX_BC6H::EncodeParams *pEP, INTEndPntPair *aQntEndPts) const;
    void EmitBlock(const D3DX_BC6H::EncodeParams *pEP, const INTEndPntPair *aEndPts, const size_t *aIndices);
    void Refine(D3DX_BC6H::EncodeParams *pEP);
    static void GeneratePaletteUnquantized(const D3DX_BC6H::EncodeParams *pEP, size_t uRegion, INTColor *aPalette);
    float MapColors(const D3DX_BC6H::EncodeParams *pEP, size_t uRegion, size_t np, const size_t *auIndex) const;
    float RoughMSE(D3DX_BC6H::EncodeParams *pEP) const;
    static const D3DX_BC6H::ModeDescriptor ms_aDesc[][82];
    static const D3DX_BC6H::ModeInfo ms_aInfo[];
    static const int ms_aModeToInfo[];
};

class D3DX_BC7 : private CBits<16> {
public:
    struct ModeInfo {
        unsigned char uPartitions;
        unsigned char uPartitionBits;
        unsigned char uPBits;
        unsigned char uRotationBits;
        unsigned char uIndexModeBits;
        unsigned char uIndexPrec;
        unsigned char uIndexPrec2;
        LDRColorA RGBAPrec;
        LDRColorA RGBAPrecWithP;
    };
    struct EncodeParams {
        EncodeParams(const HDRColorA *const aOriginal) : aHDRPixels(aOriginal) {}
        unsigned char uMode;
        LDREndPntPair aEndPts[64][3];
        LDRColorA aLDRPixels[16];
        const HDRColorA *const aHDRPixels;
    };
    void Decode(HDRColorA *pOut) const;
    void Encode(const HDRColorA *const pIn);
private:
    static unsigned char Quantize(unsigned char comp, unsigned char uPrec) {
        unsigned char rnd = (unsigned char)std::min<unsigned short>(255, unsigned short(comp) + (1 << (7 - uPrec)));
        return rnd >> (8 - uPrec);
    }

    static LDRColorA Quantize(const LDRColorA &c, const LDRColorA &RGBAPrec) {
        LDRColorA q;
        q.r = Quantize(c.r, RGBAPrec.r);
        q.g = Quantize(c.g, RGBAPrec.g);
        q.b = Quantize(c.b, RGBAPrec.b);
        if (RGBAPrec.a)
            q.a = Quantize(c.a, RGBAPrec.a);
        else
            q.a = 255;
        return q;
    }

    static unsigned char Unquantize(unsigned char comp, size_t uPrec) {
        comp = comp << (8 - uPrec);
        return comp | (comp >> uPrec);
    }

    static LDRColorA Unquantize(const LDRColorA &c, const LDRColorA &RGBAPrec) {
        LDRColorA q;
        q.r = Unquantize(c.r, RGBAPrec.r);
        q.g = Unquantize(c.g, RGBAPrec.g);
        q.b = Unquantize(c.b, RGBAPrec.b);
        q.a = RGBAPrec.a > 0 ? Unquantize(c.a, RGBAPrec.a) : 255;
        return q;
    }

    void GeneratePaletteQuantized(const D3DX_BC7::EncodeParams *pEP, size_t uIndexMode, const LDREndPntPair &endPts,
                                  LDRColorA *aPalette) const;
    float PerturbOne(const D3DX_BC7::EncodeParams *pEP, const LDRColorA *aColors, size_t np, size_t uIndexMode, size_t ch,
                     const LDREndPntPair &oldEndPts, LDREndPntPair &newEndPts, float fOldErr, unsigned char do_b) const;
    void Exhaustive(const D3DX_BC7::EncodeParams *pEP, const LDRColorA *aColors, size_t np, size_t uIndexMode, size_t ch, float &fOrgErr,
                    LDREndPntPair &optEndPt) const;
    void OptimizeOne(const D3DX_BC7::EncodeParams *pEP, const LDRColorA *aColors, size_t np, size_t uIndexMode, float fOrgErr,
                     const LDREndPntPair &org, LDREndPntPair &opt) const;
    void OptimizeEndPoints(const D3DX_BC7::EncodeParams *pEP, size_t uShape, size_t uIndexMode, const float *afOrgErr,
                           const LDREndPntPair *aOrgEndPts, LDREndPntPair *aOptEndPts) const;
    void AssignIndices(const D3DX_BC7::EncodeParams *pEP, size_t uShape, size_t uIndexMode, LDREndPntPair *endPts, size_t *aIndices,
                       size_t *aIndices2, float *afTotErr) const;
    void EmitBlock(const D3DX_BC7::EncodeParams *pEP, size_t uShape, size_t uRotation, size_t uIndexMode, const LDREndPntPair *aEndPts,
                   const size_t *aIndex, const size_t *aIndex2);
    float Refine(const D3DX_BC7::EncodeParams *pEP, size_t uShape, size_t uRotation, size_t uIndexMode);
    float MapColors(const D3DX_BC7::EncodeParams *pEP, const LDRColorA *aColors, size_t np, size_t uIndexMode,
                    const LDREndPntPair &endPts, float fMinErr) const;
    static float RoughMSE(D3DX_BC7::EncodeParams *pEP, size_t uShape, size_t uIndexMode);
    static const D3DX_BC7::ModeInfo ms_aInfo[];
};

// Finds the end points of a block of BC4 or BC5 with Newton's method. bRange is for signed values.
template <bool bRange>
void OptimizeAlpha(float *pX, float *pY, const float *pPoints, size_t cSteps) {
    static const float pC6[] = {5.0f / 5.0f, 4.0f / 5.0f, 3.0f / 5.0f, 2.0f / 5.0f, 1.0f / 5.0f, 0.0f / 5.0f};
    static const float pD6[] = {0.0f / 5.0f, 1.0f / 5.0f, 2.0f / 5.0f, 3.0f / 5.0f, 4.0f / 5.0f, 5.0f / 5.0f};
    static const float pC8[] = {7.0f / 7.0f, 6.0f / 7.0f, 5.0f / 7.0f, 4.0f / 7.0f, 3.0f / 7.0f, 2.0f / 7.0f, 1.0f / 7.0f, 0.0f / 7.0f};
    static const float pD8[] = {0.0f / 7.0f, 1.0f / 7.0f, 2.0f / 7.0f, 3.0f / 7.0f, 4.0f / 7.0f, 5.0f / 7.0f, 6.0f / 7.0f, 7.0f / 7.0f};

    const float *pC = (6 == cSteps) ? pC6 : pC8;
    const float *pD = (6 == cSteps) ? pD6 : pD8;

    float MAX_VALUE = 1.0f;
    float MIN_VALUE;
    if (bRange)
        MIN_VALUE = -1.0f;
    else
        MIN_VALUE = 0.0f;

    float fX = MAX_VALUE;
    float fY = MIN_VALUE;

    if (8 == cSteps) {
        for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
            if (pPoints[iPoint] < fX)
                fX = pPoints[iPoint];
            if (pPoints[iPoint] > fY)
                fY = pPoints[iPoint];
        }
    } else {
        for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
            if (pPoints[iPoint] < fX && pPoints[iPoint] > MIN_VALUE)
                fX = pPoints[iPoint];
            if (pPoints[iPoint] > fY && pPoints[iPoint] < MAX_VALUE)
                fY = pPoints[iPoint];
        }
        if (fX == fY)
            fY = MAX_VALUE;
    }

    float fSteps = (float)(cSteps - 1);

    for (size_t iIteration = 0; iIteration < 8; iIteration++) {
        float fScale;
        if ((fY - fX) < (1.0f / 256.0f))
            break;
        fScale = fSteps / (fY - fX);

        float pSteps[8];
        for (size_t iStep = 0; iStep < cSteps; iStep++)
            pSteps[iStep] = pC[iStep] * fX + pD[iStep] * fY;
        if (6 == cSteps) {
            pSteps[6] = MIN_VALUE;
            pSteps[7] = MAX_VALUE;
        }

        float dX = 0.0f;
        float dY = 0.0f;
        float d2X = 0.0f;
        float d2Y = 0.0f;

        for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
            float fDot = (pPoints[iPoint] - fX) * fScale;
            size_t iStep;
            if (fDot <= 0.0f)
                iStep = ((6 == cSteps) && (pPoints[iPoint] <= fX * 0.5f)) ? 6 : 0;
            else if (fDot >= fSteps)
                iStep = ((6 == cSteps) && (pPoints[iPoint] >= (fY + 1.0f) * 0.5f)) ? 7 : (cSteps - 1);
            else
                iStep = static_cast<int>(fDot + 0.5f);

            if (iStep < cSteps) {
                float fDiff = pSteps[iStep] - pPoints[iPoint];
                dX += pC[iStep] * fDiff;
                d2X += pC[iStep] * pC[iStep];
                dY += pD[iStep] * fDiff;
                d2Y += pD[iStep] * pD[iStep];
            }
        }

        if (d2X > 0.0f)
            fX -= dX / d2X;
        if (d2Y > 0.0f)
            fY -= dY / d2Y;

        if (fX > fY) {
            float f = fX;
            fX = fY;
            fY = f;
        }

        if ((dX * dX < (1.0f / 64.0f)) && (dY * dY < (1.0f / 64.0f)))
            break;
    }

    *pX = (fX < MIN_VALUE) ? MIN_VALUE : (fX > MAX_VALUE) ? MAX_VALUE : fX;
    *pY = (fY < MIN_VALUE) ? MIN_VALUE : (fY > MAX_VALUE) ? MAX_VALUE : fY;
}

}  // namespace DirectX
