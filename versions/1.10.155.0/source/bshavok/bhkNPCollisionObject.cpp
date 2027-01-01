#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"

void bhkNPCollisionObjectUnlinked::ClearSceneGraphObject() {
    m_pkSceneObject = 0;
}
