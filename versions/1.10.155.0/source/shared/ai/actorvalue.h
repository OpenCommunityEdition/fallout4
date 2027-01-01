#pragma once
#include <functional>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/bgslocalizedstring.h"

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
    static const ActorValueInfo &QABSORB_CHANCE() { return *QInstance().pABSORB_CHANCE; }
    static const ActorValueInfo &QACTION_POINTS() { return *QInstance().pACTION_POINTS; }
    static const ActorValueInfo &QAGGRESSION() { return *QInstance().pAGGRESSION; }
    static const ActorValueInfo &QAGILITY() { return *QInstance().pAGILITY; }
    static const ActorValueInfo &QAIM_STABILITY() { return *QInstance().pAIM_STABILITY; }
    static const ActorValueInfo &QALCHEMY() { return *QInstance().pALCHEMY; }
    static const ActorValueInfo &QANIMATION_MULT() { return *QInstance().pANIMATION_MULT; }
    static const ActorValueInfo &QARMOR_PERKS() { return *QInstance().pARMOR_PERKS; }
    static const ActorValueInfo &QASSISTANCE() { return *QInstance().pASSISTANCE; }
    static const ActorValueInfo &QATTACK_DAMAGE_MULT() { return *QInstance().pATTACK_DAMAGE_MULT; }
    static const ActorValueInfo &QBLINDNESS() { return *QInstance().pBLINDNESS; }
    static const ActorValueInfo &QBLOCK() { return *QInstance().pBLOCK; }
    static const ActorValueInfo &QBLOODY_MESS() { return *QInstance().pBLOODY_MESS; }
    static const ActorValueInfo &QBOW_SPEED_BONUS() { return *QInstance().pBOW_SPEED_BONUS; }
    static const ActorValueInfo &QBOW_STAGGER_BONUS() { return *QInstance().pBOW_STAGGER_BONUS; }
    static const ActorValueInfo &QBRAIN_CONDITION() { return *QInstance().pBRAIN_CONDITION; }
    static const ActorValueInfo &QCARRY_WEIGHT() { return *QInstance().pCARRY_WEIGHT; }
    static const ActorValueInfo &QCHARISMA() { return *QInstance().pCHARISMA; }
    static const ActorValueInfo &QCOMBAT_HEALTH_REGEN_MULT() { return *QInstance().pCOMBAT_HEALTH_REGEN_MULT; }
    static const ActorValueInfo &QCONFIDENCE() { return *QInstance().pCONFIDENCE; }
    static const ActorValueInfo &QCRITICAL_CHANCE() { return *QInstance().pCRITICAL_CHANCE; }
    static const ActorValueInfo &QDAMAGE_RESISTANCE() { return *QInstance().pDAMAGE_RESISTANCE; }
    static const ActorValueInfo &QDEAFNESS() { return *QInstance().pDEAFNESS; }
    static const ActorValueInfo &QENCHANTING() { return *QInstance().pENCHANTING; }
    static const ActorValueInfo &QENDURANCE() { return *QInstance().pENDURANCE; }
    static const ActorValueInfo &QENDURANCE_CONDITION() { return *QInstance().pENDURANCE_CONDITION; }
    static const ActorValueInfo &QEXPERIENCE() { return *QInstance().pEXPERIENCE; }
    static const ActorValueInfo &QHEALTH() { return *QInstance().pHEALTH; }
    static const ActorValueInfo &QHEAL_RATE_MULT() { return *QInstance().pHEAL_RATE_MULT; }
    static const ActorValueInfo &QIDLE_CHATTER_TIME_MIN() { return *QInstance().pIDLE_CHATTER_TIME_MIN; }
    static const ActorValueInfo &QIDLE_CHATTER_TIME_MAX() { return *QInstance().pIDLE_CHATTER_TIME_MAX; }
    static const ActorValueInfo &QIGNORE_CRIPPLED_LIMBS() { return *QInstance().pIGNORE_CRIPPLED_LIMBS; }
    static const ActorValueInfo &QINTELLIGENCE() { return *QInstance().pINTELLIGENCE; }
    static const ActorValueInfo &QINVISIBILITY() { return *QInstance().pINVISIBILITY; }
    static const ActorValueInfo &QKARMA() { return *QInstance().pKARMA; }
    static const ActorValueInfo &QLEFT_ATTACK_CONDITION() { return *QInstance().pLEFT_ATTACK_CONDITION; }
    static const ActorValueInfo &QLEFT_ITEM_CHARGE() { return *QInstance().pLEFT_ITEM_CHARGE; }
    static const ActorValueInfo &QLEFT_MOBILITY_CONDITION() { return *QInstance().pLEFT_MOBILITY_CONDITION; }
    static const ActorValueInfo &QLEFT_WEAPON_SPEED_MULT() { return *QInstance().pLEFT_WEAPON_SPEED_MULT; }
    static const ActorValueInfo &QLOCKPICKING() { return *QInstance().pLOCKPICKING; }
    static const ActorValueInfo &QLUCK() { return *QInstance().pLUCK; }
    static const ActorValueInfo &QMASS() { return *QInstance().pMASS; }
    static const ActorValueInfo &QMELEE_DAMAGE() { return *QInstance().pMELEE_DAMAGE; }
    static const ActorValueInfo &QMORALITY() { return *QInstance().pMORALITY; }
    static const ActorValueInfo &QMOVEMENT_NOISE_MULT() { return *QInstance().pMOVEMENT_NOISE_MULT; }
    static const ActorValueInfo &QNIGHT_EYE_BONUS() { return *QInstance().pNIGHT_EYE_BONUS; }
    static const ActorValueInfo &QPERCEPTION() { return *QInstance().pPERCEPTION; }
    static const ActorValueInfo &QPERCEPTION_CONDITION() { return *QInstance().pPERCEPTION_CONDITION; }
    static const ActorValueInfo &QPICKPOCKET() { return *QInstance().pPICKPOCKET; }
    static const ActorValueInfo &QPOISON_RESISTANCE() { return *QInstance().pPOISON_RESISTANCE; }
    static const ActorValueInfo &QPOWER_ARMOR_BATTERY() { return *QInstance().pPOWER_ARMOR_BATTERY; }
    static const ActorValueInfo &QPOWER_ARMOR_HEAD_CONDITION() { return *QInstance().pPOWER_ARMOR_HEAD_CONDITION; }
    static const ActorValueInfo &QPOWER_ARMOR_TORSO_CONDITION() { return *QInstance().pPOWER_ARMOR_TORSO_CONDITION; }
    static const ActorValueInfo &QPOWER_ARMOR_LEFT_ARM_CONDITION() { return *QInstance().pPOWER_ARMOR_LEFT_ARM_CONDITION; }
    static const ActorValueInfo &QPOWER_ARMOR_RIGHT_ARM_CONDITION() { return *QInstance().pPOWER_ARMOR_RIGHT_ARM_CONDITION; }
    static const ActorValueInfo &QPOWER_ARMOR_LEFT_LEG_CONDITION() { return *QInstance().pPOWER_ARMOR_LEFT_LEG_CONDITION; }
    static const ActorValueInfo &QPOWER_ARMOR_RIGHT_LEG_CONDITION() { return *QInstance().pPOWER_ARMOR_RIGHT_LEG_CONDITION; }
    static const ActorValueInfo &QRAD_HEALTH_MAX() { return *QInstance().pRAD_HEALTH_MAX; }
    static const ActorValueInfo &QRADS() { return *QInstance().pRADS; }
    static const ActorValueInfo &QFATIGUE_AP_MAX() { return *QInstance().pFATIGUE_AP_MAX; }
    static const ActorValueInfo &QFATIGUE() { return *QInstance().pFATIGUE; }
    static const ActorValueInfo &QREFLECT_DAMAGE() { return *QInstance().pREFLECT_DAMAGE; }
    static const ActorValueInfo &QRESTORE_CONDITION_RATE() { return *QInstance().pRESTORE_CONDITION_RATE; }
    static const ActorValueInfo &QRIGHT_ATTACK_CONDITION() { return *QInstance().pRIGHT_ATTACK_CONDITION; }
    static const ActorValueInfo &QRIGHT_ITEM_CHARGE() { return *QInstance().pRIGHT_ITEM_CHARGE; }
    static const ActorValueInfo &QRIGHT_MOBILITY_CONDITION() { return *QInstance().pRIGHT_MOBILITY_CONDITION; }
    static const ActorValueInfo &QROTATION_SPEED_CONDITION() { return *QInstance().pROTATION_SPEED_CONDITION; }
    static const ActorValueInfo &QSHIELD_PERKS() { return *QInstance().pSHIELD_PERKS; }
    static const ActorValueInfo &QSHOUT_RECOVERY_MULT() { return *QInstance().pSHOUT_RECOVERY_MULT; }
    static const ActorValueInfo &QSNEAK() { return *QInstance().pSNEAK; }
    static const ActorValueInfo &QSPEECHCRAFT() { return *QInstance().pSPEECHCRAFT; }
    static const ActorValueInfo &QSPEED_MULT() { return *QInstance().pSPEED_MULT; }
    static const ActorValueInfo &QSTAMINA() { return *QInstance().pSTAMINA; }
    static const ActorValueInfo &QSTRENGTH() { return *QInstance().pSTRENGTH; }
    static const ActorValueInfo &QSUSPICIOUS() { return *QInstance().pSUSPICIOUS; }
    static const ActorValueInfo &QTELEKINESIS() { return *QInstance().pTELEKINESIS; }
    static const ActorValueInfo &QUNARMED_DAMAGE() { return *QInstance().pUNARMED_DAMAGE; }
    static const ActorValueInfo &QVANS_PERK() { return *QInstance().pVANS_PERK; }
    static const ActorValueInfo &QWARD_POWER() { return *QInstance().pWARD_POWER; }
    static const ActorValueInfo &QWAITING_FOR_PLAYER() { return *QInstance().pWAITING_FOR_PLAYER; }
    static const ActorValueInfo &QWATER_BREATHING() { return *QInstance().pWATER_BREATHING; }
    static const ActorValueInfo &QWATER_WALKING() { return *QInstance().pWATER_WALKING; }
    static const ActorValueInfo &QWEAPON_SPEED_MULT() { return *QInstance().pWEAPON_SPEED_MULT; }
    static const ActorValueInfo &QWEAP_RELOAD_SPEED_MULT() { return *QInstance().pWEAP_RELOAD_SPEED_MULT; }
    static const ActorValueInfo &QRESTORE_HEALTH_RATE() { return *QInstance().pRESTORE_HEALTH_RATE; }
    static const ActorValueInfo &QRESTORE_AP_RATE() { return *QInstance().pRESTORE_AP_RATE; }
    static const ActorValueInfo &QAP_RATE_MULT() { return *QInstance().pAP_RATE_MULT; }
    static const ActorValueInfo &QRESTORE_RADS_RATE() { return *QInstance().pRESTORE_RADS_RATE; }
    static const ActorValueInfo &QRADS_RATE_MULT() { return *QInstance().pRADS_RATE_MULT; }
    static const ActorValueInfo &QRESTORE_FATIGUE_RATE() { return *QInstance().pRESTORE_FATIGUE_RATE; }
    static const ActorValueInfo &QFATIGUE_RATE_MULT() { return *QInstance().pFATIGUE_RATE_MULT; }
    static const ActorValueInfo &QCONDITION_RATE_MULT() { return *QInstance().pCONDITION_RATE_MULT; }
    static const ActorValueInfo &QFIRE_RESISTANCE() { return *QInstance().pFIRE_RESISTANCE; }
    static const ActorValueInfo &QELECTRICAL_RESISTANCE() { return *QInstance().pELECTRICAL_RESISTANCE; }
    static const ActorValueInfo &QFROST_RESISTANCE() { return *QInstance().pFROST_RESISTANCE; }
    static const ActorValueInfo &QMAGIC_RESISTANCE() { return *QInstance().pMAGIC_RESISTANCE; }
    static const ActorValueInfo &QRAD_INGESTION_RESISTANCE() { return *QInstance().pRAD_INGESTION_RESISTANCE; }
    static const ActorValueInfo &QRAD_EXPOSURE_RESISTANCE() { return *QInstance().pRAD_EXPOSURE_RESISTANCE; }
    static const ActorValueInfo &QENERGY() { return *QInstance().pENERGY; }
    static const ActorValueInfo &QENERGY_RESISTANCE() { return *QInstance().pENERGY_RESISTANCE; }
    static const ActorValueInfo &QPARALYSIS() { return *QInstance().pPARALYSIS; }
    static const ActorValueInfo &QATTACK_CONDITION_ALT1() { return *QInstance().pATTACK_CONDITION_ALT1; }
    static const ActorValueInfo &QATTACK_CONDITION_ALT2() { return *QInstance().pATTACK_CONDITION_ALT2; }
    static const ActorValueInfo &QATTACK_CONDITION_ALT3() { return *QInstance().pATTACK_CONDITION_ALT3; }
    static const ActorValueInfo &QPOWER_GENERATED() { return *QInstance().pPOWER_GENERATED; }
    static const ActorValueInfo &QPOWER_RADIATION() { return *QInstance().pPOWER_RADIATION; }
    static const ActorValueInfo &QPOWER_REQUIRED() { return *QInstance().pPOWER_REQUIRED; }
    static const ActorValueInfo &QRESOURCE_FOOD() { return *QInstance().pRESOURCE_FOOD; }
    static const ActorValueInfo &QRESOURCE_WATER() { return *QInstance().pRESOURCE_WATER; }
    static const ActorValueInfo &QRESOURCE_SAFETY() { return *QInstance().pRESOURCE_SAFETY; }
    static const ActorValueInfo &QRESOURCE_BED() { return *QInstance().pRESOURCE_BED; }
    static const ActorValueInfo &QRESOURCE_HAPPINESS() { return *QInstance().pRESOURCE_HAPPINESS; }
    static const ActorValueInfo &QRESOURCE_ARTILLERY() { return *QInstance().pRESOURCE_ARTILLERY; }
    static const ActorValueInfo &QWORKSHOP_ITEM_OVERLAP() { return *QInstance().pWORKSHOP_ITEM_OVERLAP; }
    static const ActorValueInfo &QWORKSHOP_ITEM_CLAMP_DIRECTION() { return *QInstance().pWORKSHOP_ITEM_CLAMP_DIRECTION; }
    static const ActorValueInfo &QWORKSHOP_ITEM_Z_OFFSET() { return *QInstance().pWORKSHOP_ITEM_Z_OFFSET; }
    static const ActorValueInfo &QWORKSHOP_PLAYER_OWNED() { return *QInstance().pWORKSHOP_PLAYER_OWNED; }
    static const ActorValueInfo &QWORKSHOP_ACTOR_WOUNDED() { return *QInstance().pWORKSHOP_ACTOR_WOUNDED; }
    static const ActorValueInfo &QWORKSHOP_STACKABLE_ITEM() { return *QInstance().pWORKSHOP_STACKABLE_ITEM; }
    static const ActorValueInfo &QWORKSHOP_SNAP_POINT_RADIUS() { return *QInstance().pWORKSHOP_SNAP_POINT_RADIUS; }
    static const ActorValueInfo &QWORKSHOP_ANYTHING_IS_GROUND() { return *QInstance().pWORKSHOP_ANYTHING_IS_GROUND; }
    static const ActorValueInfo &QWORKSHOP_MAX_TRIANGLES() { return *QInstance().pWORKSHOP_MAX_TRIANGLES; }
    static const ActorValueInfo &QWORKSHOP_MAX_DRAWS() { return *QInstance().pWORKSHOP_MAX_DRAWS; }
    static const ActorValueInfo &QWORKSHOP_CURRENT_TRIANGLES() { return *QInstance().pWORKSHOP_CURRENT_TRIANGLES; }
    static const ActorValueInfo &QWORKSHOP_CURRENT_DRAWS() { return *QInstance().pWORKSHOP_CURRENT_DRAWS; }
    static const ActorValueInfo &QWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS() { return *QInstance().pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS; }
    static const ActorValueInfo &QWORKSHOP_ALLOW_UNSUPPORTED_STACKING() { return *QInstance().pWORKSHOP_ALLOW_UNSUPPORTED_STACKING; }
    static const ActorValueInfo &QWORKSHOP_SNAP_TRANSMITS_POWER() { return *QInstance().pWORKSHOP_SNAP_TRANSMITS_POWER; }
    static const ActorValueInfo &QWORKSHOP_POWER_CONNECTION() { return *QInstance().pWORKSHOP_POWER_CONNECTION; }
    static const ActorValueInfo &QLOGIC_OPERATION() { return *QInstance().pLOGIC_OPERATION; }
    static const ActorValueInfo &QLOGIC_OUTPUT() { return *QInstance().pLOGIC_OUTPUT; }
    static const ActorValueInfo &QIGNORE_PLAYER_WHILE_FRENZIED() { return *QInstance().pIGNORE_PLAYER_WHILE_FRENZIED; }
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
    const char * GetEnumeratedName(unsigned int auiIndex) const;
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
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString(); }
    virtual bool SetFormEditorID(const char *);
    const char * GetDefaultPath() const;
    void SetModifiedCallback(std::function<void __cdecl(Actor *,ActorValueInfo const &,float,float,Actor *)> apFunction) {
        pModifiedCallback = apFunction;
    }
    void CallModifiedCallback(Actor * apActor, float afOriginalValue, float afDelta, Actor * apActorSource) const;
private:
    ActorValueInfo & operator=(const ActorValueInfo &);
public:
    static const unsigned int uiTypeID;
private:
    std::function<void __cdecl(Actor *,ActorValueInfo const &,float,float,Actor *)> pModifiedCallback;  // 0x48
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 0x68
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
