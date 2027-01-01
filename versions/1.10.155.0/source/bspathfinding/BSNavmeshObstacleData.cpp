#include "bshavok/bhknpcollisionobject.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

BSNavmeshObstacleData::BSNavmeshObstacleData() : iLastUpdateTime(0), SourceFormID(0xFFFFFFFF), SourceScale(1.0f), bActive(true),
                                             bExterior(true), bExternallyControlled(false) {}
