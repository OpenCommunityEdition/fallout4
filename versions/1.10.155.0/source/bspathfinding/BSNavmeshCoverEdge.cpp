#include <float.h>
#include <math.h>
#include "bscore/bsassert.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#define BS_FILE "BSNavmeshCoverEdge.cpp"
namespace BSNavmeshCoverUtilities { void GetCoverEdgeVertices(const BSNavmesh *, unsigned short, unsigned short, NiPoint3 &, NiPoint3 &); }

const unsigned int BSNavmeshCoverEdgeBase::HEIGHT_GRANULARITY = 1 << BSNavmeshCoverEdgeBase::HEIGHT_MASK.uiGranularity;
const float BSNavmeshCoverEdgeBase::HEIGHT_GRANULARITY_INVERSE = 1.0f / static_cast<float>(BSNavmeshCoverEdgeBase::HEIGHT_GRANULARITY);

const unsigned char BSNavmeshCoverEdgeBase::CONNECTED_HEIGHT_MAX =
    BSNavmeshCoverEdgeBase::CONNECTED_MASK[0].uiMask >> BSNavmeshCoverEdgeBase::CONNECTED_MASK[0].uiShift;

BSNavmeshCoverEdge::BSNavmeshCoverEdge(unsigned short ausLeftVertex, unsigned short ausRightVertex) : uiData(0) {
    usVertexArray[0] = ausLeftVertex;
    usVertexArray[1] = ausRightVertex;
}

void BSNavmeshCoverEdge::SetHeight(unsigned int auiHeight) {
    uiData = auiHeight >> BSNavmeshCoverEdgeBase::HEIGHT_MASK.uiGranularity << BSNavmeshCoverEdgeBase::HEIGHT_MASK.uiPosition | (~BSNavmeshCoverEdgeBase::HEIGHT_MASK.uiMask & uiData);
}

void BSNavmeshCoverEdge::SetData(unsigned int auiData, const BSNavmeshCoverEdgeBase::BitMask &arBitMask) {
    BSASSERT(110, (~arBitMask.uiMask & (auiData << arBitMask.uiPosition)) == 0, "Data is being set incorrectly on BSNavmeshCoverEdge");
    uiData = (~arBitMask.uiMask & uiData) | auiData << arBitMask.uiPosition;
}

unsigned char BSNavmeshCoverEdge::GetCoverHeight(float afHeight, bool abRoundUp, bool abRoundDown) {
    unsigned char ucResult = 255;
    if (afHeight >= 0.0f && afHeight < FLT_MAX) {
        float fvalue = HEIGHT_GRANULARITY_INVERSE * afHeight;
        float fremainder = floorf(fvalue);
        __int64 llHeight;
        if (abRoundUp) {
            if (fvalue - fremainder >= 0.25f)
                llHeight = static_cast<__int64>(ceilf(fvalue));
            else
                llHeight = static_cast<__int64>(fremainder);
        } else if (abRoundDown) {
            if (fvalue - fremainder >= 0.75f)
                llHeight = static_cast<__int64>(ceilf(fvalue));
            else
                llHeight = static_cast<__int64>(fremainder);
        } else {
            llHeight = static_cast<__int64>(fremainder);
        }
        ucResult = BSMIN(static_cast<unsigned int>(llHeight) << HEIGHT_MASK.uiGranularity, HEIGHT_MAX);
    }
    return ucResult;
}

unsigned short BSNavmeshCoverEdge::GetVertexPositionIndex(float afPosition) {
    BSASSERT(157, afPosition >= 0.0f && afPosition <= 1.0f,
        "Position must be between 0.0 and 1.0 in BSNavmeshCoverEdge::GetVertexPositionIndex");
    return static_cast<unsigned short>(static_cast<__int64>(afPosition * 65535.0f));
}

namespace BSNavmeshCoverUtilities {

void GetCoverEdgeVertices(const BSNavmesh *apNavmesh, unsigned short ausCoverEdgeIndex, NiPoint3 &arLeftVertex, NiPoint3 &arRightVertex) {
    GetCoverEdgeVertices(apNavmesh, ausCoverEdgeIndex, ausCoverEdgeIndex, arLeftVertex, arRightVertex);
}

}  // namespace BSNavmeshCoverUtilities
