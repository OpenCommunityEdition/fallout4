#pragma once
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"

class hkVector4f;
class hknpHeightFieldShapeCinfo;

namespace `anonymous-namespace' {

class hknpBSHeightFieldShape : public hknpHeightFieldShape {
public:
    hknpBSHeightFieldShape(const hknpHeightFieldShapeCinfo &, const float *, const unsigned short *, float);
    virtual ~hknpBSHeightFieldShape();
    virtual int calcSize() const;
    virtual void getQuadInfoAt(int, int, hkVector4f *, unsigned short *, unsigned int *) const;
private:
    float getHeight(int, int) const;
    unsigned short getShapeTag(int, int) const;
    const float * pfHeightData;  // 0xf0
    const unsigned short * pShapeTags;  // 0xf8
    int invZRes;  // 0x100
    float fOffset;  // 0x104
    int m_xRes;  // 0x108
};

}  // namespace `anonymous-namespace'
