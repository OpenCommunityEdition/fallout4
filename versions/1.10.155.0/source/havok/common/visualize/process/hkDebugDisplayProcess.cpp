#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplay.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/process/hkdebugdisplayprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

void hkDebugDisplayProcess::registerProcess() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Debug Display", create);
}

hkDebugDisplayProcess::~hkDebugDisplayProcess() {
    hkSingleton<hkDebugDisplay>::s_instance->removeDebugDisplayHandler(this);
}

hkResult hkDebugDisplayProcess::addGeometry(const hkArrayBase<hkDisplayGeometry *> &arArrayBase, const hkTransformf &arTransformf,
                                            unsigned __int64 aiValue, int aiValue2, unsigned __int64 aiValue3,
                                            hkGeometry::GeometryType aeGeometryType) {
    return m_displayHandler->addGeometry(arArrayBase, arTransformf, aiValue, aiValue2, aiValue3, hkGeometry::GEOMETRY_STATIC);
}

hkResult hkDebugDisplayProcess::addGeometryInstance(unsigned __int64 aiValue, const hkTransformf &arTransformf, unsigned __int64 aiValue2,
                                                    int aiValue3, unsigned __int64 aiValue4) {
    return m_displayHandler->addGeometryInstance(aiValue, arTransformf, aiValue2, aiValue3, aiValue4);
}

hkResult hkDebugDisplayProcess::setGeometryPickable(hkBool aBool, unsigned __int64 aiValue, int aiValue2) {
    return m_displayHandler->setGeometryPickable(aBool, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayGeometry(const hkArrayBase<hkDisplayGeometry *> &arArrayBase, const hkTransformf &arTransformf,
                                                unsigned int auiValue, int aiValue, int aiValue2) {
    return m_displayHandler->displayGeometry(arArrayBase, arTransformf, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayGeometry(const hkArrayBase<hkDisplayGeometry *> &arArrayBase, unsigned int auiValue, int aiValue,
                                                int aiValue2) {
    return m_displayHandler->displayGeometry(arArrayBase, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::setGeometryVisibility(int aiValue, bool abValue, unsigned __int64 aiValue2, int aiValue3) {
    return m_displayHandler->setGeometryVisibility(aiValue, abValue, aiValue2, aiValue3);
}

hkResult hkDebugDisplayProcess::setGeometryColor(unsigned int auiValue, unsigned __int64 aiValue, int aiValue2) {
    return m_displayHandler->setGeometryColor(auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::setGeometryTransparency(float afValue, unsigned __int64 aiValue, int aiValue2) {
    return m_displayHandler->setGeometryTransparency(afValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::updateGeometry(const hkTransformf &arTransformf, unsigned __int64 aiValue, int aiValue2) {
    return m_displayHandler->updateGeometry(arTransformf, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::updateGeometry(const hkMatrix4f &arMatrix4f, unsigned __int64 aiValue, int aiValue2) {
    return m_displayHandler->updateGeometry(arMatrix4f, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::skinGeometry(unsigned __int64 *apValue, int aiValue, const hkMatrix4f *apMatrix4f, int aiValue2,
                                             const hkMatrix4f &arMatrix4f, int aiValue3) {
    return m_displayHandler->skinGeometry(apValue, aiValue, apMatrix4f, aiValue2, arMatrix4f, aiValue3);
}

hkResult hkDebugDisplayProcess::removeGeometry(unsigned __int64 aiValue, int aiValue2, unsigned __int64 aiValue3) {
    return m_displayHandler->removeGeometry(aiValue, m_tag, aiValue3);
}

hkResult hkDebugDisplayProcess::updateCamera(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkVector4f &arVector4f3,
                                             float afValue, float afValue2, float afValue3, const char *apString) {
    return m_displayHandler->updateCamera(arVector4f, arVector4f2, arVector4f3, afValue, afValue2, afValue3, apString);
}

hkResult hkDebugDisplayProcess::displayPoint(const hkVector4f &arVector4f, unsigned int auiValue, int aiValue, int aiValue2) {
    return m_displayHandler->displayPoint(arVector4f, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayLine(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, unsigned int auiValue,
                                            int aiValue, int aiValue2) {
    return m_displayHandler->displayLine(arVector4f, arVector4f2, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayTriangle(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkVector4f &arVector4f3,
                                                unsigned int auiValue, int aiValue, int aiValue2) {
    return m_displayHandler->displayTriangle(arVector4f, arVector4f2, arVector4f3, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayPoint2d(const hkVector4f &arVector4f, unsigned int auiValue, int aiValue, int aiValue2) {
    return m_displayHandler->displayPoint2d(arVector4f, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayLine2d(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, unsigned int auiValue,
                                              int aiValue, int aiValue2) {
    return m_displayHandler->displayLine2d(arVector4f, arVector4f2, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayTriangle2d(const hkVector4f &arVector4f, const hkVector4f &arVector4f2,
                                                  const hkVector4f &arVector4f3, unsigned int auiValue, int aiValue, int aiValue2) {
    return m_displayHandler->displayTriangle2d(arVector4f, arVector4f2, arVector4f3, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayText2d(const char *apString, const hkVector4f &arVector4f, float afValue, unsigned int auiValue,
                                              int aiValue, int aiValue2) {
    return m_displayHandler->displayText2d(apString, arVector4f, afValue, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayText(const char *apString, unsigned int auiValue, int aiValue, int aiValue2) {
    return m_displayHandler->displayText(apString, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::display3dText(const char *apString, const hkVector4f &arVector4f, unsigned int auiValue, int aiValue,
                                              int aiValue2) {
    return m_displayHandler->display3dText(apString, arVector4f, auiValue, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::displayAnnotation(const char *apString, int aiValue, int aiValue2) {
    return m_displayHandler->displayAnnotation(apString, aiValue, aiValue2);
}

hkResult hkDebugDisplayProcess::sendMemStatsDump(const char *apString, int aiValue) {
    return m_displayHandler->sendMemStatsDump(apString, aiValue);
}

hkResult hkDebugDisplayProcess::holdImmediate() {
    return m_displayHandler->holdImmediate();
}
