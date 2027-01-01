#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"

class hknpBody;
class hknpShape;
struct hknpQueryFilterData;

class hknpNullShapeTagCodec : public hknpShapeTagCodec {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpNullShapeTagCodec);
    hknpNullShapeTagCodec();
    virtual void decode(unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
};
