#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatutilities.h"
#include "game/misc/actorutils.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern const float NI_HALF_PI;
extern BGSDefaultObject StimpakObject;
extern BGSDefaultObject RepairKitObject;
namespace ActorUtils { NiAVObject *GetBodyPart3D(const BGSBodyPartData *, NiAVObject &, const BGSBodyPartDefs::LIMB_ENUM &, bool); }

namespace {

SettingT<INISettingCollection> fVertibirdAvoidNodeSizeS("fVertibirdAvoidNodeSize", 185.0f);
SettingT<INISettingCollection> fVertibirdAvoidNodeSpacingS("fVertibirdAvoidNodeSpacing", 80.0f);

}  // namespace

namespace ActorUtils {

bool HasStimpaks(const TESObjectREFR &arActor) {
    TESForm *pForm = StimpakObject.QForm();
    return pForm && pForm->IsBoundObject() && arActor.HasObjectId(pForm->GetFormID(), false);
}

bool HasRepairKits(const TESObjectREFR &arActor) {
    TESForm *pForm = RepairKitObject.QForm();
    return pForm && pForm->IsBoundObject() && arActor.HasObjectId(pForm->GetFormID(), false);
}

NiAVObject *GetBodyPart3D(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abCheckFirst, bool abTarget) {
    NiAVObject *pGet3D = arActor.Get3D(abCheckFirst);
    if (pGet3D)
        return GetBodyPart3D(arActor.GetBodyPartData(), *pGet3D, arePart, abTarget);
    return 0;
}

NiAVObject *GetBodyPart3D(const Actor &arActor, NiAVObject &arePart, const BGSBodyPartDefs::LIMB_ENUM &abCheckFirst, bool abTarget) {
    return GetBodyPart3D(arActor.GetBodyPartData(), arePart, abCheckFirst, abTarget);
}

}  // namespace ActorUtils

namespace {

DamageResistanceCollector::DamageResistanceCollector(const Actor &arActor, const ActorValueInfo &arInfo) : pCondition(&arInfo),
                                                     fTotalResistance(0.0f) {
    if (arActor.GetCurrentAIProcess())
        arActor.ForEachEquippedItem(*this);
}

float DamageResistanceCollector::QTotalResistance() const {
    return fTotalResistance;
}

}  // namespace

namespace ActorUtils {

float GetActorAimHeading(const NiPoint3 &arActorRotation, const NiPoint2 &arAimAngles) {
    if (0.0f == arActorRotation.x && 0.0f == arActorRotation.y)
        return arActorRotation.z + arAimAngles.x;
    if (arAimAngles.x == NiPoint2::ZERO.x && NiPoint2::ZERO.y == arAimAngles.y)
        return arActorRotation.z;
    NiPoint3 kPoint3;
    CombatUtilities::CalculateHeadingVector(arAimAngles.x, arAimAngles.y, arActorRotation, kPoint3);
    return kPoint3.GetZAngleFromVector();
}

float GetActorAimLooking(const NiPoint3 &arActorRotation, const NiPoint2 &arAimAngles) {
    if (arActorRotation.x == 0.0f && 0.0f == arActorRotation.y)
        return arActorRotation.x + arAimAngles.y;
    if (arAimAngles.x == NiPoint2::ZERO.x && NiPoint2::ZERO.y == arAimAngles.y)
        return arActorRotation.x;
    NiPoint3 kPoint3;
    CombatUtilities::CalculateHeadingVector(arAimAngles.x, arAimAngles.y, arActorRotation, kPoint3);
    if (kPoint3.z > -1.0f) {
        if (kPoint3.z < 1.0f)
            return -asinf(kPoint3.z);
        return -NI_HALF_PI;
    }
    return -(-NI_HALF_PI);
}

}  // namespace ActorUtils
