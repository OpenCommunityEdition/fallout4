#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiBSplineData {

NiObject * Create() {
    return NiBSplineData::CreateObject();
}

}  // namespace CreateNS_NiBSplineData

void NiBSplineData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiBSplineData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}

bool NiBSplineData::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    if (static_cast<NiBSplineData *>(pkObject)->m_uiControlPointCount != m_uiControlPointCount
        || static_cast<NiBSplineData *>(pkObject)->m_uiCompactControlPointCount != m_uiCompactControlPointCount)
        return false;
    return true;
}
