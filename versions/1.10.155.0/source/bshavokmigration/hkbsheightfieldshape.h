#pragma once
#include "havok/physics2012/collide/shape/heightfield/hkpheightfieldshape.h"
#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldbasecinfo.h"
#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldshape.h"

class NiStream;
class hkBool;
class hkVector4f;

class hkBSHeightFieldShapeCinfo : public hkpSampledHeightFieldBaseCinfo {
public:
    hkBSHeightFieldShapeCinfo();
    void CalcMinMax();
    void WriteCInfo(NiStream &) const;
    const float *pfHeightData;
    float fOffset;
};

class hkBSHeightFieldShape : public hkpSampledHeightFieldShape {
public:
    hkBSHeightFieldShape(const hkBSHeightFieldShapeCinfo &);
    virtual float getHeightAtImpl(int, int) const;
    virtual void collideSpheres(const hkpHeightFieldShape::CollideSpheresInput &, hkVector4f *) const;
    virtual hkBool getTriangleFlipImpl() const;
    const float *QData() const;
protected:
    const float *pfHeightData;
    int invZRes;
    float fOffset;
};
