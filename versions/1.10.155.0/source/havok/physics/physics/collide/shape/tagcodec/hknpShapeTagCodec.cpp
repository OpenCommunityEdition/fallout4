#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/hknptypes.h"

void hknpShapeTagCodec::overrideInitialFilterData(hknpCollisionQueryType::Enum aeEnum, const hknpBody *apHknpBody,
                                                  const hknpShape *apHknpShape, hknpQueryFilterData *apHknpQueryFilterData) const {}
