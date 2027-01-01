#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bslagbonecontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSLagBoneController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSLagBoneController::BSLagBoneController() : LocalRotation(NiQuaternion::IDENTITY), LocalPosition(NiPoint3::ZERO), fLinVelocity(10.0f),
                                         fRotVelocity(1.57f), fMaxDistance(-1.0f) {}

NiObject *BSLagBoneController::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 48);
    BSLagBoneController *pLagBoneController = new BSLagBoneController;
    CopyMembers(pLagBoneController, arCloneData);
    return pLagBoneController;
}

void BSLagBoneController::LoadBinary(NiStream &arStream) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 85);
    NiTimeController::LoadBinary(arStream);
    NiBinaryStream *stream = &arStream.Istr();
    NiStreamLoadBinary(arStream, fLinVelocity);
    stream = &arStream.Istr();
    NiStreamLoadBinary(arStream, fRotVelocity);
    float minimum = 1.57f;
    fRotVelocity = fRotVelocity > minimum ? minimum : fRotVelocity;
    stream = &arStream.Istr();
    NiStreamLoadBinary(arStream, fMaxDistance);
}

void BSLagBoneController::LinkObject(NiStream &arStream) {
    NiTimeController::LinkObject(arStream);
    SetTargetLocalData();
}

bool BSLagBoneController::RegisterStreamables(NiStream &arStream) {
    return NiTimeController::RegisterStreamables(arStream);
}

void BSLagBoneController::SaveBinary(NiStream &arStream) {
    NiTimeController::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, fLinVelocity);
    NiStreamSaveBinary(arStream, fRotVelocity);
    NiStreamSaveBinary(arStream, fMaxDistance);
}

bool BSLagBoneController::IsEqual(NiObject *apObject) {
    bool bres = NiTimeController::IsEqual(apObject);
    if (bres)
        bres = fLinVelocity == static_cast<BSLagBoneController *>(apObject)->fLinVelocity
            && fRotVelocity == static_cast<BSLagBoneController *>(apObject)->fRotVelocity
            && fMaxDistance == static_cast<BSLagBoneController *>(apObject)->fMaxDistance;
    return bres;
}

NiObject *BSLagBoneController::CreateObject() {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 160);
    return new BSLagBoneController;
}

namespace CreateNS_BSLagBoneController {

NiObject *Create() {
    return BSLagBoneController::CreateObject();
}

}  // namespace CreateNS_BSLagBoneController

void BSLagBoneController::SetRotVelocity(float afVelocity) {
    fRotVelocity = afVelocity < 1.57f ? afVelocity : 1.57f;
}

bool BSLagBoneController::TargetIsRequiredType() const {
    if (m_pkTarget) {
        const NiRTTI *pRTTI = m_pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiAVObject::ms_RTTI)
                return true;
        }
    }
    return false;
}

void BSLagBoneController::SetTarget(NiObjectNET *apTarget) {
    NiTimeController::SetTarget(apTarget);
    SetTargetLocalData();
}

void BSLagBoneController::SetTargetLocalData() {
    if (GetTarget()) {
        LocalPosition = NiPoint3(static_cast<NiAVObject *>(GetTarget())->GetTranslate().x,
            static_cast<NiAVObject *>(GetTarget())->GetTranslate().y, static_cast<NiAVObject *>(GetTarget())->GetTranslate().z);
        static_cast<NiAVObject *>(GetTarget())->GetRotate(LocalRotation);
        LocalRotation.Normalize();
    }
}
