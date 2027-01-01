#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkLocalFrame;
class hkRotationf;
class hkStringPtr;
class hkTransformf;
struct hkGeometry;

class hkDrawUtil : public hkReferencedObject {
public:
    struct DebugDisplayGeometrySettings {
        DebugDisplayGeometrySettings();
        unsigned int m_triangleColor;
        unsigned int m_edgeColor;
        unsigned int m_vertexColor;
        unsigned int m_triangleLabelColor;
        hkBool m_showVertices;
        hkBool m_onlyShowTriangleVertices;
        hkBool m_showEdges;
        hkBool m_showTriangles;
        hkBool m_labelTriangles;
        hkBool m_labelVertices;
        hkBool m_showTriangleNormals;
        hkBool m_forceColorTrianglesByMaterial;
        hkBool m_lightTriangles;
        hkVector4f m_lightDirection;
        int m_skipTriangles;
        hkAabb m_cullingAabb;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkDrawUtil);
    hkDrawUtil(float);
    void displayOrientedPoint(const hkVector4f &, const hkRotationf &, float, unsigned int);
    void displayPoint(const hkVector4f &, float, unsigned int);
    void displaySegment(const hkVector4f &, const hkVector4f &, unsigned int);
    void displayCone(float, const hkVector4f &, const hkVector4f &, const hkVector4f &, int, unsigned int);
    void displayPlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, hkBool);
    void displayArrow(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int);
    void displayOrientedRectangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, unsigned int);
    void drawSemiCircle(const hkVector4f &, hkVector4f &, hkVector4f &, float, float, float, int, unsigned int);
    float getScale();
    void setScale(float);
    void displayMinMaxRectangleWidget(const hkTransformf &, const hkVector4f &, float, float, float, float, const hkStringPtr &, unsigned int, int);
    void displayAxisAngleWidget(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, float, int, unsigned int, int);
    static void displayLocalFrame(const hkLocalFrame &, const hkTransformf &, float, bool, unsigned int, const char *);
    static void debugDisplayGeometry(const hkGeometry &, const DebugDisplayGeometrySettings &);
protected:
    float m_scale;
};
