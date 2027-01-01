#include "f4_common.h"
#include <float.h>
#include <stddef.h>
#include <stdint.h>
#include <math.h>

// @f4 0x141d598d0
// DirectX::FindEndPointsBC4U   bc4bc5.cpp:188
namespace f4m_141d598e0 {
extern const float DAT_142e3b440[6];
extern const float DAT_142e3b458[6];

namespace DirectX {

static const size_t NUM_PIXELS_PER_BLOCK = 16;

template <bool bRange>
void OptimizeAlpha(float *pX, float *pY, const float *pPoints, size_t cSteps);

template <bool bRange>
__forceinline void OptimizeAlpha6(float *pX, float *pY, const float *theTexelsU, size_t cSteps) {
  const float MIN_NORM = 0.0f;
  const float MAX_NORM = 1.0f;
  const float *pC = DAT_142e3b440;
  const float *pD = DAT_142e3b458;

  static const float cL[6] = {5.0f / 5.0f, 4.0f / 5.0f, 3.0f / 5.0f, 2.0f / 5.0f, 1.0f / 5.0f, 0.0f / 5.0f};
  static const float dL[6] = {0.0f / 5.0f, 1.0f / 5.0f, 2.0f / 5.0f, 3.0f / 5.0f, 4.0f / 5.0f, 5.0f / 5.0f};
  float fX = MAX_NORM;
  float fY = MIN_NORM;
  for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
    if (theTexelsU[iPoint] < fX && theTexelsU[iPoint] > MIN_NORM)
      fX = theTexelsU[iPoint];
    if (theTexelsU[iPoint] > fY && theTexelsU[iPoint] < MAX_NORM)
      fY = theTexelsU[iPoint];
  }
  if (fX == fY)
    fY = MAX_NORM;

  const float fSteps = static_cast<float>(cSteps - 1);

  for (size_t iIteration = 0; iIteration < 8; iIteration++) {
    if ((fY - fX) < (1.0f / 256.0f))
      break;

    float fScale = fSteps / (fY - fX);

    float pSteps[8];
    for (size_t iStep = 0; iStep < cSteps; iStep++)
      pSteps[iStep] = cL[iStep] * fX + dL[iStep] * fY;
    pSteps[6] = MIN_NORM;
    pSteps[7] = MAX_NORM;

    float dX = 0.0f;
    float dY = 0.0f;
    float d2X = 0.0f;
    float d2Y = 0.0f;

    for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
      float fDot = (theTexelsU[iPoint] - fX) * fScale;

      size_t iStep;
      if (fDot <= 0.0f)
        iStep = ((6 == cSteps) && (theTexelsU[iPoint] <= fX * 0.5f)) ? 6 : 0;
      else if (fDot >= fSteps)
        iStep = ((6 == cSteps) && (theTexelsU[iPoint] >= (fY + MAX_NORM) * 0.5f)) ? 7u : (cSteps - 1);
      else
        iStep = static_cast<int>(fDot + 0.5f);

      if (static_cast<size_t>(iStep) < cSteps) {
        float fDiff = pSteps[iStep] - theTexelsU[iPoint];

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

  *pX = (fX < MIN_NORM) ? MIN_NORM : (fX > MAX_NORM) ? MAX_NORM : fX;
  *pY = (fY < MIN_NORM) ? MIN_NORM : (fY > MAX_NORM) ? MAX_NORM : fY;
}

// src: PC_PDB_2019 0x141d598e0
void FindEndPointsBC4U(const float theTexelsU[], uint8_t &endpointU_0, uint8_t &endpointU_1) {
  const float MIN_NORM = 0.0f;
  const float MAX_NORM = 1.0f;

  float fBlockMax = theTexelsU[0];
  float fBlockMin = theTexelsU[0];
  for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i) {
    if (theTexelsU[i] < fBlockMin)
      fBlockMin = theTexelsU[i];
    else if (theTexelsU[i] > fBlockMax)
      fBlockMax = theTexelsU[i];
  }

  if (fBlockMin != MIN_NORM && fBlockMax != MAX_NORM) {
    float fStart, fEnd;
    OptimizeAlpha<false>(&fStart, &fEnd, theTexelsU, 8);
    uint8_t iStart = static_cast<uint8_t>(fStart * 255.0f);
    uint8_t iEnd = static_cast<uint8_t>(fEnd * 255.0f);
    endpointU_0 = iEnd;
    endpointU_1 = iStart;
  } else {
    float fStart, fEnd;
    OptimizeAlpha6<false>(&fStart, &fEnd, theTexelsU, 6);
    uint8_t iEnd = static_cast<uint8_t>(fEnd * 255.0f);
    uint8_t iStart = static_cast<uint8_t>(fStart * 255.0f);
    endpointU_1 = iEnd; endpointU_0 = iStart;
  }
}

} // namespace DirectX
}   // namespace f4m_141d598e0

// @f4 0x141d59f90
// DirectX::FindEndPointsBC4S   bc4bc5.cpp:242
namespace f4m_141d59fa0 {
extern const float DAT_142e3b4e0[6];
extern const float DAT_142e3b4f8[6];

namespace DirectX {

static const size_t NUM_PIXELS_PER_BLOCK = 16;

template <bool bRange>
void OptimizeAlpha(float *pX, float *pY, const float *pPoints, size_t cSteps);

__forceinline int8_t FloatToSNorm(float fVal) {
  if (_isnan(fVal))
    fVal = 0.0f;
  else
    fVal = (fVal > 1.0f) ? 1.0f : (fVal < -1.0f) ? -1.0f : fVal;
  fVal = fVal * 127.0f;
  if (fVal >= 0)
    fVal += 0.5f;
  else
    fVal -= 0.5f;
  return static_cast<int8_t>(fVal);
}

template <bool bRange>
__forceinline void OptimizeAlpha6(float *pX, float *pY, const float *theTexelsU, size_t cSteps) {
  const float MIN_NORM = -1.0f;
  const float MAX_NORM = 1.0f;
  const float *pC = DAT_142e3b4e0;
  const float *pD = DAT_142e3b4f8;

  static const float cL[6] = {5.0f / 5.0f, 4.0f / 5.0f, 3.0f / 5.0f, 2.0f / 5.0f, 1.0f / 5.0f, 0.0f / 5.0f};
  static const float dL[6] = {0.0f / 5.0f, 1.0f / 5.0f, 2.0f / 5.0f, 3.0f / 5.0f, 4.0f / 5.0f, 5.0f / 5.0f};
  float fX = MAX_NORM;
  float fY = MIN_NORM;
  for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
    if (theTexelsU[iPoint] < fX && theTexelsU[iPoint] > MIN_NORM)
      fX = theTexelsU[iPoint];
    if (theTexelsU[iPoint] > fY && theTexelsU[iPoint] < MAX_NORM)
      fY = theTexelsU[iPoint];
  }
  if (fX == fY)
    fY = MAX_NORM;

  const float fSteps = static_cast<float>(cSteps - 1);

  for (size_t iIteration = 0; iIteration < 8; iIteration++) {
    if ((fY - fX) < (1.0f / 256.0f))
      break;

    float fScale = fSteps / (fY - fX);

    float pSteps[8];
    for (size_t iStep = 0; iStep < cSteps; iStep++)
      pSteps[iStep] = cL[iStep] * fX + dL[iStep] * fY;
    pSteps[6] = MIN_NORM;
    pSteps[7] = MAX_NORM;

    float dX = 0.0f;
    float dY = 0.0f;
    float d2X = 0.0f;
    float d2Y = 0.0f;

    for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
      float fDot = (theTexelsU[iPoint] - fX) * fScale;

      size_t iStep;
      if (fDot <= 0.0f)
        iStep = ((6 == cSteps) && (theTexelsU[iPoint] <= fX * 0.5f)) ? 6 : 0;
      else if (fDot >= fSteps)
        iStep = ((6 == cSteps) && (theTexelsU[iPoint] >= (fY + MAX_NORM) * 0.5f)) ? 7u : (cSteps - 1);
      else
        iStep = static_cast<int>(fDot + 0.5f);

      if (static_cast<size_t>(iStep) < cSteps) {
        float fDiff = pSteps[iStep] - theTexelsU[iPoint];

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

  *pX = (fX < MIN_NORM) ? MIN_NORM : (fX > MAX_NORM) ? MAX_NORM : fX;
  *pY = (fY < MIN_NORM) ? MIN_NORM : (fY > MAX_NORM) ? MAX_NORM : fY;
}

// src: PC_PDB_2019 0x141d59fa0
void FindEndPointsBC4S(const float theTexelsU[], int8_t &endpointU_0, int8_t &endpointU_1) {
  const float MIN_NORM = -1.0f;
  const float MAX_NORM = 1.0f;

  float fBlockMax = theTexelsU[0];
  float fBlockMin = theTexelsU[0];
  for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i) {
    if (theTexelsU[i] < fBlockMin)
      fBlockMin = theTexelsU[i];
    else if (theTexelsU[i] > fBlockMax)
      fBlockMax = theTexelsU[i];
  }

  if (fBlockMin != MIN_NORM && fBlockMax != MAX_NORM) {
    float fStart, fEnd;
    OptimizeAlpha<true>(&fStart, &fEnd, theTexelsU, 8);
    int8_t iStart = FloatToSNorm(fStart);
    int8_t iEnd = FloatToSNorm(fEnd);
    endpointU_0 = iEnd;
    endpointU_1 = iStart;
  } else {
    float fStart, fEnd;
    OptimizeAlpha6<true>(&fStart, &fEnd, theTexelsU, 6);
    int8_t iStart = FloatToSNorm(fStart);
    int8_t iEnd = FloatToSNorm(fEnd);
    endpointU_1 = iEnd;
    endpointU_0 = iStart;
  }
}

} // namespace DirectX
}   // namespace f4m_141d59fa0

// @f4 0x141d5a820
// DirectX::FindClosestUNORM   bc4bc5.cpp:316
namespace f4m_141d5a830 {
namespace DirectX
{
    const uint16_t NUM_PIXELS_PER_BLOCK = 16;

    struct BC4_UNORM
    {
        float DecodeFromIndex(size_t uIndex) const;
        void SetIndex(size_t uOffset, size_t uIndex)
        {
            data &= ~((uint64_t) 0x07 << (3*uOffset + 16));
            data |= ((uint64_t) uIndex << (3*uOffset + 16));
        }

        union
        {
            struct
            {
                uint8_t red_0;
                uint8_t red_1;
                uint8_t indices[6];
            };
            uint64_t data;
        };
    };
}

void DirectX_FindClosestUNORM(DirectX::BC4_UNORM* pBC, const float theTexelsU[])
{
    float rGradient[8];
    for (int i = 0; i < 8; ++i)
    {
        rGradient[i] = pBC->DecodeFromIndex(i);
    }
    for (int i = 0; i < DirectX::NUM_PIXELS_PER_BLOCK; ++i)
    {
        size_t uBestIndex = 0;
        float fBestDelta = 100000;
        for (size_t uIndex = 0; uIndex < 8; uIndex++)
        {
            float fCurrentDelta = fabsf(rGradient[uIndex]-theTexelsU[i]);
            if (fCurrentDelta < fBestDelta)
            {
                uBestIndex = uIndex;
                fBestDelta = fCurrentDelta;
            }
        }
        pBC->SetIndex(i, uBestIndex);
    }
}
}   // namespace f4m_141d5a830

// @f4 0x141d5aa10
// DirectX::FindClosestSNORM   bc4bc5.cpp:341
#pragma push_macro("NDEBUG")
namespace f4m_141d5aa20 {
#define NDEBUG
namespace DirectX {
const uint16_t NUM_PIXELS_PER_BLOCK = 16;
struct BC4_SNORM
{
    float DecodeFromIndex(size_t uIndex) const;
    void SetIndex(size_t uOffset, size_t uIndex)
    {
        data &= ~((uint64_t) 0x07 << (3*uOffset + 16));
        data |= ((uint64_t) uIndex << (3*uOffset + 16));
    }

    union
    {
        struct
        {
            int8_t red_0;
            int8_t red_1;
            uint8_t indices[6];
        };
        uint64_t data;
    };
};
void FindClosestSNORM(BC4_SNORM* pBC, const float theTexelsU[]);
// src: PC_PDB_2019 0x141d5aa20
void FindClosestSNORM(BC4_SNORM* pBC, const float theTexelsU[])
{
    float rGradient[8];
    for (int i = 0; i < 8; ++i)
    {
        rGradient[i] = pBC->DecodeFromIndex(i);
    }
    for (int i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        size_t uBestIndex = 0;
        float fBestDelta = 100000;
        for (size_t uIndex = 0; uIndex < 8; uIndex++)
        {
            float fCurrentDelta = fabsf(rGradient[uIndex]-theTexelsU[i]);
            if (fCurrentDelta < fBestDelta)
            {
                uBestIndex = uIndex;
                fBestDelta = fCurrentDelta;
            }
        }
        pBC->SetIndex(i, uBestIndex);
    }
}
}
}   // namespace f4m_141d5aa20
#pragma pop_macro("NDEBUG")

// @f4 0x141d5ac00
// DirectX::OptimizeAlpha<1>   bc.h:735
namespace f4m_141d5ac10 {
// src: PC_PDB_2019 0x141d5ac10

namespace DirectX {

extern "C" {
    extern const float DAT_142e3b4e0[6];
    extern const float DAT_142e3b4f8[6];
    extern const float DAT_142e3b510[8];
    extern const float DAT_142e3b530[8];
}

// src: PC_PDB_2019 0x141d5ac10
template <bool bRange>
void OptimizeAlpha(float* pX, float* pY, const float* pPoints, size_t cSteps) {
    const float* pC = (6 == cSteps) ? DAT_142e3b4e0 : DAT_142e3b510;
    const float* pD = (6 == cSteps) ? DAT_142e3b4f8 : DAT_142e3b530;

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
                iStep = ((6 == cSteps) && (pPoints[iPoint] <= fX * 0.5f)) ? 6 : 0;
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

template void OptimizeAlpha<true>(float* pX, float* pY, const float* pPoints, size_t cSteps);

} // namespace DirectX
}   // namespace f4m_141d5ac10

// @f4 0x141d5b270
// DirectX::BC4_SNORM::DecodeFromIndex   bc4bc5.cpp:109
#pragma push_macro("NDEBUG")
namespace f4m_141d5b280 {
#define NDEBUG
namespace DirectX {
struct BC4_SNORM
{
    float DecodeFromIndex(size_t uIndex) const;

    union
    {
        struct
        {
            int8_t red_0;
            int8_t red_1;
            uint8_t indices[6];
        };
        uint64_t data;
    };
};
// src: PC_PDB_2019 0x141d5b280
float BC4_SNORM::DecodeFromIndex(size_t uIndex) const
{
    int8_t sred_0 = (red_0 == -128)? -127 : red_0;
    int8_t sred_1 = (red_1 == -128)? -127 : red_1;

    if (uIndex == 0)
        return sred_0 / 127.0f;
    if (uIndex == 1)
        return sred_1 / 127.0f;
    float fred_0 = sred_0 / 127.0f;
    float fred_1 = sred_1 / 127.0f;
    if (red_0 > red_1)
    {
        uIndex -= 1;
        return (fred_0 * (7-uIndex) + fred_1 * uIndex) / 7.0f;
    }
    else
    {
        if (uIndex == 6)
            return -1.0f;
        if (uIndex == 7)
            return 1.0f;
        uIndex -= 1;
        return (fred_0 * (5-uIndex) + fred_1 * uIndex) / 5.0f;
    }
}
}
}   // namespace f4m_141d5b280
#pragma pop_macro("NDEBUG")
