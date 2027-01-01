#pragma once
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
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
    static hknpDynamicCompoundShapeTree &getTree(hknpDynamicCompoundShape &cmpShape) {
        return static_cast<hknpDynamicCompoundShapeInternals &>(cmpShape).m_boundingVolumeData->m_aabbTree;
    }
    static const hknpDynamicCompoundShapeTree &getTree(const hknpDynamicCompoundShape &cmpShape) {
        return getTree(const_cast<hknpDynamicCompoundShape &>(cmpShape));
    }
private:
    hknpDynamicCompoundShapeInternals();
};
