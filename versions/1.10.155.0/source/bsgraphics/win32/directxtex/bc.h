#pragma once

namespace DirectX { class HDRColorA; class INTColor; class LDRColorA; struct INTEndPntPair; struct LDREndPntPair; }

namespace DirectX {

enum BC_FLAGS {
    BC_FLAGS_NONE,
    BC_FLAGS_DITHER_RGB = 0x10000,
    BC_FLAGS_DITHER_A = 0x20000,
    BC_FLAGS_UNIFORM = 0x40000,
};

class LDRColorA {
public:
    LDRColorA(unsigned char _r, unsigned char _g, unsigned char _b, unsigned char _a);
    LDRColorA();
    unsigned char & operator[](unsigned __int64 uElement);
    const unsigned char & operator[](unsigned __int64 uElement) const;
    static void InterpolateRGB(const DirectX::LDRColorA & c0, const DirectX::LDRColorA & c1, unsigned __int64 wc, unsigned __int64 wcprec, DirectX::LDRColorA & out);
    static void InterpolateA(const DirectX::LDRColorA & c0, const DirectX::LDRColorA & c1, unsigned __int64 wa, unsigned __int64 waprec, DirectX::LDRColorA & out);
    static void Interpolate(const DirectX::LDRColorA & c0, const DirectX::LDRColorA & c1, unsigned __int64 wc, unsigned __int64 wa, unsigned __int64 wcprec, unsigned __int64 waprec, DirectX::LDRColorA & out);
    unsigned char r;  // 0x0
    unsigned char g;  // 0x1
    unsigned char b;  // 0x2
    unsigned char a;  // 0x3
};

class HDRColorA {
public:
    HDRColorA(const DirectX::LDRColorA & c);
    HDRColorA(const DirectX::HDRColorA & c);
    HDRColorA(float _r, float _g, float _b, float _a);
    HDRColorA();
    DirectX::HDRColorA operator+(const DirectX::HDRColorA & c) const;
    DirectX::HDRColorA operator-(const DirectX::HDRColorA & c) const;
    float operator*(const DirectX::HDRColorA & f) const;
    DirectX::HDRColorA operator*(float f) const;
    DirectX::HDRColorA operator/(float) const;
    DirectX::HDRColorA & operator+=(const DirectX::HDRColorA & c);
    DirectX::HDRColorA & operator-=(const DirectX::HDRColorA &);
    DirectX::HDRColorA & operator*=(float f);
    DirectX::HDRColorA & operator/=(float);
    DirectX::HDRColorA & Clamp(float fMin, float fMax);
    DirectX::LDRColorA ToLDRColorA() const;
    float r;  // 0x0
    float g;  // 0x4
    float b;  // 0x8
    float a;  // 0xc
};

struct LDREndPntPair {
    DirectX::LDRColorA A;  // 0x0
    DirectX::LDRColorA B;  // 0x4
};

struct D3DX_BC1 {
    unsigned short rgb[2];  // 0x0
    unsigned int bitmap;  // 0x4
};

struct D3DX_BC2 {
    unsigned int bitmap[2];  // 0x0
    DirectX::D3DX_BC1 bc1;  // 0x8
};

struct D3DX_BC3 {
    unsigned char alpha[2];  // 0x0
    unsigned char bitmap[6];  // 0x2
    DirectX::D3DX_BC1 bc1;  // 0x8
};

class INTColor {
public:
    INTColor(const DirectX::INTColor & c);
    INTColor(int nr, int ng, int nb);
    INTColor();
    DirectX::INTColor operator-(const DirectX::INTColor &) const;
    DirectX::INTColor & operator+=(const DirectX::INTColor & c) {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }
    DirectX::INTColor & operator-=(const DirectX::INTColor & c) {
        r -= c.r;
        g -= c.g;
        b -= c.b;
        return *this;
    }
    DirectX::INTColor & operator&=(const DirectX::INTColor & c) {
        r &= c.r;
        g &= c.g;
        b &= c.b;
        return *this;
    }
    int & operator[](unsigned char i);
    void Set(const DirectX::HDRColorA & c, bool bSigned);
    DirectX::INTColor & Clamp(int iMin, int iMax);
    DirectX::INTColor & SignExtend(const DirectX::LDRColorA & Prec);
    void ToF16(unsigned short * aF16, bool bSigned) const;
private:
    static int F16ToINT(const unsigned short & f, bool bSigned);
    static unsigned short INT2F16(int input, bool bSigned);
public:
    int r;  // 0x0
    int g;  // 0x4
    int b;  // 0x8
};

struct INTEndPntPair {
    DirectX::INTColor A;  // 0x0
    DirectX::INTColor B;  // 0xc
};

template <int T>
class CBits {
    // TODO GetBit: DEPENDENT GetBit(DEPENDENT &)
    // TODO GetBits: DEPENDENT GetBits(DEPENDENT &, DEPENDENT)
    // TODO SetBit: DEPENDENT SetBit(DEPENDENT &, DEPENDENT)
    // TODO SetBits: DEPENDENT SetBits(DEPENDENT &, DEPENDENT, DEPENDENT)
    // TODO m_uBits: its type differs between instantiations, such as ?
};

class D3DX_BC6H : private DirectX::CBits<16> {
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
        DirectX::D3DX_BC6H::EField m_eField;  // 0x0
        unsigned char m_uBit;  // 0x1
    };
    struct ModeInfo {
        unsigned char uMode;  // 0x0
        unsigned char uPartitions;  // 0x1
        bool bTransformed;  // 0x2
        unsigned char uIndexPrec;  // 0x3
        DirectX::LDRColorA RGBAPrec[2][2];  // 0x4
    };
    struct EncodeParams {
        EncodeParams(const DirectX::HDRColorA * const aOriginal, bool bSignedFormat);
        float fBestErr;  // 0x0
        const bool bSigned;  // 0x4
        unsigned char uMode;  // 0x5
        unsigned char uShape;  // 0x6
        const DirectX::HDRColorA * const aHDRPixels;  // 0x8
        DirectX::INTEndPntPair aUnqEndPts[32][2];  // 0x10
        DirectX::INTColor aIPixels[16];  // 0x610
    };
    void Decode(bool bSigned, DirectX::HDRColorA * pOut) const;
    void Encode(bool bSigned, const DirectX::HDRColorA * const pIn);
private:
    static int Quantize(int iValue, int prec, bool bSigned);
    static int Unquantize(int comp, unsigned char uBitsPerComp, bool bSigned);
    static int FinishUnquantize(int comp, bool bSigned);
    static bool EndPointsFit(const DirectX::D3DX_BC6H::EncodeParams * pEP, const DirectX::INTEndPntPair * aEndPts);
    void GeneratePaletteQuantized(const DirectX::D3DX_BC6H::EncodeParams * pEP, const DirectX::INTEndPntPair & endPts, DirectX::INTColor * aPalette) const;
    float MapColorsQuantized(const DirectX::D3DX_BC6H::EncodeParams * pEP, const DirectX::INTColor * aColors, unsigned __int64 np, const DirectX::INTEndPntPair & endPts) const;
    float PerturbOne(const DirectX::D3DX_BC6H::EncodeParams * pEP, const DirectX::INTColor * aColors, unsigned __int64 np, unsigned char ch, const DirectX::INTEndPntPair & oldEndPts, DirectX::INTEndPntPair & newEndPts, float fOldErr, int do_b) const;
    void OptimizeOne(const DirectX::D3DX_BC6H::EncodeParams * pEP, const DirectX::INTColor * aColors, unsigned __int64 np, float aOrgErr, const DirectX::INTEndPntPair & aOrgEndPts, DirectX::INTEndPntPair & aOptEndPts) const;
    void OptimizeEndPoints(const DirectX::D3DX_BC6H::EncodeParams * pEP, const float * aOrgErr, const DirectX::INTEndPntPair * aOrgEndPts, DirectX::INTEndPntPair * aOptEndPts) const;
    static void SwapIndices(const DirectX::D3DX_BC6H::EncodeParams * pEP, DirectX::INTEndPntPair * aEndPts, unsigned __int64 * aIndices);
    void AssignIndices(const DirectX::D3DX_BC6H::EncodeParams * pEP, const DirectX::INTEndPntPair * aEndPts, unsigned __int64 * aIndices, float * aTotErr) const;
    void QuantizeEndPts(const DirectX::D3DX_BC6H::EncodeParams * pEP, DirectX::INTEndPntPair * aQntEndPts) const;
    void EmitBlock(const DirectX::D3DX_BC6H::EncodeParams * pEP, const DirectX::INTEndPntPair * aEndPts, const unsigned __int64 * aIndices);
    void Refine(DirectX::D3DX_BC6H::EncodeParams * pEP);
    static void GeneratePaletteUnquantized(const DirectX::D3DX_BC6H::EncodeParams * pEP, unsigned __int64 uRegion, DirectX::INTColor * aPalette);
    float MapColors(const DirectX::D3DX_BC6H::EncodeParams * pEP, unsigned __int64 uRegion, unsigned __int64 np, const unsigned __int64 * auIndex) const;
    float RoughMSE(DirectX::D3DX_BC6H::EncodeParams * pEP) const;
    static const DirectX::D3DX_BC6H::ModeDescriptor ms_aDesc[0][82];
    static const DirectX::D3DX_BC6H::ModeInfo ms_aInfo[0];
    static const int ms_aModeToInfo[0];
};

class D3DX_BC7 : private DirectX::CBits<16> {
public:
    struct ModeInfo {
        unsigned char uPartitions;  // 0x0
        unsigned char uPartitionBits;  // 0x1
        unsigned char uPBits;  // 0x2
        unsigned char uRotationBits;  // 0x3
        unsigned char uIndexModeBits;  // 0x4
        unsigned char uIndexPrec;  // 0x5
        unsigned char uIndexPrec2;  // 0x6
        DirectX::LDRColorA RGBAPrec;  // 0x7
        DirectX::LDRColorA RGBAPrecWithP;  // 0xb
    };
    struct EncodeParams {
        EncodeParams(const DirectX::HDRColorA * const aOriginal);
        unsigned char uMode;  // 0x0
        DirectX::LDREndPntPair aEndPts[64][3];  // 0x1
        DirectX::LDRColorA aLDRPixels[16];  // 0x601
        const DirectX::HDRColorA * const aHDRPixels;  // 0x648
    };
    void Decode(DirectX::HDRColorA * pOut) const;
    void Encode(const DirectX::HDRColorA * const pIn);
private:
    static DirectX::LDRColorA Quantize(const DirectX::LDRColorA & c, const DirectX::LDRColorA & RGBAPrec);
    static unsigned char Quantize(unsigned char c, unsigned char RGBAPrec);
    static DirectX::LDRColorA Unquantize(const DirectX::LDRColorA & c, const DirectX::LDRColorA & RGBAPrec);
    static unsigned char Unquantize(unsigned char c, unsigned __int64 RGBAPrec);
    void GeneratePaletteQuantized(const DirectX::D3DX_BC7::EncodeParams * pEP, unsigned __int64 uIndexMode, const DirectX::LDREndPntPair & endPts, DirectX::LDRColorA * aPalette) const;
    float PerturbOne(const DirectX::D3DX_BC7::EncodeParams * pEP, const DirectX::LDRColorA * aColors, unsigned __int64 np, unsigned __int64 uIndexMode, unsigned __int64 ch, const DirectX::LDREndPntPair & oldEndPts, DirectX::LDREndPntPair & newEndPts, float fOldErr, unsigned char do_b) const;
    void Exhaustive(const DirectX::D3DX_BC7::EncodeParams * pEP, const DirectX::LDRColorA * aColors, unsigned __int64 np, unsigned __int64 uIndexMode, unsigned __int64 ch, float & fOrgErr, DirectX::LDREndPntPair & optEndPt) const;
    void OptimizeOne(const DirectX::D3DX_BC7::EncodeParams * pEP, const DirectX::LDRColorA * aColors, unsigned __int64 np, unsigned __int64 uIndexMode, float fOrgErr, const DirectX::LDREndPntPair & org, DirectX::LDREndPntPair & opt) const;
    void OptimizeEndPoints(const DirectX::D3DX_BC7::EncodeParams * pEP, unsigned __int64 uShape, unsigned __int64 uIndexMode, const float * afOrgErr, const DirectX::LDREndPntPair * aOrgEndPts, DirectX::LDREndPntPair * aOptEndPts) const;
    void AssignIndices(const DirectX::D3DX_BC7::EncodeParams * pEP, unsigned __int64 uShape, unsigned __int64 uIndexMode, DirectX::LDREndPntPair * endPts, unsigned __int64 * aIndices, unsigned __int64 * aIndices2, float * afTotErr) const;
    void EmitBlock(const DirectX::D3DX_BC7::EncodeParams * pEP, unsigned __int64 uShape, unsigned __int64 uRotation, unsigned __int64 uIndexMode, const DirectX::LDREndPntPair * aEndPts, const unsigned __int64 * aIndex, const unsigned __int64 * aIndex2);
    float Refine(const DirectX::D3DX_BC7::EncodeParams * pEP, unsigned __int64 uShape, unsigned __int64 uRotation, unsigned __int64 uIndexMode);
    float MapColors(const DirectX::D3DX_BC7::EncodeParams * pEP, const DirectX::LDRColorA * aColors, unsigned __int64 np, unsigned __int64 uIndexMode, const DirectX::LDREndPntPair & endPts, float fMinErr) const;
    static float RoughMSE(DirectX::D3DX_BC7::EncodeParams * pEP, unsigned __int64 uShape, unsigned __int64 uIndexMode);
    static const DirectX::D3DX_BC7::ModeInfo ms_aInfo[0];
};

}  // namespace DirectX
