#pragma once
#include "shared/formcomponents/tesform.h"

class IDebugText;
class TESCombatStyle;
class TESFile;
struct CombatStyleCloseRangeData;
struct CombatStyleCoverData;
struct CombatStyleFlightData;
struct CombatStyleGeneralData;
struct CombatStyleLongRangeData;
struct CombatStyleMeleeData;
struct CombatStyleRangedData;

struct CombatStyleGeneralData {
    CombatStyleGeneralData();
    float fOffensiveMult;  // 0x0
    float fDefensiveMult;  // 0x4
    float fGroupOffensiveMult;  // 0x8
    float fMeleeScoreMult;  // 0xc
    float fMagicScoreMult;  // 0x10
    float fRangedScoreMult;  // 0x14
    float fShoutScoreMult;  // 0x18
    float fUnarmedScoreMult;  // 0x1c
    float fStaffScoreMult;  // 0x20
    float fAvoidThreatChance;  // 0x24
    float fDodgeThreatChance;  // 0x28
    float fEvadeThreatChance;  // 0x2c
};

struct CombatStyleMeleeData {
    CombatStyleMeleeData();
    float fAttackIncapacitatedMult;  // 0x0
    float fPowerAttackIncapacitatedMult;  // 0x4
    float fPowerAttackBlockingMult;  // 0x8
    float fBashMult;  // 0xc
    float fBashRecoiledMult;  // 0x10
    float fBashAttackMult;  // 0x14
    float fBashPowerAttackMult;  // 0x18
    float fSpecialAttackMult;  // 0x1c
    float fBlockWhenIncapacitatedMult;  // 0x20
    float fAttackWhenIncapacitatedMult;  // 0x24
};

struct CombatStyleRangedData {
    CombatStyleRangedData();
    float fAccuracyMult;  // 0x0
};

struct CombatStyleCloseRangeData {
    CombatStyleCloseRangeData();
    float fCircleMult;  // 0x0
    float fFallbackMult;  // 0x4
    float fFlankDistanceMult;  // 0x8
    float fStalkTimeMult;  // 0xc
    float fChargeDistanceMult;  // 0x10
    float fFlipThrowProbability;  // 0x14
    float fSprintChargeProbability;  // 0x18
    float fSideswipeProbability;  // 0x1c
    float fDisengageProbability;  // 0x20
    unsigned int iThrowMaxTargets;  // 0x24
    float fFlankVarianceMult;  // 0x28
};

struct CombatStyleLongRangeData {
    CombatStyleLongRangeData();
    float fStrafeMult;  // 0x0
    float fAdjustRangeMult;  // 0x4
    float fCrouchMult;  // 0x8
    float fWaitMult;  // 0xc
    float fRangeMult;  // 0x10
};

struct CombatStyleCoverData {
    CombatStyleCoverData();
    float fCoverSearchDistanceMult;  // 0x0
};

struct CombatStyleFlightData {
    CombatStyleFlightData();
    float fHoverChance;  // 0x0
    float fDiveBombChance;  // 0x4
    float fGroundAttackChance;  // 0x8
    float fHoverTimeMult;  // 0xc
    float fGroundAttackTimeMult;  // 0x10
    float fPerchAttackChance;  // 0x14
    float fPerchAttackTimeMult;  // 0x18
    float fFlyingAttackChance;  // 0x1c
};

class TESCombatStyle : public TESForm {
public:
    enum FLAG {
        DUELING_STYLE = 1,
        FLANKING_STYLE,
        ALLOW_DUAL_WIELDING = 4,
        CHARGING_STYLE = 8,
        ALLOW_MELEE_RETARGET = 16,
    };
    TESCombatStyle();
    virtual ~TESCombatStyle();
    static TESCombatStyle * GetDefaultCombatStyle();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    const CombatStyleGeneralData * QGeneralData();
    const CombatStyleMeleeData * QMeleeData();
    const CombatStyleRangedData * QRangedData();
    const CombatStyleCloseRangeData * QCloseRangeData();
    const CombatStyleLongRangeData * QLongRangeData();
    const CombatStyleCoverData * QCoverData();
    const CombatStyleFlightData * QFlightData();
    float QOffensiveMult() const;
    float QDefensiveMult() const;
    float QGroupOffensiveMult() const;
    float QAvoidThreatChance() const;
    float QDodgeThreatChance() const;
    float QEvadeThreatChance() const;
    float QMeleeScoreMult() const;
    float QRangedScoreMult() const;
    float QMagicScoreMult() const;
    float QShoutScoreMult() const;
    float QUnarmedScoreMult() const;
    float QStaffScoreMult() const;
    void SetOffensiveMult(float);
    void SetDefensiveMult(float);
    void SetGroupOffensiveMult(float);
    void SetAvoidThreatChance(float);
    void SetDodgeThreatChance(float);
    void SetEvadeThreatChance(float);
    void SetMeleeScoreMult(float);
    void SetRangedScoreMult(float);
    void SetMagicScoreMult(float);
    void SetShoutScoreMult(float);
    void SetUnarmedScoreMult(float);
    void SetStaffScoreMult(float);
    float QAttackIncapacitatedMult() const;
    float QAttackWhenIncapacitatedMult() const;
    float QPowerAttackIncapacitatedMult() const;
    float QPowerAttackBlockingMult() const;
    float QBashMult() const;
    float QBashRecoiledMult() const;
    float QBashAttackMult() const;
    float QBashPowerAttackMult() const;
    float QBlockWhenIncapacitatedMult() const;
    float QSpecialAttackMult() const;
    void SetAttackIncapacitatedMult(float);
    void SetAttackWhenIncapacitatedMult(float);
    void SetPowerAttackIncapacitatedMult(float);
    void SetPowerAttackBlockingMult(float);
    void SetBashMult(float);
    void SetBashRecoiledMult(float);
    void SetBashAttackMult(float);
    void SetBashPowerAttackMult(float);
    void SetBlockWhenIncapacitatedMult(float);
    void SetSpecialAttackMult(float);
    float QAccuracyMult() const;
    void SetAccuracyMult(float);
    float QCircleMult() const;
    float QFallbackMult() const;
    float QFlankDistanceMult() const;
    float QFlankVarianceMult() const;
    float QStalkTimeMult() const;
    float QChargeDistanceMult() const;
    float QFlipThrowProbability() const;
    float QSprintChargeProbability() const;
    float QSideswipeProbability() const;
    float QDisengageProbability() const;
    unsigned int QThrowMaxTargets() const;
    void SetCircleMult(float);
    void SetFallbackMult(float);
    void SetFlankDistanceMult(float);
    void SetFlankVarianceMult(float);
    void SetStalkTimeMult(float);
    void SetChargeDistanceMult(float);
    void SetFlipThrowProbability(float);
    void SetSprintChargeProbability(float);
    void SetSideswipeProbability(float);
    void SetDisengageProbability(float);
    void SetThrowMaxTargets(unsigned int);
    float QStrafeMult() const;
    float QAdjustRangeMult() const;
    float QCrouchMult() const;
    float QWaitMult() const;
    float QRangeMult() const;
    void SetStrafeMult(float);
    void SetAdjustRangeMult(float);
    void SetCrouchMult(float);
    void SetWaitMult(float);
    void SetRangeMult(float);
    float QCoverSearchDistanceMult() const;
    void SetCoverSearchDistanceMult(float);
    float QHoverChance() const;
    float QDiveBombChance() const;
    float QGroundAttackChance() const;
    float QHoverTimeMult() const;
    float QGroundAttackTimeMult() const;
    float QPerchAttackChance() const;
    float QPerchAttackTimeMult() const;
    float QFlyingAttackChance() const;
    void SetHoverChance(float);
    void SetDiveBombChance(float);
    void SetGroundAttackChance(float);
    void SetHoverTimeMult(float);
    void SetGroundAttackTimeMult(float);
    void SetPerchAttackChance(float);
    void SetPerchAttackTimeMult(float);
    void SetFlyingAttackChance(float);
    bool QFlag(unsigned int auiFlags) const;
    unsigned int QFlags() const;
    void SetFlag(unsigned int, bool);
    void DisplayDebugText(IDebugText * apDebugText);
    static const unsigned int uiTypeID;
private:
    CombatStyleGeneralData GeneralData;  // 0x20
    CombatStyleMeleeData MeleeData;  // 0x50
    CombatStyleRangedData RangedData;  // 0x78
    CombatStyleCloseRangeData CloseRangeData;  // 0x7c
    CombatStyleLongRangeData LongRangeData;  // 0xa8
    CombatStyleCoverData CoverData;  // 0xbc
    CombatStyleFlightData FlightData;  // 0xc0
    unsigned int uiFlags;  // 0xe0
};
