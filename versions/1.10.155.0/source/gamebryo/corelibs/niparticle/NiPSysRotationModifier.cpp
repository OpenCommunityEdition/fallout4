#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysRotationModifier::NiPSysRotationModifier() : m_fInitialRotSpeed(0.0f), m_fInitialRotSpeedVar(0.0f), m_fInitialRotAngle(0.0f),
                                               m_fInitialRotAngleVar(0.0f), m_kInitialAxis(NiPoint3::UNIT_X), m_bRandomInitialAxis(true),
                                               m_bRandomRotSpeedSign(false) {}

void NiPSysRotationModifier::CopyMembers(NiPSysRotationModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_fInitialRotSpeed = m_fInitialRotSpeed;
    pkDest->m_fInitialRotSpeedVar = m_fInitialRotSpeedVar;
    pkDest->m_bRandomRotSpeedSign = m_bRandomRotSpeedSign;
    pkDest->m_fInitialRotAngle = m_fInitialRotAngle;
    pkDest->m_fInitialRotAngleVar = m_fInitialRotAngleVar;
    pkDest->m_bRandomInitialAxis = m_bRandomInitialAxis;
    pkDest->m_kInitialAxis.x = m_kInitialAxis.x;
    pkDest->m_kInitialAxis.y = m_kInitialAxis.y;
    float fValue = m_kInitialAxis.z;
    pkDest->m_kInitialAxis.z = fValue;
}

namespace CreateNS_NiPSysRotationModifier {

NiObject *Create() {
    return NiPSysRotationModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysRotationModifier

void NiPSysRotationModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fInitialRotSpeed);
    if (kStream.GetFileVersion() >= 0x14000002) {
        NiStreamLoadBinary(kStream, m_fInitialRotSpeedVar);
        NiStreamLoadBinary(kStream, m_fInitialRotAngle);
        NiStreamLoadBinary(kStream, m_fInitialRotAngleVar);
        unsigned char bRandomInitialAxis;
        NiStreamLoadBinary(kStream, bRandomInitialAxis);
        m_bRandomRotSpeedSign = bRandomInitialAxis != 0;
    }
    unsigned char bRandomRotSpeedSign;
    NiStreamLoadBinary(kStream, bRandomRotSpeedSign);
    m_bRandomInitialAxis = bRandomRotSpeedSign != 0;
    m_kInitialAxis.LoadBinary(kStream);
}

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
