#include "bscore/bsscraparray.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/navmeshsearchslpoint.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"

NavMeshSearchSLPoint::NavMeshSearchSLPoint(const PathingRequestSafeStraightLine &arRequest,
                                           const BSScrapArray<const BSNavmeshInfo *> &arHighLevelSolution,
                                           const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodeArray) : rCurrentRequest(arRequest),
                                           rBadNodes(arBadNodeArray), rHighLevelSolution(arHighLevelSolution),
                                           fMinValidRadius(arRequest.GetMinDistance() + arRequest.QGoal().QGoalRadius()),
                                           fMaxValidRadius(arRequest.GetMaxDistance() + arRequest.QGoal().QGoalRadius()) {}

NavMeshSearchSLPoint::~NavMeshSearchSLPoint() {}
