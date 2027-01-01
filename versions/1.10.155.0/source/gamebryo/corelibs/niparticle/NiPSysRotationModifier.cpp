#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

namespace CreateNS_NiPSysRotationModifier {

NiObject * Create() {
    return NiPSysRotationModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysRotationModifier

void NiPSysRotationModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool NiPSysRotationModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

bool NiPSysRotationModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject)
        && static_cast<NiPSysRotationModifier *>(pkObject)->m_fInitialRotSpeed == m_fInitialRotSpeed
            && static_cast<NiPSysRotationModifier *>(pkObject)->m_fInitialRotSpeedVar == m_fInitialRotSpeedVar
                && static_cast<NiPSysRotationModifier *>(pkObject)->m_bRandomRotSpeedSign == m_bRandomRotSpeedSign
                    && static_cast<NiPSysRotationModifier *>(pkObject)->m_fInitialRotAngle == m_fInitialRotAngle
                        && static_cast<NiPSysRotationModifier *>(pkObject)->m_fInitialRotAngleVar == m_fInitialRotAngleVar
                            && static_cast<NiPSysRotationModifier *>(pkObject)->m_bRandomInitialAxis == m_bRandomInitialAxis
                                && static_cast<NiPSysRotationModifier *>(pkObject)->m_kInitialAxis.x == m_kInitialAxis.x
                                    && static_cast<NiPSysRotationModifier *>(pkObject)->m_kInitialAxis.y == m_kInitialAxis.y
                                        && static_cast<NiPSysRotationModifier *>(pkObject)->m_kInitialAxis.z == m_kInitialAxis.z;
}
