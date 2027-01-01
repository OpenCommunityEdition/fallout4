#include <new>
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsaimmodel.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/tesforms/objects/bgsaimmodel.local.h"

namespace BGSAimModelJSON { void ApplyValues(BGSAimModel *, const Json::Value &); }
namespace BGSAimModelJSON { void CollectValues(const BGSAimModel *, Json::Value &); }
namespace BGSAimModelJSON { void BGSAimModel_MetaData(Json::Value &); }
#endif

BGSAimModel::Data::Data() : fAimModelMinConeDegrees(2.0f), fAimModelMaxConeDegrees(8.0f), fAimModelConeIncreasePerShot(0.3f),
                        fAimModelConeDecreasePerSec(2.0f), uAimModelConeDecreaseDelayMs(60), fAimModelConeSneakMultiplier(0.8f),
                        fAimModelRecoilDiminishSpringForce(125.0f), fAimModelRecoilDiminishSightsMult(1.0f),
                        fAimModelRecoilMaxDegPerShot(2.0f), fAimModelRecoilMinDegPerShot(0.25f), fAimModelRecoilHipMult(1.0f),
                        uAimModelRecoilShotsForRunaway(10), fAimModelRecoilArcDeg(60.0f), fAimModelRecoilArcRotateDeg(0.0f),
                        fAimModelConeIronSightsMultiplier(0.0f), fAimModelBaseStability(1.0f) {}

BGSAimModel::Data::Data(const BGSAimModel::Data &arCopy) : fAimModelMinConeDegrees(arCopy.fAimModelMinConeDegrees),
                        fAimModelMaxConeDegrees(arCopy.fAimModelMaxConeDegrees),
                        fAimModelConeIncreasePerShot(arCopy.fAimModelConeIncreasePerShot),
                        fAimModelConeDecreasePerSec(arCopy.fAimModelConeDecreasePerSec),
                        uAimModelConeDecreaseDelayMs(arCopy.uAimModelConeDecreaseDelayMs),
                        fAimModelConeSneakMultiplier(arCopy.fAimModelConeSneakMultiplier),
                        fAimModelRecoilDiminishSpringForce(arCopy.fAimModelRecoilDiminishSpringForce),
                        fAimModelRecoilDiminishSightsMult(arCopy.fAimModelRecoilDiminishSightsMult),
                        fAimModelRecoilMaxDegPerShot(arCopy.fAimModelRecoilMaxDegPerShot),
                        fAimModelRecoilMinDegPerShot(arCopy.fAimModelRecoilMinDegPerShot),
                        fAimModelRecoilHipMult(arCopy.fAimModelRecoilHipMult),
                        uAimModelRecoilShotsForRunaway(arCopy.uAimModelRecoilShotsForRunaway),
                        fAimModelRecoilArcDeg(arCopy.fAimModelRecoilArcDeg),
                        fAimModelRecoilArcRotateDeg(arCopy.fAimModelRecoilArcRotateDeg),
                        fAimModelConeIronSightsMultiplier(arCopy.fAimModelConeIronSightsMultiplier),
                        fAimModelBaseStability(arCopy.fAimModelBaseStability) {}

BGSAimModel::Data &BGSAimModel::Data::operator=(const BGSAimModel::Data &arCopy) {
    fAimModelMinConeDegrees = arCopy.fAimModelMinConeDegrees;
    fAimModelMaxConeDegrees = arCopy.fAimModelMaxConeDegrees;
    fAimModelConeIncreasePerShot = arCopy.fAimModelConeIncreasePerShot;
    fAimModelConeDecreasePerSec = arCopy.fAimModelConeDecreasePerSec;
    uAimModelConeDecreaseDelayMs = arCopy.uAimModelConeDecreaseDelayMs;
    fAimModelConeSneakMultiplier = arCopy.fAimModelConeSneakMultiplier;
    fAimModelRecoilDiminishSpringForce = arCopy.fAimModelRecoilDiminishSpringForce;
    fAimModelRecoilDiminishSightsMult = arCopy.fAimModelRecoilDiminishSightsMult;
    fAimModelRecoilMaxDegPerShot = arCopy.fAimModelRecoilMaxDegPerShot;
    fAimModelRecoilMinDegPerShot = arCopy.fAimModelRecoilMinDegPerShot;
    fAimModelRecoilHipMult = arCopy.fAimModelRecoilHipMult;
    uAimModelRecoilShotsForRunaway = arCopy.uAimModelRecoilShotsForRunaway;
    fAimModelRecoilArcDeg = arCopy.fAimModelRecoilArcDeg;
    fAimModelRecoilArcRotateDeg = arCopy.fAimModelRecoilArcRotateDeg;
    fAimModelConeIronSightsMultiplier = arCopy.fAimModelConeIronSightsMultiplier;
    fAimModelBaseStability = arCopy.fAimModelBaseStability;
    return *this;
}

void BGSAimModel::ClearData() {
    new (&AimModelData) BGSAimModel::Data;
}

void BGSAimModel::Copy(TESForm *apCopy) {
    if (apCopy) {
        AimModelData.fAimModelMinConeDegrees = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelMinConeDegrees;
        AimModelData.fAimModelMaxConeDegrees = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelMaxConeDegrees;
        AimModelData.fAimModelConeIncreasePerShot = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelConeIncreasePerShot;
        AimModelData.fAimModelConeDecreasePerSec = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelConeDecreasePerSec;
        AimModelData.uAimModelConeDecreaseDelayMs = static_cast<BGSAimModel *>(apCopy)->AimModelData.uAimModelConeDecreaseDelayMs;
        AimModelData.fAimModelConeSneakMultiplier = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelConeSneakMultiplier;
        AimModelData.fAimModelRecoilDiminishSpringForce =
            static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelRecoilDiminishSpringForce;
        AimModelData.fAimModelRecoilDiminishSightsMult = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelRecoilDiminishSightsMult;
        AimModelData.fAimModelRecoilMaxDegPerShot = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelRecoilMaxDegPerShot;
        AimModelData.fAimModelRecoilMinDegPerShot = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelRecoilMinDegPerShot;
        AimModelData.fAimModelRecoilHipMult = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelRecoilHipMult;
        AimModelData.uAimModelRecoilShotsForRunaway = static_cast<BGSAimModel *>(apCopy)->AimModelData.uAimModelRecoilShotsForRunaway;
        AimModelData.fAimModelRecoilArcDeg = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelRecoilArcDeg;
        AimModelData.fAimModelRecoilArcRotateDeg = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelRecoilArcRotateDeg;
        AimModelData.fAimModelConeIronSightsMultiplier = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelConeIronSightsMultiplier;
        AimModelData.fAimModelBaseStability = static_cast<BGSAimModel *>(apCopy)->AimModelData.fAimModelBaseStability;
        CopyAllComponents(apCopy);
    }
}

namespace {

#ifdef BETAVERSION
void BGSAimModelSerializer::DoApplyValues(BGSAimModel *apAimModel, const Json::Value &arRoot) {
    BGSAimModelJSON::ApplyValues(apAimModel, arRoot);
}

void BGSAimModelSerializer::DoCollectValues(const BGSAimModel *apAimModel, Json::Value &arRoot) {
    BGSAimModelJSON::CollectValues(apAimModel, arRoot);
}

void BGSAimModelSerializer::CollectMetaData(Json::Value &arRoot) {
    BGSAimModelJSON::BGSAimModel_MetaData(arRoot);
}
#endif

}  // namespace
