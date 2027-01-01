#include "bscore/memorymanager.h"
#include "bsshader/bsfogproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/niobject.h"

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
