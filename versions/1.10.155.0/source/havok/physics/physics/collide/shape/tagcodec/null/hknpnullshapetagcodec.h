#pragma once
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"

class hknpBody;
class hknpShape;
struct hknpQueryFilterData;

class hknpNullShapeTagCodec : public hknpShapeTagCodec {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpNullShapeTagCodec();
    virtual void decode(unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
};
