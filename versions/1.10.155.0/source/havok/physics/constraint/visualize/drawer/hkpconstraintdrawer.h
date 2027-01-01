#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/visualize/drawer/hkpprimitivedrawer.h"

class hkTransformf;

class hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintDrawer);
    hkpConstraintDrawer();
    void setLineLength(float);
    void setArcRadius(float);
    void setNumArcSegments(int);
    void setPivotSize(float);
    void setArrowSize(float);
    void setScale(float);
protected:
    void drawPivots(int, int);
    void drawBodyFrames(int, int);
    void updateCommonParameters(const hkTransformf &, const hkTransformf &);
    float getLineLengthForDraw() { return m_scale * m_lineLength; }
    float getArrowSizeForDraw() { return m_scale * m_arrowSize; }
    float getConeSizeForDraw() { return m_scale * m_coneSize; }
    float getPlaneSizeForDraw() { return m_scale * m_planeSize; }
    float getPivotSizeForDraw() { return m_scale * m_pivotSize; }
    float getArcRadiusForDraw() { return m_scale * m_arcRadius; }
    int getNumArcSegmentsForDraw() { return m_numArcSegments; }
private:
    float m_lineLength;
    float m_arcRadius;
    float m_pivotSize;
    float m_arrowSize;
    float m_coneSize;
    float m_planeSize;
    int m_numArcSegments;
    float m_scale;
protected:
    hkVector4f m_bodyAWPos;
    hkVector4f m_bodyBWPos;
    hkVector4f m_bodyAWPivot;
    hkVector4f m_bodyBWPivot;
    hkRotationf m_RA;
    hkRotationf m_RB;
    hkpPrimitiveDrawer m_primitiveDrawer;
};
