#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkTransformf;
class hkVector4f;
class hkpConvexVerticesConnectivity;
class hkpConvexVerticesShape;
class hkpShape;
struct hkGeometry;
struct hkResult;
template <class T> class hkArrayBase;

class hkpConvexVerticesConnectivityUtil {
public:
    struct Edge {
        int m_start;
        int m_end;
    };
    struct FaceEdge {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FaceEdge);
        int m_startIndex;
        int m_endIndex;
        FaceEdge *m_next;
    };
    struct VertexInfo {
        unsigned int m_newIndex;
        unsigned int m_outside;
        float m_side;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConvexVerticesConnectivityUtil);
    static hkResult ensureConnectivityAll(const hkpShape *);
    static hkResult ensureConnectivity(const hkpConvexVerticesShape *);
    static hkpConvexVerticesConnectivity *findConnectivity(const hkpConvexVerticesShape *);
    static const hkpConvexVerticesShape *cut(const hkpConvexVerticesShape *, const hkVector4f &, float, float);
    static hkGeometry *createGeometry(const hkpConvexVerticesShape *, const hkpConvexVerticesConnectivity *, const hkTransformf &);
    static hkGeometry *createGeometry(const hkpConvexVerticesShape *, const hkpConvexVerticesConnectivity *);
    static float calculateVolume(const hkArrayBase<hkVector4f> &, const hkpConvexVerticesConnectivity *);
    static float calculateVolume(const hkpConvexVerticesShape *, const hkpConvexVerticesConnectivity *);
private:
    hkpConvexVerticesConnectivityUtil();
};
