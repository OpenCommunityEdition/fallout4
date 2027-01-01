#pragma once
#include "shared/formcomponents/tesform.h"

class BGSAimModel;
class TESFile;

class BGSAimModel : public TESForm {
public:
    struct Data {
        Data(const BGSAimModel::Data &arCopy);
        Data();
        BGSAimModel::Data &operator=(const BGSAimModel::Data &arCopy);
        float fAimModelMinConeDegrees;
        float fAimModelMaxConeDegrees;
        float fAimModelConeIncreasePerShot;
        float fAimModelConeDecreasePerSec;
        unsigned int uAimModelConeDecreaseDelayMs;
        float fAimModelConeSneakMultiplier;
        float fAimModelRecoilDiminishSpringForce;
        float fAimModelRecoilDiminishSightsMult;
        float fAimModelRecoilMaxDegPerShot;
        float fAimModelRecoilMinDegPerShot;
        float fAimModelRecoilHipMult;
        unsigned int uAimModelRecoilShotsForRunaway;
        float fAimModelRecoilArcDeg;
        float fAimModelRecoilArcRotateDeg;
        float fAimModelConeIronSightsMultiplier;
        float fAimModelBaseStability;
    };
    BGSAimModel(const BGSAimModel &arCopy);
    BGSAimModel();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void Copy(TESForm *apCopy);
    void GetData(BGSAimModel::Data &arData) const { arData = AimModelData; }
    void SetData(const BGSAimModel::Data &arData) { AimModelData = arData; }
    const BGSAimModel::Data &QData() const { return AimModelData; }
private:
    BGSAimModel::Data AimModelData;
};
