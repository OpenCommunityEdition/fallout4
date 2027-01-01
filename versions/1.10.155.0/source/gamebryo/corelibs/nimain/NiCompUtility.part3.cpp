#include "f4_common.h"
#include <float.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1429721f0
// NiCompUtility::GetMinMax   nicomputility.cpp:68
namespace f4m_142972200 {
// NiCompUtility::GetMinMax  // src: PDB 1.10.155
void NiCompUtility_GetMinMax(const float* pfArray, int uiCount, float* pfMin, float* pfMax)
{
    unsigned int uiProcessed = 0;
    *pfMin = FLT_MAX;
    const float* pfBase = pfArray;
    *pfMax = -FLT_MAX;
    unsigned long long ullOffset = uiProcessed;

    if (uiCount >= 4)
    {
        const float* pfBlock = pfArray + 2;
        unsigned int uiBlocks = ((unsigned int)(uiCount - 4) >> 2) + 1;
        size_t uiRemaining = uiBlocks;
        uiProcessed = 4 * uiBlocks;
        ullOffset = 4ULL * uiBlocks;

        do
        {
            if (!(pfBlock[-2] >= *pfMin)) *pfMin = pfBlock[-2];
            if (pfBlock[-2] > *pfMax) *pfMax = pfBlock[-2];
            if (!(pfBlock[-1] >= *pfMin)) *pfMin = pfBlock[-1];
            if (pfBlock[-1] > *pfMax) *pfMax = pfBlock[-1];
            if (!(pfBlock[0] >= *pfMin)) *pfMin = pfBlock[0];
            if (pfBlock[0] > *pfMax) *pfMax = pfBlock[0];
            if (!(pfBlock[1] >= *pfMin)) *pfMin = pfBlock[1];
            if (pfBlock[1] > *pfMax) *pfMax = pfBlock[1];
            pfBlock += 4;
            --uiRemaining;
        } while (uiRemaining != 0);
    }

    if (uiProcessed < (unsigned int)uiCount)
    {
        const float* pfTail = pfBase + ullOffset;
        unsigned int uiTail = (unsigned int)uiCount - uiProcessed;
        size_t uiTailCount = uiTail;
        do
        {
            if (!(*pfTail >= *pfMin)) *pfMin = *pfTail;
            if (*pfTail > *pfMax) *pfMax = *pfTail;
            ++pfTail;
            --uiTailCount;
        } while (uiTailCount != 0);
    }
}
}   // namespace f4m_142972200
