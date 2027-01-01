#include "havok/physics/physics/collide/shape/tagcodec/null/hknpnullshapetagcodec.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/hknptypes.h"

void hknpNullShapeTagCodec::decode(unsigned short ausValue, hknpCollisionQueryType::Enum aeEnum, const hknpBody *apHknpBody,
                                   const hknpShape *apHknpShape, const hknpShape *apHknpShape2, unsigned int auiValue,
                                   const hknpShape *apHknpShape3, hknpQueryFilterData *apHknpQueryFilterData) const {}
