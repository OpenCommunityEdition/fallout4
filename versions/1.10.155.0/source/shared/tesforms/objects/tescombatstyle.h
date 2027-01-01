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
    float fOffensiveMult;
    float fDefensiveMult;
    float fGroupOffensiveMult;
    float fMeleeScoreMult;
    float fMagicScoreMult;
    float fRangedScoreMult;
    float fShoutScoreMult;
    float fUnarmedScoreMult;
    float fStaffScoreMult;
    float fAvoidThreatChance;
    float fDodgeThreatChance;
    float fEvadeThreatChance;
};

struct CombatStyleMeleeData {
    CombatStyleMeleeData();
    float fAttackIncapacitatedMult;
    float fPowerAttackIncapacitatedMult;
    float fPowerAttackBlockingMult;
    float fBashMult;
    float fBashRecoiledMult;
    float fBashAttackMult;
    float fBashPowerAttackMult;
    float fSpecialAttackMult;
    float fBlockWhenIncapacitatedMult;
    float fAttackWhenIncapacitatedMult;
};

struct CombatStyleRangedData {
    CombatStyleRangedData();
    float fAccuracyMult;
};

struct CombatStyleCloseRangeData {
    CombatStyleCloseRangeData();
    float fCircleMult;
    float fFallbackMult;
    float fFlankDistanceMult;
    float fStalkTimeMult;
    float fChargeDistanceMult;
    float fFlipThrowProbability;
    float fSprintChargeProbability;
    float fSideswipeProbability;
    float fDisengageProbability;
    unsigned int iThrowMaxTargets;
    float fFlankVarianceMult;
};

struct CombatStyleLongRangeData {
    CombatStyleLongRangeData();
    float fStrafeMult;
    float fAdjustRangeMult;
    float fCrouchMult;
    float fWaitMult;
    float fRangeMult;
};

struct CombatStyleCoverData {
    CombatStyleCoverData();
    float fCoverSearchDistanceMult;
};

struct CombatStyleFlightData {
    CombatStyleFlightData();
    float fHoverChance;
    float fDiveBombChance;
    float fGroundAttackChance;
    float fHoverTimeMult;
    float fGroundAttackTimeMult;
    float fPerchAttackChance;
    float fPerchAttackTimeMult;
    float fFlyingAttackChance;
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
    static TESCombatStyle *GetDefaultCombatStyle();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    const CombatStyleGeneralData *QGeneralData() { return &GeneralData; }
    const CombatStyleMeleeData *QMeleeData() { return &MeleeData; }
    const CombatStyleRangedData *QRangedData() { return &RangedData; }
    const CombatStyleCloseRangeData *QCloseRangeData() { return &CloseRangeData; }
    const CombatStyleLongRangeData *QLongRangeData() { return &LongRangeData; }
    const CombatStyleCoverData *QCoverData() { return &CoverData; }
    const CombatStyleFlightData *QFlightData() { return &FlightData; }
    float QOffensiveMult() const { return GeneralData.fOffensiveMult; }
    float QDefensiveMult() const { return GeneralData.fDefensiveMult; }
    float QGroupOffensiveMult() const { return GeneralData.fGroupOffensiveMult; }
    float QAvoidThreatChance() const { return GeneralData.fAvoidThreatChance; }
    float QDodgeThreatChance() const { return GeneralData.fDodgeThreatChance; }
    float QEvadeThreatChance() const { return GeneralData.fEvadeThreatChance; }
    float QMeleeScoreMult() const { return GeneralData.fMeleeScoreMult; }
    float QRangedScoreMult() const { return GeneralData.fRangedScoreMult; }
    float QMagicScoreMult() const { return GeneralData.fMagicScoreMult; }
    float QShoutScoreMult() const { return GeneralData.fShoutScoreMult; }
    float QUnarmedScoreMult() const { return GeneralData.fUnarmedScoreMult; }
    float QStaffScoreMult() const { return GeneralData.fStaffScoreMult; }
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
    float QAttackIncapacitatedMult() const { return MeleeData.fAttackIncapacitatedMult; }
    float QAttackWhenIncapacitatedMult() const { return MeleeData.fAttackWhenIncapacitatedMult; }
    float QPowerAttackIncapacitatedMult() const { return MeleeData.fPowerAttackIncapacitatedMult; }
    float QPowerAttackBlockingMult() const { return MeleeData.fPowerAttackBlockingMult; }
    float QBashMult() const { return MeleeData.fBashMult; }
    float QBashRecoiledMult() const { return MeleeData.fBashRecoiledMult; }
    float QBashAttackMult() const { return MeleeData.fBashAttackMult; }
    float QBashPowerAttackMult() const { return MeleeData.fBashPowerAttackMult; }
    float QBlockWhenIncapacitatedMult() const { return MeleeData.fBlockWhenIncapacitatedMult; }
    float QSpecialAttackMult() const { return MeleeData.fSpecialAttackMult; }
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
    float QAccuracyMult() const { return RangedData.fAccuracyMult; }
    void SetAccuracyMult(float);
    float QCircleMult() const { return CloseRangeData.fCircleMult; }
    float QFallbackMult() const { return CloseRangeData.fFallbackMult; }
    float QFlankDistanceMult() const { return CloseRangeData.fFlankDistanceMult; }
    float QFlankVarianceMult() const { return CloseRangeData.fFlankVarianceMult; }
    float QStalkTimeMult() const { return CloseRangeData.fStalkTimeMult; }
    float QChargeDistanceMult() const { return CloseRangeData.fChargeDistanceMult; }
    float QFlipThrowProbability() const { return CloseRangeData.fFlipThrowProbability; }
    float QSprintChargeProbability() const { return CloseRangeData.fSprintChargeProbability; }
    float QSideswipeProbability() const { return CloseRangeData.fSideswipeProbability; }
    float QDisengageProbability() const { return CloseRangeData.fDisengageProbability; }
    unsigned int QThrowMaxTargets() const { return CloseRangeData.iThrowMaxTargets; }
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
    float QStrafeMult() const { return LongRangeData.fStrafeMult; }
    float QAdjustRangeMult() const { return LongRangeData.fAdjustRangeMult; }
    float QCrouchMult() const { return LongRangeData.fCrouchMult; }
    float QWaitMult() const { return LongRangeData.fWaitMult; }
    float QRangeMult() const { return LongRangeData.fRangeMult; }
    void SetStrafeMult(float);
    void SetAdjustRangeMult(float);
    void SetCrouchMult(float);
    void SetWaitMult(float);
    void SetRangeMult(float);
    float QCoverSearchDistanceMult() const { return CoverData.fCoverSearchDistanceMult; }
    void SetCoverSearchDistanceMult(float);
    float QHoverChance() const { return FlightData.fHoverChance; }
    float QDiveBombChance() const { return FlightData.fDiveBombChance; }
    float QGroundAttackChance() const { return FlightData.fGroundAttackChance; }
    float QHoverTimeMult() const { return FlightData.fHoverTimeMult; }
    float QGroundAttackTimeMult() const { return FlightData.fGroundAttackTimeMult; }
    float QPerchAttackChance() const { return FlightData.fPerchAttackChance; }
    float QPerchAttackTimeMult() const { return FlightData.fPerchAttackTimeMult; }
    float QFlyingAttackChance() const { return FlightData.fFlyingAttackChance; }
    void SetHoverChance(float);
    void SetDiveBombChance(float);
    void SetGroundAttackChance(float);
    void SetHoverTimeMult(float);
    void SetGroundAttackTimeMult(float);
    void SetPerchAttackChance(float);
    void SetPerchAttackTimeMult(float);
    void SetFlyingAttackChance(float);
    bool QFlag(unsigned int auiFlags) const { return (uiFlags & auiFlags) != 0; }
    unsigned int QFlags() const { return uiFlags; }
    void SetFlag(unsigned int, bool);
    void DisplayDebugText(IDebugText *apDebugText);
    static const unsigned int uiTypeID = CSTY_ID;
private:
    CombatStyleGeneralData GeneralData;
    CombatStyleMeleeData MeleeData;
    CombatStyleRangedData RangedData;
    CombatStyleCloseRangeData CloseRangeData;
    CombatStyleLongRangeData LongRangeData;
    CombatStyleCoverData CoverData;
    CombatStyleFlightData FlightData;
    unsigned int uiFlags;
};
