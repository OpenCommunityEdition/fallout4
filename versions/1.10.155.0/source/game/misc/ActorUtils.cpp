#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bstsingleton.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/playercharacter.h"
#include "game/misc/actorutils.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSDefaultObject KeywordPlayerCanRepairKit;
namespace ActorUtils { bool IsRobot(const TESObjectREFR &arActor); }
extern BGSDefaultObject KeywordPlayerCanStimpak;
extern BGSDefaultObject RepairKitObject;
extern BGSDefaultObject StimpakObject;
namespace ActorUtils { bool HasRepairKits(const TESObjectREFR &arActor); }
namespace ActorUtils { bool HasStimpaks(const TESObjectREFR &arActor); }
extern BGSDefaultObject DogmeatKeyword;
namespace ActorUtils { bool IsConditionDismembered(Actor &arActor, const ActorValueInfo &arCondition); }
extern BGSDefaultObject LegendaryNPCKeyword;
extern BGSDefaultObject KeywordRoboticsExpertCommandMode;
extern const float NI_HALF_PI;
namespace ActorUtils { NiAVObject *GetBodyPart3D(const BGSBodyPartData *, NiAVObject &, const BGSBodyPartDefs::LIMB_ENUM &, bool); }

namespace {

SettingT<INISettingCollection> fVertibirdAvoidNodeSizeS("fVertibirdAvoidNodeSize", 185.0f);
SettingT<INISettingCollection> fVertibirdAvoidNodeSpacingS("fVertibirdAvoidNodeSpacing", 80.0f);

}  // namespace

namespace ActorUtils {

bool IsDogmeat(const TESObjectREFR &arActor) {
    const BGSKeyword *pdogmeatKeyword = static_cast<const BGSKeyword *>(DogmeatKeyword.QForm());
    if (pdogmeatKeyword) {
        TBO_InstanceData *graph = arActor.QExtra().GetInstanceData();
        if (arActor.HasKeyword(pdogmeatKeyword, graph))
            return true;
    }
    return false;
}

bool IsLegendaryNPC(const TESObjectREFR &arActor) {
    const BGSKeyword *pkeyword = static_cast<const BGSKeyword *>(LegendaryNPCKeyword.QForm());
    if (pkeyword) {
        TBO_InstanceData *pTBO_InstanceData = arActor.QExtra().GetInstanceData();
        if (arActor.HasKeyword(pkeyword, pTBO_InstanceData))
            return true;
    }
    return false;
}

bool PlayerCanStimpak(const TESObjectREFR &arActor) {
    TBO_InstanceData *pTBO_InstanceData;
    TESForm *pForm;
    bool bResult;
    pForm = KeywordPlayerCanStimpak.QForm();
    if (KeywordPlayerCanStimpak.QForm()) {
        pTBO_InstanceData = arActor.QExtra().GetInstanceData();
        bResult = arActor.HasKeyword(static_cast<const BGSKeyword *>(pForm), pTBO_InstanceData);
        if (bResult) {
            bResult = IsRobot(arActor);
            if (!bResult)
                return true;
        }
    }
    return false;
}

bool HasStimpaks(const TESObjectREFR &arActor) {
    TESForm *pForm = StimpakObject.QForm();
    return pForm && pForm->IsBoundObject() && arActor.HasObjectId(pForm->GetFormID(), false);
}

bool IsInRoboticsExpertCommandMode(const Actor &arActor) {
    const BGSKeyword *pkeywordRoboticsExpertCommandMode = static_cast<const BGSKeyword *>(KeywordRoboticsExpertCommandMode.QForm());
    if (pkeywordRoboticsExpertCommandMode) {
        TBO_InstanceData *pTBO_InstanceData = arActor.QExtra().GetInstanceData();
        if (arActor.HasKeyword(pkeywordRoboticsExpertCommandMode, pTBO_InstanceData))
            return true;
    }
    return false;
}

bool PlayerCanRepairKit(const TESObjectREFR &arActor) {
    const BGSKeyword *pkeywordCanRepairKit = static_cast<const BGSKeyword *>(KeywordPlayerCanRepairKit.QForm());
    if (pkeywordCanRepairKit) {
        TBO_InstanceData *context = arActor.QExtra().GetInstanceData();
        if (arActor.HasKeyword(pkeywordCanRepairKit, context) && IsRobot(arActor))
            return true;
    }
    return false;
}

bool HasRepairKits(const TESObjectREFR &arActor) {
    TESForm *pForm = RepairKitObject.QForm();
    return pForm && pForm->IsBoundObject() && arActor.HasObjectId(pForm->GetFormID(), false);
}

TESBoundObject *GetHealObjectForTarget(const TESObjectREFR &arActor, bool abFinish) {
    const BGSKeyword *pkeywordstimpak = static_cast<const BGSKeyword *>(KeywordPlayerCanStimpak.QForm());
    if (pkeywordstimpak) {
        TBO_InstanceData *target = arActor.QExtra().GetInstanceData();
        if (arActor.HasKeyword(pkeywordstimpak, target) && !IsRobot(arActor)) {
            if ((abFinish && HasStimpaks(arActor)) || (!abFinish && HasStimpaks(*pPlayer)))
                return static_cast<TESBoundObject *>(StimpakObject.QForm());
        }
    }
    const BGSKeyword *pkeywordCanRepairKit = static_cast<const BGSKeyword *>(KeywordPlayerCanRepairKit.QForm());
    if (pkeywordCanRepairKit) {
        TBO_InstanceData *pTBO_InstanceData = arActor.QExtra().GetInstanceData();
        if (arActor.HasKeyword(pkeywordCanRepairKit, pTBO_InstanceData) && IsRobot(arActor)) {
            if ((abFinish && HasRepairKits(arActor)) || (!abFinish && HasRepairKits(*pPlayer)))
                return static_cast<TESBoundObject *>(RepairKitObject.QForm());
        }
    }
    return 0;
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

bool CanAlterActorValue(Actor &arActor, const ActorValueInfo &arInfo) {
    if (arInfo.QType() == ActorValue::CONDITION) {
        if (!arActor.IsDead(true)) {
            if (&arInfo != &ActorValue::QLEFT_MOBILITY_CONDITION() && &arInfo != &ActorValue::QRIGHT_MOBILITY_CONDITION())
                return !IsConditionDismembered(arActor, arInfo);
            if (IsConditionDismembered(arActor, ActorValue::QLEFT_MOBILITY_CONDITION())
                || IsConditionDismembered(arActor, ActorValue::QRIGHT_MOBILITY_CONDITION()))
                return false;
        }
    }
    return true;
}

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
