#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hknpCompositeShape : public hknpShape {
public:
    struct EdgeWeld {
        unsigned int m_shapeKey;
        unsigned char m_edges;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompositeShape);
    static const hkClass &staticClass();
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) : hknpShape(flag), m_edgeWeldingMap(flag) {}
    hknpCompositeShape();
    virtual const hkClass *getClassType() const;
    void buildEdgeWeldingMap(const EdgeWeld *, int);
    unsigned char getEdgeWeldingInfo(unsigned int) const;
    static const hkInternalClassMember Members[];
protected:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
public:
    unsigned int m_shapeTagCodecInfo;
};
