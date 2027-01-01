#pragma once
#include "bscore/bstsingleton.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"

class hknpBSShapeCodec;
class hknpBody;
class hknpShape;
struct hknpQueryFilterData;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec, BSTSingletonSDMOpStaticBuffer> {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSShapeCodec);
    hknpBSShapeCodec() : hknpShapeTagCodec(TYPE_USER) {}
    virtual ~hknpBSShapeCodec() {}
    virtual void decode(unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
};
