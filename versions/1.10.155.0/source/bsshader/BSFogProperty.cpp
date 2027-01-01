#include "bsshader/bsfogproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"

BSFogProperty::~BSFogProperty() {}

void BSFogProperty::CopyMembers(BSFogProperty *pDest, NiCloningProcess &arCloneData) {
    NiFogProperty::CopyMembers(pDest, arCloneData);
}
