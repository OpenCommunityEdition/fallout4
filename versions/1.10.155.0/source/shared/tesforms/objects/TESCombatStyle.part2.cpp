#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14030edb0
// TESCombatStyle::TESCombatStyle   tescombatstyle.cpp:169
namespace f4m_14030edc0 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};


// A combat style.  src: PC_PDB_2019 (class name, base, field and data type names); data field names src: modding
// community (CommonLibF4)
class TESCombatStyle : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESCombatStyle();
    virtual ~TESCombatStyle();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // src: reasoned (default values from the game)
    struct CombatStyleGeneralData {
        CombatStyleGeneralData() : offensiveMult(0.5f), defensiveMult(0.5f), groupOffensiveMult(1.0f), meleeScoreMult(1.0f), magicScoreMult(1.0f), rangedScoreMult(1.0f), shoutScoreMult(1.0f), unarmedScoreMult(1.0f), staffScoreMult(1.0f), avoidThreatChance(0.2f), dodgeThreatChance(0.2f), evadeThreatChance(0.2f) {}
        float offensiveMult;
        float defensiveMult;
        float groupOffensiveMult;
        float meleeScoreMult;
        float magicScoreMult;
        float rangedScoreMult;
        float shoutScoreMult;
        float unarmedScoreMult;
        float staffScoreMult;
        float avoidThreatChance;
        float dodgeThreatChance;
        float evadeThreatChance;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleMeleeData {
        CombatStyleMeleeData() : attackIncapacitatedMult(1.0f), powerAttackIncapacitatedMult(1.0f), powerAttackBlockingMult(1.0f), bashMult(1.0f), bashRecoilMult(1.0f), bashAttackMult(1.0f), bashPowerAttackMult(1.0f), specialAttackMult(0.1f), blockWhenStaggeredMult(1.0f), attackStaggeredMult(1.0f) {}
        float attackIncapacitatedMult;
        float powerAttackIncapacitatedMult;
        float powerAttackBlockingMult;
        float bashMult;
        float bashRecoilMult;
        float bashAttackMult;
        float bashPowerAttackMult;
        float specialAttackMult;
        float blockWhenStaggeredMult;
        float attackStaggeredMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleRangedData {
        CombatStyleRangedData() : accuracyMult(0.75f) {}
        float accuracyMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleCloseRangeData {
        CombatStyleCloseRangeData() : circleMult(0.2f), fallbackMult(0.2f), flankDistanceMult(0.2f), stalkTimeMult(0.2f), chargeDistanceMult(0.2f), flipThrowProbability(0.0f), sprintFastProbability(0.0f), sideStepProbability(0.0f), throwMaxTargets(1), flankVarianceMult(0.5f) {}
        float circleMult;
        float fallbackMult;
        float flankDistanceMult;
        float stalkTimeMult;
        float chargeDistanceMult;
        float flipThrowProbability;
        float sprintFastProbability;
        float sideStepProbability;
        float disengageProbability;
        uint32_t throwMaxTargets;
        float flankVarianceMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleLongRangeData {
        CombatStyleLongRangeData() : strafeMult(0.5f), adjustRangeMult(0.5f), crouchMult(0.5f), waitMult(0.5f), rangeMult(0.5f) {}
        float strafeMult;
        float adjustRangeMult;
        float crouchMult;
        float waitMult;
        float rangeMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleCoverData {
        CombatStyleCoverData() : coverSearchDistanceMult(0.5f) {}
        float coverSearchDistanceMult;
    };
    // src: reasoned (default values from the game)
    struct CombatStyleFlightData {
        CombatStyleFlightData() : hoverChance(0.5f), diveBombChance(1.0f), groundAttackChance(0.5f), hoverTime(0.5f), groundAttackTime(0.5f), perchAttackChance(0.5f), perchAttackTime(0.5f), flyingAttackChance(0.75f) {}
        float hoverChance;
        float diveBombChance;
        float groundAttackChance;
        float hoverTime;
        float groundAttackTime;
        float perchAttackChance;
        float perchAttackTime;
        float flyingAttackChance;
    };

    CombatStyleGeneralData GeneralData;        // +20
    CombatStyleMeleeData MeleeData;            // +50
    CombatStyleRangedData RangedData;          // +78
    CombatStyleCloseRangeData CloseRangeData;  // +7C
    CombatStyleLongRangeData LongRangeData;    // +A8
    CombatStyleCoverData CoverData;            // +BC
    CombatStyleFlightData FlightData;          // +C0
    uint32_t uiFlags;                          // +E0
};

// Builds a combat style with the default values.
// src: PC_PDB_2019 0x14030edc0
TESCombatStyle::TESCombatStyle() : uiFlags(1)
{
    formType = 0x53;
    InitializeData();
}
}   // namespace f4m_14030edc0
