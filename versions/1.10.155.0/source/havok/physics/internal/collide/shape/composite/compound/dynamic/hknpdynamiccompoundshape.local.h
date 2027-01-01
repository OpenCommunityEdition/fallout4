#pragma once
#include "havok/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"

class hknpCompoundShape;
struct hknpDynamicCompoundShapeTree;

struct hknpDynamicCompoundShapeInternals : public hknpDynamicCompoundShape {
    struct UpdateNodeToLeafMapping {
        template <class T>
        void append(const T *, unsigned short);
        hknpCompoundShape *m_shape;
    };
    typedef hknpDynamicCompoundShape ShapeType;
    static const hknpDynamicCompoundShapeTree &getTree(const hknpDynamicCompoundShape &cmpShape);
    static hknpDynamicCompoundShapeTree &getTree(hknpDynamicCompoundShape &cmpShape);
private:
    hknpDynamicCompoundShapeInternals();
};
