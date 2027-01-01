#pragma once
#include "havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hknpCompositeShape : public hknpShape {
public:
    struct EdgeWeld {
        unsigned int m_shapeKey;  // 0x0
        unsigned char m_edges;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCompositeShape(hkFinishLoadedObjectFlag);
    hknpCompositeShape();
    virtual const hkClass * getClassType() const;
    void buildEdgeWeldingMap(const hknpCompositeShape::EdgeWeld *, int);
    unsigned char getEdgeWeldingInfo(unsigned int) const;
    static const hkInternalClassMember Members[0];
protected:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;  // 0x30
public:
    unsigned int m_shapeTagCodecInfo;  // 0x58
};
