#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/pointtopath/hkpparametriccurve.h"
#include "havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"

hkpPointToPathConstraintData::~hkpPointToPathConstraintData() {
    if (m_path)
        m_path->removeReference();
}

void hkpPointToPathConstraintData::setPath(hkpParametricCurve *apParametricCurve) {
    if (apParametricCurve)
        apParametricCurve->addReference();
    if (m_path)
        m_path->removeReference();
    m_path = apParametricCurve;
}

void hkpPointToPathConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    arRuntimeInfo.m_numSolverResults = 8;
    arRuntimeInfo.m_sizeOfExternalRuntime = 68;
}

void hkpPointToPathConstraintData::calcPivot(const hkTransformf &arTransformf, hkVector4f &arVector4f) const {
    arVector4f.setTransformedPos(arTransformf, m_transform_OS_KS[0].getTranslation());
}

int hkpPointToPathConstraintData::getType() const {
    return 3;
}
