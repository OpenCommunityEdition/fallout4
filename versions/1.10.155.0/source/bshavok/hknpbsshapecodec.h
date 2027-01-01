#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"

class hknpBSShapeCodec;
class hknpBody;
class hknpShape;
struct hknpQueryFilterData;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec, BSTSingletonSDMOpStaticBuffer> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBSShapeCodec();
    virtual ~hknpBSShapeCodec();
    virtual void decode(unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
};
