#include "bscore/memorymanager.h"
#include "bsshader/bsfogproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

BSFogProperty::BSFogProperty() : fStartWaterDistance(0.0f), fEndWaterDistance(0.0f), fFalloff(0.0f), fHeight(0.0f) {
    float fValue = m_fDepth;
    kPlane.m_kNormal.x = 0.0f;
    kPlane.m_kNormal.y = 0.0f;
    kPlane.m_kNormal.z = 0.0f;
    kPlane.m_fConstant = 0.0f;
    fEndDistance = 163840.0f;
    fPower = 1.0f;
    fStartDistance = (1.0f - fValue * 0.83f) * 163840.0f;
    fClamp = 1.0f;
}

BSFogProperty::~BSFogProperty() {}

void BSFogProperty::SetDepth(float afDepth) {
    fEndDistance = 163840.0f;
    fStartDistance = (1.0f - afDepth * 0.83f) * 163840.0f;
}

NiObject *BSFogProperty::CreateClone(NiCloningProcess &arCloneData) {
    BSFogProperty *pFogProperty = new BSFogProperty;
    NiFogProperty::CopyMembers(pFogProperty, arCloneData);
    return pFogProperty;
}

void BSFogProperty::CopyMembers(BSFogProperty *pDest, NiCloningProcess &arCloneData) {
    NiFogProperty::CopyMembers(pDest, arCloneData);
}

bool BSFogProperty::GetFog() const {
    return false;
}
