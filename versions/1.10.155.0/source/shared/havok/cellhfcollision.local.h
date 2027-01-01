#pragma once
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"

class hkVector4f;
class hknpHeightFieldShapeCinfo;

namespace {

class hknpBSHeightFieldShape : public hknpHeightFieldShape {
public:
    hknpBSHeightFieldShape(const hknpHeightFieldShapeCinfo &, const float *, const unsigned short *, float);
    virtual ~hknpBSHeightFieldShape();
    virtual int calcSize() const;
    virtual void getQuadInfoAt(int, int, hkVector4f *, unsigned short *, unsigned int *) const;
private:
    float getHeight(int, int) const;
    unsigned short getShapeTag(int, int) const;
    const float *pfHeightData;
    const unsigned short *pShapeTags;
    int invZRes;
    float fOffset;
    int m_xRes;
};

}  // namespace
