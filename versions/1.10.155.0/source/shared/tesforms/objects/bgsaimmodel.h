#pragma once
#include "shared/formcomponents/tesform.h"

class BGSAimModel;
class TESFile;

class BGSAimModel : public TESForm {
public:
    struct Data {
        Data(const BGSAimModel::Data & arCopy);
        Data();
        BGSAimModel::Data & operator=(const BGSAimModel::Data & arCopy);
        float fAimModelMinConeDegrees;  // 0x0
        float fAimModelMaxConeDegrees;  // 0x4
        float fAimModelConeIncreasePerShot;  // 0x8
        float fAimModelConeDecreasePerSec;  // 0xc
        unsigned int uAimModelConeDecreaseDelayMs;  // 0x10
        float fAimModelConeSneakMultiplier;  // 0x14
        float fAimModelRecoilDiminishSpringForce;  // 0x18
        float fAimModelRecoilDiminishSightsMult;  // 0x1c
        float fAimModelRecoilMaxDegPerShot;  // 0x20
        float fAimModelRecoilMinDegPerShot;  // 0x24
        float fAimModelRecoilHipMult;  // 0x28
        unsigned int uAimModelRecoilShotsForRunaway;  // 0x2c
        float fAimModelRecoilArcDeg;  // 0x30
        float fAimModelRecoilArcRotateDeg;  // 0x34
        float fAimModelConeIronSightsMultiplier;  // 0x38
        float fAimModelBaseStability;  // 0x3c
    };
    BGSAimModel(const BGSAimModel & arCopy);
    BGSAimModel();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void Copy(TESForm * apCopy);
    void GetData(BGSAimModel::Data & arData) const;
    void SetData(const BGSAimModel::Data & arData);
    const BGSAimModel::Data & QData() const;
private:
    BGSAimModel::Data AimModelData;  // 0x20
};
