#include "bscore/bstarray.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

extern const float DEG_1;

namespace {

const float OBSTACLE_MIN_ANGLE_DELTA = DEG_1 * 5.0f;

}  // namespace

BSNavmeshObstacleData::BSNavmeshObstacleData() : iLastUpdateTime(0), SourceFormID(0xFFFFFFFF), SourceScale(1.0f), bActive(true),
                                             bExterior(true), bExternallyControlled(false) {}

BSNavmeshObstacleData::~BSNavmeshObstacleData() {}

BSNavmeshObstacleCoverData::BSNavmeshObstacleCoverData() : uiFlags(0) {}

BSNavmeshObstacleCoverData::~BSNavmeshObstacleCoverData() {}

void BSNavmeshObstacleCoverData::AddCoverEdge(unsigned int auiEdgeIndex, const BSNavmeshCoverEdge &arCoverEdge) {
    uiFlags |= 1 << auiEdgeIndex;
    CoverEdgeArray.Add(arCoverEdge);
}

const BSNavmeshCoverEdge &BSNavmeshObstacleCoverData::QCoverEdge(unsigned int auiIndex) const {
    return CoverEdgeArray[auiIndex];
}
