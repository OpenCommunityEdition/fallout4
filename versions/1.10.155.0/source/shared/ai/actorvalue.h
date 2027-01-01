#pragma once
#include <functional>
#include "bscore/bsassert.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/bgslocalizedstring.h"

#undef BS_FILE
#ifdef BS_ALT_ACTORVALUE   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\formulas\\../AI/ActorValue.h"
#elif defined(BS_ALT2_ACTORVALUE)
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\magic\\../AI/ActorValue.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\ai\\ActorValue.h"
#endif

class Actor;
class ActorValue;
class ActorValueInfo;
class ActorValueOwner;
class BSTArrayHeapAllocator;
class TESFile;
template <class T, int U> class DynamicMemoryManagementPol;

enum ACTOR_AGGRESSION {
    ACTOR_AGGRESSION_CALMED = -1,
    ACTOR_AGGRESSION_UNAGGRESSIVE,
    ACTOR_AGGRESSION_AGGRESSIVE,
    ACTOR_AGGRESSION_VERY_AGGRESSIVE,
    ACTOR_AGGRESSION_FRENZIED,
    ACTOR_AGGRESSION_MAX = 3,
};

enum LOGIC_OPERATION_VALUE {
    LOGIC_NOOP,
    LOGIC_AND,
    LOGIC_OR,
    LOGIC_XOR,
    LOGIC_NAND,
    LOGIC_NOR,
    LOGIC_XNOR,
    LOGIC_COUNT,
};

enum DifficultyLevel {
    DIFFICULTY_VERY_EASY,
    DIFFICULTY_LOW = 0,
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD,
    DIFFICULTY_VERY_HARD,
    DIFFICULTY_SURVIVAL,
    DIFFICULTY_TRUE_SURVIVAL,
    DIFFICULTY_HIGH = 6,
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    enum Flags {
        DEPRECATED = 2,
        ENUMERATION = 4,
        NO_SCRIPT_MODAV = 8,
        CACHE = 16,
        CACHE_PERMANENT = 32,
        ALWAYS_CLAMP = 64,
        IMPLICIT_BASE_0 = 0x400,
        IMPLICIT_BASE_1 = 0x800,
        IMPLICIT_BASE_100 = 0x1000,
        IMPLICIT_USER_DEFINED = 0x2000,
        AVAILABLE_FLAG = 0x4000,
        DERIVED_ALWAYS = 0x8000,
        BASE_USE_AUTOCALCED_VALUE = 0x10000,
        MIN_ONE = 0x100000,
        MAX_TEN = 0x200000,
        MAX_ONE_HUNDRED = 0x400000,
        SCALE_BY_100 = 0x800000,
        PERCENTAGE = 0x1000000,
        DAMAGE_MIN_ZERO = 0x2000000,
        DAMAGE_IS_POSITIVE = 0x4000000,
        GOD_MODE_NO_DAMAGE = 0x8000000,
        DOES_NOT_RECOVER = 0x10000000,
        HARDCODED = -2147483648,
    };
    enum AVType {
        DERIVED_ATTRIBUTE,
        ATTRIBUTE,
        SKILL,
        AI_ATTRIBUTE,
        RESISTANCE,
        CONDITION,
        CHARGE,
        INT_VALUE,
        VARIABLE,
        RESOURCE,
        TYPE_COUNT,
    };
    ActorValue();
    ~ActorValue();
    // A hardcoded actor value, by its name.
#define HARDCODED_ACTOR_VALUE(line, name) \
    static const ActorValueInfo &Q##name() { \
        BSASSERT(line, QInstance().p##name, "Hard-Coded Actor Value not assigned in RegisterActorValue!"); \
        return *QInstance().p##name; \
    }

    HARDCODED_ACTOR_VALUE(191, ABSORB_CHANCE)
    HARDCODED_ACTOR_VALUE(192, ACTION_POINTS)
    HARDCODED_ACTOR_VALUE(193, AGGRESSION)
    HARDCODED_ACTOR_VALUE(194, AGILITY)
    HARDCODED_ACTOR_VALUE(195, AIM_STABILITY)
    HARDCODED_ACTOR_VALUE(196, ALCHEMY)
    HARDCODED_ACTOR_VALUE(197, ANIMATION_MULT)
    HARDCODED_ACTOR_VALUE(198, ARMOR_PERKS)
    HARDCODED_ACTOR_VALUE(199, ASSISTANCE)
    HARDCODED_ACTOR_VALUE(200, ATTACK_DAMAGE_MULT)
    HARDCODED_ACTOR_VALUE(201, BLINDNESS)
    HARDCODED_ACTOR_VALUE(202, BLOCK)
    HARDCODED_ACTOR_VALUE(203, BLOODY_MESS)
    HARDCODED_ACTOR_VALUE(204, BOW_SPEED_BONUS)
    HARDCODED_ACTOR_VALUE(205, BOW_STAGGER_BONUS)
    HARDCODED_ACTOR_VALUE(206, BRAIN_CONDITION)
    HARDCODED_ACTOR_VALUE(207, CARRY_WEIGHT)
    HARDCODED_ACTOR_VALUE(208, CHARISMA)
    HARDCODED_ACTOR_VALUE(209, COMBAT_HEALTH_REGEN_MULT)
    HARDCODED_ACTOR_VALUE(210, CONFIDENCE)
    HARDCODED_ACTOR_VALUE(211, CRITICAL_CHANCE)
    HARDCODED_ACTOR_VALUE(212, DAMAGE_RESISTANCE)
    HARDCODED_ACTOR_VALUE(213, DEAFNESS)
    HARDCODED_ACTOR_VALUE(214, ENCHANTING)
    HARDCODED_ACTOR_VALUE(215, ENDURANCE)
    HARDCODED_ACTOR_VALUE(216, ENDURANCE_CONDITION)
    HARDCODED_ACTOR_VALUE(217, EXPERIENCE)
    HARDCODED_ACTOR_VALUE(218, HEALTH)
    HARDCODED_ACTOR_VALUE(219, HEAL_RATE_MULT)
    HARDCODED_ACTOR_VALUE(220, IDLE_CHATTER_TIME_MIN)
    HARDCODED_ACTOR_VALUE(221, IDLE_CHATTER_TIME_MAX)
    HARDCODED_ACTOR_VALUE(222, IGNORE_CRIPPLED_LIMBS)
    HARDCODED_ACTOR_VALUE(223, INTELLIGENCE)
    HARDCODED_ACTOR_VALUE(224, INVISIBILITY)
    HARDCODED_ACTOR_VALUE(225, KARMA)
    HARDCODED_ACTOR_VALUE(226, LEFT_ATTACK_CONDITION)
    HARDCODED_ACTOR_VALUE(227, LEFT_ITEM_CHARGE)
    HARDCODED_ACTOR_VALUE(228, LEFT_MOBILITY_CONDITION)
    HARDCODED_ACTOR_VALUE(229, LEFT_WEAPON_SPEED_MULT)
    HARDCODED_ACTOR_VALUE(230, LOCKPICKING)
    HARDCODED_ACTOR_VALUE(231, LUCK)
    HARDCODED_ACTOR_VALUE(232, MASS)
    HARDCODED_ACTOR_VALUE(233, MELEE_DAMAGE)
    HARDCODED_ACTOR_VALUE(234, MORALITY)
    HARDCODED_ACTOR_VALUE(235, MOVEMENT_NOISE_MULT)
    HARDCODED_ACTOR_VALUE(236, NIGHT_EYE_BONUS)
    HARDCODED_ACTOR_VALUE(237, PERCEPTION)
    HARDCODED_ACTOR_VALUE(238, PERCEPTION_CONDITION)
    HARDCODED_ACTOR_VALUE(239, PICKPOCKET)
    HARDCODED_ACTOR_VALUE(240, POISON_RESISTANCE)
    HARDCODED_ACTOR_VALUE(241, POWER_ARMOR_BATTERY)
    HARDCODED_ACTOR_VALUE(242, POWER_ARMOR_HEAD_CONDITION)
    HARDCODED_ACTOR_VALUE(243, POWER_ARMOR_TORSO_CONDITION)
    HARDCODED_ACTOR_VALUE(244, POWER_ARMOR_LEFT_ARM_CONDITION)
    HARDCODED_ACTOR_VALUE(245, POWER_ARMOR_RIGHT_ARM_CONDITION)
    HARDCODED_ACTOR_VALUE(246, POWER_ARMOR_LEFT_LEG_CONDITION)
    HARDCODED_ACTOR_VALUE(247, POWER_ARMOR_RIGHT_LEG_CONDITION)
    HARDCODED_ACTOR_VALUE(248, RAD_HEALTH_MAX)
    HARDCODED_ACTOR_VALUE(249, RADS)
    HARDCODED_ACTOR_VALUE(250, FATIGUE_AP_MAX)
    HARDCODED_ACTOR_VALUE(251, FATIGUE)
    HARDCODED_ACTOR_VALUE(253, REFLECT_DAMAGE)
    HARDCODED_ACTOR_VALUE(254, RESTORE_CONDITION_RATE)
    HARDCODED_ACTOR_VALUE(255, RIGHT_ATTACK_CONDITION)
    HARDCODED_ACTOR_VALUE(256, RIGHT_ITEM_CHARGE)
    HARDCODED_ACTOR_VALUE(257, RIGHT_MOBILITY_CONDITION)
    HARDCODED_ACTOR_VALUE(258, ROTATION_SPEED_CONDITION)
    HARDCODED_ACTOR_VALUE(259, SHIELD_PERKS)
    HARDCODED_ACTOR_VALUE(260, SHOUT_RECOVERY_MULT)
    HARDCODED_ACTOR_VALUE(261, SNEAK)
    HARDCODED_ACTOR_VALUE(262, SPEECHCRAFT)
    HARDCODED_ACTOR_VALUE(263, SPEED_MULT)
    HARDCODED_ACTOR_VALUE(264, STAMINA)
    HARDCODED_ACTOR_VALUE(265, STRENGTH)
    HARDCODED_ACTOR_VALUE(266, SUSPICIOUS)
    HARDCODED_ACTOR_VALUE(267, TELEKINESIS)
    HARDCODED_ACTOR_VALUE(268, UNARMED_DAMAGE)
    HARDCODED_ACTOR_VALUE(269, VANS_PERK)
    HARDCODED_ACTOR_VALUE(270, WARD_POWER)
    HARDCODED_ACTOR_VALUE(271, WAITING_FOR_PLAYER)
    HARDCODED_ACTOR_VALUE(272, WATER_BREATHING)
    HARDCODED_ACTOR_VALUE(273, WATER_WALKING)
    HARDCODED_ACTOR_VALUE(274, WEAPON_SPEED_MULT)
    HARDCODED_ACTOR_VALUE(275, WEAP_RELOAD_SPEED_MULT)
    HARDCODED_ACTOR_VALUE(276, RESTORE_HEALTH_RATE)
    HARDCODED_ACTOR_VALUE(277, RESTORE_AP_RATE)
    HARDCODED_ACTOR_VALUE(278, AP_RATE_MULT)
    HARDCODED_ACTOR_VALUE(279, RESTORE_RADS_RATE)
    HARDCODED_ACTOR_VALUE(280, RADS_RATE_MULT)
    HARDCODED_ACTOR_VALUE(281, RESTORE_FATIGUE_RATE)
    HARDCODED_ACTOR_VALUE(282, FATIGUE_RATE_MULT)
    HARDCODED_ACTOR_VALUE(283, CONDITION_RATE_MULT)
    HARDCODED_ACTOR_VALUE(284, FIRE_RESISTANCE)
    HARDCODED_ACTOR_VALUE(285, ELECTRICAL_RESISTANCE)
    HARDCODED_ACTOR_VALUE(286, FROST_RESISTANCE)
    HARDCODED_ACTOR_VALUE(287, MAGIC_RESISTANCE)
    HARDCODED_ACTOR_VALUE(288, RAD_INGESTION_RESISTANCE)
    HARDCODED_ACTOR_VALUE(289, RAD_EXPOSURE_RESISTANCE)
    HARDCODED_ACTOR_VALUE(290, ENERGY)
    HARDCODED_ACTOR_VALUE(291, ENERGY_RESISTANCE)
    HARDCODED_ACTOR_VALUE(292, PARALYSIS)
    HARDCODED_ACTOR_VALUE(293, ATTACK_CONDITION_ALT1)
    HARDCODED_ACTOR_VALUE(294, ATTACK_CONDITION_ALT2)
    HARDCODED_ACTOR_VALUE(295, ATTACK_CONDITION_ALT3)
    HARDCODED_ACTOR_VALUE(296, POWER_GENERATED)
    HARDCODED_ACTOR_VALUE(297, POWER_RADIATION)
    HARDCODED_ACTOR_VALUE(298, POWER_REQUIRED)
    HARDCODED_ACTOR_VALUE(299, RESOURCE_FOOD)
    HARDCODED_ACTOR_VALUE(300, RESOURCE_WATER)
    HARDCODED_ACTOR_VALUE(301, RESOURCE_SAFETY)
    HARDCODED_ACTOR_VALUE(302, RESOURCE_BED)
    HARDCODED_ACTOR_VALUE(303, RESOURCE_HAPPINESS)
    HARDCODED_ACTOR_VALUE(304, RESOURCE_ARTILLERY)
    HARDCODED_ACTOR_VALUE(305, WORKSHOP_ITEM_OVERLAP)
    HARDCODED_ACTOR_VALUE(306, WORKSHOP_ITEM_CLAMP_DIRECTION)
    HARDCODED_ACTOR_VALUE(307, WORKSHOP_ITEM_Z_OFFSET)
    HARDCODED_ACTOR_VALUE(308, WORKSHOP_PLAYER_OWNED)
    HARDCODED_ACTOR_VALUE(309, WORKSHOP_ACTOR_WOUNDED)
    HARDCODED_ACTOR_VALUE(310, WORKSHOP_STACKABLE_ITEM)
    HARDCODED_ACTOR_VALUE(311, WORKSHOP_SNAP_POINT_RADIUS)
    HARDCODED_ACTOR_VALUE(312, WORKSHOP_ANYTHING_IS_GROUND)
    HARDCODED_ACTOR_VALUE(313, WORKSHOP_MAX_TRIANGLES)
    HARDCODED_ACTOR_VALUE(314, WORKSHOP_MAX_DRAWS)
    HARDCODED_ACTOR_VALUE(315, WORKSHOP_CURRENT_TRIANGLES)
    HARDCODED_ACTOR_VALUE(316, WORKSHOP_CURRENT_DRAWS)
    HARDCODED_ACTOR_VALUE(317, WORKSHOP_IGNORE_SIMPLE_INTERSECTIONS)
    HARDCODED_ACTOR_VALUE(318, WORKSHOP_ALLOW_UNSUPPORTED_STACKING)
    HARDCODED_ACTOR_VALUE(319, WORKSHOP_SNAP_TRANSMITS_POWER)
    HARDCODED_ACTOR_VALUE(320, WORKSHOP_POWER_CONNECTION)
    HARDCODED_ACTOR_VALUE(321, LOGIC_OPERATION)
    HARDCODED_ACTOR_VALUE(322, LOGIC_OUTPUT)
    HARDCODED_ACTOR_VALUE(323, IGNORE_PLAYER_WHILE_FRENZIED)

#undef HARDCODED_ACTOR_VALUE

    // Calls a functor for the actor values of a type, until it returns Stop.
    template <class Functor>
    static void ForEachActorValue(const Functor &arFunctor, AVType aeType);

    static void InitializeActorValues();
    static void AddHardcodedActorValuesToDataHandler();
    static const ActorValueInfo * FromFullCacheIndex(unsigned int auiIndex);
    static const ActorValueInfo * FromPermanentCacheIndex(unsigned int auiIndex);
    static const unsigned int QFullCacheCount() { return iFullCacheIndexCounter; }
    static const unsigned int QPermanentCacheCount() { return iPermanentCacheIndexCounter; }
    static const ActorValueInfo * RemapActorValueIndex(int aiOldActorValue);
    static unsigned int GetAVTypeCount(ActorValue::AVType aeType);
    void RegisterActorValues();
    void FreeActorValues();
    static void AddConditionActorValue(ActorValueInfo * apInfo);
private:
    ActorValueInfo * RegisterActorValue(int aiOldActorValue, const char * apEditorID, ActorValue::AVType aeAVType, unsigned int auiSortIndex, unsigned int auFlags, std::function<float __cdecl(ActorValueOwner const *,ActorValueInfo const &)> apDerivationFunction, unsigned int auiNumDependentActorValues, ...);
    static int iFullCacheIndexCounter;
    static int iPermanentCacheIndexCounter;
    ActorValueInfo * pABSORB_CHANCE;  // 0x0
    ActorValueInfo * pACTION_POINTS;  // 0x8
    ActorValueInfo * pAGGRESSION;  // 0x10
    ActorValueInfo * pAGILITY;  // 0x18
    ActorValueInfo * pAIM_STABILITY;  // 0x20
    ActorValueInfo * pALCHEMY;  // 0x28
    ActorValueInfo * pANIMATION_MULT;  // 0x30
    ActorValueInfo * pARMOR_PERKS;  // 0x38
    ActorValueInfo * pASSISTANCE;  // 0x40
    ActorValueInfo * pATTACK_DAMAGE_MULT;  // 0x48
    ActorValueInfo * pBLINDNESS;  // 0x50
    ActorValueInfo * pBLOCK;  // 0x58
    ActorValueInfo * pBLOODY_MESS;  // 0x60
    ActorValueInfo * pBOW_SPEED_BONUS;  // 0x68
    ActorValueInfo * pBOW_STAGGER_BONUS;  // 0x70
    ActorValueInfo * pBRAIN_CONDITION;  // 0x78
    ActorValueInfo * pCARRY_WEIGHT;  // 0x80
    ActorValueInfo * pCHARISMA;  // 0x88
    ActorValueInfo * pCOMBAT_HEALTH_REGEN_MULT;  // 0x90
    ActorValueInfo * pCONFIDENCE;  // 0x98
    ActorValueInfo * pCRITICAL_CHANCE;  // 0xa0
    ActorValueInfo * pDAMAGE_RESISTANCE;  // 0xa8
    ActorValueInfo * pDEAFNESS;  // 0xb0
    ActorValueInfo * pENCHANTING;  // 0xb8
    ActorValueInfo * pENDURANCE;  // 0xc0
    ActorValueInfo * pENDURANCE_CONDITION;  // 0xc8
    ActorValueInfo * pEXPERIENCE;  // 0xd0
    ActorValueInfo * pHEALTH;  // 0xd8
    ActorValueInfo * pHEAL_RATE_MULT;  // 0xe0
    ActorValueInfo * pIDLE_CHATTER_TIME_MIN;  // 0xe8
    ActorValueInfo * pIDLE_CHATTER_TIME_MAX;  // 0xf0
    ActorValueInfo * pIGNORE_CRIPPLED_LIMBS;  // 0xf8
    ActorValueInfo * pINTELLIGENCE;  // 0x100
    ActorValueInfo * pINVISIBILITY;  // 0x108
    ActorValueInfo * pKARMA;  // 0x110
    ActorValueInfo * pLEFT_ATTACK_CONDITION;  // 0x118
    ActorValueInfo * pLEFT_ITEM_CHARGE;  // 0x120
    ActorValueInfo * pLEFT_MOBILITY_CONDITION;  // 0x128
    ActorValueInfo * pLEFT_WEAPON_SPEED_MULT;  // 0x130
    ActorValueInfo * pLOCKPICKING;  // 0x138
    ActorValueInfo * pLUCK;  // 0x140
    ActorValueInfo * pMASS;  // 0x148
    ActorValueInfo * pMELEE_DAMAGE;  // 0x150
    ActorValueInfo * pMORALITY;  // 0x158
    ActorValueInfo * pMOVEMENT_NOISE_MULT;  // 0x160
    ActorValueInfo * pNIGHT_EYE_BONUS;  // 0x168
    ActorValueInfo * pPERCEPTION;  // 0x170
    ActorValueInfo * pPERCEPTION_CONDITION;  // 0x178
    ActorValueInfo * pPICKPOCKET;  // 0x180
    ActorValueInfo * pPOISON_RESISTANCE;  // 0x188
    ActorValueInfo * pPOWER_ARMOR_BATTERY;  // 0x190
    ActorValueInfo * pPOWER_ARMOR_HEAD_CONDITION;  // 0x198
    ActorValueInfo * pPOWER_ARMOR_TORSO_CONDITION;  // 0x1a0
    ActorValueInfo * pPOWER_ARMOR_LEFT_ARM_CONDITION;  // 0x1a8
    ActorValueInfo * pPOWER_ARMOR_RIGHT_ARM_CONDITION;  // 0x1b0
    ActorValueInfo * pPOWER_ARMOR_LEFT_LEG_CONDITION;  // 0x1b8
    ActorValueInfo * pPOWER_ARMOR_RIGHT_LEG_CONDITION;  // 0x1c0
    ActorValueInfo * pRAD_HEALTH_MAX;  // 0x1c8
    ActorValueInfo * pRADS;  // 0x1d0
    ActorValueInfo * pFATIGUE_AP_MAX;  // 0x1d8
    ActorValueInfo * pFATIGUE;  // 0x1e0
    ActorValueInfo * pREFLECT_DAMAGE;  // 0x1e8
    ActorValueInfo * pRESTORE_CONDITION_RATE;  // 0x1f0
    ActorValueInfo * pRIGHT_ATTACK_CONDITION;  // 0x1f8
    ActorValueInfo * pRIGHT_ITEM_CHARGE;  // 0x200
    ActorValueInfo * pRIGHT_MOBILITY_CONDITION;  // 0x208
    ActorValueInfo * pROTATION_SPEED_CONDITION;  // 0x210
    ActorValueInfo * pSHIELD_PERKS;  // 0x218
    ActorValueInfo * pSHOUT_RECOVERY_MULT;  // 0x220
    ActorValueInfo * pSNEAK;  // 0x228
    ActorValueInfo * pSPEECHCRAFT;  // 0x230
    ActorValueInfo * pSPEED_MULT;  // 0x238
    ActorValueInfo * pSTAMINA;  // 0x240
    ActorValueInfo * pSTRENGTH;  // 0x248
    ActorValueInfo * pSUSPICIOUS;  // 0x250
    ActorValueInfo * pTELEKINESIS;  // 0x258
    ActorValueInfo * pUNARMED_DAMAGE;  // 0x260
    ActorValueInfo * pVANS_PERK;  // 0x268
    ActorValueInfo * pWARD_POWER;  // 0x270
    ActorValueInfo * pWAITING_FOR_PLAYER;  // 0x278
    ActorValueInfo * pWATER_BREATHING;  // 0x280
    ActorValueInfo * pWATER_WALKING;  // 0x288
    ActorValueInfo * pWEAPON_SPEED_MULT;  // 0x290
    ActorValueInfo * pWEAP_RELOAD_SPEED_MULT;  // 0x298
    ActorValueInfo * pRESTORE_HEALTH_RATE;  // 0x2a0
    ActorValueInfo * pRESTORE_AP_RATE;  // 0x2a8
    ActorValueInfo * pAP_RATE_MULT;  // 0x2b0
    ActorValueInfo * pRESTORE_RADS_RATE;  // 0x2b8
    ActorValueInfo * pRADS_RATE_MULT;  // 0x2c0
    ActorValueInfo * pRESTORE_FATIGUE_RATE;  // 0x2c8
    ActorValueInfo * pFATIGUE_RATE_MULT;  // 0x2d0
    ActorValueInfo * pCONDITION_RATE_MULT;  // 0x2d8
    ActorValueInfo * pFIRE_RESISTANCE;  // 0x2e0
    ActorValueInfo * pELECTRICAL_RESISTANCE;  // 0x2e8
    ActorValueInfo * pFROST_RESISTANCE;  // 0x2f0
    ActorValueInfo * pMAGIC_RESISTANCE;  // 0x2f8
    ActorValueInfo * pRAD_INGESTION_RESISTANCE;  // 0x300
    ActorValueInfo * pRAD_EXPOSURE_RESISTANCE;  // 0x308
    ActorValueInfo * pENERGY;  // 0x310
    ActorValueInfo * pENERGY_RESISTANCE;  // 0x318
    ActorValueInfo * pPARALYSIS;  // 0x320
    ActorValueInfo * pATTACK_CONDITION_ALT1;  // 0x328
    ActorValueInfo * pATTACK_CONDITION_ALT2;  // 0x330
    ActorValueInfo * pATTACK_CONDITION_ALT3;  // 0x338
    ActorValueInfo * pPOWER_GENERATED;  // 0x340
    ActorValueInfo * pPOWER_RADIATION;  // 0x348
    ActorValueInfo * pPOWER_REQUIRED;  // 0x350
    ActorValueInfo * pRESOURCE_FOOD;  // 0x358
    ActorValueInfo * pRESOURCE_WATER;  // 0x360
    ActorValueInfo * pRESOURCE_SAFETY;  // 0x368
    ActorValueInfo * pRESOURCE_BED;  // 0x370
    ActorValueInfo * pRESOURCE_HAPPINESS;  // 0x378
    ActorValueInfo * pRESOURCE_ARTILLERY;  // 0x380
    ActorValueInfo * pWORKSHOP_ITEM_OVERLAP;  // 0x388
    ActorValueInfo * pWORKSHOP_ITEM_CLAMP_DIRECTION;  // 0x390
    ActorValueInfo * pWORKSHOP_ITEM_Z_OFFSET;  // 0x398
    ActorValueInfo * pWORKSHOP_PLAYER_OWNED;  // 0x3a0
    ActorValueInfo * pWORKSHOP_ACTOR_WOUNDED;  // 0x3a8
    ActorValueInfo * pWORKSHOP_STACKABLE_ITEM;  // 0x3b0
    ActorValueInfo * pWORKSHOP_SNAP_POINT_RADIUS;  // 0x3b8
    ActorValueInfo * pWORKSHOP_ANYTHING_IS_GROUND;  // 0x3c0
    ActorValueInfo * pWORKSHOP_MAX_TRIANGLES;  // 0x3c8
    ActorValueInfo * pWORKSHOP_MAX_DRAWS;  // 0x3d0
    ActorValueInfo * pWORKSHOP_CURRENT_TRIANGLES;  // 0x3d8
    ActorValueInfo * pWORKSHOP_CURRENT_DRAWS;  // 0x3e0
    ActorValueInfo * pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS;  // 0x3e8
    ActorValueInfo * pWORKSHOP_ALLOW_UNSUPPORTED_STACKING;  // 0x3f0
    ActorValueInfo * pWORKSHOP_SNAP_TRANSMITS_POWER;  // 0x3f8
    ActorValueInfo * pWORKSHOP_POWER_CONNECTION;  // 0x400
    ActorValueInfo * pLOGIC_OPERATION;  // 0x408
    ActorValueInfo * pLOGIC_OUTPUT;  // 0x410
    ActorValueInfo * pIGNORE_PLAYER_WHILE_FRENZIED;  // 0x418
    BSTArray<ActorValueInfo *, BSTArrayHeapAllocator> kHardcodedActorValuesA;  // 0x420
    BSTArray<ActorValueInfo *, BSTArrayHeapAllocator> ConditionActorValuesA;  // 0x438
    unsigned int uiAVTypeCounts[10];  // 0x450
};

class ActorValueInfo : public TESForm, public TESFullName, public TESDescription {
    friend class ActorValue;
    ActorValueInfo(const ActorValueInfo &);
public:
    ActorValueInfo();
    ActorValueInfo(int aiOldActorValue, const char * apEditorID, ActorValue::AVType aeAVType, unsigned int auFlags);
    virtual ~ActorValueInfo();
    bool operator==(const ActorValueInfo *arCompare) const { return this == arCompare; }
    bool operator==(const ActorValueInfo &arCompare) const { return this == &arCompare; }
    bool operator!=(const ActorValueInfo *arCompare) const { return this != arCompare; }
    bool operator!=(const ActorValueInfo &arCompare) const { return this != &arCompare; }
    virtual void ClearData();
    unsigned int QEnumCount() const { return uiEnumCount; }
    void AddEnumeration(const char * acName);
    const char *GetEnumeratedName(unsigned int auiIndex) const { return auiIndex < uiEnumCount ? sEnumNames[auiIndex] : 0; }
    int QFullCacheIndex() const { return iFullCacheIndex; }
    int QPermanentCacheIndex() const { return iPermanentCacheIndex; }
    float QDefaultValue() const { return fDefaultValue; }
    ActorValue::AVType QType() const { return eAVType; }
    bool IsFlagSet(ActorValue::Flags aiFlag) const { return (uFlags & aiFlag) != 0; }
    void SetFlag(ActorValue::Flags aiFlag, bool abValue) {
        if (abValue)
            uFlags |= aiFlag;
        else
            uFlags &= ~aiFlag;
    }
    const char * GetActorValueName() const;
    unsigned int QDependentActorValueCount() const { return uiNumDependentActorValues; }
    const ActorValueInfo *QDependentActorValue(unsigned int auiIndex) const {
        return auiIndex < uiNumDependentActorValues ? pDependentActorValues[auiIndex] : 0;
    }
    float ClampActorValue(float afValue) const;
    bool HasImplicitBaseValue(float & afBaseValue) const;
    bool GetDerivedActorValue(const ActorValueOwner * apActor, float & afValue) const;
    const char * QAbbreviation() const;
    virtual bool Load(TESFile * apFile);
#ifndef BETAVERSION
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString(); }
    virtual bool SetFormEditorID(const char *);
#endif
    const char * GetDefaultPath() const;
    void SetModifiedCallback(std::function<void __cdecl(Actor *,ActorValueInfo const &,float,float,Actor *)> apFunction) {
        pModifiedCallback = apFunction;
    }
    void CallModifiedCallback(Actor * apActor, float afOriginalValue, float afDelta, Actor * apActorSource) const;
private:
    ActorValueInfo & operator=(const ActorValueInfo &);
public:
    static const unsigned int uiTypeID = AVIF_ID;
private:
    std::function<void __cdecl(Actor *,ActorValueInfo const &,float,float,Actor *)> pModifiedCallback;  // 0x48
#ifndef BETAVERSION
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 0x68
#endif
    const ActorValueInfo * pDependentActorValues[15];  // 0x78
    std::function<float __cdecl(ActorValueOwner const *,ActorValueInfo const &)> pDerivationFunction;  // 0xf0
    const char * sEnumNames[10];  // 0x110
    BGSLocalizedString strAbbreviation;  // 0x160
    int iOldActorValue;  // 0x168
    unsigned int uFlags;  // 0x16c
    ActorValue::AVType eAVType;  // 0x170
    unsigned int uiNumDependentActorValues;  // 0x174
    unsigned int uiEnumCount;  // 0x178
    int iFullCacheIndex;  // 0x17c
    int iPermanentCacheIndex;  // 0x180
    float fDefaultValue;  // 0x184
    unsigned int uiSortIndex;  // 0x188
};

// The condition values in the order in which they were registered, all others from the data handler (TYPE_COUNT: of all types).
// A source that calls this includes shared/fileio/tesdatahandler.h.
template <class Functor>
void ActorValue::ForEachActorValue(const Functor &arFunctor, AVType aeType) {
    if (aeType == CONDITION) {
        for (ActorValueInfo *pinfo : QInstance().ConditionActorValuesA) {
            BSContainer::ForEachResult result = pinfo ? arFunctor(*pinfo) : BSContainer::Continue;
            if (result == BSContainer::Stop)
                break;
        }
    } else {
        TESDataHandler::QInstance().ForEachFormOfType(AVIF_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
            ActorValueInfo *pinfo = static_cast<ActorValueInfo *>(apForm);
            if ((aeType == TYPE_COUNT || pinfo->QType() == aeType) && !pinfo->IsFlagSet(DEPRECATED))
                return arFunctor(*pinfo);
            return BSContainer::Continue;
        });
    }
}
