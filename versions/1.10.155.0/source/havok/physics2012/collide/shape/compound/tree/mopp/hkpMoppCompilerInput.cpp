#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics2012/collide/shape/compound/tree/mopp/hkpmoppcompilerinput.h"

void hkpMoppCompilerInput::setAbsoluteFitToleranceOfTriangles(float afValue) {
    m_absoluteFitToleranceOfTriangles = afValue;
}

float hkpMoppCompilerInput::getAbsoluteFitToleranceOfTriangles() const {
    return m_absoluteFitToleranceOfTriangles;
}

void hkpMoppCompilerInput::setAbsoluteFitToleranceOfAxisAlignedTriangles(const hkVector4f &arVector4f) {
    m_absoluteFitToleranceOfAxisAlignedTriangles = arVector4f;
}

void hkpMoppCompilerInput::setRelativeFitToleranceOfInternalNodes(float afValue) {
    m_relativeFitToleranceOfInternalNodes = afValue;
}

float hkpMoppCompilerInput::getRelativeFitToleranceOfInternalNodes() const {
    return m_relativeFitToleranceOfInternalNodes;
}

void hkpMoppCompilerInput::setAbsoluteFitToleranceOfInternalNodes(float afValue) {
    m_absoluteFitToleranceOfInternalNodes = afValue;
}

float hkpMoppCompilerInput::getAbsoluteFitToleranceOfInternalNodes() const {
    return m_absoluteFitToleranceOfInternalNodes;
}
