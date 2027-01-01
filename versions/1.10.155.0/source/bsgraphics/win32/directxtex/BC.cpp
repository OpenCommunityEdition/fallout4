#include "f4_common.h"
#include <f4_common.h>
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x141d56280
// DirectX::D3DXEncodeBC3   bc.cpp:934
namespace f4m_141d56290 {

// src: PC_PDB_2019 0x141d56290
// src: DirectXTex jan2013 BC.cpp, D3DXEncodeBC3 (MIT licence, Microsoft Corporation)

namespace DirectX
{

class HDRColorA
{
public:
    float r, g, b, a;

    HDRColorA() {}
    HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
};

struct D3DX_BC1
{
    uint16_t    rgb[2];
    uint32_t    bitmap;
};

struct D3DX_BC3
{
    uint8_t     alpha[2];
    uint8_t     bitmap[6];
    D3DX_BC1    bc1;
};

}

extern const size_t pSteps6_f[6];   // pSteps6
extern const size_t pSteps8_f[8];   // pSteps8
void DirectX_EncodeBC1(DirectX::D3DX_BC1* pBC, const DirectX::HDRColorA* pColor, bool bColorKey, float alphaRef, unsigned long flags);   // EncodeBC1
void DirectX_OptimizeAlpha(float* pX, float* pY, const float* pPoints, size_t cSteps);   // OptimizeAlpha<false>

namespace DirectX
{

void D3DXEncodeBC3(unsigned char *pBC, const __m128 *pColor, unsigned long flags)
{

    HDRColorA Color[16];
    for(size_t i = 0; i < 16; ++i)
    {
        _mm_storeu_ps( reinterpret_cast<float*>( &Color[i] ), pColor[i] );
    }

    D3DX_BC3 *pBC3 = reinterpret_cast<D3DX_BC3 *>(pBC);

    // Quantize block to A8, using Floyd Stienberg error diffusion.  This 
    // increases the chance that colors will map directly to the quantized 
    // axis endpoints.
    float fAlpha[16];
    float fError[16];

    float fMinAlpha = Color[0].a;
    float fMaxAlpha = Color[0].a;

    if (flags & 0x20000)
        { memset(fError, 0x00, 8 * sizeof(float)); memset(fError + 8, 0x00, 8 * sizeof(float)); }

    for(size_t i = 0; i < 16; ++i)
    {
        float fAlph = Color[i].a;
        if (flags & 0x20000)
            fAlph += fError[i];

        fAlpha[i] = static_cast<int32_t>(fAlph * 255.0f + 0.5f) * (1.0f / 255.0f);

        if(fAlpha[i] < fMinAlpha)
            fMinAlpha = fAlpha[i];
        else if(fAlpha[i] > fMaxAlpha)
            fMaxAlpha = fAlpha[i];
    
        if (flags & 0x20000)
        {
            float fDiff = fAlph - fAlpha[i];

            if(3 != (i & 3))
            {
                fError[i + 1] += fDiff * (7.0f / 16.0f);
            }

            if(i < 12)
            {
                if(i & 3)
                    fError[i + 3] += fDiff * (3.0f / 16.0f);

                fError[i + 4] += fDiff * (5.0f / 16.0f);

                if(3 != (i & 3))
                {
                    fError[i + 5] += fDiff * (1.0f / 16.0f);
                }
            }
        }
    }

    // RGB part
    DirectX_EncodeBC1(&pBC3->bc1, Color, false, 0.f, flags);

    // Alpha part
    if(1.0f == fMinAlpha)
    {
        pBC3->alpha[0] = 0xff;
        pBC3->alpha[1] = 0xff;
        memset(pBC3->bitmap, 0x00, 6);
        return;
    }

    // Optimize and Quantize Min and Max values
    size_t uSteps = ((0.0f == fMinAlpha) || (1.0f == fMaxAlpha)) ? 6 : 8;

    float fAlphaA, fAlphaB;
    DirectX_OptimizeAlpha(&fAlphaA, &fAlphaB, fAlpha, uSteps);

    uint8_t bAlphaA = (uint8_t) static_cast<int32_t>(fAlphaA * 255.0f + 0.5f);
    uint8_t bAlphaB = (uint8_t) static_cast<int32_t>(fAlphaB * 255.0f + 0.5f);

    fAlphaA = (float) bAlphaA * (1.0f / 255.0f);
    fAlphaB = (float) bAlphaB * (1.0f / 255.0f);

    // Setup block
    if((8 == uSteps) && (bAlphaA == bAlphaB))
    {
        pBC3->alpha[0] = bAlphaA;
        pBC3->alpha[1] = bAlphaB;
        memset(pBC3->bitmap, 0x00, 6);
        return;
    }


    const size_t *pSteps;
    float fStep[8];

    if(6 == uSteps)
    {
        pBC3->alpha[0] = bAlphaA;
        pBC3->alpha[1] = bAlphaB;

        fStep[0] = fAlphaA;
        fStep[1] = fAlphaB;

        for(size_t i = 1; i < 5; ++i)
            fStep[i + 1] = (fStep[0] * (5 - i) + fStep[1] * i) * (1.0f / 5.0f);

        fStep[6] = 0.0f;
        fStep[7] = 1.0f;

        pSteps = pSteps6_f;
    }
    else
    {
        pBC3->alpha[0] = bAlphaB;
        pBC3->alpha[1] = bAlphaA;

        fStep[0] = fAlphaB;
        fStep[1] = fAlphaA;

        for(size_t i = 1; i < 7; ++i)
            fStep[i + 1] = (fStep[0] * (7 - i) + fStep[1] * i) * (1.0f / 7.0f);

        pSteps = pSteps8_f;
    }

    // Encode alpha bitmap
    float fSteps = (float) (uSteps - 1);
    float fScale = (fStep[0] != fStep[1]) ? (fSteps / (fStep[1] - fStep[0])) : 0.0f;

    if (flags & 0x20000)
        { memset(fError, 0x00, 8 * sizeof(float)); memset(fError + 8, 0x00, 8 * sizeof(float)); }

    for(size_t iSet = 0; iSet < 2; iSet++)
    {
        uint32_t dw = 0;

        size_t iMin = iSet * 8;
        size_t iLim = iMin + 8;

        for(size_t i = iMin; i < iLim; ++i)
        {
            float fAlph = Color[i].a;
            if (flags & 0x20000)
                fAlph += fError[i];
            float fDot = (fAlph - fStep[0]) * fScale;

            uint32_t iStep;
            if(fDot <= 0.0f)
                iStep = ((6 == uSteps) && (fAlph <= fStep[0] * 0.5f)) ? 6 : 0;
            else if(fDot >= fSteps)
                iStep = ((6 == uSteps) && (fAlph >= (fStep[1] + 1.0f) * 0.5f)) ? 7 : 1;
            else
                iStep = static_cast<uint32_t>( pSteps[static_cast<size_t>(fDot + 0.5f)] );

            dw = (iStep << 21) | (dw >> 3);

            if (flags & 0x20000)
            {
                float fDiff = (fAlph - fStep[iStep]);

                if(3 != (i & 3))
                    fError[i + 1] += fDiff * (7.0f / 16.0f);

                if(i < 12)
                {
                    if(i & 3)
                        fError[i + 3] += fDiff * (3.0f / 16.0f);

                    fError[i + 4] += fDiff * (5.0f / 16.0f);

                    if(3 != (i & 3))
                        fError[i + 5] += fDiff * (1.0f / 16.0f);
                }
            }
        }

        pBC3->bitmap[0 + iSet * 3] = ((uint8_t *) &dw)[0];
        pBC3->bitmap[1 + iSet * 3] = ((uint8_t *) &dw)[1];
        pBC3->bitmap[2 + iSet * 3] = ((uint8_t *) &dw)[2];
    }
}
}
}   // namespace f4m_141d56290

// @f4 0x141d56da0
// DirectX::OptimizeRGB   bc.cpp:71
namespace f4m_141d56db0 {
// src: DirectXTex BC.cpp, OptimizeRGB (Microsoft).
/*
The MIT License (MIT)

Copyright (c) 2015 Microsoft Corp

Permission is hereby granted, free of charge, to any person obtaining a copy of this 
software and associated documentation files (the "Software"), to deal in the Software 
without restriction, including without limitation the rights to use, copy, modify, 
merge, publish, distribute, sublicense, and/or sell copies of the Software, and to 
permit persons to whom the Software is furnished to do so, subject to the following 
conditions: 

The above copyright notice and this permission notice shall be included in all copies 
or substantial portions of the Software.  

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, 
INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A 
PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT 
HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF 
CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE 
OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

class HDRColorA {
public:
    float r, g, b, a;
    HDRColorA() {}
    HDRColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    HDRColorA(const HDRColorA& color) : r(color.r), g(color.g), b(color.b), a(color.a) {}
};

extern const float pC3_f[];
extern const float pD3_f[];
extern const float pC4_f[];
extern const float pD4_f[];
extern const HDRColorA g_Luminance_f;

void DirectX_OptimizeRGB(HDRColorA *pX, HDRColorA *pY,
                        const HDRColorA *pPoints, size_t cSteps, uint32_t flags)
{
    static const float fEpsilon = (0.25f / 64.0f) * (0.25f / 64.0f);

    const float *pC = (3 == cSteps) ? pC3_f : pC4_f;
    const float *pD = (3 == cSteps) ? pD3_f : pD4_f;

    // Find Min and Max points, as starting point
    HDRColorA X = (flags & 0x40000) ? HDRColorA(1.f, 1.f, 1.f, 1.f) : g_Luminance_f;
    HDRColorA Y = HDRColorA(0.0f, 0.0f, 0.0f, 1.0f);

    for(size_t iPoint = 0; iPoint < 16; iPoint++)
    {
        if(pPoints[iPoint].r < X.r)
            X.r = pPoints[iPoint].r;

        if(pPoints[iPoint].g < X.g)
            X.g = pPoints[iPoint].g;

        if(pPoints[iPoint].b < X.b)
            X.b = pPoints[iPoint].b;

        if(pPoints[iPoint].r > Y.r)
            Y.r = pPoints[iPoint].r;

        if(pPoints[iPoint].g > Y.g)
            Y.g = pPoints[iPoint].g;

        if(pPoints[iPoint].b > Y.b)
            Y.b = pPoints[iPoint].b;
    }

    // Diagonal axis
    HDRColorA AB;

    AB.r = Y.r - X.r;
    AB.g = Y.g - X.g;
    AB.b = Y.b - X.b;

    float fAB = AB.r * AB.r + AB.g * AB.g + AB.b * AB.b;

    // Single color block.. no need to root-find
    if(fAB < FLT_MIN)
    {
        pX->r = X.r; pX->g = X.g; pX->b = X.b;
        pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
        return;
    }

    // Try all four axis directions, to determine which diagonal best fits data
    float fABInv = 1.0f / fAB;

    HDRColorA Dir;
    Dir.r = AB.r * fABInv;
    Dir.g = AB.g * fABInv;
    Dir.b = AB.b * fABInv;

    HDRColorA Mid;
    Mid.r = (X.r + Y.r) * 0.5f;
    Mid.g = (X.g + Y.g) * 0.5f;
    Mid.b = (X.b + Y.b) * 0.5f;

    float fDir[4];
    fDir[0] = fDir[1] = fDir[2] = fDir[3] = 0.0f;

    for(size_t iPoint = 0; iPoint < 16; iPoint++)
    {
        HDRColorA Pt;
        Pt.r = (pPoints[iPoint].r - Mid.r) * Dir.r;
        Pt.g = (pPoints[iPoint].g - Mid.g) * Dir.g;
        Pt.b = (pPoints[iPoint].b - Mid.b) * Dir.b;

        float f;

        f = Pt.r + Pt.g + Pt.b;
        fDir[0] += f * f;

        f = Pt.r + Pt.g - Pt.b;
        fDir[1] += f * f;

        f = Pt.r - Pt.g + Pt.b;
        fDir[2] += f * f;

        f = Pt.r - Pt.g - Pt.b;
        fDir[3] += f * f;
    }

    float fDirMax = fDir[0];
    size_t  iDirMax = 0;

    for(size_t iDir = 1; iDir < 4; iDir++)
    {
        if(fDir[iDir] > fDirMax)
        {
            fDirMax = fDir[iDir];
            iDirMax = iDir;
        }
    }

    if(iDirMax & 2)
    {
        float f = X.g; X.g = Y.g; Y.g = f;
    }

    if(iDirMax & 1)
    {
        float f = X.b; X.b = Y.b; Y.b = f;
    }

    // Two color block.. no need to root-find
    if(fAB < 1.0f / 4096.0f)
    {
        pX->r = X.r; pX->g = X.g; pX->b = X.b;
        pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
        return;
    }

    // Use Newton's Method to find local minima of sum-of-squares error.
    float fSteps = (float) (cSteps - 1);

    for(size_t iIteration = 0; iIteration < 8; iIteration++)
    {
        // Calculate new steps
        HDRColorA pSteps[4];

        for(size_t iStep = 0; iStep < cSteps; iStep++)
        {
            pSteps[iStep].r = X.r * pC[iStep] + Y.r * pD[iStep];
            pSteps[iStep].g = X.g * pC[iStep] + Y.g * pD[iStep];
            pSteps[iStep].b = X.b * pC[iStep] + Y.b * pD[iStep];
        }

        // Calculate color direction
        Dir.r = Y.r - X.r;
        Dir.g = Y.g - X.g;
        Dir.b = Y.b - X.b;

        float fLen = (Dir.r * Dir.r + Dir.g * Dir.g + Dir.b * Dir.b);

        if(fLen < (1.0f / 4096.0f))
            break;

        float fScale = fSteps / fLen;

        Dir.r *= fScale;
        Dir.g *= fScale;
        Dir.b *= fScale;

        // Evaluate function, and derivatives
        float d2X, d2Y;
        HDRColorA dX, dY;
        d2X = d2Y = dX.r = dX.g = dX.b = dY.r = dY.g = dY.b = 0.0f;

        for(size_t iPoint = 0; iPoint < 16; iPoint++)
        {
            float fDot = (pPoints[iPoint].r - X.r) * Dir.r + 
                         (pPoints[iPoint].g - X.g) * Dir.g + 
                         (pPoints[iPoint].b - X.b) * Dir.b;

            size_t iStep;
            if(fDot >= fSteps)
                iStep = cSteps - 1;
            else
                iStep = static_cast<size_t>(fDot + 0.5f);

            HDRColorA Diff;
            Diff.r = pSteps[iStep].r - pPoints[iPoint].r;
            Diff.g = pSteps[iStep].g - pPoints[iPoint].g;
            Diff.b = pSteps[iStep].b - pPoints[iPoint].b;

            float fC = pC[iStep] * (1.0f / 8.0f);
            float fD = pD[iStep] * (1.0f / 8.0f);

            d2X  += fC * pC[iStep];
            dX.r += fC * Diff.r;
            dX.g += fC * Diff.g;
            dX.b += fC * Diff.b;

            d2Y  += fD * pD[iStep];
            dY.r += fD * Diff.r;
            dY.g += fD * Diff.g;
            dY.b += fD * Diff.b;
        }

        // Move endpoints
        if(d2X > 0.0f)
        {
            float f = -1.0f / d2X;

            X.r += dX.r * f;
            X.g += dX.g * f;
            X.b += dX.b * f;
        }

        if(d2Y > 0.0f)
        {
            float f = -1.0f / d2Y;

            Y.r += dY.r * f;
            Y.g += dY.g * f;
            Y.b += dY.b * f;
        }

        if((dX.r * dX.r < fEpsilon) && (dX.g * dX.g < fEpsilon) && (dX.b * dX.b < fEpsilon) &&
           (dY.r * dY.r < fEpsilon) && (dY.g * dY.g < fEpsilon) && (dY.b * dY.b < fEpsilon))
        {
            break;
        }
    }

    pX->r = X.r; pX->g = X.g; pX->b = X.b;
    pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
}
}   // namespace f4m_141d56db0

// @f4 0x141d58030
// DirectX::EncodeBC1   bc.cpp:377
#pragma push_macro("NDEBUG")
namespace f4m_141d58040 {
#define NDEBUG

namespace DirectX
{
    // src: DirectXTex (November 2012), BC.h
    const size_t NUM_PIXELS_PER_BLOCK = 16;

    enum BC_FLAGS
    {
        BC_FLAGS_NONE       = 0x0,
        BC_FLAGS_DITHER_RGB = 0x10000,  // Enables dithering for RGB colors for BC1-3
        BC_FLAGS_DITHER_A   = 0x20000,  // Enables dithering for Alpha channel for BC1-3
        BC_FLAGS_UNIFORM    = 0x40000,  // By default, uses perceptual weighting for BC1-3; this flag makes it a uniform weighting
    };

    class HDRColorA
    {
    public:
        float r, g, b, a;

    public:
        HDRColorA() {}
        HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
        HDRColorA(const HDRColorA& c) : r(c.r), g(c.g), b(c.b), a(c.a) {}
    };

    inline HDRColorA* HDRColorALerp(HDRColorA* pOut, const HDRColorA* pC1, const HDRColorA* pC2, float s)
    {
        pOut->r = pC1->r + s * (pC2->r - pC1->r);
        pOut->g = pC1->g + s * (pC2->g - pC1->g);
        pOut->b = pC1->b + s * (pC2->b - pC1->b);
        pOut->a = pC1->a + s * (pC2->a - pC1->a);
        return pOut;
    }

    // BC1/DXT1 compression (4 bits per texel)
    struct D3DX_BC1
    {
        uint16_t rgb[2];    // 565 colors
        uint32_t bitmap;    // 2bpp rgb bitmap
    };
}

using DirectX::HDRColorA;

extern const HDRColorA g_Luminance_f;   // g_Luminance (BC.cpp file-static)
extern const HDRColorA g_LuminanceInv_f;   // g_LuminanceInv (BC.cpp file-static)
// Q14: EncodeBC1's function-local `static const size_t pSteps3[] = { 0, 2, 1 };` and
// `static const size_t pSteps4[] = { 0, 2, 3, 1 };`, referenced by address.
extern const size_t pSteps3_f[3];
extern const size_t pSteps4_f[4];

namespace DirectX
{
    // DirectX::OptimizeRGB (BC.cpp file-static): finds the two endpoints of the colour axis by a 6D root search.
    static void DirectX_OptimizeRGB(HDRColorA* pX, HDRColorA* pY, const HDRColorA* pPoints, size_t cSteps, DWORD flags)
    {
        static const float fEpsilon = (0.25f / 64.0f) * (0.25f / 64.0f);
        static const float pC3[] = { 2.0f/2.0f, 1.0f/2.0f, 0.0f/2.0f };
        static const float pD3[] = { 0.0f/2.0f, 1.0f/2.0f, 2.0f/2.0f };
        static const float pC4[] = { 3.0f/3.0f, 2.0f/3.0f, 1.0f/3.0f, 0.0f/3.0f };
        static const float pD4[] = { 0.0f/3.0f, 1.0f/3.0f, 2.0f/3.0f, 3.0f/3.0f };

        const float *pC = (3 == cSteps) ? pC3 : pC4;
        const float *pD = (3 == cSteps) ? pD3 : pD4;

        // Find Min and Max points, as starting point
        HDRColorA X = (flags & BC_FLAGS_UNIFORM) ? HDRColorA(1.f, 1.f, 1.f, 1.f) : g_Luminance_f;
        HDRColorA Y = HDRColorA(0.0f, 0.0f, 0.0f, 1.0f);

        for(size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++)
        {
            {
                if(pPoints[iPoint].r < X.r)
                    X.r = pPoints[iPoint].r;

                if(pPoints[iPoint].g < X.g)
                    X.g = pPoints[iPoint].g;

                if(pPoints[iPoint].b < X.b)
                    X.b = pPoints[iPoint].b;

                if(pPoints[iPoint].r > Y.r)
                    Y.r = pPoints[iPoint].r;

                if(pPoints[iPoint].g > Y.g)
                    Y.g = pPoints[iPoint].g;

                if(pPoints[iPoint].b > Y.b)
                    Y.b = pPoints[iPoint].b;
            }
        }

        // Diagonal axis
        HDRColorA AB;

        AB.r = Y.r - X.r;
        AB.g = Y.g - X.g;
        AB.b = Y.b - X.b;

        float fAB = AB.r * AB.r + AB.g * AB.g + AB.b * AB.b;

        // Single color block.. no need to root-find
        if(fAB < FLT_MIN)
        {
            pX->r = X.r; pX->g = X.g; pX->b = X.b;
            pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
            return;
        }

        // Try all four axis directions, to determine which diagonal best fits data
        float fABInv = 1.0f / fAB;

        HDRColorA Dir;
        Dir.r = AB.r * fABInv;
        Dir.g = AB.g * fABInv;
        Dir.b = AB.b * fABInv;

        HDRColorA Mid;
        Mid.r = (X.r + Y.r) * 0.5f;
        Mid.g = (X.g + Y.g) * 0.5f;
        Mid.b = (X.b + Y.b) * 0.5f;

        float fDir[4];
        fDir[0] = fDir[1] = fDir[2] = fDir[3] = 0.0f;


        for(size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++)
        {
            HDRColorA Pt;
            Pt.r = (pPoints[iPoint].r - Mid.r) * Dir.r;
            Pt.g = (pPoints[iPoint].g - Mid.g) * Dir.g;
            Pt.b = (pPoints[iPoint].b - Mid.b) * Dir.b;

            float f;

            f = Pt.r + Pt.g + Pt.b;
            fDir[0] += f * f;

            f = Pt.r + Pt.g - Pt.b;
            fDir[1] += f * f;

            f = Pt.r - Pt.g + Pt.b;
            fDir[2] += f * f;

            f = Pt.r - Pt.g - Pt.b;
            fDir[3] += f * f;
        }

        float fDirMax = fDir[0];
        size_t  iDirMax = 0;

        for(size_t iDir = 1; iDir < 4; iDir++)
        {
            if(fDir[iDir] > fDirMax)
            {
                fDirMax = fDir[iDir];
                iDirMax = iDir;
            }
        }

        if(iDirMax & 2)
        {
            float f = X.g; X.g = Y.g; Y.g = f;
        }

        if(iDirMax & 1)
        {
            float f = X.b; X.b = Y.b; Y.b = f;
        }


        // Two color block.. no need to root-find
        if(fAB < 1.0f / 4096.0f)
        {
            pX->r = X.r; pX->g = X.g; pX->b = X.b;
            pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
            return;
        }


        // Use Newton's Method to find local minima of sum-of-squares error.
        float fSteps = (float) (cSteps - 1);

        for(size_t iIteration = 0; iIteration < 8; iIteration++)
        {
            // Calculate new steps
            HDRColorA pSteps[4];

            for(size_t iStep = 0; iStep < cSteps; iStep++)
            {
                pSteps[iStep].r = X.r * pC[iStep] + Y.r * pD[iStep];
                pSteps[iStep].g = X.g * pC[iStep] + Y.g * pD[iStep];
                pSteps[iStep].b = X.b * pC[iStep] + Y.b * pD[iStep];
            }


            // Calculate color direction
            Dir.r = Y.r - X.r;
            Dir.g = Y.g - X.g;
            Dir.b = Y.b - X.b;

            float fLen = (Dir.r * Dir.r + Dir.g * Dir.g + Dir.b * Dir.b);

            if(fLen < (1.0f / 4096.0f))
                break;

            float fScale = fSteps / fLen;

            Dir.r *= fScale;
            Dir.g *= fScale;
            Dir.b *= fScale;


            // Evaluate function, and derivatives
            float d2X, d2Y;
            HDRColorA dX, dY;
            d2X = d2Y = dX.r = dX.g = dX.b = dY.r = dY.g = dY.b = 0.0f;

            for(size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++)
            {
                float fDot = (pPoints[iPoint].r - X.r) * Dir.r + 
                             (pPoints[iPoint].g - X.g) * Dir.g + 
                             (pPoints[iPoint].b - X.b) * Dir.b;


                size_t iStep;
                if(fDot <= 0.0f)
                    iStep = 0;
                if(fDot >= fSteps)
                    iStep = cSteps - 1;
                else
                    iStep = static_cast<size_t>(fDot + 0.5f);


                HDRColorA Diff;
                Diff.r = pSteps[iStep].r - pPoints[iPoint].r;
                Diff.g = pSteps[iStep].g - pPoints[iPoint].g;
                Diff.b = pSteps[iStep].b - pPoints[iPoint].b;

                float fC = pC[iStep] * (1.0f / 8.0f);
                float fD = pD[iStep] * (1.0f / 8.0f);

                d2X  += fC * pC[iStep];
                dX.r += fC * Diff.r;
                dX.g += fC * Diff.g;
                dX.b += fC * Diff.b;

                d2Y  += fD * pD[iStep];
                dY.r += fD * Diff.r;
                dY.g += fD * Diff.g;
                dY.b += fD * Diff.b;
            }


            // Move endpoints
            if(d2X > 0.0f)
            {
                float f = -1.0f / d2X;

                X.r += dX.r * f;
                X.g += dX.g * f;
                X.b += dX.b * f;
            }

            if(d2Y > 0.0f)
            {
                float f = -1.0f / d2Y;

                Y.r += dY.r * f;
                Y.g += dY.g * f;
                Y.b += dY.b * f;
            }

            if((dX.r * dX.r < fEpsilon) && (dX.g * dX.g < fEpsilon) && (dX.b * dX.b < fEpsilon) &&
               (dY.r * dY.r < fEpsilon) && (dY.g * dY.g < fEpsilon) && (dY.b * dY.b < fEpsilon))
            {
                break;
            }
        }

        pX->r = X.r; pX->g = X.g; pX->b = X.b;
        pY->r = Y.r; pY->g = Y.g; pY->b = Y.b;
    }


    // src: DirectXTex (November 2012), BC.cpp
    inline static void Decode565(HDRColorA* pColor, const uint16_t w565)
    {
        pColor->r = (float)((w565 >> 11) & 31) * (1.0f / 31.0f);
        pColor->g = (float)((w565 >> 5) & 63) * (1.0f / 63.0f);
        pColor->b = (float)((w565 >> 0) & 31) * (1.0f / 31.0f);
        pColor->a = 1.0f;
    }

    inline static uint16_t Encode565(const HDRColorA* pColor)
    {
        HDRColorA Color;

        Color.r = (pColor->r < 0.0f) ? 0.0f : (pColor->r > 1.0f) ? 1.0f : pColor->r;
        Color.g = (pColor->g < 0.0f) ? 0.0f : (pColor->g > 1.0f) ? 1.0f : pColor->g;
        Color.b = (pColor->b < 0.0f) ? 0.0f : (pColor->b > 1.0f) ? 1.0f : pColor->b;

        uint16_t w;

        w = (uint16_t)((static_cast<int32_t>(Color.r * 31.0f + 0.5f) << 11) |
                       (static_cast<int32_t>(Color.g * 63.0f + 0.5f) << 5) |
                       (static_cast<int32_t>(Color.b * 31.0f + 0.5f) << 0));

        return w;
    }

    // DirectX::EncodeBC1 (BC.cpp file-static): encodes 16 pixels as one BC1 block, with optional colour key and
    // dithering.
    // src: PC_PDB_2019 0x141d58040
    void EncodeBC1(D3DX_BC1* pBC, const HDRColorA* pColor, bool bColorKey, float alphaRef, DWORD flags)
    {
        // Determine if we need to colorkey this block
        size_t uSteps;
    
        if (bColorKey)
        {
            size_t uColorKey = 0;

            for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
            {
                if(pColor[i].a < alphaRef)
                    uColorKey++;
            }

            if(NUM_PIXELS_PER_BLOCK == uColorKey)
            {
                pBC->rgb[0] = 0x0000;
                pBC->rgb[1] = 0xffff;
                pBC->bitmap = 0xffffffff;
                return;
            }

            uSteps = (uColorKey > 0) ? 3 : 4;
        }
        else
        {
            uSteps = 4;
        }

        // Quantize block to R56B5, using Floyd Stienberg error diffusion.  This 
        // increases the chance that colors will map directly to the quantized 
        // axis endpoints.
        HDRColorA Color[NUM_PIXELS_PER_BLOCK];
        HDRColorA Error[NUM_PIXELS_PER_BLOCK];

        if (flags & BC_FLAGS_DITHER_RGB)
            memset(Error, 0x00, NUM_PIXELS_PER_BLOCK * sizeof(HDRColorA));

        size_t i;
        for(i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
        {
            HDRColorA Clr;
            Clr.r = pColor[i].r;
            Clr.g = pColor[i].g;
            Clr.b = pColor[i].b;

            if (flags & BC_FLAGS_DITHER_RGB)
            {
                Clr.r += Error[i].r;
                Clr.g += Error[i].g;    
                Clr.b += Error[i].b;
            }

            Color[i].r = (float) static_cast<int32_t>(Clr.r * 31.0f + 0.5f) * (1.0f / 31.0f);
            Color[i].g = (float) static_cast<int32_t>(Clr.g * 63.0f + 0.5f) * (1.0f / 63.0f);
            Color[i].b = (float) static_cast<int32_t>(Clr.b * 31.0f + 0.5f) * (1.0f / 31.0f);

            Color[i].a = 1.0f;

            if (flags & BC_FLAGS_DITHER_RGB)
            {
                HDRColorA Diff;
                Diff.r = Color[i].a * (Clr.r - Color[i].r);
                Diff.g = Color[i].a * (Clr.g - Color[i].g);
                Diff.b = Color[i].a * (Clr.b - Color[i].b);

                if(3 != (i & 3))
                {
                    Error[i + 1].r += Diff.r * (7.0f / 16.0f);
                    Error[i + 1].g += Diff.g * (7.0f / 16.0f);
                    Error[i + 1].b += Diff.b * (7.0f / 16.0f);
                }

                if(i < 12)
                {
                    if(i & 3)
                    {
                        Error[i + 3].r += Diff.r * (3.0f / 16.0f);
                        Error[i + 3].g += Diff.g * (3.0f / 16.0f);
                        Error[i + 3].b += Diff.b * (3.0f / 16.0f);
                    }

                    Error[i + 4].r += Diff.r * (5.0f / 16.0f);
                    Error[i + 4].g += Diff.g * (5.0f / 16.0f);
                    Error[i + 4].b += Diff.b * (5.0f / 16.0f);

                    if(3 != (i & 3))
                    {
                        Error[i + 5].r += Diff.r * (1.0f / 16.0f);
                        Error[i + 5].g += Diff.g * (1.0f / 16.0f);
                        Error[i + 5].b += Diff.b * (1.0f / 16.0f);
                    }
                }
            }

            if ( !( flags & BC_FLAGS_UNIFORM ) )
            {
                Color[i].r *= g_Luminance_f.r;
                Color[i].g *= g_Luminance_f.g;
                Color[i].b *= g_Luminance_f.b;
            }
        }

        // Perform 6D root finding function to find two endpoints of color axis.
        // Then quantize and sort the endpoints depending on mode.
        HDRColorA ColorA, ColorB, ColorC, ColorD;

        DirectX_OptimizeRGB(&ColorA, &ColorB, Color, uSteps, flags);

        if ( flags & BC_FLAGS_UNIFORM )
        {
            ColorC = ColorA;
            ColorD = ColorB;
        }
        else
        {
            ColorC.r = ColorA.r * g_LuminanceInv_f.r;
            ColorC.g = ColorA.g * g_LuminanceInv_f.g;
            ColorC.b = ColorA.b * g_LuminanceInv_f.b;

            ColorD.r = ColorB.r * g_LuminanceInv_f.r;
            ColorD.g = ColorB.g * g_LuminanceInv_f.g;
            ColorD.b = ColorB.b * g_LuminanceInv_f.b;
        }

        uint16_t wColorA = Encode565(&ColorC);
        uint16_t wColorB = Encode565(&ColorD);

        if((uSteps == 4) && (wColorA == wColorB))
        {
            pBC->rgb[0] = wColorA;
            pBC->rgb[1] = wColorB;
            pBC->bitmap = 0x00000000;
            return;
        }

        Decode565(&ColorC, wColorA);
        Decode565(&ColorD, wColorB);

        if ( flags & BC_FLAGS_UNIFORM )
        {
            ColorA = ColorC;
            ColorB = ColorD;
        }
        else
        {
            ColorA.r = ColorC.r * g_Luminance_f.r;
            ColorA.g = ColorC.g * g_Luminance_f.g;
            ColorA.b = ColorC.b * g_Luminance_f.b;

            ColorB.r = ColorD.r * g_Luminance_f.r;
            ColorB.g = ColorD.g * g_Luminance_f.g;
            ColorB.b = ColorD.b * g_Luminance_f.b;
        }

        // Calculate color steps
        HDRColorA Step[4];

        if((3 == uSteps) == (wColorA <= wColorB))
        {
            pBC->rgb[0] = wColorA;
            pBC->rgb[1] = wColorB;

            Step[0] = ColorA;
            Step[1] = ColorB;
        }
        else
        {
            pBC->rgb[0] = wColorB;
            pBC->rgb[1] = wColorA;

            Step[0] = ColorB;
            Step[1] = ColorA;
        }

        const size_t *pSteps;

        if(3 == uSteps)
        {
            pSteps = pSteps3_f;

            HDRColorALerp(&Step[2], &Step[0], &Step[1], 0.5f);
        }
        else
        {
            pSteps = pSteps4_f;

            HDRColorALerp(&Step[2], &Step[0], &Step[1], 1.0f / 3.0f);
            HDRColorALerp(&Step[3], &Step[0], &Step[1], 2.0f / 3.0f);
        }

        // Calculate color direction
        HDRColorA Dir;

        Dir.r = Step[1].r - Step[0].r;
        Dir.g = Step[1].g - Step[0].g;
        Dir.b = Step[1].b - Step[0].b;

        float fSteps = (float) (uSteps - 1);
        float fScale = (wColorA != wColorB) ? (fSteps / (Dir.r * Dir.r + Dir.g * Dir.g + Dir.b * Dir.b)) : 0.0f;

        Dir.r *= fScale;
        Dir.g *= fScale;
        Dir.b *= fScale;

        // Encode colors
        uint32_t dw = 0;
        if (flags & BC_FLAGS_DITHER_RGB)
            memset(Error, 0x00, NUM_PIXELS_PER_BLOCK * sizeof(HDRColorA));

        for(i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
        {
            if((3 == uSteps) && (pColor[i].a < alphaRef))
            {
                dw = (3 << 30) | (dw >> 2);
            }
            else
            {
                HDRColorA Clr;
                if ( flags & BC_FLAGS_UNIFORM )
                {
                    Clr.r = pColor[i].r;
                    Clr.g = pColor[i].g;
                    Clr.b = pColor[i].b;
                }
                else
                {
                    Clr.r = pColor[i].r * g_Luminance_f.r;
                    Clr.g = pColor[i].g * g_Luminance_f.g;
                    Clr.b = pColor[i].b * g_Luminance_f.b;
                }

                if (flags & BC_FLAGS_DITHER_RGB)
                {
                    Clr.r += Error[i].r;
                    Clr.g += Error[i].g;
                    Clr.b += Error[i].b;
                }

                float fDot = (Clr.r - Step[0].r) * Dir.r + (Clr.g - Step[0].g) * Dir.g + (Clr.b - Step[0].b) * Dir.b;
                uint32_t iStep;

                if(fDot <= 0.0f)
                    iStep = 0;
                else if(fDot >= fSteps)
                    iStep = 1;
                else
                    iStep = static_cast<uint32_t>( pSteps[static_cast<size_t>(fDot + 0.5f)] );

                dw = (iStep << 30) | (dw >> 2);

                if (flags & BC_FLAGS_DITHER_RGB)
                {
                    HDRColorA Diff;
                    Diff.r = Color[i].a * (Clr.r - Step[iStep].r);
                    Diff.g = Color[i].a * (Clr.g - Step[iStep].g);
                    Diff.b = Color[i].a * (Clr.b - Step[iStep].b);

                    if(3 != (i & 3))
                    {
                        Error[i + 1].r += Diff.r * (7.0f / 16.0f);
                        Error[i + 1].g += Diff.g * (7.0f / 16.0f);
                        Error[i + 1].b += Diff.b * (7.0f / 16.0f);
                    }

                    if(i < 12)
                    {
                        if(i & 3)
                        {
                            Error[i + 3].r += Diff.r * (3.0f / 16.0f);
                            Error[i + 3].g += Diff.g * (3.0f / 16.0f);
                            Error[i + 3].b += Diff.b * (3.0f / 16.0f);
                        }

                        Error[i + 4].r += Diff.r * (5.0f / 16.0f);
                        Error[i + 4].g += Diff.g * (5.0f / 16.0f);
                        Error[i + 4].b += Diff.b * (5.0f / 16.0f);

                        if(3 != (i & 3))
                        {
                            Error[i + 5].r += Diff.r * (1.0f / 16.0f);
                            Error[i + 5].g += Diff.g * (1.0f / 16.0f);
                            Error[i + 5].b += Diff.b * (1.0f / 16.0f);
                        }
                    }
                }
            }
        }

        pBC->bitmap = dw;
    }

}
}   // namespace f4m_141d58040
#pragma pop_macro("NDEBUG")

// @f4 0x141d58cf0
// DirectX::OptimizeAlpha<0>   bc.h:735
namespace f4m_141d58d00 {
// src: PC_PDB_2019 0x141d58d00

namespace DirectX {

extern "C" {
    extern const float DAT_142e3b440[6];
    extern const float DAT_142e3b458[6];
    extern const float DAT_142e3b470[8];
    extern const float DAT_142e3b490[8];
}

// src: PC_PDB_2019 0x141d58d00
template <bool bRange>
void OptimizeAlpha(float* pX, float* pY, const float* pPoints, size_t cSteps) {
    const float* pC = (6 == cSteps) ? DAT_142e3b440 : DAT_142e3b470;
    const float* pD = (6 == cSteps) ? DAT_142e3b458 : DAT_142e3b490;

    const float MAX_VALUE = 1.0f;
    const float MIN_VALUE = bRange ? -1.0f : 0.0f;

    float fX = MAX_VALUE;
    float fY = MIN_VALUE;

    if (8 == cSteps) {
        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            if (pPoints[iPoint] < fX) {
                fX = pPoints[iPoint];
            }
            if (pPoints[iPoint] > fY) {
                fY = pPoints[iPoint];
            }
        }
    } else {
        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            if (pPoints[iPoint] < fX && pPoints[iPoint] > MIN_VALUE) {
                fX = pPoints[iPoint];
            }
            if (pPoints[iPoint] > fY && pPoints[iPoint] < MAX_VALUE) {
                fY = pPoints[iPoint];
            }
        }

        if (fX == fY) {
            fY = MAX_VALUE;
        }
    }

    const float fSteps = static_cast<float>(cSteps - 1);

    for (size_t iIteration = 0; iIteration < 8; ++iIteration) {
        if ((fY - fX) < (1.0f / 256.0f)) {
            break;
        }

        float fScale = fSteps / (fY - fX);

        float pSteps[8];
        for (size_t iStep = 0; iStep < cSteps; ++iStep) {
            pSteps[iStep] = pC[iStep] * fX + pD[iStep] * fY;
        }

        if (6 == cSteps) {
            pSteps[6] = MIN_VALUE;
            pSteps[7] = MAX_VALUE;
        }

        float dX = 0.0f;
        float dY = 0.0f;
        float d2X = 0.0f;
        float d2Y = 0.0f;

        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            float fDot = (pPoints[iPoint] - fX) * fScale;

            size_t iStep;
            if (fDot <= 0.0f) {
                iStep = ((6 == cSteps) && (pPoints[iPoint] <= (fX + MIN_VALUE) * 0.5f)) ? 6 : 0;
            } else if (fDot >= fSteps) {
                iStep = ((6 == cSteps) && (pPoints[iPoint] >= (fY + MAX_VALUE) * 0.5f)) ? 7 : (cSteps - 1);
            } else {
                iStep = static_cast<int>(fDot + 0.5f);
            }

            if (iStep < cSteps) {
                float fDiff = pSteps[iStep] - pPoints[iPoint];

                dX += pC[iStep] * fDiff;
                d2X += pC[iStep] * pC[iStep];

                dY += pD[iStep] * fDiff;
                d2Y += pD[iStep] * pD[iStep];
            }
        }

        if (d2X > 0.0f) {
            fX -= dX / d2X;
        }

        if (d2Y > 0.0f) {
            fY -= dY / d2Y;
        }

        if (fX > fY) {
            float f = fX;
            fX = fY;
            fY = f;
        }

        if ((dX * dX < (1.0f / 64.0f)) && (dY * dY < (1.0f / 64.0f))) {
            break;
        }
    }

    *pX = (fX < MIN_VALUE) ? MIN_VALUE : ((fX > MAX_VALUE) ? MAX_VALUE : fX);
    *pY = (fY < MIN_VALUE) ? MIN_VALUE : ((fY > MAX_VALUE) ? MAX_VALUE : fY);
}

template void OptimizeAlpha<false>(float* pX, float* pY, const float* pPoints, size_t cSteps);

} // namespace DirectX
}   // namespace f4m_141d58d00
