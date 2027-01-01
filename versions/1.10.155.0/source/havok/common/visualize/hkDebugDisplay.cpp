#include <windows.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplay.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

hkDebugDisplay::hkDebugDisplay() : m_arrayLock(new hkCriticalSection(1000)) {
}

void hkDebugDisplay::addDebugDisplayHandler(hkDebugDisplayHandler *apDebugDisplayHandler) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    m_debugDisplayHandlers.pushBack(apDebugDisplayHandler);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::removeDebugDisplayHandler(hkDebugDisplayHandler *debugDisplay) {
    m_arrayLock->enter();
    int index = m_debugDisplayHandlers.indexOf(debugDisplay);
    if (index >= 0)
        m_debugDisplayHandlers.removeAt(index);
    m_arrayLock->leave();
}

void hkDebugDisplay::addGeometry(const hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &arArray, const hkTransformf &arTransformf,
                                 unsigned __int64 aiValue, int aiValue2, unsigned __int64 aiValue3) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->addGeometry(arArray, arTransformf, aiValue, aiValue2, aiValue3, hkGeometry::GEOMETRY_STATIC);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::addGeometry(hkDisplayGeometry *apDisplayGeometry, unsigned __int64 aiValue, int aiValue2, unsigned __int64 aiValue3) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->addGeometry(apDisplayGeometry, aiValue, aiValue2, aiValue3);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::addGeometryInstance(unsigned __int64 aiValue, const hkTransformf &arTransformf, unsigned __int64 aiValue2,
                                         int aiValue3, unsigned __int64 aiValue4) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->addGeometryInstance(aiValue, arTransformf, aiValue2, aiValue3, aiValue4);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::setGeometryPickable(hkBool aBool, unsigned __int64 aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->setGeometryPickable(aBool, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::setGeometryColor(unsigned int auiValue, unsigned __int64 aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->setGeometryColor(auiValue, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::updateGeometry(const hkTransformf &arTransformf, unsigned __int64 aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->updateGeometry(arTransformf, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::updateGeometry(const hkMatrix4f &arMatrix4f, unsigned __int64 aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->updateGeometry(arMatrix4f, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::updateGeometry(const hkQsTransformf &arQsTransformf, unsigned __int64 aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->updateGeometry(arQsTransformf, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::skinGeometry(unsigned __int64 *ids, int numIds, const hkMatrix4f *poseModel, int numPoseModel,
    const hkMatrix4f &worldFromModel, int tag) {
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->skinGeometry(ids, numIds, poseModel, numPoseModel, worldFromModel, tag);
    m_arrayLock->leave();
}

void hkDebugDisplay::skinGeometry(unsigned __int64 *ids, int numIds, const hkQsTransformf *poseModel, int numPoseModel,
    const hkQsTransformf &worldFromModel, int tag) {
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->skinGeometry(ids, numIds, poseModel, numPoseModel, worldFromModel, tag);
    m_arrayLock->leave();
}

void hkDebugDisplay::removeGeometry(unsigned __int64 aiValue, int aiValue2, unsigned __int64 aiValue3) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->removeGeometry(aiValue, aiValue2, aiValue3);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::updateCamera(const hkVector4f &from, const hkVector4f &to, const hkVector4f &up, float nearPlane, float farPlane,
    float fov, const char *name) {
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->updateCamera(from, to, up, nearPlane, farPlane, fov, name);
    m_arrayLock->leave();
}

void hkDebugDisplay::displayPoint(const hkVector4f &arVector4f, unsigned int auiValue, int aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayPoint(arVector4f, auiValue, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::displayLine(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, unsigned int auiValue, int aiValue,
                                 int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayLine(arVector4f, arVector4f2, auiValue, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::displayTriangle(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkVector4f &arVector4f3,
                                     unsigned int auiValue, int aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayTriangle(arVector4f, arVector4f2, arVector4f3, auiValue, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::displayLineModelSpace(const hkQsTransformf &arQsTransformf, const hkVector4f &arVector4f,
                                           const hkVector4f &arVector4f2, unsigned int auiValue, int aiValue, int aiValue2) {
    hkVector4f kVector4f;
    kVector4f.setTransformedPos(arQsTransformf, arVector4f);
    hkVector4f kVector4f2;
    kVector4f2.setTransformedPos(arQsTransformf, arVector4f2);
    displayLine(kVector4f, kVector4f2, auiValue, aiValue, aiValue2);
}

void hkDebugDisplay::displayRay(const hkVector4f &start, const hkVector4f &direction, unsigned int color, int id, int tag) {
    hkVector4f end;
    end.setAdd(start, *reinterpret_cast<const hkSimdFloat32 *>(&direction));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayLine(start, end, color, id, tag);
}

void hkDebugDisplay::displayRayModelSpace(const hkQsTransformf &arQsTransformf, const hkVector4f &arVector4f,
                                          const hkVector4f &arVector4f2, unsigned int auiValue, int aiValue, int aiValue2) {
    hkVector4f kVector4f;
    kVector4f.setTransformedPos(arQsTransformf, arVector4f);
    hkVector4f kVector4f2;
    kVector4f2.setRotatedDir(arQsTransformf.m_rotation, arVector4f2);
    displayRay(kVector4f, kVector4f2, auiValue, aiValue, aiValue2);
}

void hkDebugDisplay::displayStarModelSpace(const hkQsTransformf &arQsTransformf, const hkVector4f &arVector4f, float afValue,
                                           unsigned int auiValue, int aiValue, int aiValue2) {
    hkVector4f kVector4f;
    kVector4f.setTransformedPos(arQsTransformf, arVector4f);
    displayStar(kVector4f, afValue, auiValue, aiValue, aiValue2);
}

void hkDebugDisplay::displayStarModelSpace(const hkTransformf &arTransformf, const hkVector4f &arVector4f, float afValue,
                                           unsigned int auiValue, int aiValue, int aiValue2) {
    hkVector4f kVector4f;
    kVector4f.setTransformedPos(arTransformf, arVector4f);
    displayStar(kVector4f, afValue, auiValue, aiValue, aiValue2);
}

void hkDebugDisplay::displayModelSpacePose(int numTransforms, const short *parentIndices, const hkQsTransformf *modelSpacePose,
    const hkQsTransformf &worldFromModel, int id, int tag, unsigned int color) {
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayModelSpacePose(numTransforms, parentIndices, modelSpacePose, worldFromModel, color, id, tag);
    m_arrayLock->leave();
}

void hkDebugDisplay::displayLocalSpacePose(int numTransforms, const short *parentIndices, const hkQsTransformf *localSpacePose,
    const hkQsTransformf &worldFromModel, int id, int tag, unsigned int color) {
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayLocalSpacePose(numTransforms, parentIndices, localSpacePose, worldFromModel, color, id, tag);
    m_arrayLock->leave();
}

void hkDebugDisplay::displayText(const char *apString, unsigned int auiValue, int aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayText(apString, auiValue, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::display3dText(const char *apString, const hkVector4f &arVector4f, unsigned int auiValue, int aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->display3dText(apString, arVector4f, auiValue, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::displayGeometry(const hkArrayBase<hkDisplayGeometry *> &arArrayBase, const hkTransformf &arTransformf,
                                     unsigned int auiValue, int aiValue, int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayGeometry(arArrayBase, arTransformf, auiValue, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}

void hkDebugDisplay::displayGeometry(const hkArrayBase<hkDisplayGeometry *> &arArrayBase, unsigned int auiValue, int aiValue,
                                     int aiValue2) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->displayGeometry(arArrayBase, auiValue, aiValue, aiValue2);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_arrayLock));
}
