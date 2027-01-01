#pragma once
#include "havok/physics2012/collide/shape/compound/tree/mopp/hkpmoppbvtreeshape.h"

class hkpMoppCode;
class hkpShapeCollection;

class hkScaledMoppBvTreeShape : public hkpMoppBvTreeShape {
public:
    hkScaledMoppBvTreeShape(const hkpShapeCollection *apCollection, const hkpMoppCode *apCode, const hkpMoppCode *apOriginal);
    virtual ~hkScaledMoppBvTreeShape();
    const hkpMoppCode *QOriginalCode() const;
protected:
    const hkpMoppCode *pOriginalCode;
};
