#pragma once
#include "havok/source/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"

class hknpCompoundShape;
struct hknpDynamicCompoundShapeTree;

struct hknpDynamicCompoundShapeInternals : public hknpDynamicCompoundShape {
    struct UpdateNodeToLeafMapping {
        hknpCompoundShape * m_shape;  // 0x0
    };
    typedef hknpDynamicCompoundShape ShapeType;
    static const hknpDynamicCompoundShapeTree & getTree(const hknpDynamicCompoundShape & cmpShape);
    static hknpDynamicCompoundShapeTree & getTree(hknpDynamicCompoundShape & cmpShape);
private:
    hknpDynamicCompoundShapeInternals();
};
