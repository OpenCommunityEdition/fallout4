#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include "Setting.h"

// @f4 0x140666470
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140666480 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140666480

// @f4 0x1406664d0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1406664e0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1406664e0;

class Checker_1406664e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1406664e0* a_item);  // 20
};

struct Callback_1406664e0 {
    bool*              result;   // 00
    Checker_1406664e0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1406664e0* a_item);
};

uint32_t Callback_1406664e0::lambda_8070c6ed_op_call(void* a_key, Item_1406664e0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1406664e0

// @f4 0x140666510
// MenuGameSettings::IsStimpak   menugamesettings.cpp:1000
namespace f4m_140666520 {
extern "C" void* DAT_1459dcbb0;

struct TargetStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct CompareStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" bool MenuGameSettings_IsStimpak(TargetStruct* self, void* unused)
{
    CompareStruct* comp = (CompareStruct*)DAT_1459dcbb0;
    if (comp != nullptr)
    {
        if (comp->unk14 == self->unk14)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140666520

// @f4 0x140666530
// MenuGameSettings::IsRepairKit   menugamesettings.cpp:1011
namespace f4m_140666540 {
extern "C" void* DAT_1459dcde0;

struct TargetStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct CompareStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" bool MenuGameSettings_IsRepairKit(TargetStruct* self, void* unused)
{
    CompareStruct* comp = (CompareStruct*)DAT_1459dcde0;
    if (comp != nullptr)
    {
        if (comp->unk14 == self->unk14)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140666540

// @f4 0x140666550
// PipboyStatusDataUtils::GetMinigameHolotapeFormIDs   menugamesettings.cpp:1178
namespace f4m_140666560 {
struct TESForm {
    char baseFields[0x14];
    uint32_t formID;
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);
extern uint32_t DAT_14372e298;
extern TESForm *DAT_1459de318, *DAT_1459de350, *DAT_1459de388;
extern TESForm *DAT_1459de3c0, *DAT_1459de3f8, *DAT_1459de430;

struct FormIDArray : BSScrapArrayAllocator, BSTArrayBase {
    void Reserve(uint32_t wanted) {
        if (wanted > capacity) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
            BSTArrayBase_SetAllocSize(this, allocator, capacity, wanted, sizeof(uint32_t));
        }
    }

    void Append(const TESForm* form) {
        uint32_t id = form ? form->formID : 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(id));
        new (static_cast<uint32_t*>(data) + index) uint32_t(id);
    }
};

// src: reasoned from reserving space and collecting the IDs of six global forms.
void AppendGlobalFormIDs(FormIDArray& ids) {
    ids.Reserve(ids.size + DAT_14372e298);
    ids.Append(DAT_1459de318);
    ids.Append(DAT_1459de350);
    ids.Append(DAT_1459de388);
    ids.Append(DAT_1459de3c0);
    ids.Append(DAT_1459de3f8);
    ids.Append(DAT_1459de430);
}
}   // namespace f4m_140666560

// @f4 0x142a3c6d0
// `anonymous namespace'::`dynamic initializer for 'AtomicCommand_HolotapeGame_DO''   menugamesettings.cpp:1167
namespace f4m_142a3c6e0 {
extern unsigned char DAT_1459de2f8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_AtomicCommand_HolotapeGame_DO();

void init_AtomicCommand_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(DAT_1459de2f8, "AtomicCommand_HolotapeGame_DO", 0x32, "Atomic Command Holotape Game");
    atexit_f(destroy_AtomicCommand_HolotapeGame_DO);
}
}   // namespace f4m_142a3c6e0

// @f4 0x142a3c710
// `dynamic initializer for 'AutoLoadHolotape_DO''   menugamesettings.cpp:652
namespace f4m_142a3c720 {
extern unsigned char AutoLoadHolotape_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_AutoLoadHolotape_DO();

void init_AutoLoadHolotape_DO()
{
    BGSDefaultObject_ctor(AutoLoadHolotape_DO_f, "AutoLoadHolotape_DO", 4, "Keyword used on terminals to autoload a holotape");
    atexit_f(destroy_AutoLoadHolotape_DO);
}
}   // namespace f4m_142a3c720

// @f4 0x142a3c750
// `anonymous namespace'::`dynamic initializer for 'DLC_HolotapeGame1_DO''   menugamesettings.cpp:1172
namespace f4m_142a3c760 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition DAT_1459de410;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                    const char* description);
void destroy_DLC_HolotapeGame1_DO();
int atexit_f(void (*cleanup)());

int init_DLC_HolotapeGame1_DO()
{
    BGSDefaultObject_ctor(&DAT_1459de410, "DLC_HolotapeGame1_DO", 0x32, "Future Use Holotape Game");
    return atexit_f(destroy_DLC_HolotapeGame1_DO);
}
}   // namespace f4m_142a3c760

// @f4 0x142a3c790
// `dynamic initializer for 'FastTravelSkipEncumberanceTest_DO''   menugamesettings.cpp:1071
namespace f4m_142a3c7a0 {
extern unsigned char FastTravelSkipEncumberanceTest_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FastTravelSkipEncumberanceTest_DO();

void init_FastTravelSkipEncumberanceTest_DO()
{
    BGSDefaultObject_ctor(FastTravelSkipEncumberanceTest_DO_f, "FastTravelSkipEncumberanceTest_DO", 0x62, "When this actor value is not 0 the over encumbered test will be ignored for fast travel.");
    atexit_f(destroy_FastTravelSkipEncumberanceTest_DO);
}
}   // namespace f4m_142a3c7a0

// @f4 0x142a3c7d0
// `anonymous namespace'::`dynamic initializer for 'Grognak_HolotapeGame_DO''   menugamesettings.cpp:1171
namespace f4m_142a3c7e0 {
extern unsigned char DAT_1459de3d8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Grognak_HolotapeGame_DO();

void init_Grognak_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(DAT_1459de3d8, "Grognak_HolotapeGame_DO", 0x32, "Grognak Holotape Game");
    atexit_f(destroy_Grognak_HolotapeGame_DO);
}
}   // namespace f4m_142a3c7e0

// @f4 0x142a3c810
// `dynamic initializer for 'HC_ActorValueCausesAlchemyItemRepopulateList''   menugamesettings.cpp:1112
namespace f4m_142a3c820 {
extern unsigned char HC_ActorValueCausesAlchemyItemRepopulateList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HC_ActorValueCausesAlchemyItemRepopulateList();

void init_HC_ActorValueCausesAlchemyItemRepopulateList()
{
    BGSDefaultObject_ctor(HC_ActorValueCausesAlchemyItemRepopulateList_f, "HC_ActorValueCausesAlchemyItemRepopulateList", 0x5e, "Form list for actor values that update pipboy alchemy stats display");
    atexit_f(destroy_HC_ActorValueCausesAlchemyItemRepopulateList);
}
}   // namespace f4m_142a3c820

// @f4 0x142a3c850
// `dynamic initializer for 'HardcoreAdrenalineEffectKeyword_DO''   menugamesettings.cpp:868
namespace f4m_142a3c860 {
extern unsigned char HardcoreAdrenalineEffectKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreAdrenalineEffectKeyword_DO();

void init_HardcoreAdrenalineEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreAdrenalineEffectKeyword_DO_f, "HardcoreAdrenalineEffectKeyword_DO", 4, "Keyword that marks a potion that gives adrenaline effects.");
    atexit_f(destroy_HardcoreAdrenalineEffectKeyword_DO);
}
}   // namespace f4m_142a3c860

// @f4 0x142a3c890
// `dynamic initializer for 'HardcoreAllowFastTravelGlobal_DO''   menugamesettings.cpp:863
namespace f4m_142a3c8a0 {
extern unsigned char HardcoreAllowFastTravelGlobal_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreAllowFastTravelGlobal_DO();

void init_HardcoreAllowFastTravelGlobal_DO()
{
    BGSDefaultObject_ctor(HardcoreAllowFastTravelGlobal_DO_f, "HardcoreAllowFastTravelGlobal_DO", 0xb, "Global variable that overrides disabled Hardcore fast-travel.");
    atexit_f(destroy_HardcoreAllowFastTravelGlobal_DO);
}
}   // namespace f4m_142a3c8a0

// @f4 0x142a3c8d0
// `dynamic initializer for 'HardcoreAllowFastTravelList_DO''   menugamesettings.cpp:862
namespace f4m_142a3c8e0 {
extern unsigned char HardcoreAllowFastTravelList_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreAllowFastTravelList_DO();

void init_HardcoreAllowFastTravelList_DO()
{
    BGSDefaultObject_ctor(HardcoreAllowFastTravelList_DO_f, "HardcoreAllowFastTravelList_DO", 0x5e, "List of map markers that we are allowed to fast-travel to while in Hardcore mode.");
    atexit_f(destroy_HardcoreAllowFastTravelList_DO);
}
}   // namespace f4m_142a3c8e0

// @f4 0x142a3c910
// `dynamic initializer for 'HardcoreDiseaseEffectKeyword_DO''   menugamesettings.cpp:867
namespace f4m_142a3c920 {
extern unsigned char HardcoreDiseaseEffectKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreDiseaseEffectKeyword_DO();

void init_HardcoreDiseaseEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreDiseaseEffectKeyword_DO_f, "HardcoreDiseaseEffectKeyword_DO", 4, "Keyword that marks a potion that gives disease effects.");
    atexit_f(destroy_HardcoreDiseaseEffectKeyword_DO);
}
}   // namespace f4m_142a3c920

// @f4 0x142a3c950
// `dynamic initializer for 'HardcoreHungerEffectKeyword_DO''   menugamesettings.cpp:865
namespace f4m_142a3c960 {
extern unsigned char HardcoreHungerEffectKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreHungerEffectKeyword_DO();

void init_HardcoreHungerEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreHungerEffectKeyword_DO_f, "HardcoreHungerEffectKeyword_DO", 4, "Keyword that marks a potion that gives hunger effects.");
    atexit_f(destroy_HardcoreHungerEffectKeyword_DO);
}
}   // namespace f4m_142a3c960

// @f4 0x142a3c990
// `dynamic initializer for 'HardcoreIconColorKeywordOrange_DO''   menugamesettings.cpp:872
namespace f4m_142a3c9a0 {
extern unsigned char HardcoreIconColorKeywordOrange_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreIconColorKeywordOrange_DO();

void init_HardcoreIconColorKeywordOrange_DO()
{
    BGSDefaultObject_ctor(HardcoreIconColorKeywordOrange_DO_f, "HardcoreIconColorKeywordOrange_DO", 4, "Keyword that marks the active effect icon on the hud should be orange.");
    atexit_f(destroy_HardcoreIconColorKeywordOrange_DO);
}
}   // namespace f4m_142a3c9a0

// @f4 0x142a3c9d0
// `dynamic initializer for 'HardcoreIconColorKeywordRed_DO''   menugamesettings.cpp:871
namespace f4m_142a3c9e0 {
extern unsigned char HardcoreIconColorKeywordRed_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreIconColorKeywordRed_DO();

void init_HardcoreIconColorKeywordRed_DO()
{
    BGSDefaultObject_ctor(HardcoreIconColorKeywordRed_DO_f, "HardcoreIconColorKeywordRed_DO", 4, "Keyword that marks the active effect icon on the hud should be red.");
    atexit_f(destroy_HardcoreIconColorKeywordRed_DO);
}
}   // namespace f4m_142a3c9e0

// @f4 0x142a3ca10
// `dynamic initializer for 'HardcoreIconColorKeywordYellow_DO''   menugamesettings.cpp:873
namespace f4m_142a3ca20 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition HardcoreIconColorKeywordYellow_DO_f;
extern const char DAT_142ce5c00[];
extern void destroy_HardcoreIconColorKeywordYellow_DO();

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType, const char* description);
int atexit_f(void (*cleanup)());

int init_HardcoreIconColorKeywordYellow_DO()
{
    BGSDefaultObject_ctor(&HardcoreIconColorKeywordYellow_DO_f, "HardcoreIconColorKeywordYellow_DO", 4, DAT_142ce5c00);
    return atexit_f(destroy_HardcoreIconColorKeywordYellow_DO);
}
}   // namespace f4m_142a3ca20

// @f4 0x142a3ca50
// `dynamic initializer for 'HardcoreModeSettingsFormList''   menugamesettings.cpp:1111
namespace f4m_142a3ca60 {
extern unsigned char HardcoreModeSettingsFormList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreModeSettingsFormList();

void init_HardcoreModeSettingsFormList()
{
    BGSDefaultObject_ctor(HardcoreModeSettingsFormList_f, "HardcoreModeSettingsFormList", 0x5e, "Form list for hard core settings");
    atexit_f(destroy_HardcoreModeSettingsFormList);
}
}   // namespace f4m_142a3ca60

// @f4 0x142a3ca90
// `dynamic initializer for 'HardcoreSleepEffectKeyword_DO''   menugamesettings.cpp:864
namespace f4m_142a3caa0 {
extern unsigned char HardcoreSleepEffectKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreSleepEffectKeyword_DO();

void init_HardcoreSleepEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreSleepEffectKeyword_DO_f, "HardcoreSleepEffectKeyword_DO", 4, "Keyword that marks a potion that gives sleep effects.");
    atexit_f(destroy_HardcoreSleepEffectKeyword_DO);
}
}   // namespace f4m_142a3caa0

// @f4 0x142a3cad0
// `dynamic initializer for 'HardcoreThirstEffectKeyword_DO''   menugamesettings.cpp:866
namespace f4m_142a3cae0 {
extern unsigned char HardcoreThirstEffectKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HardcoreThirstEffectKeyword_DO();

void init_HardcoreThirstEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreThirstEffectKeyword_DO_f, "HardcoreThirstEffectKeyword_DO", 4, "Keyword that marks a potion that gives thirst effects.");
    atexit_f(destroy_HardcoreThirstEffectKeyword_DO);
}
}   // namespace f4m_142a3cae0

// @f4 0x142a3cb10
// `dynamic initializer for 'HoloTapeFSound_DO''   menugamesettings.cpp:1070
namespace f4m_142a3cb20 {
extern unsigned char HoloTapeFSound_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HoloTapeFSound_DO();

void init_HoloTapeFSound_DO()
{
    BGSDefaultObject_ctor(HoloTapeFSound_DO_f, "HoloTapeFXSound_DO", 0x84, "Sound played when holo tape starts playing.");
    atexit_f(destroy_HoloTapeFSound_DO);
}
}   // namespace f4m_142a3cb20

// @f4 0x142a3cb50
// `dynamic initializer for 'ImmortalModeKillSound_DO''   menugamesettings.cpp:1075
namespace f4m_142a3cb60 {
extern unsigned char ImmortalModeKillSound_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ImmortalModeKillSound_DO();

void init_ImmortalModeKillSound_DO()
{
    BGSDefaultObject_ctor(ImmortalModeKillSound_DO_f, "ImmortalModeKillSound_DO", 0x84, "Sound played when the player would have been killed while in Immortal Mode.");
    atexit_f(destroy_ImmortalModeKillSound_DO);
}
}   // namespace f4m_142a3cb60

// @f4 0x142a3cb90
// `dynamic initializer for 'IronSightsSoundDefaultIn''   menugamesettings.cpp:1083
namespace f4m_142a3cba0 {
extern unsigned char IronSightsSoundDefaultIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundDefaultIn();

void init_IronSightsSoundDefaultIn()
{
    BGSDefaultObject_ctor(IronSightsSoundDefaultIn_f, "IronSightsSoundDefaultIn", 0x84, "Default sound played when entering iron sights");
    atexit_f(destroy_IronSightsSoundDefaultIn);
}
}   // namespace f4m_142a3cba0

// @f4 0x142a3cbd0
// `dynamic initializer for 'IronSightsSoundDefaultOut''   menugamesettings.cpp:1084
namespace f4m_142a3cbe0 {
extern unsigned char IronSightsSoundDefaultOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundDefaultOut();

void init_IronSightsSoundDefaultOut()
{
    BGSDefaultObject_ctor(IronSightsSoundDefaultOut_f, "IronSightsSoundDefaultOut", 0x84, "Default sound played when exiting iron sights");
    atexit_f(destroy_IronSightsSoundDefaultOut);
}
}   // namespace f4m_142a3cbe0

// @f4 0x142a3cc10
// `dynamic initializer for 'IronSightsSoundWeaponAIn''   menugamesettings.cpp:1086
namespace f4m_142a3cc20 {
extern unsigned char IronSightsSoundWeaponAIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponAIn();

void init_IronSightsSoundWeaponAIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponAIn_f, "IronSightsSoundWeaponAIn", 0x84, "Sound played when entering iron sights with Weapon A");
    atexit_f(destroy_IronSightsSoundWeaponAIn);
}
}   // namespace f4m_142a3cc20

// @f4 0x142a3cc50
// `dynamic initializer for 'IronSightsSoundWeaponAKeyword''   menugamesettings.cpp:1104
namespace f4m_142a3cc60 {
extern unsigned char IronSightsSoundWeaponAKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponAKeyword();

void init_IronSightsSoundWeaponAKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponAKeyword_f, "IronSightsSoundWeaponAKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_f(destroy_IronSightsSoundWeaponAKeyword);
}
}   // namespace f4m_142a3cc60

// @f4 0x142a3cc90
// `dynamic initializer for 'IronSightsSoundWeaponAOut''   menugamesettings.cpp:1087
namespace f4m_142a3cca0 {
extern unsigned char IronSightsSoundWeaponAOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponAOut();

void init_IronSightsSoundWeaponAOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponAOut_f, "IronSightsSoundWeaponAOut", 0x84, "Sound played when exiting iron sights with Weapon A");
    atexit_f(destroy_IronSightsSoundWeaponAOut);
}
}   // namespace f4m_142a3cca0

// @f4 0x142a3ccd0
// `dynamic initializer for 'IronSightsSoundWeaponBIn''   menugamesettings.cpp:1089
namespace f4m_142a3cce0 {
extern unsigned char IronSightsSoundWeaponBIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponBIn();

void init_IronSightsSoundWeaponBIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponBIn_f, "IronSightsSoundWeaponBIn", 0x84, "Sound played when entering iron sights with Weapon B");
    atexit_f(destroy_IronSightsSoundWeaponBIn);
}
}   // namespace f4m_142a3cce0

// @f4 0x142a3cd10
// `dynamic initializer for 'IronSightsSoundWeaponBKeyword''   menugamesettings.cpp:1105
namespace f4m_142a3cd20 {
extern unsigned char IronSightsSoundWeaponBKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponBKeyword();

void init_IronSightsSoundWeaponBKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponBKeyword_f, "IronSightsSoundWeaponBKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_f(destroy_IronSightsSoundWeaponBKeyword);
}
}   // namespace f4m_142a3cd20

// @f4 0x142a3cd50
// `dynamic initializer for 'IronSightsSoundWeaponBOut''   menugamesettings.cpp:1090
namespace f4m_142a3cd60 {
extern unsigned char IronSightsSoundWeaponBOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponBOut();

void init_IronSightsSoundWeaponBOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponBOut_f, "IronSightsSoundWeaponBOut", 0x84, "Sound played when exiting iron sights with Weapon B");
    atexit_f(destroy_IronSightsSoundWeaponBOut);
}
}   // namespace f4m_142a3cd60

// @f4 0x142a3cd90
// `dynamic initializer for 'IronSightsSoundWeaponCIn''   menugamesettings.cpp:1092
namespace f4m_142a3cda0 {
extern unsigned char IronSightsSoundWeaponCIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponCIn();

void init_IronSightsSoundWeaponCIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponCIn_f, "IronSightsSoundWeaponCIn", 0x84, "Sound played when entering iron sights with Weapon C");
    atexit_f(destroy_IronSightsSoundWeaponCIn);
}
}   // namespace f4m_142a3cda0

// @f4 0x142a3cdd0
// `dynamic initializer for 'IronSightsSoundWeaponCKeyword''   menugamesettings.cpp:1106
namespace f4m_142a3cde0 {
extern unsigned char IronSightsSoundWeaponCKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponCKeyword();

void init_IronSightsSoundWeaponCKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponCKeyword_f, "IronSightsSoundWeaponCKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_f(destroy_IronSightsSoundWeaponCKeyword);
}
}   // namespace f4m_142a3cde0

// @f4 0x142a3ce10
// `dynamic initializer for 'IronSightsSoundWeaponCOut''   menugamesettings.cpp:1093
namespace f4m_142a3ce20 {
extern unsigned char IronSightsSoundWeaponCOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponCOut();

void init_IronSightsSoundWeaponCOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponCOut_f, "IronSightsSoundWeaponCOut", 0x84, "Sound played when exiting iron sights with Weapon C");
    atexit_f(destroy_IronSightsSoundWeaponCOut);
}
}   // namespace f4m_142a3ce20

// @f4 0x142a3ce50
// `dynamic initializer for 'IronSightsSoundWeaponDIn''   menugamesettings.cpp:1095
namespace f4m_142a3ce60 {
extern unsigned char IronSightsSoundWeaponDIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponDIn();

void init_IronSightsSoundWeaponDIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponDIn_f, "IronSightsSoundWeaponDIn", 0x84, "Sound played when entering iron sights with Weapon D");
    atexit_f(destroy_IronSightsSoundWeaponDIn);
}
}   // namespace f4m_142a3ce60

// @f4 0x142a3ce90
// `dynamic initializer for 'IronSightsSoundWeaponDKeyword''   menugamesettings.cpp:1107
namespace f4m_142a3cea0 {
extern unsigned char IronSightsSoundWeaponDKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponDKeyword();

void init_IronSightsSoundWeaponDKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponDKeyword_f, "IronSightsSoundWeaponDKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_f(destroy_IronSightsSoundWeaponDKeyword);
}
}   // namespace f4m_142a3cea0

// @f4 0x142a3ced0
// `dynamic initializer for 'IronSightsSoundWeaponDOut''   menugamesettings.cpp:1096
namespace f4m_142a3cee0 {
extern unsigned char IronSightsSoundWeaponDOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponDOut();

void init_IronSightsSoundWeaponDOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponDOut_f, "IronSightsSoundWeaponDOut", 0x84, "Sound played when exiting iron sights with Weapon D");
    atexit_f(destroy_IronSightsSoundWeaponDOut);
}
}   // namespace f4m_142a3cee0

// @f4 0x142a3cf10
// `dynamic initializer for 'IronSightsSoundWeaponEIn''   menugamesettings.cpp:1098
namespace f4m_142a3cf20 {
extern unsigned char IronSightsSoundWeaponEIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponEIn();

void init_IronSightsSoundWeaponEIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponEIn_f, "IronSightsSoundWeaponEIn", 0x84, "Sound played when entering iron sights with Weapon E");
    atexit_f(destroy_IronSightsSoundWeaponEIn);
}
}   // namespace f4m_142a3cf20

// @f4 0x142a3cf50
// `dynamic initializer for 'IronSightsSoundWeaponEKeyword''   menugamesettings.cpp:1108
namespace f4m_142a3cf60 {
extern unsigned char IronSightsSoundWeaponEKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponEKeyword();

void init_IronSightsSoundWeaponEKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponEKeyword_f, "IronSightsSoundWeaponEKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_f(destroy_IronSightsSoundWeaponEKeyword);
}
}   // namespace f4m_142a3cf60

// @f4 0x142a3cf90
// `dynamic initializer for 'IronSightsSoundWeaponEOut''   menugamesettings.cpp:1099
namespace f4m_142a3cfa0 {
extern unsigned char IronSightsSoundWeaponEOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponEOut();

void init_IronSightsSoundWeaponEOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponEOut_f, "IronSightsSoundWeaponEOut", 0x84, "Sound played when exiting iron sights with Weapon E");
    atexit_f(destroy_IronSightsSoundWeaponEOut);
}
}   // namespace f4m_142a3cfa0

// @f4 0x142a3cfd0
// `dynamic initializer for 'IronSightsSoundWeaponFIn''   menugamesettings.cpp:1101
namespace f4m_142a3cfe0 {
extern unsigned char IronSightsSoundWeaponFIn_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponFIn();

void init_IronSightsSoundWeaponFIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponFIn_f, "IronSightsSoundWeaponFIn", 0x84, "Sound played when entering iron sights with Weapon F");
    atexit_f(destroy_IronSightsSoundWeaponFIn);
}
}   // namespace f4m_142a3cfe0

// @f4 0x142a3d010
// `dynamic initializer for 'IronSightsSoundWeaponFKeyword''   menugamesettings.cpp:1109
namespace f4m_142a3d020 {
extern unsigned char IronSightsSoundWeaponFKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponFKeyword();

void init_IronSightsSoundWeaponFKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponFKeyword_f, "IronSightsSoundWeaponFKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_f(destroy_IronSightsSoundWeaponFKeyword);
}
}   // namespace f4m_142a3d020

// @f4 0x142a3d050
// `dynamic initializer for 'IronSightsSoundWeaponFOut''   menugamesettings.cpp:1102
namespace f4m_142a3d060 {
extern unsigned char IronSightsSoundWeaponFOut_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IronSightsSoundWeaponFOut();

void init_IronSightsSoundWeaponFOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponFOut_f, "IronSightsSoundWeaponFOut", 0x84, "Sound played when exiting iron sights with Weapon F");
    atexit_f(destroy_IronSightsSoundWeaponFOut);
}
}   // namespace f4m_142a3d060

// @f4 0x142a3d090
// `dynamic initializer for 'IsCircularTerminal_DO''   menugamesettings.cpp:861
namespace f4m_142a3d0a0 {
extern unsigned char IsCircularTerminal_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_IsCircularTerminal_DO();

void init_IsCircularTerminal_DO()
{
    BGSDefaultObject_ctor(IsCircularTerminal_DO_f, "IsCircularTerminal_DO", 4, "Keyword used to mark a terminal as having a circular monitor.");
    atexit_f(destroy_IsCircularTerminal_DO);
}
}   // namespace f4m_142a3d0a0

// @f4 0x142a3d0d0
// `dynamic initializer for 'Keyword1HMeleeWeap_DO''   menugamesettings.cpp:1025
namespace f4m_142a3d0e0 {
extern unsigned char Keyword1HMeleeWeap_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Keyword1HMeleeWeap_DO();

void init_Keyword1HMeleeWeap_DO()
{
    BGSDefaultObject_ctor(Keyword1HMeleeWeap_DO_f, "Keyword1HMeleeWeap_DO", 4, "This keyword is used to identify any one-handed melee weapons.");
    atexit_f(destroy_Keyword1HMeleeWeap_DO);
}
}   // namespace f4m_142a3d0e0

// @f4 0x142a3d110
// `dynamic initializer for 'Keyword2HMeleeWeap_DO''   menugamesettings.cpp:1026
namespace f4m_142a3d120 {
extern unsigned char Keyword2HMeleeWeap_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Keyword2HMeleeWeap_DO();

void init_Keyword2HMeleeWeap_DO()
{
    BGSDefaultObject_ctor(Keyword2HMeleeWeap_DO_f, "Keyword2HMeleeWeap_DO", 4, "This keyword is used to identify any two handed melee weapons.");
    atexit_f(destroy_Keyword2HMeleeWeap_DO);
}
}   // namespace f4m_142a3d120

// @f4 0x142a3d150
// `dynamic initializer for 'KeywordAlienBlaster_DO''   menugamesettings.cpp:1040
namespace f4m_142a3d160 {
extern unsigned char KeywordAlienBlaster_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordAlienBlaster_DO();

void init_KeywordAlienBlaster_DO()
{
    BGSDefaultObject_ctor(KeywordAlienBlaster_DO_f, "KeywordAlienBlaster_DO", 4, "This keyword is used to identify the Alien Blaster and variants.");
    atexit_f(destroy_KeywordAlienBlaster_DO);
}
}   // namespace f4m_142a3d160

// @f4 0x142a3d190
// `dynamic initializer for 'KeywordAssaultRifle_DO''   menugamesettings.cpp:1022
namespace f4m_142a3d1a0 {
extern unsigned char KeywordAssaultRifle_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordAssaultRifle_DO();

void init_KeywordAssaultRifle_DO()
{
    BGSDefaultObject_ctor(KeywordAssaultRifle_DO_f, "KeywordAssaultRifle_DO", 4, "This keyword is used to identify any assault rifle weapons.");
    atexit_f(destroy_KeywordAssaultRifle_DO);
}
}   // namespace f4m_142a3d1a0

// @f4 0x142a3d1d0
// `dynamic initializer for 'KeywordBasicPistol_DO''   menugamesettings.cpp:1017
namespace f4m_142a3d1e0 {
extern unsigned char KeywordBasicPistol_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordBasicPistol_DO();

void init_KeywordBasicPistol_DO()
{
    BGSDefaultObject_ctor(KeywordBasicPistol_DO_f, "KeywordBasicPistol_DO", 4, "This keyword is used to identify any basic pistol weapons.");
    atexit_f(destroy_KeywordBasicPistol_DO);
}
}   // namespace f4m_142a3d1e0

// @f4 0x142a3d210
// `dynamic initializer for 'KeywordBasicRifle_DO''   menugamesettings.cpp:1021
namespace f4m_142a3d220 {
extern unsigned char KeywordBasicRifle_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordBasicRifle_DO();

void init_KeywordBasicRifle_DO()
{
    BGSDefaultObject_ctor(KeywordBasicRifle_DO_f, "KeywordBasicRifle_DO", 4, "This keyword is used to identify any basic rifle weapons.");
    atexit_f(destroy_KeywordBasicRifle_DO);
}
}   // namespace f4m_142a3d220

// @f4 0x142a3d250
// `dynamic initializer for 'KeywordBottlecapMine_DO''   menugamesettings.cpp:1043
namespace f4m_142a3d260 {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject KeywordBottlecapMine_DO_f;
extern const char DAT_142ce7bf0[];

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_f(void (*function)());
void destroy_KeywordBottlecapMine_DO();

// Dynamic initializer: registers the "KeywordBottlecapMine_DO" keyword slot and its release at exit.
void init_KeywordBottlecapMine_DO()
{
    BGSDefaultObject_ctor(&KeywordBottlecapMine_DO_f, "KeywordBottlecapMine_DO", 4, DAT_142ce7bf0);
    atexit_f(destroy_KeywordBottlecapMine_DO);
}
}   // namespace f4m_142a3d260

// @f4 0x142a3d290
// `dynamic initializer for 'KeywordBroadsider_DO''   menugamesettings.cpp:1039
namespace f4m_142a3d2a0 {
extern unsigned char KeywordBroadsider_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordBroadsider_DO();

void init_KeywordBroadsider_DO()
{
    BGSDefaultObject_ctor(KeywordBroadsider_DO_f, "KeywordBroadsider_DO", 4, "This keyword is used to identify the Broadsider and variants.");
    atexit_f(destroy_KeywordBroadsider_DO);
}
}   // namespace f4m_142a3d2a0

// @f4 0x142a3d2d0
// `dynamic initializer for 'KeywordCryoGrenade_DO''   menugamesettings.cpp:1044
namespace f4m_142a3d2e0 {
extern unsigned char KeywordCryoGrenade_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordCryoGrenade_DO();

void init_KeywordCryoGrenade_DO()
{
    BGSDefaultObject_ctor(KeywordCryoGrenade_DO_f, "KeywordCryoGrenade_DO", 4, "This keyword is used to identify any cryo grenade weapons.");
    atexit_f(destroy_KeywordCryoGrenade_DO);
}
}   // namespace f4m_142a3d2e0

// @f4 0x142a3d310
// `dynamic initializer for 'KeywordCryoMine_DO''   menugamesettings.cpp:1045
namespace f4m_142a3d320 {
extern unsigned char KeywordCryoMine_DO_f[]; // src: PDB 1.10.155 (KeywordCryoMine_DO)
extern const char DAT_142ce7cd8[];    // "KeywordCryoMine_DO"
extern const char DAT_142ce7ca0[];    // "This keyword is used to identify any cryo mine weapons."

void BGSDefaultObject_ctor(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 atexit_f(__int64 func); // src: PDB 1.10.155 (atexit)
void destroy_KeywordCryoMine_DO(void); // src: PDB 1.10.155 (dynamic atexit destructor for KeywordCryoMine_DO)

// dynamic initializer for 'KeywordCryoMine_DO'  // src: PDB 1.10.155
__int64 init_KeywordCryoMine_DO()
{
    BGSDefaultObject_ctor(&KeywordCryoMine_DO_f, DAT_142ce7cd8, 4, DAT_142ce7ca0);
    return atexit_f((__int64)destroy_KeywordCryoMine_DO);
}
}   // namespace f4m_142a3d320

// @f4 0x142a3d350
// `dynamic initializer for 'KeywordCryolator_DO''   menugamesettings.cpp:1032
namespace f4m_142a3d360 {
extern unsigned char KeywordCryolator_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordCryolator_DO();

void init_KeywordCryolator_DO()
{
    BGSDefaultObject_ctor(KeywordCryolator_DO_f, "KeywordCryolator_DO", 4, "This keyword is used to identify the Cryolator and variants.");
    atexit_f(destroy_KeywordCryolator_DO);
}
}   // namespace f4m_142a3d360

// @f4 0x142a3d390
// `dynamic initializer for 'KeywordFatman_DO''   menugamesettings.cpp:1029
namespace f4m_142a3d3a0 {
extern unsigned char KeywordFatman_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordFatman_DO();

void init_KeywordFatman_DO()
{
    BGSDefaultObject_ctor(KeywordFatman_DO_f, "KeywordFatman_DO", 4, "This keyword is used to identify the Fatman and variants.");
    atexit_f(destroy_KeywordFatman_DO);
}
}   // namespace f4m_142a3d3a0

// @f4 0x142a3d3d0
// `dynamic initializer for 'KeywordFlamer_DO''   menugamesettings.cpp:1033
namespace f4m_142a3d3e0 {
extern unsigned char KeywordFlamer_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordFlamer_DO();

void init_KeywordFlamer_DO()
{
    BGSDefaultObject_ctor(KeywordFlamer_DO_f, "KeywordFlamer_DO", 4, "This keyword is used to identify the Flamer and variants.");
    atexit_f(destroy_KeywordFlamer_DO);
}
}   // namespace f4m_142a3d3e0

// @f4 0x142a3d410
// `dynamic initializer for 'KeywordFlareGun_DO''   menugamesettings.cpp:1034
namespace f4m_142a3d420 {
extern unsigned char KeywordFlareGun_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordFlareGun_DO();

void init_KeywordFlareGun_DO()
{
    BGSDefaultObject_ctor(KeywordFlareGun_DO_f, "KeywordFlareGun_DO", 4, "This keyword is used to identify the Flare Gun and variants.");
    atexit_f(destroy_KeywordFlareGun_DO);
}
}   // namespace f4m_142a3d420

// @f4 0x142a3d450
// `dynamic initializer for 'KeywordGammaGun_DO''   menugamesettings.cpp:1035
namespace f4m_142a3d460 {
extern unsigned char KeywordGammaGun_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordGammaGun_DO();

void init_KeywordGammaGun_DO()
{
    BGSDefaultObject_ctor(KeywordGammaGun_DO_f, "KeywordGammaGun_DO", 4, "This keyword is used to identify the Gamma Gun and variants.");
    atexit_f(destroy_KeywordGammaGun_DO);
}
}   // namespace f4m_142a3d460

// @f4 0x142a3d490
// `dynamic initializer for 'KeywordGatlingLaser_DO''   menugamesettings.cpp:1031
namespace f4m_142a3d4a0 {
extern unsigned char KeywordGatlingLaser_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordGatlingLaser_DO();

void init_KeywordGatlingLaser_DO()
{
    BGSDefaultObject_ctor(KeywordGatlingLaser_DO_f, "KeywordGatlingLaser_DO", 4, "This keyword is used to identify the Gatling Laser and variants.");
    atexit_f(destroy_KeywordGatlingLaser_DO);
}
}   // namespace f4m_142a3d4a0

// @f4 0x142a3d4d0
// `dynamic initializer for 'KeywordGaussRifle_DO''   menugamesettings.cpp:1023
namespace f4m_142a3d4e0 {
extern unsigned char KeywordGaussRifle_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordGaussRifle_DO();

void init_KeywordGaussRifle_DO()
{
    BGSDefaultObject_ctor(KeywordGaussRifle_DO_f, "KeywordGaussRifle_DO", 4, "This keyword is used to identify any gauss rifle weapons.");
    atexit_f(destroy_KeywordGaussRifle_DO);
}
}   // namespace f4m_142a3d4e0

// @f4 0x142a3d510
// `dynamic initializer for 'KeywordH2HWeap_DO''   menugamesettings.cpp:1027
namespace f4m_142a3d520 {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject KeywordH2HWeap_DO_f;

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_f(void (*function)());
void destroy_KeywordH2HWeap_DO();

// Dynamic initializer: registers the "KeywordH2HWeap_DO" keyword slot and its release at exit.
void init_KeywordH2HWeap_DO()
{
    BGSDefaultObject_ctor(&KeywordH2HWeap_DO_f, "KeywordH2HWeap_DO", 4, "This keyword is used to identify any hand-to-hand weapons.");
    atexit_f(destroy_KeywordH2HWeap_DO);
}
}   // namespace f4m_142a3d520

// @f4 0x142a3d550
// `dynamic initializer for 'KeywordJunkJet_DO''   menugamesettings.cpp:1036
namespace f4m_142a3d560 {
extern unsigned char KeywordJunkJet_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordJunkJet_DO();

void init_KeywordJunkJet_DO()
{
    BGSDefaultObject_ctor(KeywordJunkJet_DO_f, "KeywordJunkJet_DO", 4, "This keyword is used to identify the Junk Jet and variants.");
    atexit_f(destroy_KeywordJunkJet_DO);
}
}   // namespace f4m_142a3d560

// @f4 0x142a3d590
// `dynamic initializer for 'KeywordLaserMusket_DO''   menugamesettings.cpp:1024
namespace f4m_142a3d5a0 {
struct DefaultObjectDefinition;

extern DefaultObjectDefinition KeywordLaserMusket_DO_f;
extern const char DAT_142ce7528[];

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
void destroy_KeywordLaserMusket_DO();
int atexit_f(void (*cleanup)());

int init_KeywordLaserMusket_DO()
{
    BGSDefaultObject_ctor(&KeywordLaserMusket_DO_f, "KeywordLaserMusket_DO", 4, DAT_142ce7528);
    return atexit_f(destroy_KeywordLaserMusket_DO);
}
}   // namespace f4m_142a3d5a0

// @f4 0x142a3d5d0
// `dynamic initializer for 'KeywordLaserType_DO''   menugamesettings.cpp:1018
namespace f4m_142a3d5e0 {
extern unsigned char KeywordLaserType_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordLaserType_DO();

void init_KeywordLaserType_DO()
{
    BGSDefaultObject_ctor(KeywordLaserType_DO_f, "KeywordLaserType_DO", 4, "This keyword is used to identify any laser-type weapons.");
    atexit_f(destroy_KeywordLaserType_DO);
}
}   // namespace f4m_142a3d5e0

// @f4 0x142a3d610
// `dynamic initializer for 'KeywordMinigun_DO''   menugamesettings.cpp:1030
namespace f4m_142a3d620 {
extern unsigned char KeywordMinigun_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordMinigun_DO();

void init_KeywordMinigun_DO()
{
    BGSDefaultObject_ctor(KeywordMinigun_DO_f, "KeywordMinigun_DO", 4, "This keyword is used to identify the Minigun and variants.");
    atexit_f(destroy_KeywordMinigun_DO);
}
}   // namespace f4m_142a3d620

// @f4 0x142a3d650
// `dynamic initializer for 'KeywordMissileLauncher_DO''   menugamesettings.cpp:1028
namespace f4m_142a3d660 {
extern unsigned char KeywordMissileLauncher_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordMissileLauncher_DO();

void init_KeywordMissileLauncher_DO()
{
    BGSDefaultObject_ctor(KeywordMissileLauncher_DO_f, "KeywordMissileLauncher_DO", 4, "This keyword is used to identify the Missile Launcher and variants.");
    atexit_f(destroy_KeywordMissileLauncher_DO);
}
}   // namespace f4m_142a3d660

// @f4 0x142a3d690
// `dynamic initializer for 'KeywordMolotovCocktail_DO''   menugamesettings.cpp:1050
namespace f4m_142a3d6a0 {
extern unsigned char KeywordMolotovCocktail_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordMolotovCocktail_DO();

void init_KeywordMolotovCocktail_DO()
{
    BGSDefaultObject_ctor(KeywordMolotovCocktail_DO_f, "KeywordMolotovCocktail_DO", 4, "This keyword is used to identify any molotov cocktail weapons.");
    atexit_f(destroy_KeywordMolotovCocktail_DO);
}
}   // namespace f4m_142a3d6a0

// @f4 0x142a3d6d0
// `dynamic initializer for 'KeywordNukaGrenade_DO''   menugamesettings.cpp:1051
namespace f4m_142a3d6e0 {
extern unsigned char KeywordNukaGrenade_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordNukaGrenade_DO();

void init_KeywordNukaGrenade_DO()
{
    BGSDefaultObject_ctor(KeywordNukaGrenade_DO_f, "KeywordNukaGrenade_DO", 4, "This keyword is used to identify any nuka grenade weapons.");
    atexit_f(destroy_KeywordNukaGrenade_DO);
}
}   // namespace f4m_142a3d6e0

// @f4 0x142a3d710
// `dynamic initializer for 'KeywordNukaMine_DO''   menugamesettings.cpp:1052
namespace f4m_142a3d720 {
extern unsigned char KeywordNukaMine_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordNukaMine_DO();

void init_KeywordNukaMine_DO()
{
    BGSDefaultObject_ctor(KeywordNukaMine_DO_f, "KeywordNukaMine_DO", 4, "This keyword is used to identify any nuka mine weapons.");
    atexit_f(destroy_KeywordNukaMine_DO);
}
}   // namespace f4m_142a3d720

// @f4 0x142a3d750
// `dynamic initializer for 'KeywordPlasmaGrenade_DO''   menugamesettings.cpp:1048
namespace f4m_142a3d760 {
extern unsigned char KeywordPlasmaGrenade_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordPlasmaGrenade_DO();

void init_KeywordPlasmaGrenade_DO()
{
    BGSDefaultObject_ctor(KeywordPlasmaGrenade_DO_f, "KeywordPlasmaGrenade_DO", 4, "This keyword is used to identify any plasma grenade weapons.");
    atexit_f(destroy_KeywordPlasmaGrenade_DO);
}
}   // namespace f4m_142a3d760

// @f4 0x142a3d790
// `dynamic initializer for 'KeywordPlasmaMine_DO''   menugamesettings.cpp:1049
namespace f4m_142a3d7a0 {
extern unsigned char KeywordPlasmaMine_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordPlasmaMine_DO();

void init_KeywordPlasmaMine_DO()
{
    BGSDefaultObject_ctor(KeywordPlasmaMine_DO_f, "KeywordPlasmaMine_DO", 4, "This keyword is used to identify any plasma mine weapons.");
    atexit_f(destroy_KeywordPlasmaMine_DO);
}
}   // namespace f4m_142a3d7a0

// @f4 0x142a3d7d0
// `dynamic initializer for 'KeywordPlasmaType_DO''   menugamesettings.cpp:1019
namespace f4m_142a3d7e0 {
extern unsigned char KeywordPlasmaType_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordPlasmaType_DO();

void init_KeywordPlasmaType_DO()
{
    BGSDefaultObject_ctor(KeywordPlasmaType_DO_f, "KeywordPlasmaType_DO", 4, "This keyword is used to identify any plasma-type weapons.");
    atexit_f(destroy_KeywordPlasmaType_DO);
}
}   // namespace f4m_142a3d7e0

// @f4 0x142a3d810
// `dynamic initializer for 'KeywordPlayerCanRepairKit''   menugamesettings.cpp:1008
namespace f4m_142a3d820 {
extern unsigned char KeywordPlayerCanRepairKit_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordPlayerCanRepairKit();

void init_KeywordPlayerCanRepairKit()
{
    BGSDefaultObject_ctor(KeywordPlayerCanRepairKit_f, "KeywordPlayerCanRepairKit_DO", 4, "This identifies a robot that can receive a repairkit.");
    atexit_f(destroy_KeywordPlayerCanRepairKit);
}
}   // namespace f4m_142a3d820

// @f4 0x142a3d850
// `dynamic initializer for 'KeywordPulseGrenade_DO''   menugamesettings.cpp:1046
namespace f4m_142a3d860 {
extern unsigned char KeywordPulseGrenade_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordPulseGrenade_DO();

void init_KeywordPulseGrenade_DO()
{
    BGSDefaultObject_ctor(KeywordPulseGrenade_DO_f, "KeywordPulseGrenade_DO", 4, "This keyword is used to identify any pulse grenade weapons.");
    atexit_f(destroy_KeywordPulseGrenade_DO);
}
}   // namespace f4m_142a3d860

// @f4 0x142a3d890
// `dynamic initializer for 'KeywordPulseMine_DO''   menugamesettings.cpp:1047
namespace f4m_142a3d8a0 {
extern unsigned char KeywordPulseMine_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordPulseMine_DO();

void init_KeywordPulseMine_DO()
{
    BGSDefaultObject_ctor(KeywordPulseMine_DO_f, "KeywordPulseMine_DO", 4, "This keyword is used to identify any pulse mine weapons.");
    atexit_f(destroy_KeywordPulseMine_DO);
}
}   // namespace f4m_142a3d8a0

// @f4 0x142a3d8d0
// `dynamic initializer for 'KeywordRailwayRifle_DO''   menugamesettings.cpp:1037
namespace f4m_142a3d8e0 {
extern unsigned char KeywordRailwayRifle_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordRailwayRifle_DO();

void init_KeywordRailwayRifle_DO()
{
    BGSDefaultObject_ctor(KeywordRailwayRifle_DO_f, "KeywordRailwayRifle_DO", 4, "This keyword is used to identify the Railway Rifle and variants.");
    atexit_f(destroy_KeywordRailwayRifle_DO);
}
}   // namespace f4m_142a3d8e0

// @f4 0x142a3d910
// `dynamic initializer for 'KeywordRepairKitObject''   menugamesettings.cpp:1007
namespace f4m_142a3d920 {
extern unsigned char KeywordRepairKitObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordRepairKitObject();

void init_KeywordRepairKitObject()
{
    BGSDefaultObject_ctor(KeywordRepairKitObject_f, "KeywordRepairKitObject_DO", 4, "This keyword is used to identify any repairkit-like objects.");
    atexit_f(destroy_KeywordRepairKitObject);
}
}   // namespace f4m_142a3d920

// @f4 0x142a3d950
// `dynamic initializer for 'KeywordRipper_DO''   menugamesettings.cpp:1041
namespace f4m_142a3d960 {
extern unsigned char KeywordRipper_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordRipper_DO();

void init_KeywordRipper_DO()
{
    BGSDefaultObject_ctor(KeywordRipper_DO_f, "KeywordRipper_DO", 4, "This keyword is used to identify the Ripper and variants.");
    atexit_f(destroy_KeywordRipper_DO);
}
}   // namespace f4m_142a3d960

// @f4 0x142a3d990
// `dynamic initializer for 'KeywordShishkebab_DO''   menugamesettings.cpp:1042
namespace f4m_142a3d9a0 {
extern unsigned char KeywordShishkebab_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordShishkebab_DO();

void init_KeywordShishkebab_DO()
{
    BGSDefaultObject_ctor(KeywordShishkebab_DO_f, "KeywordShishkebab_DO", 4, "This keyword is used to identify the Shishkebab and variants.");
    atexit_f(destroy_KeywordShishkebab_DO);
}
}   // namespace f4m_142a3d9a0

// @f4 0x142a3d9d0
// `dynamic initializer for 'KeywordShotgun_DO''   menugamesettings.cpp:1020
namespace f4m_142a3d9e0 {
extern unsigned char KeywordShotgun_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordShotgun_DO();

void init_KeywordShotgun_DO()
{
    BGSDefaultObject_ctor(KeywordShotgun_DO_f, "KeywordShotgun_DO", 4, "This keyword is used to identify any shotgun weapons.");
    atexit_f(destroy_KeywordShotgun_DO);
}
}   // namespace f4m_142a3d9e0

// @f4 0x142a3da10
// `dynamic initializer for 'KeywordStimpakObject''   menugamesettings.cpp:987
namespace f4m_142a3da20 {
extern unsigned char KeywordStimpakObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordStimpakObject();

void init_KeywordStimpakObject()
{
    BGSDefaultObject_ctor(KeywordStimpakObject_f, "KeywordStimpakObject_DO", 4, "This keyword is used to identify any stimpak-like objects.");
    atexit_f(destroy_KeywordStimpakObject);
}
}   // namespace f4m_142a3da20

// @f4 0x142a3da50
// `dynamic initializer for 'KeywordSyringer_DO''   menugamesettings.cpp:1038
namespace f4m_142a3da60 {
extern unsigned char KeywordSyringer_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_KeywordSyringer_DO();

void init_KeywordSyringer_DO()
{
    BGSDefaultObject_ctor(KeywordSyringer_DO_f, "KeywordSyringer_DO", 4, "This keyword is used to identify the Syringer and variants.");
    atexit_f(destroy_KeywordSyringer_DO);
}
}   // namespace f4m_142a3da60

// @f4 0x142a3da90
// `dynamic initializer for 'MapMarkerAlwaysExclude_DO''   menugamesettings.cpp:1065
namespace f4m_142a3daa0 {
extern unsigned char MapMarkerAlwaysExclude_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MapMarkerAlwaysExclude_DO();

void init_MapMarkerAlwaysExclude_DO()
{
    BGSDefaultObject_ctor(MapMarkerAlwaysExclude_DO_f, "MapMarkerAlwaysExclude_DO", 4, "This is a map marker that should never be shown.");
    atexit_f(destroy_MapMarkerAlwaysExclude_DO);
}
}   // namespace f4m_142a3daa0

// @f4 0x142a3dad0
// `dynamic initializer for 'MapMarkerRaider_DO''   menugamesettings.cpp:1063
namespace f4m_142a3dae0 {
extern unsigned char MapMarkerRaider_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MapMarkerRaider_DO();

void init_MapMarkerRaider_DO()
{
    BGSDefaultObject_ctor(MapMarkerRaider_DO_f, "MapMarkerRaider_DO", 4, "This is a map marker for a raider settlement.");
    atexit_f(destroy_MapMarkerRaider_DO);
}
}   // namespace f4m_142a3dae0

// @f4 0x142a3db10
// `dynamic initializer for 'MapMarkerRefType_DO''   menugamesettings.cpp:1061
namespace f4m_142a3db20 {
extern unsigned char MapMarkerRefType_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MapMarkerRefType_DO();

void init_MapMarkerRefType_DO()
{
    BGSDefaultObject_ctor(MapMarkerRefType_DO_f, "MapMarkerRefType_DO", 5, "Keyword used to mark a special ref in a given location as the map marker for that location.");
    atexit_f(destroy_MapMarkerRefType_DO);
}
}   // namespace f4m_142a3db20

// @f4 0x142a3db50
// `dynamic initializer for 'MapMarkerVassal_DO''   menugamesettings.cpp:1064
namespace f4m_142a3db60 {
extern unsigned char MapMarkerVassal_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MapMarkerVassal_DO();

void init_MapMarkerVassal_DO()
{
    BGSDefaultObject_ctor(MapMarkerVassal_DO_f, "MapMarkerVassal_DO", 4, "This is a map marker for a vassal settlement.");
    atexit_f(destroy_MapMarkerVassal_DO);
}
}   // namespace f4m_142a3db60

// @f4 0x142a3db90
// `dynamic initializer for 'ModMenuSlotKeywordList''   menugamesettings.cpp:1123
namespace f4m_142a3dba0 {
extern unsigned char ModMenuSlotKeywordList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ModMenuSlotKeywordList();

void init_ModMenuSlotKeywordList()
{
    BGSDefaultObject_ctor(ModMenuSlotKeywordList_f, "ModMenuSlotKeywordList", 0x5e, "This form list should contain keywords for all possible slots, in the order they should appear in the menu.");
    atexit_f(destroy_ModMenuSlotKeywordList);
}
}   // namespace f4m_142a3dba0

// @f4 0x142a3dbd0
// `dynamic initializer for 'ModdableBotKeyword''   menugamesettings.cpp:895
namespace f4m_142a3dbe0 {
extern unsigned char ModdableBotKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ModdableBotKeyword();

void init_ModdableBotKeyword()
{
    BGSDefaultObject_ctor(ModdableBotKeyword_f, "ModdableBotKeyword", 4, "Keyword indicating a bot can be modded");
    atexit_f(destroy_ModdableBotKeyword);
}
}   // namespace f4m_142a3dbe0

// @f4 0x142a3dc10
// `dynamic initializer for 'NoDetachKeyword''   menugamesettings.cpp:894
namespace f4m_142a3dc20 {
extern unsigned char NoDetachKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_NoDetachKeyword();

void init_NoDetachKeyword()
{
    BGSDefaultObject_ctor(NoDetachKeyword_f, "NoDetachKeyword", 4, "Keyword indicating a Mod cannot be detached");
    atexit_f(destroy_NoDetachKeyword);
}
}   // namespace f4m_142a3dc20

// @f4 0x142a3dc50
// `dynamic initializer for 'NoFirstTimeLootKeyword_DO''   menugamesettings.cpp:1067
namespace f4m_142a3dc60 {
extern unsigned char NoFirstTimeLootKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_NoFirstTimeLootKeyword_DO();

void init_NoFirstTimeLootKeyword_DO()
{
    BGSDefaultObject_ctor(NoFirstTimeLootKeyword_DO_f, "NoFirstTimeLootKeyword_DO", 4, "This object will not be removed from a dead actor the first time the player loots the body.");
    atexit_f(destroy_NoFirstTimeLootKeyword_DO);
}
}   // namespace f4m_142a3dc60

// @f4 0x142a3dc90
// `dynamic initializer for 'PerkBulletPenetration''   menugamesettings.cpp:1058
namespace f4m_142a3dca0 {
extern unsigned char PerkBulletPenetration_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PerkBulletPenetration();

void init_PerkBulletPenetration()
{
    BGSDefaultObject_ctor(PerkBulletPenetration_f, "PerkBulletPenetration_DO", 0x5f, "Perk indicating an actor's bullets penetrate geometry.");
    atexit_f(destroy_PerkBulletPenetration);
}
}   // namespace f4m_142a3dca0

// @f4 0x142a3dcd0
// `dynamic initializer for 'PerkImmuneCold''   menugamesettings.cpp:1055
namespace f4m_142a3dce0 {
extern unsigned char PerkImmuneCold_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PerkImmuneCold();

void init_PerkImmuneCold()
{
    BGSDefaultObject_ctor(PerkImmuneCold_f, "PerkImmuneCold_DO", 0x5f, "Perk indicating an actor is immune to cold.");
    atexit_f(destroy_PerkImmuneCold);
}
}   // namespace f4m_142a3dce0

// @f4 0x142a3dd10
// `dynamic initializer for 'PerkImmuneFire''   menugamesettings.cpp:1054
namespace f4m_142a3dd20 {
extern unsigned char PerkImmuneFire_f[]; // src: PDB 1.10.155 (PerkImmuneFire_DO)
extern const char DAT_142ce7f88[];    // "PerkImmuneFire_DO"
extern const char DAT_142ce7f58[];    // "Perk indicating an actor is immune to fire."

void BGSDefaultObject_ctor(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 atexit_f(__int64 func); // src: PDB 1.10.155 (atexit)
void destroy_PerkImmuneFire(void);            // src: PDB 1.10.155 (dynamic atexit destructor for 'PerkImmuneFire')

// dynamic initializer for 'PerkImmuneFire'  // src: PDB 1.10.155
__int64 init_PerkImmuneFire()
{
    BGSDefaultObject_ctor(&PerkImmuneFire_f, DAT_142ce7f88, 0x5f, DAT_142ce7f58);
    return atexit_f((__int64)destroy_PerkImmuneFire);
}
}   // namespace f4m_142a3dd20

// @f4 0x142a3dd50
// `dynamic initializer for 'PerkImmunePoison''   menugamesettings.cpp:1057
namespace f4m_142a3dd60 {
extern unsigned char PerkImmunePoison_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PerkImmunePoison();

void init_PerkImmunePoison()
{
    BGSDefaultObject_ctor(PerkImmunePoison_f, "PerkImmunePoison_DO", 0x5f, "Perk indicating an actor is immune to poison.");
    atexit_f(destroy_PerkImmunePoison);
}
}   // namespace f4m_142a3dd60

// @f4 0x142a3dd90
// `dynamic initializer for 'PerkImmuneRadiation''   menugamesettings.cpp:1056
namespace f4m_142a3dda0 {
extern unsigned char PerkImmuneRadiation_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PerkImmuneRadiation();

void init_PerkImmuneRadiation()
{
    BGSDefaultObject_ctor(PerkImmuneRadiation_f, "PerkImmuneRadiation_DO", 0x5f, "Perk indicating an actor is immune to radiation.");
    atexit_f(destroy_PerkImmuneRadiation);
}
}   // namespace f4m_142a3dda0

// @f4 0x142a3ddd0
// `dynamic initializer for 'PipboyClean''   menugamesettings.cpp:992
namespace f4m_142a3dde0 {
extern unsigned char PipboyClean_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PipboyClean();

void init_PipboyClean()
{
    BGSDefaultObject_ctor(PipboyClean_f, "PipboyCleanObject_DO", 0x1d, "This is the cleaned version of the pipboy.");
    atexit_f(destroy_PipboyClean);
}
}   // namespace f4m_142a3dde0

// @f4 0x142a3de10
// `dynamic initializer for 'PipboyDusty''   menugamesettings.cpp:993
namespace f4m_142a3de20 {
extern unsigned char PipboyDusty_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PipboyDusty();

void init_PipboyDusty()
{
    BGSDefaultObject_ctor(PipboyDusty_f, "PipboyDustyObject_DO", 0x1d, "This is the pipboy object that is in the player's inventory until it's cleaned.");
    atexit_f(destroy_PipboyDusty);
}
}   // namespace f4m_142a3de20

// @f4 0x142a3de50
// `anonymous namespace'::`dynamic initializer for 'Pipfall_HolotapeGame_DO''   menugamesettings.cpp:1169
namespace f4m_142a3de60 {
extern unsigned char DAT_1459de368[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Pipfall_HolotapeGame_DO();

void init_Pipfall_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(DAT_1459de368, "Pipfall_HolotapeGame_DO", 0x32, "Pipfall Holotape Game");
    atexit_f(destroy_Pipfall_HolotapeGame_DO);
}
}   // namespace f4m_142a3de60

// @f4 0x142a3de90
// `dynamic initializer for 'PlayAnimOnActivateKeyword''   menugamesettings.cpp:994
namespace f4m_142a3dea0 {
extern unsigned char PlayAnimOnActivateKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayAnimOnActivateKeyword();

void init_PlayAnimOnActivateKeyword()
{
    BGSDefaultObject_ctor(PlayAnimOnActivateKeyword_f, "PlayAnimOnActivateKeyword_DO", 4, "When an object with this keyword is used by the player he will exit the pipboy and play an animation.");
    atexit_f(destroy_PlayAnimOnActivateKeyword);
}
}   // namespace f4m_142a3dea0

// @f4 0x142a3ded0
// `dynamic initializer for 'PlayerCannotEquipKeyword''   menugamesettings.cpp:573
namespace f4m_142a3dee0 {
extern unsigned char PlayerCannotEquipKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerCannotEquipKeyword();

void init_PlayerCannotEquipKeyword()
{
    BGSDefaultObject_ctor(PlayerCannotEquipKeyword_f, "PlayerCannotEquipKeyword_DO", 4, "Objects with this keyword cannot be equipped by the player.");
    atexit_f(destroy_PlayerCannotEquipKeyword);
}
}   // namespace f4m_142a3dee0

// @f4 0x142a3df10
// `dynamic initializer for 'RadAwayObject''   menugamesettings.cpp:990
namespace f4m_142a3df20 {
extern unsigned char RadAwayObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RadAwayObject();

void init_RadAwayObject()
{
    BGSDefaultObject_ctor(RadAwayObject_f, "RadAwayObject_DO", 0x30, "This is the object which is consumed when the player presses the RadAway button in the menu.");
    atexit_f(destroy_RadAwayObject);
}
}   // namespace f4m_142a3df20

// @f4 0x142a3df50
// `dynamic initializer for 'RadXObject''   menugamesettings.cpp:991
namespace f4m_142a3df60 {
extern unsigned char RadXObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RadXObject();

void init_RadXObject()
{
    BGSDefaultObject_ctor(RadXObject_f, "RadXObject_DO", 0x30, "This is the object which is consumed when the player presses the RadX button in the menu.");
    atexit_f(destroy_RadXObject);
}
}   // namespace f4m_142a3df60

// @f4 0x142a3df90
// `anonymous namespace'::`dynamic initializer for 'RedMenace_HolotapeGame_DO''   menugamesettings.cpp:1170
namespace f4m_142a3dfa0 {
extern unsigned char DAT_1459de3a0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RedMenace_HolotapeGame_DO();

void init_RedMenace_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(DAT_1459de3a0, "RedMenace_HolotapeGame_DO", 0x32, "Red Menace Holotape Game");
    atexit_f(destroy_RedMenace_HolotapeGame_DO);
}
}   // namespace f4m_142a3dfa0

// @f4 0x142a3dfd0
// `dynamic initializer for 'RepairKitObject''   menugamesettings.cpp:1006
namespace f4m_142a3dfe0 {
extern unsigned char RepairKitObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RepairKitObject();

void init_RepairKitObject()
{
    BGSDefaultObject_ctor(RepairKitObject_f, "RepairKitObject_DO", 0x30, "This is the object which is consumed when the player uses a repair kit.");
    atexit_f(destroy_RepairKitObject);
}
}   // namespace f4m_142a3dfe0

// @f4 0x142a3e010
// `dynamic initializer for 'RobotModMenuBaseBot''   menugamesettings.cpp:1128
namespace f4m_142a3e020 {
extern unsigned char RobotModMenuBaseBot_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotModMenuBaseBot();

void init_RobotModMenuBaseBot()
{
    BGSDefaultObject_ctor(RobotModMenuBaseBot_f, "RobotModMenuBaseBot", 0x2d, "This is the robot used for the robot mod menu if the player has no follower.");
    atexit_f(destroy_RobotModMenuBaseBot);
}
}   // namespace f4m_142a3e020

// @f4 0x142a3e050
// `dynamic initializer for 'RobotWorkBench_Codsworth''   menugamesettings.cpp:1137
namespace f4m_142a3e060 {
extern unsigned char RobotWorkBench_Codsworth_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_Codsworth();

void init_RobotWorkBench_Codsworth()
{
    BGSDefaultObject_ctor(RobotWorkBench_Codsworth_f, "RobotWorkBench_Codsworth", 0x2d, "A form Robot Workbench utilizes to check for replacing mods upon entering the build a bot menu");
    atexit_f(destroy_RobotWorkBench_Codsworth);
}
}   // namespace f4m_142a3e060

// @f4 0x142a3e090
// `dynamic initializer for 'RobotWorkBench_CodsworthOriginalModList''   menugamesettings.cpp:1138
namespace f4m_142a3e0a0 {
extern unsigned char RobotWorkBench_CodsworthOriginalModList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_CodsworthOriginalModList();

void init_RobotWorkBench_CodsworthOriginalModList()
{
    BGSDefaultObject_ctor(RobotWorkBench_CodsworthOriginalModList_f, "RobotWorkBench_CodsworthOriginalModList", 0x5e, "Mods attached to the original Codsworth reference.");
    atexit_f(destroy_RobotWorkBench_CodsworthOriginalModList);
}
}   // namespace f4m_142a3e0a0

// @f4 0x142a3e0d0
// `dynamic initializer for 'RobotWorkBench_CodsworthReplacementModList''   menugamesettings.cpp:1139
namespace f4m_142a3e0e0 {
extern unsigned char RobotWorkBench_CodsworthReplacementModList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_CodsworthReplacementModList();

void init_RobotWorkBench_CodsworthReplacementModList()
{
    BGSDefaultObject_ctor(RobotWorkBench_CodsworthReplacementModList_f, "RobotWorkBench_CodsworthReplacementModList", 0x5e, "DLC01 mods which should replace the mods contained in the CodsworthOriginalModList default object.  Order of mods should match between the two lists.");
    atexit_f(destroy_RobotWorkBench_CodsworthReplacementModList);
}
}   // namespace f4m_142a3e0e0

// @f4 0x142a3e110
// `dynamic initializer for 'RobotWorkBench_Curie''   menugamesettings.cpp:1141
namespace f4m_142a3e120 {
extern unsigned char RobotWorkBench_Curie_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_Curie();

void init_RobotWorkBench_Curie()
{
    BGSDefaultObject_ctor(RobotWorkBench_Curie_f, "RobotWorkBench_Curie", 0x2d, "A form Robot Workbench utilizes to check for replacing mods upon entering the build a bot menu");
    atexit_f(destroy_RobotWorkBench_Curie);
}
}   // namespace f4m_142a3e120

// @f4 0x142a3e150
// `dynamic initializer for 'RobotWorkBench_CurieOriginalModList''   menugamesettings.cpp:1142
namespace f4m_142a3e160 {
extern unsigned char RobotWorkBench_CurieOriginalModList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_CurieOriginalModList();

void init_RobotWorkBench_CurieOriginalModList()
{
    BGSDefaultObject_ctor(RobotWorkBench_CurieOriginalModList_f, "RobotWorkBench_CurieOriginalModList", 0x5e, "Mods attached to the original Curie reference.");
    atexit_f(destroy_RobotWorkBench_CurieOriginalModList);
}
}   // namespace f4m_142a3e160

// @f4 0x142a3e190
// `dynamic initializer for 'RobotWorkBench_CurieReplacementModList''   menugamesettings.cpp:1143
namespace f4m_142a3e1a0 {
extern unsigned char RobotWorkBench_CurieReplacementModList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_CurieReplacementModList();

void init_RobotWorkBench_CurieReplacementModList()
{
    BGSDefaultObject_ctor(RobotWorkBench_CurieReplacementModList_f, "RobotWorkBench_CurieReplacementModList", 0x5e, "DLC01 mods which should replace the mods contained in the RobotWorkBench_CurieOriginalModList default object.  Order of mods should match between the two lists.");
    atexit_f(destroy_RobotWorkBench_CurieReplacementModList);
}
}   // namespace f4m_142a3e1a0

// @f4 0x142a3e1d0
// `dynamic initializer for 'RobotWorkBench_DefaultBotRecipe''   menugamesettings.cpp:1163
namespace f4m_142a3e1e0 {
extern unsigned char RobotWorkBench_DefaultBotRecipe_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_DefaultBotRecipe();

void init_RobotWorkBench_DefaultBotRecipe()
{
    BGSDefaultObject_ctor(RobotWorkBench_DefaultBotRecipe_f, "RobotWorkBench_DefaultBotRecipe", 0x8f, "Recipe to build the default bot.");
    atexit_f(destroy_RobotWorkBench_DefaultBotRecipe);
}
}   // namespace f4m_142a3e1e0

// @f4 0x142a3e210
// `dynamic initializer for 'RobotWorkBench_EquipWeapFirstKeywordList''   menugamesettings.cpp:1159
namespace f4m_142a3e220 {
extern unsigned char RobotWorkBench_EquipWeapFirstKeywordList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_EquipWeapFirstKeywordList();

void init_RobotWorkBench_EquipWeapFirstKeywordList()
{
    BGSDefaultObject_ctor(RobotWorkBench_EquipWeapFirstKeywordList_f, "RobotWorkBench_EquipWeapFirstKeywordList", 0x5e, "List of keywords used to equipped weapons first in the Robot Workbench.");
    atexit_f(destroy_RobotWorkBench_EquipWeapFirstKeywordList);
}
}   // namespace f4m_142a3e220

// @f4 0x142a3e250
// `dynamic initializer for 'RobotWorkBench_LegsKeyword''   menugamesettings.cpp:1157
namespace f4m_142a3e260 {
extern unsigned char RobotWorkBench_LegsKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_LegsKeyword();

void init_RobotWorkBench_LegsKeyword()
{
    BGSDefaultObject_ctor(RobotWorkBench_LegsKeyword_f, "RobotWorkBench_LegsKeyword", 4, "Keyword used to build list of leg mods for the Robot Workbench.");
    atexit_f(destroy_RobotWorkBench_LegsKeyword);
}
}   // namespace f4m_142a3e260

// @f4 0x142a3e290
// `dynamic initializer for 'RobotWorkBench_ModExclusionList''   menugamesettings.cpp:1148
namespace f4m_142a3e2a0 {
extern unsigned char RobotWorkBench_ModExclusionList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_ModExclusionList();

void init_RobotWorkBench_ModExclusionList()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModExclusionList_f, "RobotWorkBench_ModExclusionList", 0x5e, "A list of mods which when added to a bot cause the removal of the corresponding entry in RobotWorkBench_ModExclusionRemovalList.");
    atexit_f(destroy_RobotWorkBench_ModExclusionList);
}
}   // namespace f4m_142a3e2a0

// @f4 0x142a3e2d0
// `dynamic initializer for 'RobotWorkBench_ModExclusionRemovalList''   menugamesettings.cpp:1149
namespace f4m_142a3e2e0 {
extern unsigned char RobotWorkBench_ModExclusionRemovalList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_ModExclusionRemovalList();

void init_RobotWorkBench_ModExclusionRemovalList()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModExclusionRemovalList_f, "RobotWorkBench_ModExclusionRemovalList", 0x5e, "A list of mods which are removed when the corresponding mod from  RobotWorkBench_ModExclusionList is added to the bot.");
    atexit_f(destroy_RobotWorkBench_ModExclusionRemovalList);
}
}   // namespace f4m_142a3e2e0

// @f4 0x142a3e310
// `dynamic initializer for 'RobotWorkBench_ModIndexAssignmentList''   menugamesettings.cpp:1161
namespace f4m_142a3e320 {
extern unsigned char RobotWorkBench_ModIndexAssignmentList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_ModIndexAssignmentList();

void init_RobotWorkBench_ModIndexAssignmentList()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModIndexAssignmentList_f, "RobotWorkBench_ModIndexAssignmentList", 0x5e, "A list of form lists used to specify mods which can only be placed at certain indices.");
    atexit_f(destroy_RobotWorkBench_ModIndexAssignmentList);
}
}   // namespace f4m_142a3e320

// @f4 0x142a3e350
// `dynamic initializer for 'RobotWorkBench_ModIndexPrefixLists''   menugamesettings.cpp:1153
namespace f4m_142a3e360 {
extern unsigned char RobotWorkBench_ModIndexPrefixLists_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_ModIndexPrefixLists();

void init_RobotWorkBench_ModIndexPrefixLists()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModIndexPrefixLists_f, "RobotWorkBench_ModIndexPrefixLists", 0x5e, "A list of form lists used to define the prefixes for a mod at a particular index in the mod list menu.");
    atexit_f(destroy_RobotWorkBench_ModIndexPrefixLists);
}
}   // namespace f4m_142a3e360

// @f4 0x142a3e390
// `dynamic initializer for 'RobotWorkBench_ModIndexPrefix_ModSlotOnly''   menugamesettings.cpp:1154
namespace f4m_142a3e3a0 {
extern unsigned char RobotWorkBench_ModIndexPrefix_ModSlotOnly_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_ModIndexPrefix_ModSlotOnly();

void init_RobotWorkBench_ModIndexPrefix_ModSlotOnly()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModIndexPrefix_ModSlotOnly_f, "RobotWorkBench_ModIndexPrefix_ModSlotOnly", 4, "Keyword that can be added to the entries of RobotWorkBench_ModIndexPrefixLists to indicate the prefix should only be shown for mods without entries selected.");
    atexit_f(destroy_RobotWorkBench_ModIndexPrefix_ModSlotOnly);
}
}   // namespace f4m_142a3e3a0

// @f4 0x142a3e3d0
// `dynamic initializer for 'RobotWorkBench_ModRaceChangeList''   menugamesettings.cpp:1146
namespace f4m_142a3e3e0 {
// The parser helper, its output target, and the registration target; they live in other units.
void BGSDefaultObject_ctor(void* self, const char* name, unsigned char delimiter, void* out);
void atexit_f(void* target);

extern unsigned char RobotWorkBench_ModRaceChangeList_f;
extern unsigned char DAT_142ce92b0;
extern unsigned char destroy_RobotWorkBench_ModRaceChangeList;

// Registers the RobotWorkBench_ModRaceChangeList handler: parses the entry name with the
// caret delimiter into the parse result, then initializes the registration target.
void init_RobotWorkBench_ModRaceChangeList() {
    BGSDefaultObject_ctor(&RobotWorkBench_ModRaceChangeList_f, "RobotWorkBench_ModRaceChangeList", '^', &DAT_142ce92b0);
    atexit_f(&destroy_RobotWorkBench_ModRaceChangeList);
}
}   // namespace f4m_142a3e3e0

// @f4 0x142a3e410
// `dynamic initializer for 'RobotWorkBench_RaceChangeList''   menugamesettings.cpp:1145
namespace f4m_142a3e420 {
extern unsigned char RobotWorkBench_RaceChangeList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_RaceChangeList();

void init_RobotWorkBench_RaceChangeList()
{
    BGSDefaultObject_ctor(RobotWorkBench_RaceChangeList_f, "RobotWorkBench_RaceChangeList", 0x5e, "A list of races which are changed to when a mod is selected from the RobotWorkBench_ModRaceChangeList form list.");
    atexit_f(destroy_RobotWorkBench_RaceChangeList);
}
}   // namespace f4m_142a3e420

// @f4 0x142a3e450
// `dynamic initializer for 'RobotWorkBench_SlotSubLists''   menugamesettings.cpp:1152
namespace f4m_142a3e460 {
extern unsigned char RobotWorkBench_SlotSubLists_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_SlotSubLists();

void init_RobotWorkBench_SlotSubLists()
{
    BGSDefaultObject_ctor(RobotWorkBench_SlotSubLists_f, "RobotWorkBench_SlotSubLists", 0x5e, "A list of form lists used to fill the second level of slots.");
    atexit_f(destroy_RobotWorkBench_SlotSubLists);
}
}   // namespace f4m_142a3e460

// @f4 0x142a3e490
// `dynamic initializer for 'RobotWorkBench_TopSlotList''   menugamesettings.cpp:1151
namespace f4m_142a3e4a0 {
extern unsigned char RobotWorkBench_TopSlotList_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_TopSlotList();

void init_RobotWorkBench_TopSlotList()
{
    BGSDefaultObject_ctor(RobotWorkBench_TopSlotList_f, "RobotWorkBench_TopSlotList", 0x5e, "A list of attach points used to fill the top level slots.");
    atexit_f(destroy_RobotWorkBench_TopSlotList);
}
}   // namespace f4m_142a3e4a0

// @f4 0x142a3e4d0
// `dynamic initializer for 'RobotWorkBench_TorsoKeyword''   menugamesettings.cpp:1156
namespace f4m_142a3e4e0 {
extern unsigned char RobotWorkBench_TorsoKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RobotWorkBench_TorsoKeyword();

void init_RobotWorkBench_TorsoKeyword()
{
    BGSDefaultObject_ctor(RobotWorkBench_TorsoKeyword_f, "RobotWorkBench_TorsoKeyword", 4, "Keyword used to build list of torso mods for the Robot Workbench.");
    atexit_f(destroy_RobotWorkBench_TorsoKeyword);
}
}   // namespace f4m_142a3e4e0

// @f4 0x142a3e510
// `dynamic initializer for 'ShowWornItemsKeyword_DO''   menugamesettings.cpp:997
namespace f4m_142a3e520 {
extern unsigned char ShowWornItemsKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ShowWornItemsKeyword_DO();

void init_ShowWornItemsKeyword_DO()
{
    BGSDefaultObject_ctor(ShowWornItemsKeyword_DO_f, "ShowWornItemsKeyword_DO", 4, "This keyword will allow the teammate container menu to show worn items.");
    atexit_f(destroy_ShowWornItemsKeyword_DO);
}
}   // namespace f4m_142a3e520

// @f4 0x142a3e550
// `dynamic initializer for 'StealthBoyObject''   menugamesettings.cpp:995
namespace f4m_142a3e560 {
extern unsigned char StealthBoyObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_StealthBoyObject();

void init_StealthBoyObject()
{
    BGSDefaultObject_ctor(StealthBoyObject_f, "StealthBoyObject_DO", 0x30, "This is the object which is consumed when the player presses the StealthBoy button in the menu.");
    atexit_f(destroy_StealthBoyObject);
}
}   // namespace f4m_142a3e560

// @f4 0x142a3e590
// `dynamic initializer for 'StimpakObject''   menugamesettings.cpp:988
namespace f4m_142a3e5a0 {
extern unsigned char StimpakObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_StimpakObject();

void init_StimpakObject()
{
    BGSDefaultObject_ctor(StimpakObject_f, "StimpackObject_DO", 0x30, "This is the object which is consumed when the player presses the Stimpak button in the menu.");
    atexit_f(destroy_StimpakObject);
}
}   // namespace f4m_142a3e5a0

// @f4 0x142a3e5d0
// `dynamic initializer for 'SuperStimpakObject''   menugamesettings.cpp:989
namespace f4m_142a3e5e0 {
extern unsigned char SuperStimpakObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_SuperStimpakObject();

void init_SuperStimpakObject()
{
    BGSDefaultObject_ctor(SuperStimpakObject_f, "SuperStimpackObject_DO", 0x30, "This is the object which is consumed when the player presses the Super Stimpak button in the menu.");
    atexit_f(destroy_SuperStimpakObject);
}
}   // namespace f4m_142a3e5e0

// @f4 0x142a3e610
// `dynamic initializer for 'UltraLegendaryObject_DO''   menugamesettings.cpp:859
namespace f4m_142a3e620 {
extern unsigned char UltraLegendaryObject_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_UltraLegendaryObject_DO();

void init_UltraLegendaryObject_DO()
{
    BGSDefaultObject_ctor(UltraLegendaryObject_DO_f, "UltraLegendaryObject_DO", 4, "Ultra-legendary object");
    atexit_f(destroy_UltraLegendaryObject_DO);
}
}   // namespace f4m_142a3e620

// @f4 0x142a3e650
// `dynamic initializer for 'UnarmedPlayerWeapon_DO''   menugamesettings.cpp:996
namespace f4m_142a3e660 {
extern unsigned char UnarmedPlayerWeapon_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_UnarmedPlayerWeapon_DO();

void init_UnarmedPlayerWeapon_DO()
{
    BGSDefaultObject_ctor(UnarmedPlayerWeapon_DO_f, "UnarmedPlayerWeapon_DO", 0x2b, "The unarmed weapon used to calculate the player's displayed attack stats when no weapon is equipped.");
    atexit_f(destroy_UnarmedPlayerWeapon_DO);
}
}   // namespace f4m_142a3e660

// @f4 0x142a3e690
// `dynamic initializer for 'UnscrappableObject_DO''   menugamesettings.cpp:858
namespace f4m_142a3e6a0 {
extern unsigned char UnscrappableObject_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_UnscrappableObject_DO();

void init_UnscrappableObject_DO()
{
    BGSDefaultObject_ctor(UnscrappableObject_DO_f, "UnscrappableObject_DO", 4, "Unscrappable object");
    atexit_f(destroy_UnscrappableObject_DO);
}
}   // namespace f4m_142a3e6a0

// @f4 0x142a3e6d0
// `dynamic initializer for 'VATSApplyCriticalImageSpaceModifier''   menugamesettings.cpp:562
namespace f4m_142a3e6e0 {
extern unsigned char VATSApplyCriticalImageSpaceModifier_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSApplyCriticalImageSpaceModifier();

void init_VATSApplyCriticalImageSpaceModifier()
{
    BGSDefaultObject_ctor(VATSApplyCriticalImageSpaceModifier_f, "VATSApplyCriticalImageSpaceModifier", 0x5d, "Imagespace modifier applied when critical attack is used.");
    atexit_f(destroy_VATSApplyCriticalImageSpaceModifier);
}
}   // namespace f4m_142a3e6e0

// @f4 0x142a3e710
// `dynamic initializer for 'VATSCriticalButtonImageSpaceModifier''   menugamesettings.cpp:561
namespace f4m_142a3e720 {
extern unsigned char VATSCriticalButtonImageSpaceModifier_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSCriticalButtonImageSpaceModifier();

void init_VATSCriticalButtonImageSpaceModifier()
{
    BGSDefaultObject_ctor(VATSCriticalButtonImageSpaceModifier_f, "VATSCriticalButtonImageSpaceModifier", 0x5d, "Imagespace modifier applied when critical attack button is pressed.");
    atexit_f(destroy_VATSCriticalButtonImageSpaceModifier);
}
}   // namespace f4m_142a3e720

// @f4 0x142a3e750
// `dynamic initializer for 'VATSGlassOccludeMaterial''   menugamesettings.cpp:570
namespace f4m_142a3e760 {
extern unsigned char VATSGlassOccludeMaterial_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSGlassOccludeMaterial();

void init_VATSGlassOccludeMaterial()
{
    BGSDefaultObject_ctor(VATSGlassOccludeMaterial_f, "VATSGlassOccludeMaterial", 0x66, "Glass material which will occlude targets from VATS targeting.");
    atexit_f(destroy_VATSGlassOccludeMaterial);
}
}   // namespace f4m_142a3e760

// @f4 0x142a3e790
// `dynamic initializer for 'VATSLongBurstKeyword''   menugamesettings.cpp:564
namespace f4m_142a3e7a0 {
extern unsigned char VATSLongBurstKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSLongBurstKeyword();

void init_VATSLongBurstKeyword()
{
    BGSDefaultObject_ctor(VATSLongBurstKeyword_f, "VATSLongBurstKeyword", 4, "Keyword used on weapons that fire extra rounds during a VATS attack action (minigun)");
    atexit_f(destroy_VATSLongBurstKeyword);
}
}   // namespace f4m_142a3e7a0

// @f4 0x142a3e7d0
// `dynamic initializer for 'VATSMenuImageSpaceModifier''   menugamesettings.cpp:563
namespace f4m_142a3e7e0 {
extern unsigned char VATSMenuImageSpaceModifier_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSMenuImageSpaceModifier();

void init_VATSMenuImageSpaceModifier()
{
    BGSDefaultObject_ctor(VATSMenuImageSpaceModifier_f, "VATSMenuImageSpaceModifier", 0x5d, "Imagespace modifier applied when in VATS menu.");
    atexit_f(destroy_VATSMenuImageSpaceModifier);
}
}   // namespace f4m_142a3e7e0

// @f4 0x142a3e810
// `dynamic initializer for 'VATSMysteriousStranger''   menugamesettings.cpp:567
namespace f4m_142a3e820 {
extern unsigned char VATSMysteriousStranger_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSMysteriousStranger();

void init_VATSMysteriousStranger()
{
    BGSDefaultObject_ctor(VATSMysteriousStranger_f, "VATSMysteriousStranger", 0x2d, "Actor used as the Mysterious Stranger.");
    atexit_f(destroy_VATSMysteriousStranger);
}
}   // namespace f4m_142a3e820

// @f4 0x142a3e850
// `dynamic initializer for 'VATSMysteriousStrangerPerk''   menugamesettings.cpp:568
namespace f4m_142a3e860 {
extern unsigned char VATSMysteriousStrangerPerk_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSMysteriousStrangerPerk();

void init_VATSMysteriousStrangerPerk()
{
    BGSDefaultObject_ctor(VATSMysteriousStrangerPerk_f, "VATSMysteriousStrangerPerk", 0x5f, "Perk which allows Mysterious Stranger to appear.");
    atexit_f(destroy_VATSMysteriousStrangerPerk);
}
}   // namespace f4m_142a3e860

// @f4 0x142a3e890
// `dynamic initializer for 'VATSMysteriousStrangerSoundCategorySnapshot''   menugamesettings.cpp:569
namespace f4m_142a3e8a0 {
extern char VATSMysteriousStrangerSoundCategorySnapshot_f;
extern char DAT_142ce1eb0;
extern char destroy_VATSMysteriousStrangerSoundCategorySnapshot;
void BGSDefaultObject_ctor(void *, const char *, unsigned char, void *);
void atexit_f(void *);

void init_VATSMysteriousStrangerSoundCategorySnapshot()
{
    BGSDefaultObject_ctor(&VATSMysteriousStrangerSoundCategorySnapshot_f, "VATSMysteriousStrangerSoundCategorySnapshot", 0x98, &DAT_142ce1eb0);
    atexit_f(&destroy_VATSMysteriousStrangerSoundCategorySnapshot);
}
}   // namespace f4m_142a3e8a0

// @f4 0x142a3e8d0
// `dynamic initializer for 'VATSRestrictedTarget_DO''   menugamesettings.cpp:565
namespace f4m_142a3e8e0 {
extern unsigned char VATSRestrictedTarget_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSRestrictedTarget_DO();

void init_VATSRestrictedTarget_DO()
{
    BGSDefaultObject_ctor(VATSRestrictedTarget_DO_f, "VATSRestrictedTarget_DO", 4, "Specifies a VATS target that will only display a full body highlight and cannot be attacked.");
    atexit_f(destroy_VATSRestrictedTarget_DO);
}
}   // namespace f4m_142a3e8e0

// @f4 0x142a3e910
// `dynamic initializer for 'VATSWeakSpotPerk''   menugamesettings.cpp:566
namespace f4m_142a3e920 {
extern unsigned char VATSWeakSpotPerk_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VATSWeakSpotPerk();

void init_VATSWeakSpotPerk()
{
    BGSDefaultObject_ctor(VATSWeakSpotPerk_f, "VATSWeakSpotPerk", 0x5f, "Perk that enables VATS to show a target's resistances.");
    atexit_f(destroy_VATSWeakSpotPerk);
}
}   // namespace f4m_142a3e920

// @f4 0x142a3e950
// `dynamic initializer for 'VaultSuit_DO''   menugamesettings.cpp:1068
namespace f4m_142a3e960 {
extern unsigned char VaultSuit_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VaultSuit_DO();

void init_VaultSuit_DO()
{
    BGSDefaultObject_ctor(VaultSuit_DO_f, "VaultSuit_DO", 4, "This piece of armor is a vault suit.");
    atexit_f(destroy_VaultSuit_DO);
}
}   // namespace f4m_142a3e960

// @f4 0x142a3e990
// `dynamic initializer for 'WorkbenchScrappableKeyword''   menugamesettings.cpp:860
namespace f4m_142a3e9a0 {
extern unsigned char WorkbenchScrappableKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkbenchScrappableKeyword();

void init_WorkbenchScrappableKeyword()
{
    BGSDefaultObject_ctor(WorkbenchScrappableKeyword_f, "WorkbenchScrappableKeyword", 4, "Keyword indicating a constructible object represents a workbench scrap list.");
    atexit_f(destroy_WorkbenchScrappableKeyword);
}
}   // namespace f4m_142a3e9a0

// @f4 0x142a3e9d0
// `dynamic initializer for 'WorkshopBonusHappiness_DO''   menugamesettings.cpp:854
namespace f4m_142a3e9e0 {
extern unsigned char WorkshopBonusHappiness_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopBonusHappiness_DO();

void init_WorkshopBonusHappiness_DO()
{
    BGSDefaultObject_ctor(WorkshopBonusHappiness_DO_f, "WorkshopBonusHappiness_DO", 0x62, "Workshop bonushappiness av");
    atexit_f(destroy_WorkshopBonusHappiness_DO);
}
}   // namespace f4m_142a3e9e0

// @f4 0x142a3ea10
// `dynamic initializer for 'WorkshopHappiness_DO''   menugamesettings.cpp:853
namespace f4m_142a3ea20 {
extern unsigned char WorkshopHappiness_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopHappiness_DO();

void init_WorkshopHappiness_DO()
{
    BGSDefaultObject_ctor(WorkshopHappiness_DO_f, "WorkshopHappiness_DO", 0x62, "Workshop happiness av");
    atexit_f(destroy_WorkshopHappiness_DO);
}
}   // namespace f4m_142a3ea20

// @f4 0x142a3ea50
// `dynamic initializer for 'WorkshopLocRefType_DO''   menugamesettings.cpp:1060
namespace f4m_142a3ea60 {
extern unsigned char WorkshopLocRefType_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopLocRefType_DO();

void init_WorkshopLocRefType_DO()
{
    BGSDefaultObject_ctor(WorkshopLocRefType_DO_f, "WorkshopLocRefType_DO", 5, "Keyword used to mark a special ref in a given location as the workshop container for that location.");
    atexit_f(destroy_WorkshopLocRefType_DO);
}
}   // namespace f4m_142a3ea60

// @f4 0x142a3ea90
// `dynamic initializer for 'WorkshopPopulationNoBed_DO''   menugamesettings.cpp:852
namespace f4m_142a3eaa0 {
extern unsigned char WorkshopPopulationNoBed_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopPopulationNoBed_DO();

void init_WorkshopPopulationNoBed_DO()
{
    BGSDefaultObject_ctor(WorkshopPopulationNoBed_DO_f, "WorkshopPopulationNoBed_DO", 0x62, "The number of NPCs assigned to a workshop that do not require beds.");
    atexit_f(destroy_WorkshopPopulationNoBed_DO);
}
}   // namespace f4m_142a3eaa0

// @f4 0x142a3ead0
// `dynamic initializer for 'WorkshopPopulation_DO''   menugamesettings.cpp:851
namespace f4m_142a3eae0 {
extern unsigned char WorkshopPopulation_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopPopulation_DO();

void init_WorkshopPopulation_DO()
{
    BGSDefaultObject_ctor(WorkshopPopulation_DO_f, "WorkshopPopulation_DO", 0x62, "Number of NPCs assigned to a workshop.");
    atexit_f(destroy_WorkshopPopulation_DO);
}
}   // namespace f4m_142a3eae0

// @f4 0x142a3eb10
// `dynamic initializer for 'WorkshopRatingHappinessTarget_DO''   menugamesettings.cpp:855
namespace f4m_142a3eb20 {
extern unsigned char WorkshopRatingHappinessTarget_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopRatingHappinessTarget_DO();

void init_WorkshopRatingHappinessTarget_DO()
{
    BGSDefaultObject_ctor(WorkshopRatingHappinessTarget_DO_f, "WorkshopRatingHappinessTarget_DO", 0x62, "Workshop happiness Target av");
    atexit_f(destroy_WorkshopRatingHappinessTarget_DO);
}
}   // namespace f4m_142a3eb20

// @f4 0x142a3eb50
// `dynamic initializer for 'WorkshopRatingMissingFood_DO''   menugamesettings.cpp:856
namespace f4m_142a3eb60 {
extern unsigned char WorkshopRatingMissingFood_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopRatingMissingFood_DO();

void init_WorkshopRatingMissingFood_DO()
{
    BGSDefaultObject_ctor(WorkshopRatingMissingFood_DO_f, "WorkshopRatingMissingFood_DO", 0x62, "Workshop Missing Food av");
    atexit_f(destroy_WorkshopRatingMissingFood_DO);
}
}   // namespace f4m_142a3eb60

// @f4 0x142a3eb90
// `dynamic initializer for 'WorkshopRatingMissingWater_DO''   menugamesettings.cpp:857
namespace f4m_142a3eba0 {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition WorkshopRatingMissingWater_DO_f;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
void destroy_WorkshopRatingMissingWater_DO();
int atexit_f(void (*cleanup)());

int init_WorkshopRatingMissingWater_DO()
{
    BGSDefaultObject_ctor(&WorkshopRatingMissingWater_DO_f, "WorkshopRatingMissingWater_DO", 0x62,
                  "Workshop Missing Water av");
    return atexit_f(destroy_WorkshopRatingMissingWater_DO);
}
}   // namespace f4m_142a3eba0

// @f4 0x142a3ebd0
// `anonymous namespace'::`dynamic initializer for 'ZetaInvaders_HolotapeGame_DO''   menugamesettings.cpp:1168
namespace f4m_142a3ebe0 {
extern unsigned char DAT_1459de330[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ZetaInvaders_HolotapeGame_DO();

void init_ZetaInvaders_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(DAT_1459de330, "ZetaInvaders_HolotapeGame_DO", 0x32, "Zeta Invaders Holotape Game");
    atexit_f(destroy_ZetaInvaders_HolotapeGame_DO);
}
}   // namespace f4m_142a3ebe0

// @f4 0x142a3ec10
// `dynamic initializer for 'bEnableConsoleMenuDuringSurvival''   menugamesettings.cpp:317
namespace f4m_142a3ec20 {
// src: PC_PDB_2019 0x142a3ec20: bEnableConsoleMenuDuringSurvival. One definition, two functions: its dynamic initializer 0x142a3ec20 and its atexit
// destructor 0x142ba9b30.
SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival("bEnableConsoleMenuDuringSurvival", false);
}   // namespace f4m_142a3ec20

// @f4 0x142a3ec70
// `dynamic initializer for 'fArbUnits''   menugamesettings.cpp:310
namespace f4m_142a3ec80 {
// src: PC_PDB_2019 0x142a3ec80: fArbUnits. One definition, two functions: its dynamic initializer 0x142a3ec80 and its atexit
// destructor 0x142ba9b70.
SettingT<GameSettingCollection> fArbUnits("fArbUnits", 100.0f);
}   // namespace f4m_142a3ec80

// @f4 0x142a3ece0
// `dynamic initializer for 'fCookingExpBase''   menugamesettings.cpp:884
namespace f4m_142a3ecf0 {
// src: PC_PDB_2019 0x142a3ecf0: fCookingExpBase. One definition, two functions: its dynamic initializer 0x142a3ecf0 and its atexit
// destructor 0x142ba9bb0.
SettingT<GameSettingCollection> fCookingExpBase("fCookingExpBase", 0.0f);
}   // namespace f4m_142a3ecf0

// @f4 0x142a3ed50
// `dynamic initializer for 'fCookingExpMax''   menugamesettings.cpp:885
namespace f4m_142a3ed60 {
// src: PC_PDB_2019 0x142a3ed60: fCookingExpMax. One definition, two functions: its dynamic initializer 0x142a3ed60 and its atexit
// destructor 0x142ba9bf0.
SettingT<GameSettingCollection> fCookingExpMax("fCookingExpMax", 200.0f);
}   // namespace f4m_142a3ed60

// @f4 0x142a3edc0
// `dynamic initializer for 'fCookingExpMult''   menugamesettings.cpp:883
namespace f4m_142a3edd0 {
// src: PC_PDB_2019 0x142a3edd0: fCookingExpMult. One definition, two functions: its dynamic initializer 0x142a3edd0 and its atexit
// destructor 0x142ba9c30.
SettingT<GameSettingCollection> fCookingExpMult("fCookingExpMult", 0.5f);
}   // namespace f4m_142a3edd0

// @f4 0x142a3ee30
// `dynamic initializer for 'fCreditsScrollSpeed''   menugamesettings.cpp:485
namespace f4m_142a3ee40 {
// src: PC_PDB_2019 0x142a3ee40: fCreditsScrollSpeed. One definition, two functions: its dynamic initializer 0x142a3ee40 and its atexit
// destructor 0x142ba9c70.
SettingT<GameSettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed", 1.0f);
}   // namespace f4m_142a3ee40

// @f4 0x142a3eea0
// `dynamic initializer for 'fDialogFocalDepthRange''   menugamesettings.cpp:191
namespace f4m_142a3eeb0 {
// src: PC_PDB_2019 0x142a3eeb0: fDialogFocalDepthRange. One definition, two functions: its dynamic initializer 0x142a3eeb0 and its atexit
// destructor 0x142ba9cb0.
SettingT<GameSettingCollection> fDialogFocalDepthRange("fDialogFocalDepthRange", 300.0f);
}   // namespace f4m_142a3eeb0

// @f4 0x142a3ef10
// `dynamic initializer for 'fDialogFocalDepthStrength''   menugamesettings.cpp:192
namespace f4m_142a3ef20 {
// src: PC_PDB_2019 0x142a3ef20: fDialogFocalDepthStrength. One definition, two functions: its dynamic initializer 0x142a3ef20 and its atexit
// destructor 0x142ba9cf0.
SettingT<GameSettingCollection> fDialogFocalDepthStrength("fDialogFocalDepthStrength", 0.65f);
}   // namespace f4m_142a3ef20

// @f4 0x142a3ef80
// `dynamic initializer for 'fDialogSpeechDelaySeconds''   menugamesettings.cpp:190
namespace f4m_142a3ef90 {
// src: PC_PDB_2019 0x142a3ef90: fDialogSpeechDelaySeconds. One definition, two functions: its dynamic initializer 0x142a3ef90 and its atexit
// destructor 0x142ba9d30.
SettingT<GameSettingCollection> fDialogSpeechDelaySeconds("fDialogSpeechDelaySeconds", 2.0f);
}   // namespace f4m_142a3ef90

// @f4 0x142a3eff0
// `dynamic initializer for 'fDialogZoomInSeconds''   menugamesettings.cpp:188
namespace f4m_142a3f000 {
// src: PC_PDB_2019 0x142a3f000: fDialogZoomInSeconds. One definition, two functions: its dynamic initializer 0x142a3f000 and its atexit
// destructor 0x142ba9d70.
SettingT<GameSettingCollection> fDialogZoomInSeconds("fDialogZoomInSeconds", 1.5f);
}   // namespace f4m_142a3f000

// @f4 0x142a3f060
// `dynamic initializer for 'fDialogZoomOutSeconds''   menugamesettings.cpp:189
namespace f4m_142a3f070 {
// src: PC_PDB_2019 0x142a3f070: fDialogZoomOutSeconds. One definition, two functions: its dynamic initializer 0x142a3f070 and its atexit
// destructor 0x142ba9db0.
SettingT<GameSettingCollection> fDialogZoomOutSeconds("fDialogZoomOutSeconds", 0.5f);
}   // namespace f4m_142a3f070

// @f4 0x142a3f0d0
// `dynamic initializer for 'fDoorMarkerDisplayHeight''   menugamesettings.cpp:307
namespace f4m_142a3f0e0 {
// src: PC_PDB_2019 0x142a3f0e0: fDoorMarkerDisplayHeight. One definition, two functions: its dynamic initializer 0x142a3f0e0 and its atexit
// destructor 0x142ba9df0.
SettingT<GameSettingCollection> fDoorMarkerDisplayHeight("fDoorMarkerDisplayHeight:Interface", 64.0f);
}   // namespace f4m_142a3f0e0

// @f4 0x142a3f140
// `dynamic initializer for 'fDoorMarkerHeightDiffLimit''   menugamesettings.cpp:308
namespace f4m_142a3f150 {
// src: PC_PDB_2019 0x142a3f150: fDoorMarkerHeightDiffLimit. One definition, two functions: its dynamic initializer 0x142a3f150 and its atexit
// destructor 0x142ba9e30.
SettingT<GameSettingCollection> fDoorMarkerHeightDiffLimit("fDoorMarkerHeightDiffLimit:Interface", 1024.0f);
}   // namespace f4m_142a3f150

// @f4 0x142a3f1b0
// `dynamic initializer for 'fFloatQuestMarkerFloatHeight''   menugamesettings.cpp:208
namespace f4m_142a3f1c0 {
// src: PC_PDB_2019 0x142a3f1c0: fFloatQuestMarkerFloatHeight. One definition, two functions: its dynamic initializer 0x142a3f1c0 and its atexit
// destructor 0x142ba9e70.
SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight("fFloatQuestMarkerFloatHeight", 20.0f);
}   // namespace f4m_142a3f1c0

// @f4 0x142a3f220
// `dynamic initializer for 'fFloatQuestMarkerMaxDistance''   menugamesettings.cpp:207
namespace f4m_142a3f230 {
// src: PC_PDB_2019 0x142a3f230: fFloatQuestMarkerMaxDistance. One definition, two functions: its dynamic initializer 0x142a3f230 and its atexit
// destructor 0x142ba9eb0.
SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance("fFloatQuestMarkerMaxDistance", 2000.0f);
}   // namespace f4m_142a3f230

// @f4 0x142a3f290
// `dynamic initializer for 'fFloatQuestMarkerMinDistance''   menugamesettings.cpp:206
namespace f4m_142a3f2a0 {
// src: PC_PDB_2019 0x142a3f2a0: fFloatQuestMarkerMinDistance. One definition, two functions: its dynamic initializer 0x142a3f2a0 and its atexit
// destructor 0x142ba9ef0.
SettingT<GameSettingCollection> fFloatQuestMarkerMinDistance("fFloatQuestMarkerMinDistance", 1000.0f);
}   // namespace f4m_142a3f2a0

// @f4 0x142a3f300
// `dynamic initializer for 'fHUDCompassLocationMaxDist''   menugamesettings.cpp:293
namespace f4m_142a3f310 {
// src: PC_PDB_2019 0x142a3f310: fHUDCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a3f310 and its atexit
// destructor 0x142ba9f30.
SettingT<GameSettingCollection> fHUDCompassLocationMaxDist("fHUDCompassLocationMaxDist", 8000.0f);
}   // namespace f4m_142a3f310

// @f4 0x142a3f370
// `dynamic initializer for 'fLoadingWheelScale''   menugamesettings.cpp:130
namespace f4m_142a3f380 {
// src: PC_PDB_2019 0x142a3f380: fLoadingWheelScale. One definition, two functions: its dynamic initializer 0x142a3f380 and its atexit
// destructor 0x142ba9f70.
SettingT<GameSettingCollection> fLoadingWheelScale("fLoadingWheelScale", 2.0f);
}   // namespace f4m_142a3f380

// @f4 0x142a3f3e0
// `dynamic initializer for 'fMapMarkerMaxPercentSize''   menugamesettings.cpp:306
namespace f4m_142a3f3f0 {
// src: PC_PDB_2019 0x142a3f3f0: fMapMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3f3f0 and its atexit
// destructor 0x142ba9fb0.
SettingT<GameSettingCollection> fMapMarkerMaxPercentSize("fMapMarkerMaxPercentSize", 130.0f);
}   // namespace f4m_142a3f3f0

// @f4 0x142a3f450
// `dynamic initializer for 'fMapMarkerMinFadeAlpha''   menugamesettings.cpp:299
namespace f4m_142a3f460 {
// src: PC_PDB_2019 0x142a3f460: fMapMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3f460 and its atexit
// destructor 0x142ba9ff0.
SettingT<GameSettingCollection> fMapMarkerMinFadeAlpha("fMapMarkerMinFadeAlpha", 40.0f);
}   // namespace f4m_142a3f460

// @f4 0x142a3f4c0
// `dynamic initializer for 'fMapMarkerMinPercentSize''   menugamesettings.cpp:305
namespace f4m_142a3f4d0 {
// src: PC_PDB_2019 0x142a3f4d0: fMapMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3f4d0 and its atexit
// destructor 0x142baa030.
SettingT<GameSettingCollection> fMapMarkerMinPercentSize("fMapMarkerMinPercentSize", 90.0f);
}   // namespace f4m_142a3f4d0

// @f4 0x142a3f530
// `dynamic initializer for 'fMaxSellMult''   menugamesettings.cpp:126
namespace f4m_142a3f540 {
// src: PC_PDB_2019 0x142a3f540: fMaxSellMult. One definition, two functions: its dynamic initializer 0x142a3f540 and its atexit
// destructor 0x142baa070.
SettingT<GameSettingCollection> fMaxSellMult("fMaxSellMult", 1.0f);
}   // namespace f4m_142a3f540

// @f4 0x142a3f5a0
// `dynamic initializer for 'fMinBuyMult''   menugamesettings.cpp:125
namespace f4m_142a3f5b0 {
// src: PC_PDB_2019 0x142a3f5b0: fMinBuyMult. One definition, two functions: its dynamic initializer 0x142a3f5b0 and its atexit
// destructor 0x142baa0b0.
SettingT<GameSettingCollection> fMinBuyMult("fMinBuyMult", 1.0f);
}   // namespace f4m_142a3f5b0

// @f4 0x142a3f610
// `dynamic initializer for 'fPerceptionCompassBase''   menugamesettings.cpp:297
namespace f4m_142a3f620 {
// src: PC_PDB_2019 0x142a3f620: fPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a3f620 and its atexit
// destructor 0x142baa0f0.
SettingT<GameSettingCollection> fPerceptionCompassBase("fPerceptionCompassBase", 768.0f);
}   // namespace f4m_142a3f620

// @f4 0x142a3f680
// `dynamic initializer for 'fPerceptionCompassMult''   menugamesettings.cpp:298
namespace f4m_142a3f690 {
// src: PC_PDB_2019 0x142a3f690: fPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a3f690 and its atexit
// destructor 0x142baa130.
SettingT<GameSettingCollection> fPerceptionCompassMult("fPerceptionCompassMult", 128.0f);
}   // namespace f4m_142a3f690

// @f4 0x142a3f6f0
// `dynamic initializer for 'fPipboyRotationInputScalar''   menugamesettings.cpp:329
namespace f4m_142a3f700 {
// src: PC_PDB_2019 0x142a3f700: fPipboyRotationInputScalar. One definition, two functions: its dynamic initializer 0x142a3f700 and its atexit
// destructor 0x142baa170.
SettingT<GameSettingCollection> fPipboyRotationInputScalar("fPipboyRoationInputScalar", 2.5f);
}   // namespace f4m_142a3f700

// @f4 0x142a3f760
// `dynamic initializer for 'fPotentialVassalDistance''   menugamesettings.cpp:311
namespace f4m_142a3f770 {
// src: PC_PDB_2019 0x142a3f770: fPotentialVassalDistance. One definition, two functions: its dynamic initializer 0x142a3f770 and its atexit
// destructor 0x142baa1b0.
SettingT<GameSettingCollection> fPotentialVassalDistance("fPotentialVassalDistance", 50000.0f);
}   // namespace f4m_142a3f770

// @f4 0x142a3f7d0
// `dynamic initializer for 'fQuestCinematicCharacterFadeIn''   menugamesettings.cpp:270
namespace f4m_142a3f7e0 {
// src: PC_PDB_2019 0x142a3f7e0: fQuestCinematicCharacterFadeIn. One definition, two functions: its dynamic initializer 0x142a3f7e0 and its atexit
// destructor 0x142baa1f0.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeIn("fQuestCinematicCharacterFadeIn", 2.0f);
}   // namespace f4m_142a3f7e0

// @f4 0x142a3f840
// `dynamic initializer for 'fQuestCinematicCharacterFadeInDelay''   menugamesettings.cpp:273
namespace f4m_142a3f850 {
// src: PC_PDB_2019 0x142a3f850: fQuestCinematicCharacterFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3f850 and its atexit
// destructor 0x142baa230.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeInDelay("fQuestCinematicCharacterFadeInDelay", 0.1f);
}   // namespace f4m_142a3f850

// @f4 0x142a3f8b0
// `dynamic initializer for 'fQuestCinematicCharacterFadeOut''   menugamesettings.cpp:271
namespace f4m_142a3f8c0 {
// src: PC_PDB_2019 0x142a3f8c0: fQuestCinematicCharacterFadeOut. One definition, two functions: its dynamic initializer 0x142a3f8c0 and its atexit
// destructor 0x142baa270.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeOut("fQuestCinematicCharacterFadeOut", 2.0f);
}   // namespace f4m_142a3f8c0

// @f4 0x142a3f920
// `dynamic initializer for 'fQuestCinematicCharacterRemain''   menugamesettings.cpp:272
namespace f4m_142a3f930 {
// src: PC_PDB_2019 0x142a3f930: fQuestCinematicCharacterRemain. One definition, two functions: its dynamic initializer 0x142a3f930 and its atexit
// destructor 0x142baa2b0.
SettingT<GameSettingCollection> fQuestCinematicCharacterRemain("fQuestCinematicCharacterRemain", 4.0f);
}   // namespace f4m_142a3f930

// @f4 0x142a3f990
// `dynamic initializer for 'fQuestCinematicObjectiveFadeIn''   menugamesettings.cpp:275
namespace f4m_142a3f9a0 {
// src: PC_PDB_2019 0x142a3f9a0: fQuestCinematicObjectiveFadeIn. One definition, two functions: its dynamic initializer 0x142a3f9a0 and its atexit
// destructor 0x142baa2f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeIn("fQuestCinematicObjectiveFadeIn", 0.5f);
}   // namespace f4m_142a3f9a0

// @f4 0x142a3fa00
// `dynamic initializer for 'fQuestCinematicObjectiveFadeInDelay''   menugamesettings.cpp:277
namespace f4m_142a3fa10 {
// src: PC_PDB_2019 0x142a3fa10: fQuestCinematicObjectiveFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3fa10 and its atexit
// destructor 0x142baa330.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeInDelay("fQuestCinematicObjectiveFadeInDelay", 1.0f);
}   // namespace f4m_142a3fa10

// @f4 0x142a3fa70
// `dynamic initializer for 'fQuestCinematicObjectiveFadeOut''   menugamesettings.cpp:276
namespace f4m_142a3fa80 {
// src: PC_PDB_2019 0x142a3fa80: fQuestCinematicObjectiveFadeOut. One definition, two functions: its dynamic initializer 0x142a3fa80 and its atexit
// destructor 0x142baa370.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeOut("fQuestCinematicObjectiveFadeOut", 0.5f);
}   // namespace f4m_142a3fa80

// @f4 0x142a3fae0
// `dynamic initializer for 'fQuestCinematicObjectivePauseTime''   menugamesettings.cpp:279
namespace f4m_142a3faf0 {
// src: PC_PDB_2019 0x142a3faf0: fQuestCinematicObjectivePauseTime. One definition, two functions: its dynamic initializer 0x142a3faf0 and its atexit
// destructor 0x142baa3b0.
SettingT<GameSettingCollection> fQuestCinematicObjectivePauseTime("fQuestCinematicObjectivePauseTime", 3.0f);
}   // namespace f4m_142a3faf0

// @f4 0x142a3fb50
// `dynamic initializer for 'fQuestCinematicObjectiveScrollTime''   menugamesettings.cpp:278
namespace f4m_142a3fb60 {
// src: PC_PDB_2019 0x142a3fb60: fQuestCinematicObjectiveScrollTime. One definition, two functions: its dynamic initializer 0x142a3fb60 and its atexit
// destructor 0x142baa3f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveScrollTime("fQuestCinematicObjectiveScrollTime", 0.5f);
}   // namespace f4m_142a3fb60

// @f4 0x142a3fbc0
// `dynamic initializer for 'fQuestMarkerFullSizeDistance''   menugamesettings.cpp:303
namespace f4m_142a3fbd0 {
// src: PC_PDB_2019 0x142a3fbd0: fQuestMarkerFullSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fbd0 and its atexit
// destructor 0x142baa430.
SettingT<GameSettingCollection> fQuestMarkerFullSizeDistance("fQuestMarkerFullSizeDistance", 100.0f);
}   // namespace f4m_142a3fbd0

// @f4 0x142a3fc30
// `dynamic initializer for 'fQuestMarkerMaxPercentSize''   menugamesettings.cpp:302
namespace f4m_142a3fc40 {
// src: PC_PDB_2019 0x142a3fc40: fQuestMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3fc40 and its atexit
// destructor 0x142baa470.
SettingT<GameSettingCollection> fQuestMarkerMaxPercentSize("fMapQuestMarkerMaxPercentSize", 100.0f);
}   // namespace f4m_142a3fc40

// @f4 0x142a3fca0
// `dynamic initializer for 'fQuestMarkerMinFadeAlpha''   menugamesettings.cpp:300
namespace f4m_142a3fcb0 {
// src: PC_PDB_2019 0x142a3fcb0: fQuestMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3fcb0 and its atexit
// destructor 0x142baa4b0.
SettingT<GameSettingCollection> fQuestMarkerMinFadeAlpha("fQuestMarkerMinFadeAlpha", 90.0f);
}   // namespace f4m_142a3fcb0

// @f4 0x142a3fd10
// `dynamic initializer for 'fQuestMarkerMinPercentSize''   menugamesettings.cpp:301
namespace f4m_142a3fd20 {
// src: PC_PDB_2019 0x142a3fd20: fQuestMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3fd20 and its atexit
// destructor 0x142baa4f0.
SettingT<GameSettingCollection> fQuestMarkerMinPercentSize("fQuestMarkerMinPercentSize", 67.0f);
}   // namespace f4m_142a3fd20

// @f4 0x142a3fd80
// `dynamic initializer for 'fQuestMarkerMinSizeDistance''   menugamesettings.cpp:304
namespace f4m_142a3fd90 {
// src: PC_PDB_2019 0x142a3fd90: fQuestMarkerMinSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fd90 and its atexit
// destructor 0x142baa530.
SettingT<GameSettingCollection> fQuestMarkerMinSizeDistance("fQuestMarkerMinSizeDistance", 150.0f);
}   // namespace f4m_142a3fd90

// @f4 0x142a3fdf0
// `dynamic initializer for 'fQuestMarkerZDiffThreshold''   menugamesettings.cpp:309
namespace f4m_142a3fe00 {
// src: PC_PDB_2019 0x142a3fe00: fQuestMarkerZDiffThreshold. One definition, two functions: its dynamic initializer 0x142a3fe00 and its atexit
// destructor 0x142baa570.
SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold("fQuestMarkerZDiffThreshold:Interface", 250.0f);
}   // namespace f4m_142a3fe00

// @f4 0x142a3fe60
// `dynamic initializer for 'fRobotExpBase''   menugamesettings.cpp:887
namespace f4m_142a3fe70 {
// src: PC_PDB_2019 0x142a3fe70: fRobotExpBase. One definition, two functions: its dynamic initializer 0x142a3fe70 and its atexit
// destructor 0x142baa5b0.
SettingT<GameSettingCollection> fRobotExpBase("fRobotExpBase", 0.0f);
}   // namespace f4m_142a3fe70

// @f4 0x142a3fed0
// `dynamic initializer for 'fRobotExpMax''   menugamesettings.cpp:888
namespace f4m_142a3fee0 {
// src: PC_PDB_2019 0x142a3fee0: fRobotExpMax. One definition, two functions: its dynamic initializer 0x142a3fee0 and its atexit
// destructor 0x142baa5f0.
SettingT<GameSettingCollection> fRobotExpMax("fRobotExpMax", 200.0f);
}   // namespace f4m_142a3fee0

// @f4 0x142a3ff40
// `dynamic initializer for 'fRobotExpMult''   menugamesettings.cpp:886
namespace f4m_142a3ff50 {
// src: PC_PDB_2019 0x142a3ff50: fRobotExpMult. One definition, two functions: its dynamic initializer 0x142a3ff50 and its atexit
// destructor 0x142baa630.
SettingT<GameSettingCollection> fRobotExpMult("fRobotExpMult", 0.5f);
}   // namespace f4m_142a3ff50

// @f4 0x142a3ffb0
// `dynamic initializer for 'fScopeEnteringFadeInSec''   menugamesettings.cpp:1078
namespace f4m_142a3ffc0 {
// src: PC_PDB_2019 0x142a3ffc0: fScopeEnteringFadeInSec. One definition, two functions: its dynamic initializer 0x142a3ffc0 and its atexit
// destructor 0x142baa670.
SettingT<GameSettingCollection> fScopeEnteringFadeInSec("fScopeEnteringFadeInSec", 0.25f);
}   // namespace f4m_142a3ffc0

// @f4 0x142a40020
// `dynamic initializer for 'fScopeEnteringFadeOutSec''   menugamesettings.cpp:1079
namespace f4m_142a40030 {
// src: PC_PDB_2019 0x142a40030: fScopeEnteringFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40030 and its atexit
// destructor 0x142baa6b0.
SettingT<GameSettingCollection> fScopeEnteringFadeOutSec("fScopeEnteringFadeOutSec", 0.75f);
}   // namespace f4m_142a40030

// @f4 0x142a40090
// `dynamic initializer for 'fScopeExitingFadeInSec''   menugamesettings.cpp:1080
namespace f4m_142a400a0 {
// src: PC_PDB_2019 0x142a400a0: fScopeExitingFadeInSec. One definition, two functions: its dynamic initializer 0x142a400a0 and its atexit
// destructor 0x142baa6f0.
SettingT<GameSettingCollection> fScopeExitingFadeInSec("fScopeExitingFadeInSec", 0.25f);
}   // namespace f4m_142a400a0

// @f4 0x142a40100
// `dynamic initializer for 'fScopeExitingFadeOutSec''   menugamesettings.cpp:1081
namespace f4m_142a40110 {
// src: PC_PDB_2019 0x142a40110: fScopeExitingFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40110 and its atexit
// destructor 0x142baa730.
SettingT<GameSettingCollection> fScopeExitingFadeOutSec("fScopeExitingFadeOutSec", 0.25f);
}   // namespace f4m_142a40110

// @f4 0x142a40170
// `dynamic initializer for 'fSneakNoticeMin''   menugamesettings.cpp:283
namespace f4m_142a40180 {
// src: PC_PDB_2019 0x142a40180: fSneakNoticeMin. One definition, two functions: its dynamic initializer 0x142a40180 and its atexit
// destructor 0x142baa770.
SettingT<GameSettingCollection> fSneakNoticeMin("fSneakNoticeMin", -20.0f);
}   // namespace f4m_142a40180

// @f4 0x142a401e0
// `dynamic initializer for 'fSubtitleSpeechDelay''   menugamesettings.cpp:204
namespace f4m_142a401f0 {
// src: PC_PDB_2019 0x142a401f0: fSubtitleSpeechDelay. One definition, two functions: its dynamic initializer 0x142a401f0 and its atexit
// destructor 0x142baa7b0.
SettingT<GameSettingCollection> fSubtitleSpeechDelay("fSubtitleSpeechDelay", 1.5f);
}   // namespace f4m_142a401f0

// @f4 0x142a40250
// `dynamic initializer for 'fSurvivalCompassLocationMaxDist''   menugamesettings.cpp:314
namespace f4m_142a40260 {
// src: PC_PDB_2019 0x142a40260: fSurvivalCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a40260 and its atexit
// destructor 0x142baa7f0.
SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist("fSurvivalCompassLocationMaxDist", 5000.0f);
}   // namespace f4m_142a40260

// @f4 0x142a402c0
// `dynamic initializer for 'fSurvivalPerceptionCompassBase''   menugamesettings.cpp:315
namespace f4m_142a402d0 {
// src: PC_PDB_2019 0x142a402d0: fSurvivalPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a402d0 and its atexit
// destructor 0x142baa830.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase("fSurvivalPerceptionCompassBase", 0.0f);
}   // namespace f4m_142a402d0

// @f4 0x142a40330
// `dynamic initializer for 'fSurvivalPerceptionCompassMult''   menugamesettings.cpp:316
namespace f4m_142a40340 {
// src: PC_PDB_2019 0x142a40340: fSurvivalPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a40340 and its atexit
// destructor 0x142baa870.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult("fSurvivalPerceptionCompassMult", 0.0f);
}   // namespace f4m_142a40340

// @f4 0x142a403a0
// `dynamic initializer for 'fTerminalHoldButtonClose''   menugamesettings.cpp:646
namespace f4m_142a403b0 {
// src: PC_PDB_2019 0x142a403b0: fTerminalHoldButtonClose. One definition, two functions: its dynamic initializer 0x142a403b0 and its atexit
// destructor 0x142baa8b0.
SettingT<GameSettingCollection> fTerminalHoldButtonClose("fTerminalHoldButtonClose", 0.5f);
}   // namespace f4m_142a403b0

// @f4 0x142a40410
// `dynamic initializer for 'fVATSCamZoomInTime''   menugamesettings.cpp:548
namespace f4m_142a40420 {
// src: PC_PDB_2019 0x142a40420: fVATSCamZoomInTime. One definition, two functions: its dynamic initializer 0x142a40420 and its atexit
// destructor 0x142baa8f0.
SettingT<GameSettingCollection> fVATSCamZoomInTime("fVATSCamZoomInTime", 0.75f);
}   // namespace f4m_142a40420

// @f4 0x142a40480
// `dynamic initializer for 'fVATSCriticalChargeLimit''   menugamesettings.cpp:559
namespace f4m_142a40490 {
// src: PC_PDB_2019 0x142a40490: fVATSCriticalChargeLimit. One definition, two functions: its dynamic initializer 0x142a40490 and its atexit
// destructor 0x142baa930.
SettingT<GameSettingCollection> fVATSCriticalChargeLimit("fVATSCriticalChargeLimit", 100.0f);
}   // namespace f4m_142a40490

// @f4 0x142a404f0
// `dynamic initializer for 'fVATSLimbSelectCamPanTime''   menugamesettings.cpp:549
namespace f4m_142a40500 {
// src: PC_PDB_2019 0x142a40500: fVATSLimbSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a40500 and its atexit
// destructor 0x142baa970.
SettingT<GameSettingCollection> fVATSLimbSelectCamPanTime("fVATSLimbSelectCamPanTime", 0.3f);
}   // namespace f4m_142a40500

// @f4 0x142a40560
// `dynamic initializer for 'fVATSMaxEngageDistance''   menugamesettings.cpp:550
namespace f4m_142a40570 {
// src: PC_PDB_2019 0x142a40570: fVATSMaxEngageDistance. One definition, two functions: its dynamic initializer 0x142a40570 and its atexit
// destructor 0x142baa9b0.
SettingT<GameSettingCollection> fVATSMaxEngageDistance("fVATSMaxEngageDistance", 5000.0f);
}   // namespace f4m_142a40570

// @f4 0x142a405d0
// `dynamic initializer for 'fVATSTargetSelectCamPanTime''   menugamesettings.cpp:547
namespace f4m_142a405e0 {
// src: PC_PDB_2019 0x142a405e0: fVATSTargetSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a405e0 and its atexit
// destructor 0x142baa9f0.
SettingT<GameSettingCollection> fVATSTargetSelectCamPanTime("fVATSTargetSelectCamPanTime", 0.75f);
}   // namespace f4m_142a405e0

// @f4 0x142a40640
// `dynamic initializer for 'fVATSTimeMultEnter''   menugamesettings.cpp:557
namespace f4m_142a40650 {
// src: PC_PDB_2019 0x142a40650: fVATSTimeMultEnter. One definition, two functions: its dynamic initializer 0x142a40650 and its atexit
// destructor 0x142baaa30.
SettingT<GameSettingCollection> fVATSTimeMultEnter("fVATSTimeMultEnter", 1.0f);
}   // namespace f4m_142a40650

// @f4 0x142a406b0
// `dynamic initializer for 'fVATSTimeMultExit''   menugamesettings.cpp:558
namespace f4m_142a406c0 {
// src: PC_PDB_2019 0x142a406c0: fVATSTimeMultExit. One definition, two functions: its dynamic initializer 0x142a406c0 and its atexit
// destructor 0x142baaa70.
SettingT<GameSettingCollection> fVATSTimeMultExit("fVATSTimeMultExit", 1.0f);
}   // namespace f4m_142a406c0

// @f4 0x142a40720
// `dynamic initializer for 'fVATSTimeMultTargetSelect''   menugamesettings.cpp:556
namespace f4m_142a40730 {
// src: PC_PDB_2019 0x142a40730: fVATSTimeMultTargetSelect. One definition, two functions: its dynamic initializer 0x142a40730 and its atexit
// destructor 0x142baaab0.
SettingT<GameSettingCollection> fVATSTimeMultTargetSelect("fVATSTimeMultTargetSelect", 0.08f);
}   // namespace f4m_142a40730

// @f4 0x142a40790
// `dynamic initializer for 'fWorkbenchExperienceBase''   menugamesettings.cpp:1125
namespace f4m_142a407a0 {
// src: PC_PDB_2019 0x142a407a0: fWorkbenchExperienceBase. One definition, two functions: its dynamic initializer 0x142a407a0 and its atexit
// destructor 0x142baaaf0.
SettingT<GameSettingCollection> fWorkbenchExperienceBase("fWorkbenchExperienceBase", 0.0f);
}   // namespace f4m_142a407a0

// @f4 0x142a40800
// `dynamic initializer for 'fWorkbenchExperienceMax''   menugamesettings.cpp:1126
namespace f4m_142a40810 {
// src: PC_PDB_2019 0x142a40810: fWorkbenchExperienceMax. One definition, two functions: its dynamic initializer 0x142a40810 and its atexit
// destructor 0x142baab30.
SettingT<GameSettingCollection> fWorkbenchExperienceMax("fWorkbenchExperienceMax", 200.0f);
}   // namespace f4m_142a40810

// @f4 0x142a40870
// `dynamic initializer for 'fWorkbenchExperienceMult''   menugamesettings.cpp:1124
namespace f4m_142a40880 {
// src: PC_PDB_2019 0x142a40880: fWorkbenchExperienceMult. One definition, two functions: its dynamic initializer 0x142a40880 and its atexit
// destructor 0x142baab70.
SettingT<GameSettingCollection> fWorkbenchExperienceMult("fWorkbenchExperienceMult", 0.5f);
}   // namespace f4m_142a40880

// @f4 0x142a408e0
// `dynamic initializer for 'iAllowAlchemyDuringCombat''   menugamesettings.cpp:726
namespace f4m_142a408f0 {
// src: PC_PDB_2019 0x142a408f0: iAllowAlchemyDuringCombat. One definition, two functions: its dynamic initializer 0x142a408f0 and its atexit
// destructor 0x142baabb0.
SettingT<GameSettingCollection> iAllowAlchemyDuringCombat("iAllowAlchemyDuringCombat", 0);
}   // namespace f4m_142a408f0

// @f4 0x142a40940
// `dynamic initializer for 'iAllowRechargeDuringCombat''   menugamesettings.cpp:724
namespace f4m_142a40950 {
// src: PC_PDB_2019 0x142a40950: iAllowRechargeDuringCombat. One definition, two functions: its dynamic initializer 0x142a40950 and its atexit
// destructor 0x142baabf0.
SettingT<GameSettingCollection> iAllowRechargeDuringCombat("iAllowRechargeDuringCombat", 1);
}   // namespace f4m_142a40950

// @f4 0x142a409a0
// `dynamic initializer for 'iAllowRepairDuringCombat''   menugamesettings.cpp:725
namespace f4m_142a409b0 {
// src: PC_PDB_2019 0x142a409b0: iAllowRepairDuringCombat. One definition, two functions: its dynamic initializer 0x142a409b0 and its atexit
// destructor 0x142baac30.
SettingT<GameSettingCollection> iAllowRepairDuringCombat("iAllowRepairDuringCombat", 0);
}   // namespace f4m_142a409b0

// @f4 0x142a40a00
// `dynamic initializer for 'iFeaturedItemMessageWaitTime''   menugamesettings.cpp:233
namespace f4m_142a40a10 {
// src: PC_PDB_2019 0x142a40a10: iFeaturedItemMessageWaitTime. One definition, two functions: its dynamic initializer 0x142a40a10 and its atexit
// destructor 0x142baac70.
SettingT<GameSettingCollection> iFeaturedItemMessageWaitTime("iFeaturedItemMessageWaitTime", 1500);
}   // namespace f4m_142a40a10

// @f4 0x142a40a60
// `dynamic initializer for 'iFeaturedItemVaultboyDisplayTime''   menugamesettings.cpp:232
namespace f4m_142a40a70 {
// src: PC_PDB_2019 0x142a40a70: iFeaturedItemVaultboyDisplayTime. One definition, two functions: its dynamic initializer 0x142a40a70 and its atexit
// destructor 0x142baacb0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyDisplayTime("iFeaturedItemVaultboyDisplayTime", 4000);
}   // namespace f4m_142a40a70

// @f4 0x142a40ac0
// `dynamic initializer for 'iFeaturedItemVaultboyWaitTime''   menugamesettings.cpp:231
namespace f4m_142a40ad0 {
// src: PC_PDB_2019 0x142a40ad0: iFeaturedItemVaultboyWaitTime. One definition, two functions: its dynamic initializer 0x142a40ad0 and its atexit
// destructor 0x142baacf0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime("iFeaturedItemVaultboyWaitTime", 500);
}   // namespace f4m_142a40ad0

// @f4 0x142a40b20
// `dynamic initializer for 'iHUDEnemyHealthSkullIconLevelDifference''   menugamesettings.cpp:261
namespace f4m_142a40b30 {
// src: PC_PDB_2019 0x142a40b30: iHUDEnemyHealthSkullIconLevelDifference. One definition, two functions: its dynamic initializer 0x142a40b30 and its atexit
// destructor 0x142baad30.
SettingT<GameSettingCollection> iHUDEnemyHealthSkullIconLevelDifference("iHUDEnemyHealthSkullIconLevelDifference", 10);
}   // namespace f4m_142a40b30

// @f4 0x142a40b80
// `dynamic initializer for 'iHairColor00''   menugamesettings.cpp:467
namespace f4m_142a40b90 {
// src: PC_PDB_2019 0x142a40b90: iHairColor00. One definition, two functions: its dynamic initializer 0x142a40b90 and its atexit
// destructor 0x142baad70.
SettingT<GameSettingCollection> iHairColor00("iHairColor00", 8289918);
}   // namespace f4m_142a40b90

// @f4 0x142a40be0
// `dynamic initializer for 'iHairColor01''   menugamesettings.cpp:468
namespace f4m_142a40bf0 {
// src: PC_PDB_2019 0x142a40bf0: iHairColor01. One definition, two functions: its dynamic initializer 0x142a40bf0 and its atexit
// destructor 0x142baadb0.
SettingT<GameSettingCollection> iHairColor01("iHairColor01", 3618617);
}   // namespace f4m_142a40bf0

// @f4 0x142a40c40
// `dynamic initializer for 'iHairColor02''   menugamesettings.cpp:469
namespace f4m_142a40c50 {
// src: PC_PDB_2019 0x142a40c50: iHairColor02. One definition, two functions: its dynamic initializer 0x142a40c50 and its atexit
// destructor 0x142baadf0.
SettingT<GameSettingCollection> iHairColor02("iHairColor02", 2039585);
}   // namespace f4m_142a40c50

// @f4 0x142a40ca0
// `dynamic initializer for 'iHairColor03''   menugamesettings.cpp:470
namespace f4m_142a40cb0 {
// src: PC_PDB_2019 0x142a40cb0: iHairColor03. One definition, two functions: its dynamic initializer 0x142a40cb0 and its atexit
// destructor 0x142baae30.
SettingT<GameSettingCollection> iHairColor03("iHairColor03", 4289146);
}   // namespace f4m_142a40cb0

// @f4 0x142a40d00
// `dynamic initializer for 'iHairColor04''   menugamesettings.cpp:471
namespace f4m_142a40d10 {
// src: PC_PDB_2019 0x142a40d10: iHairColor04. One definition, two functions: its dynamic initializer 0x142a40d10 and its atexit
// destructor 0x142baae70.
SettingT<GameSettingCollection> iHairColor04("iHairColor04", 4680837);
}   // namespace f4m_142a40d10

// @f4 0x142a40d60
// `dynamic initializer for 'iHairColor05''   menugamesettings.cpp:472
namespace f4m_142a40d70 {
// src: PC_PDB_2019 0x142a40d70: iHairColor05. One definition, two functions: its dynamic initializer 0x142a40d70 and its atexit
// destructor 0x142baaeb0.
SettingT<GameSettingCollection> iHairColor05("iHairColor05", 3557724);
}   // namespace f4m_142a40d70

// @f4 0x142a40dc0
// `dynamic initializer for 'iHairColor06''   menugamesettings.cpp:473
namespace f4m_142a40dd0 {
// src: PC_PDB_2019 0x142a40dd0: iHairColor06. One definition, two functions: its dynamic initializer 0x142a40dd0 and its atexit
// destructor 0x142baaef0.
SettingT<GameSettingCollection> iHairColor06("iHairColor06", 3360589);
}   // namespace f4m_142a40dd0

// @f4 0x142a40e20
// `dynamic initializer for 'iHairColor07''   menugamesettings.cpp:474
namespace f4m_142a40e30 {
// src: PC_PDB_2019 0x142a40e30: iHairColor07. One definition, two functions: its dynamic initializer 0x142a40e30 and its atexit
// destructor 0x142baaf30.
SettingT<GameSettingCollection> iHairColor07("iHairColor07", 2830157);
}   // namespace f4m_142a40e30

// @f4 0x142a40e80
// `dynamic initializer for 'iHairColor08''   menugamesettings.cpp:475
namespace f4m_142a40e90 {
// src: PC_PDB_2019 0x142a40e90: iHairColor08. One definition, two functions: its dynamic initializer 0x142a40e90 and its atexit
// destructor 0x142baaf70.
SettingT<GameSettingCollection> iHairColor08("iHairColor08", 2965094);
}   // namespace f4m_142a40e90

// @f4 0x142a40ee0
// `dynamic initializer for 'iHairColor09''   menugamesettings.cpp:476
namespace f4m_142a40ef0 {
// src: PC_PDB_2019 0x142a40ef0: iHairColor09. One definition, two functions: its dynamic initializer 0x142a40ef0 and its atexit
// destructor 0x142baafb0.
SettingT<GameSettingCollection> iHairColor09("iHairColor09", 4287105);
}   // namespace f4m_142a40ef0

// @f4 0x142a40f40
// `dynamic initializer for 'iHairColor10''   menugamesettings.cpp:477
namespace f4m_142a40f50 {
// src: PC_PDB_2019 0x142a40f50: iHairColor10. One definition, two functions: its dynamic initializer 0x142a40f50 and its atexit
// destructor 0x142baaff0.
SettingT<GameSettingCollection> iHairColor10("iHairColor10", 1000298);
}   // namespace f4m_142a40f50

// @f4 0x142a40fa0
// `dynamic initializer for 'iHairColor11''   menugamesettings.cpp:478
namespace f4m_142a40fb0 {
// src: PC_PDB_2019 0x142a40fb0: iHairColor11. One definition, two functions: its dynamic initializer 0x142a40fb0 and its atexit
// destructor 0x142bab030.
SettingT<GameSettingCollection> iHairColor11("iHairColor11", 1974080);
}   // namespace f4m_142a40fb0

// @f4 0x142a41000
// `dynamic initializer for 'iHairColor12''   menugamesettings.cpp:479
namespace f4m_142a41010 {
// src: PC_PDB_2019 0x142a41010: iHairColor12. One definition, two functions: its dynamic initializer 0x142a41010 and its atexit
// destructor 0x142bab070.
SettingT<GameSettingCollection> iHairColor12("iHairColor12", 2958114);
}   // namespace f4m_142a41010

// @f4 0x142a41060
// `dynamic initializer for 'iHairColor13''   menugamesettings.cpp:480
namespace f4m_142a41070 {
// src: PC_PDB_2019 0x142a41070: iHairColor13. One definition, two functions: its dynamic initializer 0x142a41070 and its atexit
// destructor 0x142bab0b0.
SettingT<GameSettingCollection> iHairColor13("iHairColor13", 2239537);
}   // namespace f4m_142a41070

// @f4 0x142a410c0
// `dynamic initializer for 'iHairColor14''   menugamesettings.cpp:481
namespace f4m_142a410d0 {
// src: PC_PDB_2019 0x142a410d0: iHairColor14. One definition, two functions: its dynamic initializer 0x142a410d0 and its atexit
// destructor 0x142bab0f0.
SettingT<GameSettingCollection> iHairColor14("iHairColor14", 7237230);
}   // namespace f4m_142a410d0

// @f4 0x142a41120
// `dynamic initializer for 'iHairColor15''   menugamesettings.cpp:482
namespace f4m_142a41130 {
// src: PC_PDB_2019 0x142a41130: iHairColor15. One definition, two functions: its dynamic initializer 0x142a41130 and its atexit
// destructor 0x142bab130.
SettingT<GameSettingCollection> iHairColor15("iHairColor15", 5400188);
}   // namespace f4m_142a41130

// @f4 0x142a41180
// `dynamic initializer for 'iInventoryAskQuantityAt''   menugamesettings.cpp:347
namespace f4m_142a41190 {
// src: PC_PDB_2019 0x142a41190: iInventoryAskQuantityAt. One definition, two functions: its dynamic initializer 0x142a41190 and its atexit
// destructor 0x142bab170.
SettingT<GameSettingCollection> iInventoryAskQuantityAt("iInventoryAskQuantityAt", 5);
}   // namespace f4m_142a41190

// @f4 0x142a411e0
// `dynamic initializer for 'iLevelUpReminder''   menugamesettings.cpp:228
namespace f4m_142a411f0 {
// src: PC_PDB_2019 0x142a411f0: iLevelUpReminder. One definition, two functions: its dynamic initializer 0x142a411f0 and its atexit
// destructor 0x142bab1b0.
SettingT<GameSettingCollection> iLevelUpReminder("iLevelUpReminder", 300000);
}   // namespace f4m_142a411f0

// @f4 0x142a41240
// `dynamic initializer for 'iMapMarkerFadeStartDistance''   menugamesettings.cpp:296
namespace f4m_142a41250 {
// src: PC_PDB_2019 0x142a41250: iMapMarkerFadeStartDistance. One definition, two functions: its dynamic initializer 0x142a41250 and its atexit
// destructor 0x142bab1f0.
SettingT<GameSettingCollection> iMapMarkerFadeStartDistance("iMapMarkerFadeStartDistance", 7500);
}   // namespace f4m_142a41250

// @f4 0x142a412a0
// `dynamic initializer for 'iMapMarkerFullAlphaDistance''   menugamesettings.cpp:295
namespace f4m_142a412b0 {
// src: PC_PDB_2019 0x142a412b0: iMapMarkerFullAlphaDistance. One definition, two functions: its dynamic initializer 0x142a412b0 and its atexit
// destructor 0x142bab230.
SettingT<GameSettingCollection> iMapMarkerFullAlphaDistance("iMapMarkerFullAlphaDistance", 100);
}   // namespace f4m_142a412b0

// @f4 0x142a41300
// `dynamic initializer for 'iMapMarkerRevealDistance''   menugamesettings.cpp:294
namespace f4m_142a41310 {
// src: PC_PDB_2019 0x142a41310: iMapMarkerRevealDistance. One definition, two functions: its dynamic initializer 0x142a41310 and its atexit
// destructor 0x142bab270.
SettingT<GameSettingCollection> iMapMarkerRevealDistance("iMapMarkerRevealDistance", 1000);
}   // namespace f4m_142a41310

// @f4 0x142a41360
// `dynamic initializer for 'iObjectivesWaitTime''   menugamesettings.cpp:263
namespace f4m_142a41370 {
// src: PC_PDB_2019 0x142a41370: iObjectivesWaitTime. One definition, two functions: its dynamic initializer 0x142a41370 and its atexit
// destructor 0x142bab2b0.
SettingT<GameSettingCollection> iObjectivesWaitTime("iObjectivesWaitTime:Interface", 250);
}   // namespace f4m_142a41370

// @f4 0x142a413c0
// `dynamic initializer for 'iPipboyCategoryVariationChance''   menugamesettings.cpp:328
namespace f4m_142a413d0 {
// src: PC_PDB_2019 0x142a413d0: iPipboyCategoryVariationChance. One definition, two functions: its dynamic initializer 0x142a413d0 and its atexit
// destructor 0x142bab2f0.
SettingT<GameSettingCollection> iPipboyCategoryVariationChance("iPipboyCategoryVariationChance", 5);
}   // namespace f4m_142a413d0

// @f4 0x142a41420
// `dynamic initializer for 'iPipboyTabVariationChance''   menugamesettings.cpp:327
namespace f4m_142a41430 {
// src: PC_PDB_2019 0x142a41430: iPipboyTabVariationChance. One definition, two functions: its dynamic initializer 0x142a41430 and its atexit
// destructor 0x142bab330.
SettingT<GameSettingCollection> iPipboyTabVariationChance("iPipboyTabVariationChance", 5);
}   // namespace f4m_142a41430

// @f4 0x142a41480
// `dynamic initializer for 'iQuestReminderPipboyDisabledTime''   menugamesettings.cpp:281
namespace f4m_142a41490 {
// src: PC_PDB_2019 0x142a41490: iQuestReminderPipboyDisabledTime. One definition, two functions: its dynamic initializer 0x142a41490 and its atexit
// destructor 0x142bab370.
SettingT<GameSettingCollection> iQuestReminderPipboyDisabledTime("iQuestReminderPipboyDisabledTime", 30);
}   // namespace f4m_142a41490

// @f4 0x142a414e0
// `dynamic initializer for 'iQuestUpdateTime''   menugamesettings.cpp:230
namespace f4m_142a414f0 {
// src: PC_PDB_2019 0x142a414f0: iQuestUpdateTime. One definition, two functions: its dynamic initializer 0x142a414f0 and its atexit
// destructor 0x142bab3b0.
SettingT<GameSettingCollection> iQuestUpdateTime("iQuestUpdateTime", 2000);
}   // namespace f4m_142a414f0

// @f4 0x142a41540
// `dynamic initializer for 'iQuestWaitTime''   menugamesettings.cpp:264
namespace f4m_142a41550 {
// src: PC_PDB_2019 0x142a41550: iQuestWaitTime. One definition, two functions: its dynamic initializer 0x142a41550 and its atexit
// destructor 0x142bab3f0.
SettingT<GameSettingCollection> iQuestWaitTime("iQuestWaitTime:Interface", 1000);
}   // namespace f4m_142a41550

// @f4 0x142a415a0
// `dynamic initializer for 'iTerminalDisplayRate''   menugamesettings.cpp:647
namespace f4m_142a415b0 {
// src: PC_PDB_2019 0x142a415b0: iTerminalDisplayRate. One definition, two functions: its dynamic initializer 0x142a415b0 and its atexit
// destructor 0x142bab430.
SettingT<GameSettingCollection> iTerminalDisplayRate("iTerminalDisplayRate", 60);
}   // namespace f4m_142a415b0

// @f4 0x142a41600
// `dynamic initializer for 'iVATSConcentratedFireBonus''   menugamesettings.cpp:546
namespace f4m_142a41610 {
// src: PC_PDB_2019 0x142a41610: iVATSConcentratedFireBonus. One definition, two functions: its dynamic initializer 0x142a41610 and its atexit
// destructor 0x142bab470.
SettingT<GameSettingCollection> iVATSConcentratedFireBonus("iVATSConcentratedFireBonus", 5);
}   // namespace f4m_142a41610

// @f4 0x142a41660
// `dynamic initializer for 'iWorkshopSettlerPopulationMax''   menugamesettings.cpp:879
namespace f4m_142a41670 {
// src: PC_PDB_2019 0x142a41670: iWorkshopSettlerPopulationMax. One definition, two functions: its dynamic initializer 0x142a41670 and its atexit
// destructor 0x142bab4b0.
SettingT<GameSettingCollection> iWorkshopSettlerPopulationMax("iWorkshopSettlerPopulationMax", 10);
}   // namespace f4m_142a41670

// @f4 0x142a416c0
// `dynamic initializer for 'sAccept''   menugamesettings.cpp:70
namespace f4m_142a416d0 {
// src: PC_PDB_2019 0x142a416d0: sAccept. One definition, two functions: its dynamic initializer 0x142a416d0 and its atexit
// destructor 0x142bab4f0.
SettingT<GameSettingCollection> sAccept("sAccept", "Accept");
}   // namespace f4m_142a416d0

// @f4 0x142a41720
// `dynamic initializer for 'sActivate''   menugamesettings.cpp:214
namespace f4m_142a41730 {
// src: PC_PDB_2019 0x142a41730: sActivate. One definition, two functions: its dynamic initializer 0x142a41730 and its atexit
// destructor 0x142bab530.
SettingT<GameSettingCollection> sActivate("sActivate", "Activate");
}   // namespace f4m_142a41730

// @f4 0x142a41780
// `dynamic initializer for 'sActivationChoiceMessage''   menugamesettings.cpp:771
namespace f4m_142a41790 {
// src: PC_PDB_2019 0x142a41790: sActivationChoiceMessage. One definition, two functions: its dynamic initializer 0x142a41790 and its atexit
// destructor 0x142bab570.
SettingT<GameSettingCollection> sActivationChoiceMessage("sActivationChoiceMessage", "What would you like to do?");
}   // namespace f4m_142a41790

// @f4 0x142a417e0
// `dynamic initializer for 'sActiveEffects''   menugamesettings.cpp:179
namespace f4m_142a417f0 {
// src: PC_PDB_2019 0x142a417f0: sActiveEffects. One definition, two functions: its dynamic initializer 0x142a417f0 and its atexit
// destructor 0x142bab5b0.
SettingT<GameSettingCollection> sActiveEffects("sActiveEffects", "ACTIVE EFFECTS");
}   // namespace f4m_142a417f0

// @f4 0x142a41840
// `dynamic initializer for 'sActiveExplosiveDescription''   menugamesettings.cpp:152
namespace f4m_142a41850 {
// src: PC_PDB_2019 0x142a41850: sActiveExplosiveDescription. One definition, two functions: its dynamic initializer 0x142a41850 and its atexit
// destructor 0x142bab5f0.
SettingT<GameSettingCollection> sActiveExplosiveDescription("sActiveExplosiveDescription", "Live");
}   // namespace f4m_142a41850

// @f4 0x142a418a0
// `dynamic initializer for 'sAdd''   menugamesettings.cpp:969
namespace f4m_142a418b0 {
// src: PC_PDB_2019 0x142a418b0: sAdd. One definition, two functions: its dynamic initializer 0x142a418b0 and its atexit
// destructor 0x142bab630.
SettingT<GameSettingCollection> sAdd("sAdd", "Add");
}   // namespace f4m_142a418b0

// @f4 0x142a41900
// `dynamic initializer for 'sAddCrimeGold''   menugamesettings.cpp:829
namespace f4m_142a41910 {
// src: PC_PDB_2019 0x142a41910: sAddCrimeGold. One definition, two functions: its dynamic initializer 0x142a41910 and its atexit
// destructor 0x142bab670.
SettingT<GameSettingCollection> sAddCrimeGold("sAddCrimeGold", "crimegold added to");
}   // namespace f4m_142a41910

// @f4 0x142a41960
// `dynamic initializer for 'sAddItemtoInventory''   menugamesettings.cpp:86
namespace f4m_142a41970 {
// src: PC_PDB_2019 0x142a41970: sAddItemtoInventory. One definition, two functions: its dynamic initializer 0x142a41970 and its atexit
// destructor 0x142bab6b0.
SettingT<GameSettingCollection> sAddItemtoInventory("sAddItemtoInventory", "Added");
}   // namespace f4m_142a41970

// @f4 0x142a419c0
// `dynamic initializer for 'sAddItemtoSpellList''   menugamesettings.cpp:87
namespace f4m_142a419d0 {
// src: PC_PDB_2019 0x142a419d0: sAddItemtoSpellList. One definition, two functions: its dynamic initializer 0x142a419d0 and its atexit
// destructor 0x142bab6f0.
SettingT<GameSettingCollection> sAddItemtoSpellList("sAddItemtoSpellList", "added");
}   // namespace f4m_142a419d0

// @f4 0x142a41a20
// `dynamic initializer for 'sAddedEffects''   menugamesettings.cpp:734
namespace f4m_142a41a30 {
// src: PC_PDB_2019 0x142a41a30: sAddedEffects. One definition, two functions: its dynamic initializer 0x142a41a30 and its atexit
// destructor 0x142bab730.
SettingT<GameSettingCollection> sAddedEffects("sAddedEffects", "Added Effects");
}   // namespace f4m_142a41a30

// @f4 0x142a41a80
// `dynamic initializer for 'sAddedNote''   menugamesettings.cpp:137
namespace f4m_142a41a90 {
// src: PC_PDB_2019 0x142a41a90: sAddedNote. One definition, two functions: its dynamic initializer 0x142a41a90 and its atexit
// destructor 0x142bab770.
SettingT<GameSettingCollection> sAddedNote("sAddedNote", "Note Added: %s");
}   // namespace f4m_142a41a90

// @f4 0x142a41ae0
// `dynamic initializer for 'sAlchemy''   menugamesettings.cpp:964
namespace f4m_142a41af0 {
// src: PC_PDB_2019 0x142a41af0: sAlchemy. One definition, two functions: its dynamic initializer 0x142a41af0 and its atexit
// destructor 0x142bab7b0.
SettingT<GameSettingCollection> sAlchemy("sAlchemy", "Alchemy");
}   // namespace f4m_142a41af0

// @f4 0x142a41b40
// `dynamic initializer for 'sAlchemyMenuDescription''   menugamesettings.cpp:966
namespace f4m_142a41b50 {
// src: PC_PDB_2019 0x142a41b50: sAlchemyMenuDescription. One definition, two functions: its dynamic initializer 0x142a41b50 and its atexit
// destructor 0x142bab7f0.
SettingT<GameSettingCollection> sAlchemyMenuDescription("sAlchemyMenuDescription", "Combine ingredients to make potions");
}   // namespace f4m_142a41b50

// @f4 0x142a41ba0
// `dynamic initializer for 'sAllItems''   menugamesettings.cpp:160
namespace f4m_142a41bb0 {
// src: PC_PDB_2019 0x142a41bb0: sAllItems. One definition, two functions: its dynamic initializer 0x142a41bb0 and its atexit
// destructor 0x142bab830.
SettingT<GameSettingCollection> sAllItems("sAllItems", "ALL");
}   // namespace f4m_142a41bb0

// @f4 0x142a41c00
// `dynamic initializer for 'sAlreadyKnown''   menugamesettings.cpp:538
namespace f4m_142a41c10 {
// src: PC_PDB_2019 0x142a41c10: sAlreadyKnown. One definition, two functions: its dynamic initializer 0x142a41c10 and its atexit
// destructor 0x142bab870.
SettingT<GameSettingCollection> sAlreadyKnown("sAlreadyKnown", "You already know");
}   // namespace f4m_142a41c10

// @f4 0x142a41c60
// `dynamic initializer for 'sAlreadyPlacedMine''   menugamesettings.cpp:153
namespace f4m_142a41c70 {
// src: PC_PDB_2019 0x142a41c70: sAlreadyPlacedMine. One definition, two functions: its dynamic initializer 0x142a41c70 and its atexit
// destructor 0x142bab8b0.
SettingT<GameSettingCollection> sAlreadyPlacedMine("sAlreadyPlacedMine", "An active mine has already been placed on this enemy.");
}   // namespace f4m_142a41c70

// @f4 0x142a41cc0
// `dynamic initializer for 'sAlteration''   menugamesettings.cpp:172
namespace f4m_142a41cd0 {
// src: PC_PDB_2019 0x142a41cd0: sAlteration. One definition, two functions: its dynamic initializer 0x142a41cd0 and its atexit
// destructor 0x142bab8f0.
SettingT<GameSettingCollection> sAlteration("sAlteration", "ALTERATION");
}   // namespace f4m_142a41cd0

// @f4 0x142a41d20
// `dynamic initializer for 'sAnimationCanNotEquipArmor''   menugamesettings.cpp:583
namespace f4m_142a41d30 {
// src: PC_PDB_2019 0x142a41d30: sAnimationCanNotEquipArmor. One definition, two functions: its dynamic initializer 0x142a41d30 and its atexit
// destructor 0x142bab930.
SettingT<GameSettingCollection> sAnimationCanNotEquipArmor("sAnimationCanNotEquipArmor", "You cannot change armor while attacking.");
}   // namespace f4m_142a41d30

// @f4 0x142a41d80
// `dynamic initializer for 'sAnimationCanNotEquipWeapon''   menugamesettings.cpp:582
namespace f4m_142a41d90 {
// src: PC_PDB_2019 0x142a41d90: sAnimationCanNotEquipWeapon. One definition, two functions: its dynamic initializer 0x142a41d90 and its atexit
// destructor 0x142bab970.
SettingT<GameSettingCollection> sAnimationCanNotEquipWeapon("sAnimationCanNotEquipWeapon", "You cannot change weapons while attacking.");
}   // namespace f4m_142a41d90

// @f4 0x142a41de0
// `dynamic initializer for 'sAnimationCanNotUnequip''   menugamesettings.cpp:590
namespace f4m_142a41df0 {
// src: PC_PDB_2019 0x142a41df0: sAnimationCanNotUnequip. One definition, two functions: its dynamic initializer 0x142a41df0 and its atexit
// destructor 0x142bab9b0.
SettingT<GameSettingCollection> sAnimationCanNotUnequip("sAnimationCanNotUnequip", "You cannot change weapons while attacking.");
}   // namespace f4m_142a41df0

// @f4 0x142a41e40
// `dynamic initializer for 'sAnimatonCanNotDropItem''   menugamesettings.cpp:578
namespace f4m_142a41e50 {
// src: PC_PDB_2019 0x142a41e50: sAnimatonCanNotDropItem. One definition, two functions: its dynamic initializer 0x142a41e50 and its atexit
// destructor 0x142bab9f0.
SettingT<GameSettingCollection> sAnimatonCanNotDropItem("sDropEquippedItemWarning", "You cannot drop an equipped item until you complete your current action.");
}   // namespace f4m_142a41e50

// @f4 0x142a41ea0
// `dynamic initializer for 'sApparel''   menugamesettings.cpp:162
namespace f4m_142a41eb0 {
// src: PC_PDB_2019 0x142a41eb0: sApparel. One definition, two functions: its dynamic initializer 0x142a41eb0 and its atexit
// destructor 0x142baba30.
SettingT<GameSettingCollection> sApparel("sApparel", "APPAREL");
}   // namespace f4m_142a41eb0

// @f4 0x142a41f00
// `dynamic initializer for 'sApprenticeDisplayName''   menugamesettings.cpp:982
namespace f4m_142a41f10 {
// src: PC_PDB_2019 0x142a41f10: sApprenticeDisplayName. One definition, two functions: its dynamic initializer 0x142a41f10 and its atexit
// destructor 0x142baba70.
SettingT<GameSettingCollection> sApprenticeDisplayName("sApprenticeDisplayName", "Apprentice");
}   // namespace f4m_142a41f10

// @f4 0x142a41f60
// `dynamic initializer for 'sAreaText''   menugamesettings.cpp:738
namespace f4m_142a41f70 {
// src: PC_PDB_2019 0x142a41f70: sAreaText. One definition, two functions: its dynamic initializer 0x142a41f70 and its atexit
// destructor 0x142babab0.
SettingT<GameSettingCollection> sAreaText("sAreaText", "Area");
}   // namespace f4m_142a41f70

// @f4 0x142a41fc0
// `dynamic initializer for 'sArmor''   menugamesettings.cpp:938
namespace f4m_142a41fd0 {
// src: PC_PDB_2019 0x142a41fd0: sArmor. One definition, two functions: its dynamic initializer 0x142a41fd0 and its atexit
// destructor 0x142babaf0.
SettingT<GameSettingCollection> sArmor("sArmor", "ARMOR");
}   // namespace f4m_142a41fd0

// @f4 0x142a42020
// `dynamic initializer for 'sArmorEnchantments''   menugamesettings.cpp:936
namespace f4m_142a42030 {
// src: PC_PDB_2019 0x142a42030: sArmorEnchantments. One definition, two functions: its dynamic initializer 0x142a42030 and its atexit
// destructor 0x142babb30.
SettingT<GameSettingCollection> sArmorEnchantments("sArmorEnchantments", "ARMOR ENCHANTMENTS");
}   // namespace f4m_142a42030

// @f4 0x142a42080
// `dynamic initializer for 'sArmorRating''   menugamesettings.cpp:923
namespace f4m_142a42090 {
// src: PC_PDB_2019 0x142a42090: sArmorRating. One definition, two functions: its dynamic initializer 0x142a42090 and its atexit
// destructor 0x142babb70.
SettingT<GameSettingCollection> sArmorRating("sArmorRating", "Armor Rating");
}   // namespace f4m_142a42090

// @f4 0x142a420e0
// `dynamic initializer for 'sArmorSmithing''   menugamesettings.cpp:925
namespace f4m_142a420f0 {
// src: PC_PDB_2019 0x142a420f0: sArmorSmithing. One definition, two functions: its dynamic initializer 0x142a420f0 and its atexit
// destructor 0x142babbb0.
SettingT<GameSettingCollection> sArmorSmithing("sArmorSmithing", "Armor Smithing");
}   // namespace f4m_142a420f0

// @f4 0x142a42140
// `dynamic initializer for 'sAttack''   menugamesettings.cpp:222
namespace f4m_142a42150 {
// src: PC_PDB_2019 0x142a42150: sAttack. One definition, two functions: its dynamic initializer 0x142a42150 and its atexit
// destructor 0x142babbf0.
SettingT<GameSettingCollection> sAttack("sAttack", "Attack");
}   // namespace f4m_142a42150

// @f4 0x142a421a0
// `dynamic initializer for 'sAttributeDamaged''   menugamesettings.cpp:812
namespace f4m_142a421b0 {
// src: PC_PDB_2019 0x142a421b0: sAttributeDamaged. One definition, two functions: its dynamic initializer 0x142a421b0 and its atexit
// destructor 0x142babc30.
SettingT<GameSettingCollection> sAttributeDamaged("sAttributeDamaged", "has been damaged");
}   // namespace f4m_142a421b0

// @f4 0x142a42200
// `dynamic initializer for 'sAttributeDrained''   menugamesettings.cpp:813
namespace f4m_142a42210 {
// src: PC_PDB_2019 0x142a42210: sAttributeDrained. One definition, two functions: its dynamic initializer 0x142a42210 and its atexit
// destructor 0x142babc70.
SettingT<GameSettingCollection> sAttributeDrained("sAttributeDrained", "is being drained");
}   // namespace f4m_142a42210

// @f4 0x142a42260
// `dynamic initializer for 'sAutoLoading''   menugamesettings.cpp:696
namespace f4m_142a42270 {
// src: PC_PDB_2019 0x142a42270: sAutoLoading. One definition, two functions: its dynamic initializer 0x142a42270 and its atexit
// destructor 0x142babcb0.
SettingT<GameSettingCollection> sAutoLoading("sAutoLoading", "Autoloading...");
}   // namespace f4m_142a42270

// @f4 0x142a422c0
// `dynamic initializer for 'sAutoLockPickBrokePick''   menugamesettings.cpp:618
namespace f4m_142a422d0 {
// src: PC_PDB_2019 0x142a422d0: sAutoLockPickBrokePick. One definition, two functions: its dynamic initializer 0x142a422d0 and its atexit
// destructor 0x142babcf0.
SettingT<GameSettingCollection> sAutoLockPickBrokePick("sAutoLockPickBrokePick", "You broke a bobby pin.");
}   // namespace f4m_142a422d0

// @f4 0x142a42320
// `dynamic initializer for 'sAutoLockPickContainer''   menugamesettings.cpp:622
namespace f4m_142a42330 {
// src: PC_PDB_2019 0x142a42330: sAutoLockPickContainer. One definition, two functions: its dynamic initializer 0x142a42330 and its atexit
// destructor 0x142babd30.
SettingT<GameSettingCollection> sAutoLockPickContainer("sAutoLockPickContainer", "You have unlocked the container.");
}   // namespace f4m_142a42330

// @f4 0x142a42380
// `dynamic initializer for 'sAutoLockPickDoor''   menugamesettings.cpp:621
namespace f4m_142a42390 {
// src: PC_PDB_2019 0x142a42390: sAutoLockPickDoor. One definition, two functions: its dynamic initializer 0x142a42390 and its atexit
// destructor 0x142babd70.
SettingT<GameSettingCollection> sAutoLockPickDoor("sAutoLockPickDoor", "You have unlocked the door.");
}   // namespace f4m_142a42390

// @f4 0x142a423e0
// `dynamic initializer for 'sAutoLockPickGateFail''   menugamesettings.cpp:617
namespace f4m_142a423f0 {
// src: PC_PDB_2019 0x142a423f0: sAutoLockPickGateFail. One definition, two functions: its dynamic initializer 0x142a423f0 and its atexit
// destructor 0x142babdb0.
SettingT<GameSettingCollection> sAutoLockPickGateFail("sAutoLockPickGateFail", "Your perception is too low.");
}   // namespace f4m_142a423f0

// @f4 0x142a42440
// `dynamic initializer for 'sAutoLockPickInaccessible''   menugamesettings.cpp:623
namespace f4m_142a42450 {
// src: PC_PDB_2019 0x142a42450: sAutoLockPickInaccessible. One definition, two functions: its dynamic initializer 0x142a42450 and its atexit
// destructor 0x142babdf0.
SettingT<GameSettingCollection> sAutoLockPickInaccessible("sAutoLockPickInaccessible", "This cannot be opened.");
}   // namespace f4m_142a42450

// @f4 0x142a424a0
// `dynamic initializer for 'sAutoLockPickKeyOnly''   menugamesettings.cpp:619
namespace f4m_142a424b0 {
// src: PC_PDB_2019 0x142a424b0: sAutoLockPickKeyOnly. One definition, two functions: its dynamic initializer 0x142a424b0 and its atexit
// destructor 0x142babe30.
SettingT<GameSettingCollection> sAutoLockPickKeyOnly("sAutoLockPickKeyOnly", "Only %s can unlock.");
}   // namespace f4m_142a424b0

// @f4 0x142a42500
// `dynamic initializer for 'sAutoLockPickNoKey''   menugamesettings.cpp:620
namespace f4m_142a42510 {
// src: PC_PDB_2019 0x142a42510: sAutoLockPickNoKey. One definition, two functions: its dynamic initializer 0x142a42510 and its atexit
// destructor 0x142babe70.
SettingT<GameSettingCollection> sAutoLockPickNoKey("sAutoLockPickNoKey", "This is unlocked elsewhere.");
}   // namespace f4m_142a42510

// @f4 0x142a42560
// `dynamic initializer for 'sAutoLockPickNoPicks''   menugamesettings.cpp:616
namespace f4m_142a42570 {
// src: PC_PDB_2019 0x142a42570: sAutoLockPickNoPicks. One definition, two functions: its dynamic initializer 0x142a42570 and its atexit
// destructor 0x142babeb0.
SettingT<GameSettingCollection> sAutoLockPickNoPicks("sAutoLockPickNoPicks", "No bobby pins.");
}   // namespace f4m_142a42570

// @f4 0x142a425c0
// `dynamic initializer for 'sAutoLockPickTerminal''   menugamesettings.cpp:624
namespace f4m_142a425d0 {
// src: PC_PDB_2019 0x142a425d0: sAutoLockPickTerminal. One definition, two functions: its dynamic initializer 0x142a425d0 and its atexit
// destructor 0x142babef0.
SettingT<GameSettingCollection> sAutoLockPickTerminal("sAutoLockPickTerminal", "This is opened with a terminal.");
}   // namespace f4m_142a425d0

// @f4 0x142a42620
// `dynamic initializer for 'sAutoSaveDisabledDueToLackOfSpace''   menugamesettings.cpp:656
namespace f4m_142a42630 {
// src: PC_PDB_2019 0x142a42630: sAutoSaveDisabledDueToLackOfSpace. One definition, two functions: its dynamic initializer 0x142a42630 and its atexit
// destructor 0x142babf30.
SettingT<GameSettingCollection> sAutoSaveDisabledDueToLackOfSpace("sAutoSaveDisabledDueToLackOfSpace", "Save location full. Disabling Autosave.");
}   // namespace f4m_142a42630

// @f4 0x142a42680
// `dynamic initializer for 'sAutoSaving''   menugamesettings.cpp:694
namespace f4m_142a42690 {
// src: PC_PDB_2019 0x142a42690: sAutoSaving. One definition, two functions: its dynamic initializer 0x142a42690 and its atexit
// destructor 0x142babf70.
SettingT<GameSettingCollection> sAutoSaving("sAutoSaving", "Autosaving...");
}   // namespace f4m_142a42690

// @f4 0x142a426e0
// `dynamic initializer for 'sAutoSavingLong''   menugamesettings.cpp:695
namespace f4m_142a426f0 {
// src: PC_PDB_2019 0x142a426f0: sAutoSavingLong. One definition, two functions: its dynamic initializer 0x142a426f0 and its atexit
// destructor 0x142babfb0.
SettingT<GameSettingCollection> sAutoSavingLong("sAutoSavingLong", "Saving content. Please don't turn off your console.");
}   // namespace f4m_142a426f0

// @f4 0x142a42740
// `dynamic initializer for 'sAutosaveAbbrev''   menugamesettings.cpp:527
namespace f4m_142a42750 {
// src: PC_PDB_2019 0x142a42750: sAutosaveAbbrev. One definition, two functions: its dynamic initializer 0x142a42750 and its atexit
// destructor 0x142babff0.
SettingT<GameSettingCollection> sAutosaveAbbrev("sAutosaveAbbrev", "AUTO");
}   // namespace f4m_142a42750

// @f4 0x142a427a0
// `dynamic initializer for 'sBack''   menugamesettings.cpp:72
namespace f4m_142a427b0 {
// src: PC_PDB_2019 0x142a427b0: sBack. One definition, two functions: its dynamic initializer 0x142a427b0 and its atexit
// destructor 0x142bac030.
SettingT<GameSettingCollection> sBack("sBack", "Back");
}   // namespace f4m_142a427b0

// @f4 0x142a42800
// `dynamic initializer for 'sBaseBot''   menugamesettings.cpp:1129
namespace f4m_142a42810 {
// src: PC_PDB_2019 0x142a42810: sBaseBot. One definition, two functions: its dynamic initializer 0x142a42810 and its atexit
// destructor 0x142bac070.
SettingT<GameSettingCollection> sBaseBot("sBaseBot", "Construct new bot.");
}   // namespace f4m_142a42810

// @f4 0x142a42860
// `dynamic initializer for 'sBleedingOutMessage''   menugamesettings.cpp:205
namespace f4m_142a42870 {
// src: PC_PDB_2019 0x142a42870: sBleedingOutMessage. One definition, two functions: its dynamic initializer 0x142a42870 and its atexit
// destructor 0x142bac0b0.
SettingT<GameSettingCollection> sBleedingOutMessage("sBleedingOutMessage", "You are bleeding out!");
}   // namespace f4m_142a42870

// @f4 0x142a428c0
// `dynamic initializer for 'sBooks''   menugamesettings.cpp:168
namespace f4m_142a428d0 {
// src: PC_PDB_2019 0x142a428d0: sBooks. One definition, two functions: its dynamic initializer 0x142a428d0 and its atexit
// destructor 0x142bac0f0.
SettingT<GameSettingCollection> sBooks("sBooks", "BOOKS");
}   // namespace f4m_142a428d0

// @f4 0x142a42920
// `dynamic initializer for 'sBroken''   menugamesettings.cpp:290
namespace f4m_142a42930 {
// src: PC_PDB_2019 0x142a42930: sBroken. One definition, two functions: its dynamic initializer 0x142a42930 and its atexit
// destructor 0x142bac130.
SettingT<GameSettingCollection> sBroken("sBroken", "[Locked - Broken]");
}   // namespace f4m_142a42930

// @f4 0x142a42980
// `dynamic initializer for 'sBuildBaseBot''   menugamesettings.cpp:890
namespace f4m_142a42990 {
// src: PC_PDB_2019 0x142a42990: sBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42990 and its atexit
// destructor 0x142bac170.
SettingT<GameSettingCollection> sBuildBaseBot("sBuildBaseBot", "Build base bot?");
}   // namespace f4m_142a42990

// @f4 0x142a429e0
// `dynamic initializer for 'sCanNotEquipWornEnchantment''   menugamesettings.cpp:592
namespace f4m_142a429f0 {
// src: PC_PDB_2019 0x142a429f0: sCanNotEquipWornEnchantment. One definition, two functions: its dynamic initializer 0x142a429f0 and its atexit
// destructor 0x142bac1b0.
SettingT<GameSettingCollection> sCanNotEquipWornEnchantment("sCanNotEquipWornEnchantment", "You cannot equip this item right now.");
}   // namespace f4m_142a429f0

// @f4 0x142a42a40
// `dynamic initializer for 'sCanNotReadBook''   menugamesettings.cpp:722
namespace f4m_142a42a50 {
// src: PC_PDB_2019 0x142a42a50: sCanNotReadBook. One definition, two functions: its dynamic initializer 0x142a42a50 and its atexit
// destructor 0x142bac1f0.
SettingT<GameSettingCollection> sCanNotReadBook("sCanNotReadBook", "You cannot read a book while in combat.");
}   // namespace f4m_142a42a50

// @f4 0x142a42aa0
// `dynamic initializer for 'sCanNotTrainAnymore''   menugamesettings.cpp:974
namespace f4m_142a42ab0 {
// src: PC_PDB_2019 0x142a42ab0: sCanNotTrainAnymore. One definition, two functions: its dynamic initializer 0x142a42ab0 and its atexit
// destructor 0x142bac230.
SettingT<GameSettingCollection> sCanNotTrainAnymore("sCanNotTrainAnymore", "You have reached your training limit for your current level.");
}   // namespace f4m_142a42ab0

// @f4 0x142a42b00
// `dynamic initializer for 'sCanNotTrainHigher''   menugamesettings.cpp:975
namespace f4m_142a42b10 {
// src: PC_PDB_2019 0x142a42b10: sCanNotTrainHigher. One definition, two functions: its dynamic initializer 0x142a42b10 and its atexit
// destructor 0x142bac270.
SettingT<GameSettingCollection> sCanNotTrainHigher("sCanNotTrainHigher", "This NPC cannot help you train any higher.");
}   // namespace f4m_142a42b10

// @f4 0x142a42b60
// `dynamic initializer for 'sCancel''   menugamesettings.cpp:69
namespace f4m_142a42b70 {
// src: PC_PDB_2019 0x142a42b70: sCancel. One definition, two functions: its dynamic initializer 0x142a42b70 and its atexit
// destructor 0x142bac2b0.
SettingT<GameSettingCollection> sCancel("sCancel", "Cancel");
}   // namespace f4m_142a42b70

// @f4 0x142a42bc0
// `dynamic initializer for 'sCannotBuildBaseBot''   menugamesettings.cpp:891
namespace f4m_142a42bd0 {
// src: PC_PDB_2019 0x142a42bd0: sCannotBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42bd0 and its atexit
// destructor 0x142bac2f0.
SettingT<GameSettingCollection> sCannotBuildBaseBot("sCannotBuildBaseBot", "You lack the requirements to build the base bot.");
}   // namespace f4m_142a42bd0

// @f4 0x142a42c20
// `dynamic initializer for 'sCannotBuildMessage''   menugamesettings.cpp:848
namespace f4m_142a42c30 {
// src: PC_PDB_2019 0x142a42c30: sCannotBuildMessage. One definition, two functions: its dynamic initializer 0x142a42c30 and its atexit
// destructor 0x142bac330.
SettingT<GameSettingCollection> sCannotBuildMessage("sCannotBuildMessage", "You lack the requirements to create this item.");
}   // namespace f4m_142a42c30

// @f4 0x142a42c80
// `dynamic initializer for 'sCannotRepairMessage''   menugamesettings.cpp:849
namespace f4m_142a42c90 {
// src: PC_PDB_2019 0x142a42c90: sCannotRepairMessage. One definition, two functions: its dynamic initializer 0x142a42c90 and its atexit
// destructor 0x142bac370.
SettingT<GameSettingCollection> sCannotRepairMessage("sCannotRepairMessage", "You lack the requirements to repair this item.");
}   // namespace f4m_142a42c90

// @f4 0x142a42ce0
// `dynamic initializer for 'sCannotScrap''   menugamesettings.cpp:875
namespace f4m_142a42cf0 {
// src: PC_PDB_2019 0x142a42cf0: sCannotScrap. One definition, two functions: its dynamic initializer 0x142a42cf0 and its atexit
// destructor 0x142bac3b0.
SettingT<GameSettingCollection> sCannotScrap("sCannotScrap", "This item cannot be scrapped");
}   // namespace f4m_142a42cf0

// @f4 0x142a42d40
// `dynamic initializer for 'sCantEquipAttackCondition''   menugamesettings.cpp:593
namespace f4m_142a42d50 {
// src: PC_PDB_2019 0x142a42d50: sCantEquipAttackCondition. One definition, two functions: its dynamic initializer 0x142a42d50 and its atexit
// destructor 0x142bac3f0.
SettingT<GameSettingCollection> sCantEquipAttackCondition("sCantEquipAttackCondition", "Cannot equip weapon, your arm is damaged.");
}   // namespace f4m_142a42d50

// @f4 0x142a42da0
// `dynamic initializer for 'sCantEquipBrokenItem''   menugamesettings.cpp:588
namespace f4m_142a42db0 {
// src: PC_PDB_2019 0x142a42db0: sCantEquipBrokenItem. One definition, two functions: its dynamic initializer 0x142a42db0 and its atexit
// destructor 0x142bac430.
SettingT<GameSettingCollection> sCantEquipBrokenItem("sCantEquipBrokenItem", "You must repair this item before equipping it.");
}   // namespace f4m_142a42db0

// @f4 0x142a42e00
// `dynamic initializer for 'sCantEquipGeneric''   menugamesettings.cpp:584
namespace f4m_142a42e10 {
// src: PC_PDB_2019 0x142a42e10: sCantEquipGeneric. One definition, two functions: its dynamic initializer 0x142a42e10 and its atexit
// destructor 0x142bac470.
SettingT<GameSettingCollection> sCantEquipGeneric("sCantEquipGeneric", "You cannot equip this item.");
}   // namespace f4m_142a42e10

// @f4 0x142a42e60
// `dynamic initializer for 'sCantEquipMods''   menugamesettings.cpp:589
namespace f4m_142a42e70 {
// src: PC_PDB_2019 0x142a42e70: sCantEquipMods. One definition, two functions: its dynamic initializer 0x142a42e70 and its atexit
// destructor 0x142bac4b0.
SettingT<GameSettingCollection> sCantEquipMods("sCantEquipMods", "Mods can only be attached at a workbench.");
}   // namespace f4m_142a42e70

// @f4 0x142a42ec0
// `dynamic initializer for 'sCantEquipNonPA''   menugamesettings.cpp:586
namespace f4m_142a42ed0 {
// src: PC_PDB_2019 0x142a42ed0: sCantEquipNonPA. One definition, two functions: its dynamic initializer 0x142a42ed0 and its atexit
// destructor 0x142bac4f0.
SettingT<GameSettingCollection> sCantEquipNonPA("sCantEquipNonPA", "You cannot equip this while in Power Armor.");
}   // namespace f4m_142a42ed0

// @f4 0x142a42f20
// `dynamic initializer for 'sCantEquipPA''   menugamesettings.cpp:585
namespace f4m_142a42f30 {
// src: PC_PDB_2019 0x142a42f30: sCantEquipPA. One definition, two functions: its dynamic initializer 0x142a42f30 and its atexit
// destructor 0x142bac530.
SettingT<GameSettingCollection> sCantEquipPA("sCantEquipPA", "You must be in Power Armor to equip this.");
}   // namespace f4m_142a42f30

// @f4 0x142a42f80
// `dynamic initializer for 'sCantEquipPowerArmor''   menugamesettings.cpp:587
namespace f4m_142a42f90 {
// src: PC_PDB_2019 0x142a42f90: sCantEquipPowerArmor. One definition, two functions: its dynamic initializer 0x142a42f90 and its atexit
// destructor 0x142bac570.
SettingT<GameSettingCollection> sCantEquipPowerArmor("sCantEquipPowerArmor", "Power armor training is required to equip this item.");
}   // namespace f4m_142a42f90

// @f4 0x142a42fe0
// `dynamic initializer for 'sCantExitPowerArmor''   menugamesettings.cpp:118
namespace f4m_142a42ff0 {
// src: PC_PDB_2019 0x142a42ff0: sCantExitPowerArmor. One definition, two functions: its dynamic initializer 0x142a42ff0 and its atexit
// destructor 0x142bac5b0.
SettingT<GameSettingCollection> sCantExitPowerArmor("sCantExitPowerArmor", "You can't exit your armor here.");
}   // namespace f4m_142a42ff0

// @f4 0x142a43040
// `dynamic initializer for 'sCantFavoriteItem''   menugamesettings.cpp:200
namespace f4m_142a43050 {
// src: PC_PDB_2019 0x142a43050: sCantFavoriteItem. One definition, two functions: its dynamic initializer 0x142a43050 and its atexit
// destructor 0x142bac5f0.
SettingT<GameSettingCollection> sCantFavoriteItem("sCantFavoriteItem", "You cannot favorite that item.");
}   // namespace f4m_142a43050

// @f4 0x142a430a0
// `dynamic initializer for 'sCantFindQuickLoad''   menugamesettings.cpp:692
namespace f4m_142a430b0 {
// src: PC_PDB_2019 0x142a430b0: sCantFindQuickLoad. One definition, two functions: its dynamic initializer 0x142a430b0 and its atexit
// destructor 0x142bac630.
SettingT<GameSettingCollection> sCantFindQuickLoad("sCantFindQuickLoad", "No quicksave found.");
}   // namespace f4m_142a430b0

// @f4 0x142a43100
// `dynamic initializer for 'sCantPlaceItemInContainer''   menugamesettings.cpp:594
namespace f4m_142a43110 {
// src: PC_PDB_2019 0x142a43110: sCantPlaceItemInContainer. One definition, two functions: its dynamic initializer 0x142a43110 and its atexit
// destructor 0x142bac670.
SettingT<GameSettingCollection> sCantPlaceItemInContainer("sCantPlaceItemInContainer", "You cannot store that here.");
}   // namespace f4m_142a43110

// @f4 0x142a43160
// `dynamic initializer for 'sCantQuickLoad''   menugamesettings.cpp:691
namespace f4m_142a43170 {
// src: PC_PDB_2019 0x142a43170: sCantQuickLoad. One definition, two functions: its dynamic initializer 0x142a43170 and its atexit
// destructor 0x142bac6b0.
SettingT<GameSettingCollection> sCantQuickLoad("sCantQuickLoad", "You can't Quickload while the game is paused.");
}   // namespace f4m_142a43170

// @f4 0x142a431c0
// `dynamic initializer for 'sCantQuickSave''   menugamesettings.cpp:690
namespace f4m_142a431d0 {
// src: PC_PDB_2019 0x142a431d0: sCantQuickSave. One definition, two functions: its dynamic initializer 0x142a431d0 and its atexit
// destructor 0x142bac6f0.
SettingT<GameSettingCollection> sCantQuickSave("sCantQuickSave", "You can't Quicksave while the game is paused.");
}   // namespace f4m_142a431d0

// @f4 0x142a43220
// `dynamic initializer for 'sCantRemoveWornItem''   menugamesettings.cpp:576
namespace f4m_142a43230 {
// src: PC_PDB_2019 0x142a43230: sCantRemoveWornItem. One definition, two functions: its dynamic initializer 0x142a43230 and its atexit
// destructor 0x142bac730.
SettingT<GameSettingCollection> sCantRemoveWornItem("sCantRemoveWornItem", "Unable to remove the worn item.");
}   // namespace f4m_142a43230

// @f4 0x142a43280
// `dynamic initializer for 'sCantRepairPastMax''   menugamesettings.cpp:499
namespace f4m_142a43290 {
// src: PC_PDB_2019 0x142a43290: sCantRepairPastMax. One definition, two functions: its dynamic initializer 0x142a43290 and its atexit
// destructor 0x142bac770.
SettingT<GameSettingCollection> sCantRepairPastMax("sCantRepairPastMax", "CANNOT REPAIR PAST %.0f%s");
}   // namespace f4m_142a43290

// @f4 0x142a432e0
// `dynamic initializer for 'sCantSaveNow''   menugamesettings.cpp:687
namespace f4m_142a432f0 {
// src: PC_PDB_2019 0x142a432f0: sCantSaveNow. One definition, two functions: its dynamic initializer 0x142a432f0 and its atexit
// destructor 0x142bac7b0.
SettingT<GameSettingCollection> sCantSaveNow("sCantSaveNow", "You cannot save right now.");
}   // namespace f4m_142a432f0

// @f4 0x142a43340
// `dynamic initializer for 'sCantUnequipGeneric''   menugamesettings.cpp:591
namespace f4m_142a43350 {
// src: PC_PDB_2019 0x142a43350: sCantUnequipGeneric. One definition, two functions: its dynamic initializer 0x142a43350 and its atexit
// destructor 0x142bac7f0.
SettingT<GameSettingCollection> sCantUnequipGeneric("sCantUnequipGeneric", "You cannot unequip this item.");
}   // namespace f4m_142a43350

// @f4 0x142a433a0
// `dynamic initializer for 'sChangeItemSelection''   menugamesettings.cpp:488
namespace f4m_142a433b0 {
// src: PC_PDB_2019 0x142a433b0: sChangeItemSelection. One definition, two functions: its dynamic initializer 0x142a433b0 and its atexit
// destructor 0x142bac830.
SettingT<GameSettingCollection> sChangeItemSelection("sChangeItemSelection", "Change Item Selection");
}   // namespace f4m_142a433b0

// @f4 0x142a43400
// `dynamic initializer for 'sCharGenControlsDisabled''   menugamesettings.cpp:525
namespace f4m_142a43410 {
// src: PC_PDB_2019 0x142a43410: sCharGenControlsDisabled. One definition, two functions: its dynamic initializer 0x142a43410 and its atexit
// destructor 0x142bac870.
SettingT<GameSettingCollection> sCharGenControlsDisabled("sCharGenControlsDisabled", "Your hands are bound.");
}   // namespace f4m_142a43410

// @f4 0x142a43460
// `dynamic initializer for 'sChemsAddicted''   menugamesettings.cpp:748
namespace f4m_142a43470 {
// src: PC_PDB_2019 0x142a43470: sChemsAddicted. One definition, two functions: its dynamic initializer 0x142a43470 and its atexit
// destructor 0x142bac8b0.
SettingT<GameSettingCollection> sChemsAddicted("sChemsAddicted", "You have become addicted to %s.");
}   // namespace f4m_142a43470

// @f4 0x142a434c0
// `dynamic initializer for 'sChemsWithdrawal''   menugamesettings.cpp:749
namespace f4m_142a434d0 {
// src: PC_PDB_2019 0x142a434d0: sChemsWithdrawal. One definition, two functions: its dynamic initializer 0x142a434d0 and its atexit
// destructor 0x142bac8f0.
SettingT<GameSettingCollection> sChemsWithdrawal("sChemsWithdrawal", "You are suffering from %s withdrawal.");
}   // namespace f4m_142a434d0

// @f4 0x142a43520
// `dynamic initializer for 'sChemsWornOff''   menugamesettings.cpp:747
namespace f4m_142a43530 {
// src: PC_PDB_2019 0x142a43530: sChemsWornOff. One definition, two functions: its dynamic initializer 0x142a43530 and its atexit
// destructor 0x142bac930.
SettingT<GameSettingCollection> sChemsWornOff("sChemsWornOff", "%s has worn off.");
}   // namespace f4m_142a43530

// @f4 0x142a43580
// `dynamic initializer for 'sChoose''   menugamesettings.cpp:80
namespace f4m_142a43590 {
// src: PC_PDB_2019 0x142a43590: sChoose. One definition, two functions: its dynamic initializer 0x142a43590 and its atexit
// destructor 0x142bac970.
SettingT<GameSettingCollection> sChoose("sChoose", "Choose");
}   // namespace f4m_142a43590

// @f4 0x142a435e0
// `dynamic initializer for 'sClearSelections''   menugamesettings.cpp:965
namespace f4m_142a435f0 {
// src: PC_PDB_2019 0x142a435f0: sClearSelections. One definition, two functions: its dynamic initializer 0x142a435f0 and its atexit
// destructor 0x142bac9b0.
SettingT<GameSettingCollection> sClearSelections("sClearSelections", "Clear Selections");
}   // namespace f4m_142a435f0

// @f4 0x142a43640
// `dynamic initializer for 'sCleared''   menugamesettings.cpp:380
namespace f4m_142a43650 {
// src: PC_PDB_2019 0x142a43650: sCleared. One definition, two functions: its dynamic initializer 0x142a43650 and its atexit
// destructor 0x142bac9f0.
SettingT<GameSettingCollection> sCleared("sCleared", "Cleared");
}   // namespace f4m_142a43650

// @f4 0x142a436a0
// `dynamic initializer for 'sClose''   menugamesettings.cpp:212
namespace f4m_142a436b0 {
// src: PC_PDB_2019 0x142a436b0: sClose. One definition, two functions: its dynamic initializer 0x142a436b0 and its atexit
// destructor 0x142baca30.
SettingT<GameSettingCollection> sClose("sClose", "Close");
}   // namespace f4m_142a436b0

// @f4 0x142a43700
// `dynamic initializer for 'sCombatCannotActivate''   menugamesettings.cpp:723
namespace f4m_142a43710 {
// src: PC_PDB_2019 0x142a43710: sCombatCannotActivate. One definition, two functions: its dynamic initializer 0x142a43710 and its atexit
// destructor 0x142baca70.
SettingT<GameSettingCollection> sCombatCannotActivate("sCombatCannotActivate", "You cannot use this while in combat.");
}   // namespace f4m_142a43710

// @f4 0x142a43760
// `dynamic initializer for 'sConfirmAttribute''   menugamesettings.cpp:373
namespace f4m_142a43770 {
// src: PC_PDB_2019 0x142a43770: sConfirmAttribute. One definition, two functions: its dynamic initializer 0x142a43770 and its atexit
// destructor 0x142bacab0.
SettingT<GameSettingCollection> sConfirmAttribute("sConfirmAttribute", "Increase %s?");
}   // namespace f4m_142a43770

// @f4 0x142a437c0
// `dynamic initializer for 'sConfirmContainerTakeAll''   menugamesettings.cpp:265
namespace f4m_142a437d0 {
// src: PC_PDB_2019 0x142a437d0: sConfirmContainerTakeAll. One definition, two functions: its dynamic initializer 0x142a437d0 and its atexit
// destructor 0x142bacaf0.
SettingT<GameSettingCollection> sConfirmContainerTakeAll("sConfirmContainerTakeAll", "Are you sure you want to take all?");
}   // namespace f4m_142a437d0

// @f4 0x142a43820
// `dynamic initializer for 'sConfirmDeleteContent''   menugamesettings.cpp:267
namespace f4m_142a43830 {
// src: PC_PDB_2019 0x142a43830: sConfirmDeleteContent. One definition, two functions: its dynamic initializer 0x142a43830 and its atexit
// destructor 0x142bacb30.
SettingT<GameSettingCollection> sConfirmDeleteContent("sConfirmDeleteContent", "Are you sure you want to delete this DLC? Game data will be reset.");
}   // namespace f4m_142a43830

// @f4 0x142a43880
// `dynamic initializer for 'sConfirmDisenchant''   menugamesettings.cpp:953
namespace f4m_142a43890 {
// src: PC_PDB_2019 0x142a43890: sConfirmDisenchant. One definition, two functions: its dynamic initializer 0x142a43890 and its atexit
// destructor 0x142bacb70.
SettingT<GameSettingCollection> sConfirmDisenchant("sConfirmDisenchant", "Are you sure you want to destroy this item and learn its enchantment?");
}   // namespace f4m_142a43890

// @f4 0x142a438e0
// `dynamic initializer for 'sConfirmExitWorkshopMessage''   menugamesettings.cpp:846
namespace f4m_142a438f0 {
// src: PC_PDB_2019 0x142a438f0: sConfirmExitWorkshopMessage. One definition, two functions: its dynamic initializer 0x142a438f0 and its atexit
// destructor 0x142bacbb0.
SettingT<GameSettingCollection> sConfirmExitWorkshopMessage("sConfirmExitWorkshopMessage", "Do you want to exit Workshop mode?");
}   // namespace f4m_142a438f0

// @f4 0x142a43940
// `dynamic initializer for 'sConjuration''   menugamesettings.cpp:175
namespace f4m_142a43950 {
// src: PC_PDB_2019 0x142a43950: sConjuration. One definition, two functions: its dynamic initializer 0x142a43950 and its atexit
// destructor 0x142bacbf0.
SettingT<GameSettingCollection> sConjuration("sConjuration", "CONJURATION");
}   // namespace f4m_142a43950

// @f4 0x142a439a0
// `dynamic initializer for 'sConstructibleMenuConfirm''   menugamesettings.cpp:901
namespace f4m_142a439b0 {
// src: PC_PDB_2019 0x142a439b0: sConstructibleMenuConfirm. One definition, two functions: its dynamic initializer 0x142a439b0 and its atexit
// destructor 0x142bacc30.
SettingT<GameSettingCollection> sConstructibleMenuConfirm("sConstructibleMenuConfirm", "Do you want to create this item?");
}   // namespace f4m_142a439b0

// @f4 0x142a43a00
// `dynamic initializer for 'sConstructibleMenuDescription''   menugamesettings.cpp:898
namespace f4m_142a43a10 {
// src: PC_PDB_2019 0x142a43a10: sConstructibleMenuDescription. One definition, two functions: its dynamic initializer 0x142a43a10 and its atexit
// destructor 0x142bacc70.
SettingT<GameSettingCollection> sConstructibleMenuDescription("sConstructibleMenuDescription", "Choose an item to create");
}   // namespace f4m_142a43a10

// @f4 0x142a43a60
// `dynamic initializer for 'sContainerActivate''   menugamesettings.cpp:116
namespace f4m_142a43a70 {
// src: PC_PDB_2019 0x142a43a70: sContainerActivate. One definition, two functions: its dynamic initializer 0x142a43a70 and its atexit
// destructor 0x142baccb0.
SettingT<GameSettingCollection> sContainerActivate("sContainerActivate", "[$OWNER]'s [$CONTAINER]");
}   // namespace f4m_142a43a70

// @f4 0x142a43ac0
// `dynamic initializer for 'sContainerItemsTitle''   menugamesettings.cpp:143
namespace f4m_142a43ad0 {
// src: PC_PDB_2019 0x142a43ad0: sContainerItemsTitle. One definition, two functions: its dynamic initializer 0x142a43ad0 and its atexit
// destructor 0x142baccf0.
SettingT<GameSettingCollection> sContainerItemsTitle("sContainerItemsTitle", "Inventory");
}   // namespace f4m_142a43ad0

// @f4 0x142a43b20
// `dynamic initializer for 'sContainerPlaceChance''   menugamesettings.cpp:142
namespace f4m_142a43b30 {
// src: PC_PDB_2019 0x142a43b30: sContainerPlaceChance. One definition, two functions: its dynamic initializer 0x142a43b30 and its atexit
// destructor 0x142bacd30.
SettingT<GameSettingCollection> sContainerPlaceChance("sContainerPlaceChance", "TO PLACE");
}   // namespace f4m_142a43b30

// @f4 0x142a43b80
// `dynamic initializer for 'sContainerStealChance''   menugamesettings.cpp:141
namespace f4m_142a43b90 {
// src: PC_PDB_2019 0x142a43b90: sContainerStealChance. One definition, two functions: its dynamic initializer 0x142a43b90 and its atexit
// destructor 0x142bacd70.
SettingT<GameSettingCollection> sContainerStealChance("sContainerStealChance", "TO STEAL");
}   // namespace f4m_142a43b90

// @f4 0x142a43be0
// `dynamic initializer for 'sContinue''   menugamesettings.cpp:99
namespace f4m_142a43bf0 {
// src: PC_PDB_2019 0x142a43bf0: sContinue. One definition, two functions: its dynamic initializer 0x142a43bf0 and its atexit
// destructor 0x142bacdb0.
SettingT<GameSettingCollection> sContinue("sContinue", "Continue");
}   // namespace f4m_142a43bf0

// @f4 0x142a43c40
// `dynamic initializer for 'sContractedDisease''   menugamesettings.cpp:814
namespace f4m_142a43c50 {
// src: PC_PDB_2019 0x142a43c50: sContractedDisease. One definition, two functions: its dynamic initializer 0x142a43c50 and its atexit
// destructor 0x142bacdf0.
SettingT<GameSettingCollection> sContractedDisease("sContractedDisease", "You have contracted");
}   // namespace f4m_142a43c50

// @f4 0x142a43ca0
// `dynamic initializer for 'sControllerOption''   menugamesettings.cpp:603
namespace f4m_142a43cb0 {
// src: PC_PDB_2019 0x142a43cb0: sControllerOption. One definition, two functions: its dynamic initializer 0x142a43cb0 and its atexit
// destructor 0x142bace30.
SettingT<GameSettingCollection> sControllerOption("sControllerOption", "Turn off controller in the Controls section of the Settings menu to switch back to Keyboard/Mouse.");
}   // namespace f4m_142a43cb0

// @f4 0x142a43d00
// `dynamic initializer for 'sCorruptContentMessage''   menugamesettings.cpp:705
namespace f4m_142a43d10 {
// src: PC_PDB_2019 0x142a43d10: sCorruptContentMessage. One definition, two functions: its dynamic initializer 0x142a43d10 and its atexit
// destructor 0x142bace70.
SettingT<GameSettingCollection> sCorruptContentMessage("sCorruptContentMessage", "Some of your downloaded content is corrupt and could not be loaded.");
}   // namespace f4m_142a43d10

// @f4 0x142a43d60
// `dynamic initializer for 'sCraft''   menugamesettings.cpp:844
namespace f4m_142a43d70 {
// src: PC_PDB_2019 0x142a43d70: sCraft. One definition, two functions: its dynamic initializer 0x142a43d70 and its atexit
// destructor 0x142baceb0.
SettingT<GameSettingCollection> sCraft("sCraft", "Craft");
}   // namespace f4m_142a43d70

// @f4 0x142a43dc0
// `dynamic initializer for 'sCreate''   menugamesettings.cpp:899
namespace f4m_142a43dd0 {
// src: PC_PDB_2019 0x142a43dd0: sCreate. One definition, two functions: its dynamic initializer 0x142a43dd0 and its atexit
// destructor 0x142bacef0.
SettingT<GameSettingCollection> sCreate("sCreate", "Create");
}   // namespace f4m_142a43dd0

// @f4 0x142a43e20
// `dynamic initializer for 'sCreated''   menugamesettings.cpp:961
namespace f4m_142a43e30 {
// src: PC_PDB_2019 0x142a43e30: sCreated. One definition, two functions: its dynamic initializer 0x142a43e30 and its atexit
// destructor 0x142bacf30.
SettingT<GameSettingCollection> sCreated("sCreated", "Created");
}   // namespace f4m_142a43e30

// @f4 0x142a43e80
// `dynamic initializer for 'sCreatedPoisonNamePrefix''   menugamesettings.cpp:182
namespace f4m_142a43e90 {
// src: PC_PDB_2019 0x142a43e90: sCreatedPoisonNamePrefix. One definition, two functions: its dynamic initializer 0x142a43e90 and its atexit
// destructor 0x142bacf70.
SettingT<GameSettingCollection> sCreatedPoisonNamePrefix("sCreatedPoisonNamePrefix", "Poison of ");
}   // namespace f4m_142a43e90

// @f4 0x142a43ee0
// `dynamic initializer for 'sCreatedPotionNamePrefix''   menugamesettings.cpp:181
namespace f4m_142a43ef0 {
// src: PC_PDB_2019 0x142a43ef0: sCreatedPotionNamePrefix. One definition, two functions: its dynamic initializer 0x142a43ef0 and its atexit
// destructor 0x142bacfb0.
SettingT<GameSettingCollection> sCreatedPotionNamePrefix("sCreatedPotionNamePrefix", "Potion of ");
}   // namespace f4m_142a43ef0

// @f4 0x142a43f40
// `dynamic initializer for 'sCriticalStrike''   menugamesettings.cpp:729
namespace f4m_142a43f50 {
// src: PC_PDB_2019 0x142a43f50: sCriticalStrike. One definition, two functions: its dynamic initializer 0x142a43f50 and its atexit
// destructor 0x142bacff0.
SettingT<GameSettingCollection> sCriticalStrike("sCriticalStrike", "Critical Strike on");
}   // namespace f4m_142a43f50

// @f4 0x142a43fa0
// `dynamic initializer for 'sCurrentLocation''   menugamesettings.cpp:379
namespace f4m_142a43fb0 {
// src: PC_PDB_2019 0x142a43fb0: sCurrentLocation. One definition, two functions: its dynamic initializer 0x142a43fb0 and its atexit
// destructor 0x142bad030.
SettingT<GameSettingCollection> sCurrentLocation("sCurrentLocation", "Current Location");
}   // namespace f4m_142a43fb0

// @f4 0x142a44000
// `dynamic initializer for 'sCurrentObjective''   menugamesettings.cpp:131
namespace f4m_142a44010 {
// src: PC_PDB_2019 0x142a44010: sCurrentObjective. One definition, two functions: its dynamic initializer 0x142a44010 and its atexit
// destructor 0x142bad070.
SettingT<GameSettingCollection> sCurrentObjective("sCurrentObjective", "CURRENT OBJECTIVE");
}   // namespace f4m_142a44010

// @f4 0x142a44060
// `dynamic initializer for 'sCursorFilename''   menugamesettings.cpp:64
namespace f4m_142a44070 {
// src: PC_PDB_2019 0x142a44070: sCursorFilename. One definition, two functions: its dynamic initializer 0x142a44070 and its atexit
// destructor 0x142bad0b0.
SettingT<GameSettingCollection> sCursorFilename("sCursorFilename", "Interface\\Icons\\Misc\\cursor.dds");
}   // namespace f4m_142a44070

// @f4 0x142a440c0
// `dynamic initializer for 'sDaedric''   menugamesettings.cpp:903
namespace f4m_142a440d0 {
// src: PC_PDB_2019 0x142a440d0: sDaedric. One definition, two functions: its dynamic initializer 0x142a440d0 and its atexit
// destructor 0x142bad0f0.
SettingT<GameSettingCollection> sDaedric("sDaedric", "DAEDRIC");
}   // namespace f4m_142a440d0

// @f4 0x142a44120
// `dynamic initializer for 'sDamage''   menugamesettings.cpp:922
namespace f4m_142a44130 {
// src: PC_PDB_2019 0x142a44130: sDamage. One definition, two functions: its dynamic initializer 0x142a44130 and its atexit
// destructor 0x142bad130.
SettingT<GameSettingCollection> sDamage("sDamage", "Damage");
}   // namespace f4m_142a44130

// @f4 0x142a44180
// `dynamic initializer for 'sDefaultMessage''   menugamesettings.cpp:102
namespace f4m_142a44190 {
// src: PC_PDB_2019 0x142a44190: sDefaultMessage. One definition, two functions: its dynamic initializer 0x142a44190 and its atexit
// destructor 0x142bad170.
SettingT<GameSettingCollection> sDefaultMessage("sDefaultMessage", "DEFAULT MESSAGE TEXT");
}   // namespace f4m_142a44190

// @f4 0x142a441e0
// `dynamic initializer for 'sDefaultPlayerName''   menugamesettings.cpp:530
namespace f4m_142a441f0 {
// src: PC_PDB_2019 0x142a441f0: sDefaultPlayerName. One definition, two functions: its dynamic initializer 0x142a441f0 and its atexit
// destructor 0x142bad1b0.
SettingT<GameSettingCollection> sDefaultPlayerName("sDefaultPlayerName", "Player Name");
}   // namespace f4m_142a441f0

// @f4 0x142a44240
// `dynamic initializer for 'sDeleteSaveGame''   menugamesettings.cpp:684
namespace f4m_142a44250 {
// src: PC_PDB_2019 0x142a44250: sDeleteSaveGame. One definition, two functions: its dynamic initializer 0x142a44250 and its atexit
// destructor 0x142bad1f0.
SettingT<GameSettingCollection> sDeleteSaveGame("sDeleteSaveGame", "Are you sure you want to delete this save game?");
}   // namespace f4m_142a44250

// @f4 0x142a442a0
// `dynamic initializer for 'sDeleteSuccessful''   menugamesettings.cpp:700
namespace f4m_142a442b0 {
// src: PC_PDB_2019 0x142a442b0: sDeleteSuccessful. One definition, two functions: its dynamic initializer 0x142a442b0 and its atexit
// destructor 0x142bad230.
SettingT<GameSettingCollection> sDeleteSuccessful("sDeleteSuccessful", "Save game deleted.");
}   // namespace f4m_142a442b0

// @f4 0x142a44300
// `dynamic initializer for 'sDestruction''   menugamesettings.cpp:174
namespace f4m_142a44310 {
// src: PC_PDB_2019 0x142a44310: sDestruction. One definition, two functions: its dynamic initializer 0x142a44310 and its atexit
// destructor 0x142bad270.
SettingT<GameSettingCollection> sDestruction("sDestruction", "DESTRUCTION");
}   // namespace f4m_142a44310

// @f4 0x142a44360
// `dynamic initializer for 'sDeviceRemoved''   menugamesettings.cpp:701
namespace f4m_142a44370 {
// src: PC_PDB_2019 0x142a44370: sDeviceRemoved. One definition, two functions: its dynamic initializer 0x142a44370 and its atexit
// destructor 0x142bad2b0.
SettingT<GameSettingCollection> sDeviceRemoved("sDeviceRemoved", "The save device you selected is no longer available.  You will need to select a new device the next time you save.  Until then, Autosave is disabled.");
}   // namespace f4m_142a44370

// @f4 0x142a443c0
// `dynamic initializer for 'sDialogResponseNegative''   menugamesettings.cpp:194
namespace f4m_142a443d0 {
// src: PC_PDB_2019 0x142a443d0: sDialogResponseNegative. One definition, two functions: its dynamic initializer 0x142a443d0 and its atexit
// destructor 0x142bad2f0.
SettingT<GameSettingCollection> sDialogResponseNegative("sDialogResponseNegative", "Negative");
}   // namespace f4m_142a443d0

// @f4 0x142a44420
// `dynamic initializer for 'sDialogResponseNeutral''   menugamesettings.cpp:195
namespace f4m_142a44430 {
// src: PC_PDB_2019 0x142a44430: sDialogResponseNeutral. One definition, two functions: its dynamic initializer 0x142a44430 and its atexit
// destructor 0x142bad330.
SettingT<GameSettingCollection> sDialogResponseNeutral("sDialogResponseNeutral", "Neutral");
}   // namespace f4m_142a44430

// @f4 0x142a44480
// `dynamic initializer for 'sDialogResponsePositive''   menugamesettings.cpp:193
namespace f4m_142a44490 {
// src: PC_PDB_2019 0x142a44490: sDialogResponsePositive. One definition, two functions: its dynamic initializer 0x142a44490 and its atexit
// destructor 0x142bad370.
SettingT<GameSettingCollection> sDialogResponsePositive("sDialogResponsePositive", "Positive");
}   // namespace f4m_142a44490

// @f4 0x142a444e0
// `dynamic initializer for 'sDialogResponseQuestion''   menugamesettings.cpp:196
namespace f4m_142a444f0 {
// src: PC_PDB_2019 0x142a444f0: sDialogResponseQuestion. One definition, two functions: its dynamic initializer 0x142a444f0 and its atexit
// destructor 0x142bad3b0.
SettingT<GameSettingCollection> sDialogResponseQuestion("sDialogResponseQuestion", "Question");
}   // namespace f4m_142a444f0

// @f4 0x142a44540
// `dynamic initializer for 'sDisableHelp''   menugamesettings.cpp:321
namespace f4m_142a44550 {
// src: PC_PDB_2019 0x142a44550: sDisableHelp. One definition, two functions: its dynamic initializer 0x142a44550 and its atexit
// destructor 0x142bad3f0.
SettingT<GameSettingCollection> sDisableHelp("sDisableHelp", "Disable Help");
}   // namespace f4m_142a44550

// @f4 0x142a445a0
// `dynamic initializer for 'sDisableXBoxController''   menugamesettings.cpp:604
namespace f4m_142a445b0 {
// src: PC_PDB_2019 0x142a445b0: sDisableXBoxController. One definition, two functions: its dynamic initializer 0x142a445b0 and its atexit
// destructor 0x142bad430.
SettingT<GameSettingCollection> sDisableXBoxController("sDisableXBoxController", "Please connect a controller to continue.");
}   // namespace f4m_142a445b0

// @f4 0x142a44600
// `dynamic initializer for 'sDisarm''   menugamesettings.cpp:226
namespace f4m_142a44610 {
// src: PC_PDB_2019 0x142a44610: sDisarm. One definition, two functions: its dynamic initializer 0x142a44610 and its atexit
// destructor 0x142bad470.
SettingT<GameSettingCollection> sDisarm("sDisram", "Disarm");
}   // namespace f4m_142a44610

// @f4 0x142a44660
// `dynamic initializer for 'sDiscoveredEffects''   menugamesettings.cpp:963
namespace f4m_142a44670 {
// src: PC_PDB_2019 0x142a44670: sDiscoveredEffects. One definition, two functions: its dynamic initializer 0x142a44670 and its atexit
// destructor 0x142bad4b0.
SettingT<GameSettingCollection> sDiscoveredEffects("sDiscoveredEffects", "Discovered effects");
}   // namespace f4m_142a44670

// @f4 0x142a446c0
// `dynamic initializer for 'sDiscoveredIngredientEffectEating''   menugamesettings.cpp:348
namespace f4m_142a446d0 {
// src: PC_PDB_2019 0x142a446d0: sDiscoveredIngredientEffectEating. One definition, two functions: its dynamic initializer 0x142a446d0 and its atexit
// destructor 0x142bad4f0.
SettingT<GameSettingCollection> sDiscoveredIngredientEffectEating("sDiscoveredIngredientEffectEating", "%s discovered from %s");
}   // namespace f4m_142a446d0

// @f4 0x142a44720
// `dynamic initializer for 'sDiscoveredText''   menugamesettings.cpp:790
namespace f4m_142a44730 {
// src: PC_PDB_2019 0x142a44730: sDiscoveredText. One definition, two functions: its dynamic initializer 0x142a44730 and its atexit
// destructor 0x142bad530.
SettingT<GameSettingCollection> sDiscoveredText("sDiscoveredText", "Discovered");
}   // namespace f4m_142a44730

// @f4 0x142a44780
// `dynamic initializer for 'sDisenchant''   menugamesettings.cpp:954
namespace f4m_142a44790 {
// src: PC_PDB_2019 0x142a44790: sDisenchant. One definition, two functions: its dynamic initializer 0x142a44790 and its atexit
// destructor 0x142bad570.
SettingT<GameSettingCollection> sDisenchant("sDisenchant", "Disenchant");
}   // namespace f4m_142a44790

// @f4 0x142a447e0
// `dynamic initializer for 'sDone''   menugamesettings.cpp:81
namespace f4m_142a447f0 {
// src: PC_PDB_2019 0x142a447f0: sDone. One definition, two functions: its dynamic initializer 0x142a447f0 and its atexit
// destructor 0x142bad5b0.
SettingT<GameSettingCollection> sDone("sDone", "Done");
}   // namespace f4m_142a447f0

// @f4 0x142a44840
// `dynamic initializer for 'sDragon''   menugamesettings.cpp:904
namespace f4m_142a44850 {
// src: PC_PDB_2019 0x142a44850: sDragon. One definition, two functions: its dynamic initializer 0x142a44850 and its atexit
// destructor 0x142bad5f0.
SettingT<GameSettingCollection> sDragon("sDragon", "DRAGON");
}   // namespace f4m_142a44850

// @f4 0x142a448a0
// `dynamic initializer for 'sDraugr''   menugamesettings.cpp:916
namespace f4m_142a448b0 {
// src: PC_PDB_2019 0x142a448b0: sDraugr. One definition, two functions: its dynamic initializer 0x142a448b0 and its atexit
// destructor 0x142bad630.
SettingT<GameSettingCollection> sDraugr("sDraugr", "DRAUGR");
}   // namespace f4m_142a448b0

// @f4 0x142a44900
// `dynamic initializer for 'sDropQuestItemWarning''   menugamesettings.cpp:577
namespace f4m_142a44910 {
// src: PC_PDB_2019 0x142a44910: sDropQuestItemWarning. One definition, two functions: its dynamic initializer 0x142a44910 and its atexit
// destructor 0x142bad670.
SettingT<GameSettingCollection> sDropQuestItemWarning("sDropQuestItemWarning", "You cannot remove Quest Items from your Inventory.");
}   // namespace f4m_142a44910

// @f4 0x142a44960
// `dynamic initializer for 'sDungeonCleared''   menugamesettings.cpp:820
namespace f4m_142a44970 {
// src: PC_PDB_2019 0x142a44970: sDungeonCleared. One definition, two functions: its dynamic initializer 0x142a44970 and its atexit
// destructor 0x142bad6b0.
SettingT<GameSettingCollection> sDungeonCleared("sDungeonCleared", "Dungeon Cleared!");
}   // namespace f4m_142a44970

// @f4 0x142a449c0
// `dynamic initializer for 'sDurationText''   menugamesettings.cpp:736
namespace f4m_142a449d0 {
// src: PC_PDB_2019 0x142a449d0: sDurationText. One definition, two functions: its dynamic initializer 0x142a449d0 and its atexit
// destructor 0x142bad6f0.
SettingT<GameSettingCollection> sDurationText("sDurationText", "Duration");
}   // namespace f4m_142a449d0

// @f4 0x142a44a20
// `dynamic initializer for 'sDwarven''   menugamesettings.cpp:905
namespace f4m_142a44a30 {
// src: PC_PDB_2019 0x142a44a30: sDwarven. One definition, two functions: its dynamic initializer 0x142a44a30 and its atexit
// destructor 0x142bad730.
SettingT<GameSettingCollection> sDwarven("sDwarven", "DWARVEN");
}   // namespace f4m_142a44a30

// @f4 0x142a44a80
// `dynamic initializer for 'sEbony''   menugamesettings.cpp:906
namespace f4m_142a44a90 {
// src: PC_PDB_2019 0x142a44a90: sEbony. One definition, two functions: its dynamic initializer 0x142a44a90 and its atexit
// destructor 0x142bad770.
SettingT<GameSettingCollection> sEbony("sEbony", "EBONY");
}   // namespace f4m_142a44a90

// @f4 0x142a44ae0
// `dynamic initializer for 'sEffectAlreadyAdded''   menugamesettings.cpp:743
namespace f4m_142a44af0 {
// src: PC_PDB_2019 0x142a44af0: sEffectAlreadyAdded. One definition, two functions: its dynamic initializer 0x142a44af0 and its atexit
// destructor 0x142bad7b0.
SettingT<GameSettingCollection> sEffectAlreadyAdded("sEffectAlreadyAdded", "Effect has already been added.  Edit the effect instead.");
}   // namespace f4m_142a44af0

// @f4 0x142a44b40
// `dynamic initializer for 'sEffectsListDisplayHour''   menugamesettings.cpp:346
namespace f4m_142a44b50 {
// src: PC_PDB_2019 0x142a44b50: sEffectsListDisplayHour. One definition, two functions: its dynamic initializer 0x142a44b50 and its atexit
// destructor 0x142bad7f0.
SettingT<GameSettingCollection> sEffectsListDisplayHour("sEffectsListDisplayHour", "hour");
}   // namespace f4m_142a44b50

// @f4 0x142a44ba0
// `dynamic initializer for 'sEffectsListDisplayHours''   menugamesettings.cpp:343
namespace f4m_142a44bb0 {
// src: PC_PDB_2019 0x142a44bb0: sEffectsListDisplayHours. One definition, two functions: its dynamic initializer 0x142a44bb0 and its atexit
// destructor 0x142bad830.
SettingT<GameSettingCollection> sEffectsListDisplayHours("sEffectsListDisplayHours", "hours");
}   // namespace f4m_142a44bb0

// @f4 0x142a44c00
// `dynamic initializer for 'sEffectsListDisplayMin''   menugamesettings.cpp:345
namespace f4m_142a44c10 {
// src: PC_PDB_2019 0x142a44c10: sEffectsListDisplayMin. One definition, two functions: its dynamic initializer 0x142a44c10 and its atexit
// destructor 0x142bad870.
SettingT<GameSettingCollection> sEffectsListDisplayMin("sEffectsListDisplayMin", "min");
}   // namespace f4m_142a44c10

// @f4 0x142a44c60
// `dynamic initializer for 'sEffectsListDisplayMins''   menugamesettings.cpp:342
namespace f4m_142a44c70 {
// src: PC_PDB_2019 0x142a44c70: sEffectsListDisplayMins. One definition, two functions: its dynamic initializer 0x142a44c70 and its atexit
// destructor 0x142bad8b0.
SettingT<GameSettingCollection> sEffectsListDisplayMins("sEffectsListDisplayMins", "mins");
}   // namespace f4m_142a44c70

// @f4 0x142a44cc0
// `dynamic initializer for 'sEffectsListDisplaySec''   menugamesettings.cpp:344
namespace f4m_142a44cd0 {
// src: PC_PDB_2019 0x142a44cd0: sEffectsListDisplaySec. One definition, two functions: its dynamic initializer 0x142a44cd0 and its atexit
// destructor 0x142bad8f0.
SettingT<GameSettingCollection> sEffectsListDisplaySec("sEffectsListDisplaySec", "sec");
}   // namespace f4m_142a44cd0

// @f4 0x142a44d20
// `dynamic initializer for 'sEffectsListDisplaySecs''   menugamesettings.cpp:340
namespace f4m_142a44d30 {
// src: PC_PDB_2019 0x142a44d30: sEffectsListDisplaySecs. One definition, two functions: its dynamic initializer 0x142a44d30 and its atexit
// destructor 0x142bad930.
SettingT<GameSettingCollection> sEffectsListDisplaySecs("sEffectsListDisplaySecs", "secs");
}   // namespace f4m_142a44d30

// @f4 0x142a44d80
// `dynamic initializer for 'sEffectsListDisplaySecsShort''   menugamesettings.cpp:341
namespace f4m_142a44d90 {
// src: PC_PDB_2019 0x142a44d90: sEffectsListDisplaySecsShort. One definition, two functions: its dynamic initializer 0x142a44d90 and its atexit
// destructor 0x142bad970.
SettingT<GameSettingCollection> sEffectsListDisplaySecsShort("sEffectsListDisplaySecsShort", "s");
}   // namespace f4m_142a44d90

// @f4 0x142a44de0
// `dynamic initializer for 'sEjectTape''   menugamesettings.cpp:642
namespace f4m_142a44df0 {
// src: PC_PDB_2019 0x142a44df0: sEjectTape. One definition, two functions: its dynamic initializer 0x142a44df0 and its atexit
// destructor 0x142bad9b0.
SettingT<GameSettingCollection> sEjectTape("sEjectTape", "Eject Holotape");
}   // namespace f4m_142a44df0

// @f4 0x142a44e40
// `dynamic initializer for 'sElven''   menugamesettings.cpp:908
namespace f4m_142a44e50 {
// src: PC_PDB_2019 0x142a44e50: sElven. One definition, two functions: its dynamic initializer 0x142a44e50 and its atexit
// destructor 0x142bad9f0.
SettingT<GameSettingCollection> sElven("sElven", "ELVEN");
}   // namespace f4m_142a44e50

// @f4 0x142a44ea0
// `dynamic initializer for 'sEmpty''   menugamesettings.cpp:114
namespace f4m_142a44eb0 {
// src: PC_PDB_2019 0x142a44eb0: sEmpty. One definition, two functions: its dynamic initializer 0x142a44eb0 and its atexit
// destructor 0x142bada30.
SettingT<GameSettingCollection> sEmpty("sEmpty", "Empty");
}   // namespace f4m_142a44eb0

// @f4 0x142a44f00
// `dynamic initializer for 'sEnableHelp''   menugamesettings.cpp:322
namespace f4m_142a44f10 {
// src: PC_PDB_2019 0x142a44f10: sEnableHelp. One definition, two functions: its dynamic initializer 0x142a44f10 and its atexit
// destructor 0x142bada70.
SettingT<GameSettingCollection> sEnableHelp("sEnableHelp", "Enable Help");
}   // namespace f4m_142a44f10

// @f4 0x142a44f60
// `dynamic initializer for 'sEnchantArmorIncompatible''   menugamesettings.cpp:958
namespace f4m_142a44f70 {
// src: PC_PDB_2019 0x142a44f70: sEnchantArmorIncompatible. One definition, two functions: its dynamic initializer 0x142a44f70 and its atexit
// destructor 0x142badab0.
SettingT<GameSettingCollection> sEnchantArmorIncompatible("sEnchantArmorIncompatible", "Chosen enchantment cannot be applied to this item");
}   // namespace f4m_142a44f70

// @f4 0x142a44fc0
// `dynamic initializer for 'sEnchantDeconstructMenuDescription''   menugamesettings.cpp:952
namespace f4m_142a44fd0 {
// src: PC_PDB_2019 0x142a44fd0: sEnchantDeconstructMenuDescription. One definition, two functions: its dynamic initializer 0x142a44fd0 and its atexit
// destructor 0x142badaf0.
SettingT<GameSettingCollection> sEnchantDeconstructMenuDescription("sEnchantDeconstructMenuDescription", "Choose an item to destroy and learn its effects");
}   // namespace f4m_142a44fd0

// @f4 0x142a45020
// `dynamic initializer for 'sEnchantInsufficientCharge''   menugamesettings.cpp:957
namespace f4m_142a45030 {
// src: PC_PDB_2019 0x142a45030: sEnchantInsufficientCharge. One definition, two functions: its dynamic initializer 0x142a45030 and its atexit
// destructor 0x142badb30.
SettingT<GameSettingCollection> sEnchantInsufficientCharge("sEnchantInsufficientCharge", "Insufficient charge for enchantment");
}   // namespace f4m_142a45030

// @f4 0x142a45080
// `dynamic initializer for 'sEnchantItem''   menugamesettings.cpp:946
namespace f4m_142a45090 {
// src: PC_PDB_2019 0x142a45090: sEnchantItem. One definition, two functions: its dynamic initializer 0x142a45090 and its atexit
// destructor 0x142badb70.
SettingT<GameSettingCollection> sEnchantItem("sEnchantItem", "Enchant item?");
}   // namespace f4m_142a45090

// @f4 0x142a450e0
// `dynamic initializer for 'sEnchantMenuDescription''   menugamesettings.cpp:940
namespace f4m_142a450f0 {
// src: PC_PDB_2019 0x142a450f0: sEnchantMenuDescription. One definition, two functions: its dynamic initializer 0x142a450f0 and its atexit
// destructor 0x142badbb0.
SettingT<GameSettingCollection> sEnchantMenuDescription("sEnchantMenuDescription", "Choose an item to destroy and learn its Enchantment, or combine an Item, Enchantment, and Soul Gem to create magic items");
}   // namespace f4m_142a450f0

// @f4 0x142a45140
// `dynamic initializer for 'sEnchantMustChooseItems''   menugamesettings.cpp:956
namespace f4m_142a45150 {
// src: PC_PDB_2019 0x142a45150: sEnchantMustChooseItems. One definition, two functions: its dynamic initializer 0x142a45150 and its atexit
// destructor 0x142badbf0.
SettingT<GameSettingCollection> sEnchantMustChooseItems("sEnchantMustChooseItems", "Choose an item, enchantment, and soul gem");
}   // namespace f4m_142a45150

// @f4 0x142a451a0
// `dynamic initializer for 'sEnchanting''   menugamesettings.cpp:939
namespace f4m_142a451b0 {
// src: PC_PDB_2019 0x142a451b0: sEnchanting. One definition, two functions: its dynamic initializer 0x142a451b0 and its atexit
// destructor 0x142badc30.
SettingT<GameSettingCollection> sEnchanting("sEnchanting", "Enchanting");
}   // namespace f4m_142a451b0

// @f4 0x142a45200
// `dynamic initializer for 'sEnchantment''   menugamesettings.cpp:942
namespace f4m_142a45210 {
// src: PC_PDB_2019 0x142a45210: sEnchantment. One definition, two functions: its dynamic initializer 0x142a45210 and its atexit
// destructor 0x142badc70.
SettingT<GameSettingCollection> sEnchantment("sEnchantment", "Enchantment");
}   // namespace f4m_142a45210

// @f4 0x142a45260
// `dynamic initializer for 'sEnchantmentKnown''   menugamesettings.cpp:955
namespace f4m_142a45270 {
// src: PC_PDB_2019 0x142a45270: sEnchantmentKnown. One definition, two functions: its dynamic initializer 0x142a45270 and its atexit
// destructor 0x142badcb0.
SettingT<GameSettingCollection> sEnchantmentKnown("sEnchantmentKnown", "The enchantment on this item is already known");
}   // namespace f4m_142a45270

// @f4 0x142a452c0
// `dynamic initializer for 'sEnchantmentsLearned''   menugamesettings.cpp:951
namespace f4m_142a452d0 {
// src: PC_PDB_2019 0x142a452d0: sEnchantmentsLearned. One definition, two functions: its dynamic initializer 0x142a452d0 and its atexit
// destructor 0x142badcf0.
SettingT<GameSettingCollection> sEnchantmentsLearned("sEnchantmentsLearned", "You learned the %s enchantment from destroying this item.");
}   // namespace f4m_142a452d0

// @f4 0x142a45320
// `dynamic initializer for 'sEnterItemName''   menugamesettings.cpp:948
namespace f4m_142a45330 {
// src: PC_PDB_2019 0x142a45330: sEnterItemName. One definition, two functions: its dynamic initializer 0x142a45330 and its atexit
// destructor 0x142badd30.
SettingT<GameSettingCollection> sEnterItemName("sEnterItemName", "Enter Item Name");
}   // namespace f4m_142a45330

// @f4 0x142a45380
// `dynamic initializer for 'sEnterName''   menugamesettings.cpp:110
namespace f4m_142a45390 {
// src: PC_PDB_2019 0x142a45390: sEnterName. One definition, two functions: its dynamic initializer 0x142a45390 and its atexit
// destructor 0x142badd70.
SettingT<GameSettingCollection> sEnterName("sEnterName", "Enter character name.");
}   // namespace f4m_142a45390

// @f4 0x142a453e0
// `dynamic initializer for 'sEnterNameGeneric''   menugamesettings.cpp:112
namespace f4m_142a453f0 {
// src: PC_PDB_2019 0x142a453f0: sEnterNameGeneric. One definition, two functions: its dynamic initializer 0x142a453f0 and its atexit
// destructor 0x142baddb0.
SettingT<GameSettingCollection> sEnterNameGeneric("sEnterNameGeneric", "Enter name.");
}   // namespace f4m_142a453f0

// @f4 0x142a45440
// `dynamic initializer for 'sEquipItemOnPlayer''   menugamesettings.cpp:89
namespace f4m_142a45450 {
// src: PC_PDB_2019 0x142a45450: sEquipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a45450 and its atexit
// destructor 0x142baddf0.
SettingT<GameSettingCollection> sEquipItemOnPlayer("sEquipItemOnPlayer", "was equipped.");
}   // namespace f4m_142a45450

// @f4 0x142a454a0
// `dynamic initializer for 'sEssentialCharacterDown''   menugamesettings.cpp:721
namespace f4m_142a454b0 {
// src: PC_PDB_2019 0x142a454b0: sEssentialCharacterDown. One definition, two functions: its dynamic initializer 0x142a454b0 and its atexit
// destructor 0x142bade30.
SettingT<GameSettingCollection> sEssentialCharacterDown("sEssentialCharacterDown", "is unconscious.");
}   // namespace f4m_142a454b0

// @f4 0x142a45500
// `dynamic initializer for 'sExit''   menugamesettings.cpp:105
namespace f4m_142a45510 {
// src: PC_PDB_2019 0x142a45510: sExit. One definition, two functions: its dynamic initializer 0x142a45510 and its atexit
// destructor 0x142bade70.
SettingT<GameSettingCollection> sExit("sExit", "Exit");
}   // namespace f4m_142a45510

// @f4 0x142a45560
// `dynamic initializer for 'sExitWorkbenchMenu''   menugamesettings.cpp:1121
namespace f4m_142a45570 {
// src: PC_PDB_2019 0x142a45570: sExitWorkbenchMenu. One definition, two functions: its dynamic initializer 0x142a45570 and its atexit
// destructor 0x142badeb0.
SettingT<GameSettingCollection> sExitWorkbenchMenu("sExitWorkbenchMenu", "Exit Workbench?");
}   // namespace f4m_142a45570

// @f4 0x142a455c0
// `dynamic initializer for 'sExitsaveAbbrev''   menugamesettings.cpp:529
namespace f4m_142a455d0 {
// src: PC_PDB_2019 0x142a455d0: sExitsaveAbbrev. One definition, two functions: its dynamic initializer 0x142a455d0 and its atexit
// destructor 0x142badef0.
SettingT<GameSettingCollection> sExitsaveAbbrev("sExitsaveAbbrev", "EXIT");
}   // namespace f4m_142a455d0

// @f4 0x142a45620
// `dynamic initializer for 'sExpert''   menugamesettings.cpp:978
namespace f4m_142a45630 {
// src: PC_PDB_2019 0x142a45630: sExpert. One definition, two functions: its dynamic initializer 0x142a45630 and its atexit
// destructor 0x142badf30.
SettingT<GameSettingCollection> sExpert("sExpert", "Expert");
}   // namespace f4m_142a45630

// @f4 0x142a45680
// `dynamic initializer for 'sExpertDisplayName''   menugamesettings.cpp:984
namespace f4m_142a45690 {
// src: PC_PDB_2019 0x142a45690: sExpertDisplayName. One definition, two functions: its dynamic initializer 0x142a45690 and its atexit
// destructor 0x142badf70.
SettingT<GameSettingCollection> sExpertDisplayName("sExpertDisplayName", "Expert");
}   // namespace f4m_142a45690

// @f4 0x142a456e0
// `dynamic initializer for 'sFailedActivation''   menugamesettings.cpp:107
namespace f4m_142a456f0 {
// src: PC_PDB_2019 0x142a456f0: sFailedActivation. One definition, two functions: its dynamic initializer 0x142a456f0 and its atexit
// destructor 0x142badfb0.
SettingT<GameSettingCollection> sFailedActivation("sFailedActivation", "This object cannot be activated right now.");
}   // namespace f4m_142a456f0

// @f4 0x142a45740
// `dynamic initializer for 'sFalmer''   menugamesettings.cpp:909
namespace f4m_142a45750 {
// src: PC_PDB_2019 0x142a45750: sFalmer. One definition, two functions: its dynamic initializer 0x142a45750 and its atexit
// destructor 0x142badff0.
SettingT<GameSettingCollection> sFalmer("sFalmer", "FALMER");
}   // namespace f4m_142a45750

// @f4 0x142a457a0
// `dynamic initializer for 'sFastTravelNoTravelHealthDamage''   menugamesettings.cpp:781
namespace f4m_142a457b0 {
// src: PC_PDB_2019 0x142a457b0: sFastTravelNoTravelHealthDamage. One definition, two functions: its dynamic initializer 0x142a457b0 and its atexit
// destructor 0x142bae030.
SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage("sFastTravelNoTravelHealthDamage", "You can't fast travel while taking health damage");
}   // namespace f4m_142a457b0

// @f4 0x142a45800
// `dynamic initializer for 'sFatigueWarningString''   menugamesettings.cpp:266
namespace f4m_142a45810 {
// src: PC_PDB_2019 0x142a45810: sFatigueWarningString. One definition, two functions: its dynamic initializer 0x142a45810 and its atexit
// destructor 0x142bae070.
SettingT<GameSettingCollection> sFatigueWarningString("sFatigueWarningString", "+FATIGUE");
}   // namespace f4m_142a45810

// @f4 0x142a45860
// `dynamic initializer for 'sFavoriteComponents''   menugamesettings.cpp:892
namespace f4m_142a45870 {
// src: PC_PDB_2019 0x142a45870: sFavoriteComponents. One definition, two functions: its dynamic initializer 0x142a45870 and its atexit
// destructor 0x142bae0b0.
SettingT<GameSettingCollection> sFavoriteComponents("sFavoriteComponents", "TAG FOR SEARCH");
}   // namespace f4m_142a45870

// @f4 0x142a458c0
// `dynamic initializer for 'sFavorites''   menugamesettings.cpp:170
namespace f4m_142a458d0 {
// src: PC_PDB_2019 0x142a458d0: sFavorites. One definition, two functions: its dynamic initializer 0x142a458d0 and its atexit
// destructor 0x142bae0f0.
SettingT<GameSettingCollection> sFavorites("sFavorites", "FAVORITES");
}   // namespace f4m_142a458d0

// @f4 0x142a45920
// `dynamic initializer for 'sFileNotFound''   menugamesettings.cpp:693
namespace f4m_142a45930 {
// src: PC_PDB_2019 0x142a45930: sFileNotFound. One definition, two functions: its dynamic initializer 0x142a45930 and its atexit
// destructor 0x142bae130.
SettingT<GameSettingCollection> sFileNotFound("sFileNotFound", "File does not exist");
}   // namespace f4m_142a45930

// @f4 0x142a45980
// `dynamic initializer for 'sFindingContentMessage''   menugamesettings.cpp:710
namespace f4m_142a45990 {
// src: PC_PDB_2019 0x142a45990: sFindingContentMessage. One definition, two functions: its dynamic initializer 0x142a45990 and its atexit
// destructor 0x142bae170.
SettingT<GameSettingCollection> sFindingContentMessage("sFindingContentMessage", "Looking for content.  Please wait.");
}   // namespace f4m_142a45990

// @f4 0x142a459e0
// `dynamic initializer for 'sFood''   menugamesettings.cpp:163
namespace f4m_142a459f0 {
// src: PC_PDB_2019 0x142a459f0: sFood. One definition, two functions: its dynamic initializer 0x142a459f0 and its atexit
// destructor 0x142bae1b0.
SettingT<GameSettingCollection> sFood("sFood", "FOOD");
}   // namespace f4m_142a459f0

// @f4 0x142a45a40
// `dynamic initializer for 'sFor''   menugamesettings.cpp:73
namespace f4m_142a45a50 {
// src: PC_PDB_2019 0x142a45a50: sFor. One definition, two functions: its dynamic initializer 0x142a45a50 and its atexit
// destructor 0x142bae1f0.
SettingT<GameSettingCollection> sFor("sFor", "for");
}   // namespace f4m_142a45a50

// @f4 0x142a45aa0
// `dynamic initializer for 'sFullHealth''   menugamesettings.cpp:201
namespace f4m_142a45ab0 {
// src: PC_PDB_2019 0x142a45ab0: sFullHealth. One definition, two functions: its dynamic initializer 0x142a45ab0 and its atexit
// destructor 0x142bae230.
SettingT<GameSettingCollection> sFullHealth("sFullHealth", "You are already at full health.");
}   // namespace f4m_142a45ab0

// @f4 0x142a45b00
// `dynamic initializer for 'sFurnitureSleep''   menugamesettings.cpp:217
namespace f4m_142a45b10 {
// src: PC_PDB_2019 0x142a45b10: sFurnitureSleep. One definition, two functions: its dynamic initializer 0x142a45b10 and its atexit
// destructor 0x142bae270.
SettingT<GameSettingCollection> sFurnitureSleep("sFurnitureSleep", "Sleep");
}   // namespace f4m_142a45b10

// @f4 0x142a45b60
// `dynamic initializer for 'sGlass''   menugamesettings.cpp:910
namespace f4m_142a45b70 {
// src: PC_PDB_2019 0x142a45b70: sGlass. One definition, two functions: its dynamic initializer 0x142a45b70 and its atexit
// destructor 0x142bae2b0.
SettingT<GameSettingCollection> sGlass("sGlass", "GLASS");
}   // namespace f4m_142a45b70

// @f4 0x142a45bc0
// `dynamic initializer for 'sGold''   menugamesettings.cpp:75
namespace f4m_142a45bd0 {
// src: PC_PDB_2019 0x142a45bd0: sGold. One definition, two functions: its dynamic initializer 0x142a45bd0 and its atexit
// destructor 0x142bae2f0.
SettingT<GameSettingCollection> sGold("sGold", "gold");
}   // namespace f4m_142a45bd0

// @f4 0x142a45c20
// `dynamic initializer for 'sGotAwayWithStealing''   menugamesettings.cpp:765
namespace f4m_142a45c30 {
// src: PC_PDB_2019 0x142a45c30: sGotAwayWithStealing. One definition, two functions: its dynamic initializer 0x142a45c30 and its atexit
// destructor 0x142bae330.
SettingT<GameSettingCollection> sGotAwayWithStealing("sGotAwayWithStealing", "got away with stealing");
}   // namespace f4m_142a45c30

// @f4 0x142a45c80
// `dynamic initializer for 'sHUDArmorRating''   menugamesettings.cpp:235
namespace f4m_142a45c90 {
// src: PC_PDB_2019 0x142a45c90: sHUDArmorRating. One definition, two functions: its dynamic initializer 0x142a45c90 and its atexit
// destructor 0x142bae370.
SettingT<GameSettingCollection> sHUDArmorRating("sHUDArmorRating", "ARMOR RATING");
}   // namespace f4m_142a45c90

// @f4 0x142a45ce0
// `dynamic initializer for 'sHUDCommandAssign''   menugamesettings.cpp:254
namespace f4m_142a45cf0 {
// src: PC_PDB_2019 0x142a45cf0: sHUDCommandAssign. One definition, two functions: its dynamic initializer 0x142a45cf0 and its atexit
// destructor 0x142bae3b0.
SettingT<GameSettingCollection> sHUDCommandAssign("sHUDCommandAssign", "Assign");
}   // namespace f4m_142a45cf0

// @f4 0x142a45d40
// `dynamic initializer for 'sHUDCommandAttack''   menugamesettings.cpp:250
namespace f4m_142a45d50 {
// src: PC_PDB_2019 0x142a45d50: sHUDCommandAttack. One definition, two functions: its dynamic initializer 0x142a45d50 and its atexit
// destructor 0x142bae3f0.
SettingT<GameSettingCollection> sHUDCommandAttack("sHUDCommandAttack", "Attack");
}   // namespace f4m_142a45d50

// @f4 0x142a45da0
// `dynamic initializer for 'sHUDCommandCall''   menugamesettings.cpp:245
namespace f4m_142a45db0 {
// src: PC_PDB_2019 0x142a45db0: sHUDCommandCall. One definition, two functions: its dynamic initializer 0x142a45db0 and its atexit
// destructor 0x142bae430.
SettingT<GameSettingCollection> sHUDCommandCall("sHUDCommandCall", "Command");
}   // namespace f4m_142a45db0

// @f4 0x142a45e00
// `dynamic initializer for 'sHUDCommandDrink''   menugamesettings.cpp:244
namespace f4m_142a45e10 {
// src: PC_PDB_2019 0x142a45e10: sHUDCommandDrink. One definition, two functions: its dynamic initializer 0x142a45e10 and its atexit
// destructor 0x142bae470.
SettingT<GameSettingCollection> sHUDCommandDrink("sHUDCommandDrink", "Drink Water");
}   // namespace f4m_142a45e10

// @f4 0x142a45e60
// `dynamic initializer for 'sHUDCommandEnter''   menugamesettings.cpp:256
namespace f4m_142a45e70 {
// src: PC_PDB_2019 0x142a45e70: sHUDCommandEnter. One definition, two functions: its dynamic initializer 0x142a45e70 and its atexit
// destructor 0x142bae4b0.
SettingT<GameSettingCollection> sHUDCommandEnter("sHUDCommandEnter", "Enter");
}   // namespace f4m_142a45e70

// @f4 0x142a45ec0
// `dynamic initializer for 'sHUDCommandFollow''   menugamesettings.cpp:247
namespace f4m_142a45ed0 {
// src: PC_PDB_2019 0x142a45ed0: sHUDCommandFollow. One definition, two functions: its dynamic initializer 0x142a45ed0 and its atexit
// destructor 0x142bae4f0.
SettingT<GameSettingCollection> sHUDCommandFollow("sHUDCommandFollow", "Follow");
}   // namespace f4m_142a45ed0

// @f4 0x142a45f20
// `dynamic initializer for 'sHUDCommandHeal''   menugamesettings.cpp:253
namespace f4m_142a45f30 {
// src: PC_PDB_2019 0x142a45f30: sHUDCommandHeal. One definition, two functions: its dynamic initializer 0x142a45f30 and its atexit
// destructor 0x142bae530.
SettingT<GameSettingCollection> sHUDCommandHeal("sHUDCommandHeal", "Stimpak");
}   // namespace f4m_142a45f30

// @f4 0x142a45f80
// `dynamic initializer for 'sHUDCommandInspect''   menugamesettings.cpp:248
namespace f4m_142a45f90 {
// src: PC_PDB_2019 0x142a45f90: sHUDCommandInspect. One definition, two functions: its dynamic initializer 0x142a45f90 and its atexit
// destructor 0x142bae570.
SettingT<GameSettingCollection> sHUDCommandInspect("sHUDCommandInspect", "Inspect");
}   // namespace f4m_142a45f90

// @f4 0x142a45fe0
// `dynamic initializer for 'sHUDCommandInspectChair''   menugamesettings.cpp:249
namespace f4m_142a45ff0 {
// src: PC_PDB_2019 0x142a45ff0: sHUDCommandInspectChair. One definition, two functions: its dynamic initializer 0x142a45ff0 and its atexit
// destructor 0x142bae5b0.
SettingT<GameSettingCollection> sHUDCommandInspectChair("sHUDCommandInspectChair", "Sit");
}   // namespace f4m_142a45ff0

// @f4 0x142a46040
// `dynamic initializer for 'sHUDCommandMove''   menugamesettings.cpp:252
namespace f4m_142a46050 {
// src: PC_PDB_2019 0x142a46050: sHUDCommandMove. One definition, two functions: its dynamic initializer 0x142a46050 and its atexit
// destructor 0x142bae5f0.
SettingT<GameSettingCollection> sHUDCommandMove("sHUDCommandMove", "Go");
}   // namespace f4m_142a46050

// @f4 0x142a460a0
// `dynamic initializer for 'sHUDCommandRetrieve''   menugamesettings.cpp:251
namespace f4m_142a460b0 {
// src: PC_PDB_2019 0x142a460b0: sHUDCommandRetrieve. One definition, two functions: its dynamic initializer 0x142a460b0 and its atexit
// destructor 0x142bae630.
SettingT<GameSettingCollection> sHUDCommandRetrieve("sHUDCommandRetrieve", "Get");
}   // namespace f4m_142a460b0

// @f4 0x142a46100
// `dynamic initializer for 'sHUDCommandRide''   menugamesettings.cpp:255
namespace f4m_142a46110 {
// src: PC_PDB_2019 0x142a46110: sHUDCommandRide. One definition, two functions: its dynamic initializer 0x142a46110 and its atexit
// destructor 0x142bae670.
SettingT<GameSettingCollection> sHUDCommandRide("sHUDCommandRide", "Ride");
}   // namespace f4m_142a46110

// @f4 0x142a46160
// `dynamic initializer for 'sHUDCommandStay''   menugamesettings.cpp:246
namespace f4m_142a46170 {
// src: PC_PDB_2019 0x142a46170: sHUDCommandStay. One definition, two functions: its dynamic initializer 0x142a46170 and its atexit
// destructor 0x142bae6b0.
SettingT<GameSettingCollection> sHUDCommandStay("sHUDCommandStay", "Stay");
}   // namespace f4m_142a46170

// @f4 0x142a461c0
// `dynamic initializer for 'sHUDCompleted''   menugamesettings.cpp:237
namespace f4m_142a461d0 {
// src: PC_PDB_2019 0x142a461d0: sHUDCompleted. One definition, two functions: its dynamic initializer 0x142a461d0 and its atexit
// destructor 0x142bae6f0.
SettingT<GameSettingCollection> sHUDCompleted("sHUDCompleted", "Completed");
}   // namespace f4m_142a461d0

// @f4 0x142a46220
// `dynamic initializer for 'sHUDDamage''   menugamesettings.cpp:234
namespace f4m_142a46230 {
// src: PC_PDB_2019 0x142a46230: sHUDDamage. One definition, two functions: its dynamic initializer 0x142a46230 and its atexit
// destructor 0x142bae730.
SettingT<GameSettingCollection> sHUDDamage("sHUDDamage", "DAMAGE");
}   // namespace f4m_142a46230

// @f4 0x142a46280
// `dynamic initializer for 'sHUDDrink''   menugamesettings.cpp:243
namespace f4m_142a46290 {
// src: PC_PDB_2019 0x142a46290: sHUDDrink. One definition, two functions: its dynamic initializer 0x142a46290 and its atexit
// destructor 0x142bae770.
SettingT<GameSettingCollection> sHUDDrink("sHUDDrink", "WATER\nDRINK");
}   // namespace f4m_142a46290

// @f4 0x142a462e0
// `dynamic initializer for 'sHUDFailed''   menugamesettings.cpp:238
namespace f4m_142a462f0 {
// src: PC_PDB_2019 0x142a462f0: sHUDFailed. One definition, two functions: its dynamic initializer 0x142a462f0 and its atexit
// destructor 0x142bae7b0.
SettingT<GameSettingCollection> sHUDFailed("sHUDFailed", "Failed");
}   // namespace f4m_142a462f0

// @f4 0x142a46340
// `dynamic initializer for 'sHUDFailed_UpperCase''   menugamesettings.cpp:239
namespace f4m_142a46350 {
// src: PC_PDB_2019 0x142a46350: sHUDFailed_UpperCase. One definition, two functions: its dynamic initializer 0x142a46350 and its atexit
// destructor 0x142bae7f0.
SettingT<GameSettingCollection> sHUDFailed_UpperCase("sHUDFailed_UpperCase", "FAILED");
}   // namespace f4m_142a46350

// @f4 0x142a463a0
// `dynamic initializer for 'sHUDLevelUp''   menugamesettings.cpp:242
namespace f4m_142a463b0 {
// src: PC_PDB_2019 0x142a463b0: sHUDLevelUp. One definition, two functions: its dynamic initializer 0x142a463b0 and its atexit
// destructor 0x142bae830.
SettingT<GameSettingCollection> sHUDLevelUp("sHUDLevelUp", "LEVEL UP!");
}   // namespace f4m_142a463b0

// @f4 0x142a46400
// `dynamic initializer for 'sHUDRads''   menugamesettings.cpp:257
namespace f4m_142a46410 {
// src: PC_PDB_2019 0x142a46410: sHUDRads. One definition, two functions: its dynamic initializer 0x142a46410 and its atexit
// destructor 0x142bae870.
SettingT<GameSettingCollection> sHUDRads("sHUDRads", "RADS");
}   // namespace f4m_142a46410

// @f4 0x142a46460
// `dynamic initializer for 'sHUDStarted''   menugamesettings.cpp:236
namespace f4m_142a46470 {
// src: PC_PDB_2019 0x142a46470: sHUDStarted. One definition, two functions: its dynamic initializer 0x142a46470 and its atexit
// destructor 0x142bae8b0.
SettingT<GameSettingCollection> sHUDStarted("sHUDStarted", "Started");
}   // namespace f4m_142a46470

// @f4 0x142a464c0
// `dynamic initializer for 'sHUDXP''   menugamesettings.cpp:241
namespace f4m_142a464d0 {
// src: PC_PDB_2019 0x142a464d0: sHUDXP. One definition, two functions: its dynamic initializer 0x142a464d0 and its atexit
// destructor 0x142bae8f0.
SettingT<GameSettingCollection> sHUDXP("sHUDXP", "XP");
}   // namespace f4m_142a464d0

// @f4 0x142a46520
// `dynamic initializer for 'sHackingAccepted''   menugamesettings.cpp:630
namespace f4m_142a46530 {
// src: PC_PDB_2019 0x142a46530: sHackingAccepted. One definition, two functions: its dynamic initializer 0x142a46530 and its atexit
// destructor 0x142bae930.
SettingT<GameSettingCollection> sHackingAccepted("sHackingAccepted", "Password Accepted.");
}   // namespace f4m_142a46530

// @f4 0x142a46580
// `dynamic initializer for 'sHackingDudRemoved''   menugamesettings.cpp:635
namespace f4m_142a46590 {
// src: PC_PDB_2019 0x142a46590: sHackingDudRemoved. One definition, two functions: its dynamic initializer 0x142a46590 and its atexit
// destructor 0x142bae970.
SettingT<GameSettingCollection> sHackingDudRemoved("sHackingDudRemoved", "Dud Removed");
}   // namespace f4m_142a46590

// @f4 0x142a465e0
// `dynamic initializer for 'sHackingError''   menugamesettings.cpp:634
namespace f4m_142a465f0 {
// src: PC_PDB_2019 0x142a465f0: sHackingError. One definition, two functions: its dynamic initializer 0x142a465f0 and its atexit
// destructor 0x142bae9b0.
SettingT<GameSettingCollection> sHackingError("sHackingError", "Error");
}   // namespace f4m_142a465f0

// @f4 0x142a46640
// `dynamic initializer for 'sHackingGateFail''   menugamesettings.cpp:627
namespace f4m_142a46650 {
// src: PC_PDB_2019 0x142a46650: sHackingGateFail. One definition, two functions: its dynamic initializer 0x142a46650 and its atexit
// destructor 0x142bae9f0.
SettingT<GameSettingCollection> sHackingGateFail("sHackingGateFail", "Your intelligence is too low.");
}   // namespace f4m_142a46650

// @f4 0x142a466a0
// `dynamic initializer for 'sHackingKeyOnly''   menugamesettings.cpp:628
namespace f4m_142a466b0 {
// src: PC_PDB_2019 0x142a466b0: sHackingKeyOnly. One definition, two functions: its dynamic initializer 0x142a466b0 and its atexit
// destructor 0x142baea30.
SettingT<GameSettingCollection> sHackingKeyOnly("sHackingKeyOnly", "%s needed for terminal.");
}   // namespace f4m_142a466b0

// @f4 0x142a46700
// `dynamic initializer for 'sHackingLikeness''   menugamesettings.cpp:632
namespace f4m_142a46710 {
// src: PC_PDB_2019 0x142a46710: sHackingLikeness. One definition, two functions: its dynamic initializer 0x142a46710 and its atexit
// destructor 0x142baea70.
SettingT<GameSettingCollection> sHackingLikeness("sHackingLikeness", "Likeness=%d");
}   // namespace f4m_142a46710

// @f4 0x142a46760
// `dynamic initializer for 'sHackingLockout''   menugamesettings.cpp:633
namespace f4m_142a46770 {
// src: PC_PDB_2019 0x142a46770: sHackingLockout. One definition, two functions: its dynamic initializer 0x142a46770 and its atexit
// destructor 0x142baeab0.
SettingT<GameSettingCollection> sHackingLockout("sHackingLockout", "Init Lockout");
}   // namespace f4m_142a46770

// @f4 0x142a467c0
// `dynamic initializer for 'sHackingRejected''   menugamesettings.cpp:631
namespace f4m_142a467d0 {
// src: PC_PDB_2019 0x142a467d0: sHackingRejected. One definition, two functions: its dynamic initializer 0x142a467d0 and its atexit
// destructor 0x142baeaf0.
SettingT<GameSettingCollection> sHackingRejected("sHackingRejected", "Entry denied");
}   // namespace f4m_142a467d0

// @f4 0x142a46820
// `dynamic initializer for 'sHackingTriesReset''   menugamesettings.cpp:636
namespace f4m_142a46830 {
// src: PC_PDB_2019 0x142a46830: sHackingTriesReset. One definition, two functions: its dynamic initializer 0x142a46830 and its atexit
// destructor 0x142baeb30.
SettingT<GameSettingCollection> sHackingTriesReset("sHackingTriesReset", "Tries Reset");
}   // namespace f4m_142a46830

// @f4 0x142a46880
// `dynamic initializer for 'sHairColor0''   menugamesettings.cpp:450
namespace f4m_142a46890 {
// src: PC_PDB_2019 0x142a46890: sHairColor0. One definition, two functions: its dynamic initializer 0x142a46890 and its atexit
// destructor 0x142baeb70.
SettingT<GameSettingCollection> sHairColor0("sHairColor0", "sHairColor0");
}   // namespace f4m_142a46890

// @f4 0x142a468e0
// `dynamic initializer for 'sHairColor10''   menugamesettings.cpp:460
namespace f4m_142a468f0 {
// src: PC_PDB_2019 0x142a468f0: sHairColor10. One definition, two functions: its dynamic initializer 0x142a468f0 and its atexit
// destructor 0x142baebb0.
SettingT<GameSettingCollection> sHairColor10("sHairColor10", "sHairColor10");
}   // namespace f4m_142a468f0

// @f4 0x142a46940
// `dynamic initializer for 'sHairColor11''   menugamesettings.cpp:461
namespace f4m_142a46950 {
// src: PC_PDB_2019 0x142a46950: sHairColor11. One definition, two functions: its dynamic initializer 0x142a46950 and its atexit
// destructor 0x142baebf0.
SettingT<GameSettingCollection> sHairColor11("sHairColor11", "sHairColor11");
}   // namespace f4m_142a46950

// @f4 0x142a469a0
// `dynamic initializer for 'sHairColor12''   menugamesettings.cpp:462
namespace f4m_142a469b0 {
// src: PC_PDB_2019 0x142a469b0: sHairColor12. One definition, two functions: its dynamic initializer 0x142a469b0 and its atexit
// destructor 0x142baec30.
SettingT<GameSettingCollection> sHairColor12("sHairColor12", "sHairColor12");
}   // namespace f4m_142a469b0

// @f4 0x142a46a00
// `dynamic initializer for 'sHairColor13''   menugamesettings.cpp:463
namespace f4m_142a46a10 {
// src: PC_PDB_2019 0x142a46a10: sHairColor13. One definition, two functions: its dynamic initializer 0x142a46a10 and its atexit
// destructor 0x142baec70.
SettingT<GameSettingCollection> sHairColor13("sHairColor13", "sHairColor13");
}   // namespace f4m_142a46a10

// @f4 0x142a46a60
// `dynamic initializer for 'sHairColor14''   menugamesettings.cpp:464
namespace f4m_142a46a70 {
// src: PC_PDB_2019 0x142a46a70: sHairColor14. One definition, two functions: its dynamic initializer 0x142a46a70 and its atexit
// destructor 0x142baecb0.
SettingT<GameSettingCollection> sHairColor14("sHairColor14", "sHairColor14");
}   // namespace f4m_142a46a70

// @f4 0x142a46ac0
// `dynamic initializer for 'sHairColor15''   menugamesettings.cpp:465
namespace f4m_142a46ad0 {
// src: PC_PDB_2019 0x142a46ad0: sHairColor15. One definition, two functions: its dynamic initializer 0x142a46ad0 and its atexit
// destructor 0x142baecf0.
SettingT<GameSettingCollection> sHairColor15("sHairColor15", "sHairColor15");
}   // namespace f4m_142a46ad0

// @f4 0x142a46b20
// `dynamic initializer for 'sHairColor1''   menugamesettings.cpp:451
namespace f4m_142a46b30 {
// src: PC_PDB_2019 0x142a46b30: sHairColor1. One definition, two functions: its dynamic initializer 0x142a46b30 and its atexit
// destructor 0x142baed30.
SettingT<GameSettingCollection> sHairColor1("sHairColor1", "sHairColor1");
}   // namespace f4m_142a46b30

// @f4 0x142a46b80
// `dynamic initializer for 'sHairColor2''   menugamesettings.cpp:452
namespace f4m_142a46b90 {
// src: PC_PDB_2019 0x142a46b90: sHairColor2. One definition, two functions: its dynamic initializer 0x142a46b90 and its atexit
// destructor 0x142baed70.
SettingT<GameSettingCollection> sHairColor2("sHairColor2", "sHairColor2");
}   // namespace f4m_142a46b90

// @f4 0x142a46be0
// `dynamic initializer for 'sHairColor3''   menugamesettings.cpp:453
namespace f4m_142a46bf0 {
// src: PC_PDB_2019 0x142a46bf0: sHairColor3. One definition, two functions: its dynamic initializer 0x142a46bf0 and its atexit
// destructor 0x142baedb0.
SettingT<GameSettingCollection> sHairColor3("sHairColor3", "sHairColor3");
}   // namespace f4m_142a46bf0

// @f4 0x142a46c40
// `dynamic initializer for 'sHairColor4''   menugamesettings.cpp:454
namespace f4m_142a46c50 {
// src: PC_PDB_2019 0x142a46c50: sHairColor4. One definition, two functions: its dynamic initializer 0x142a46c50 and its atexit
// destructor 0x142baedf0.
SettingT<GameSettingCollection> sHairColor4("sHairColor4", "sHairColor4");
}   // namespace f4m_142a46c50

// @f4 0x142a46ca0
// `dynamic initializer for 'sHairColor5''   menugamesettings.cpp:455
namespace f4m_142a46cb0 {
// src: PC_PDB_2019 0x142a46cb0: sHairColor5. One definition, two functions: its dynamic initializer 0x142a46cb0 and its atexit
// destructor 0x142baee30.
SettingT<GameSettingCollection> sHairColor5("sHairColor5", "sHairColor5");
}   // namespace f4m_142a46cb0

// @f4 0x142a46d00
// `dynamic initializer for 'sHairColor6''   menugamesettings.cpp:456
namespace f4m_142a46d10 {
// src: PC_PDB_2019 0x142a46d10: sHairColor6. One definition, two functions: its dynamic initializer 0x142a46d10 and its atexit
// destructor 0x142baee70.
SettingT<GameSettingCollection> sHairColor6("sHairColor6", "sHairColor6");
}   // namespace f4m_142a46d10

// @f4 0x142a46d60
// `dynamic initializer for 'sHairColor7''   menugamesettings.cpp:457
namespace f4m_142a46d70 {
// src: PC_PDB_2019 0x142a46d70: sHairColor7. One definition, two functions: its dynamic initializer 0x142a46d70 and its atexit
// destructor 0x142baeeb0.
SettingT<GameSettingCollection> sHairColor7("sHairColor7", "sHairColor7");
}   // namespace f4m_142a46d70

// @f4 0x142a46dc0
// `dynamic initializer for 'sHairColor8''   menugamesettings.cpp:458
namespace f4m_142a46dd0 {
// src: PC_PDB_2019 0x142a46dd0: sHairColor8. One definition, two functions: its dynamic initializer 0x142a46dd0 and its atexit
// destructor 0x142baeef0.
SettingT<GameSettingCollection> sHairColor8("sHairColor8", "sHairColor8");
}   // namespace f4m_142a46dd0

// @f4 0x142a46e20
// `dynamic initializer for 'sHairColor9''   menugamesettings.cpp:459
namespace f4m_142a46e30 {
// src: PC_PDB_2019 0x142a46e30: sHairColor9. One definition, two functions: its dynamic initializer 0x142a46e30 and its atexit
// destructor 0x142baef30.
SettingT<GameSettingCollection> sHairColor9("sHairColor9", "sHairColor9");
}   // namespace f4m_142a46e30

// @f4 0x142a46e80
// `dynamic initializer for 'sHarvest''   menugamesettings.cpp:209
namespace f4m_142a46e90 {
// src: PC_PDB_2019 0x142a46e90: sHarvest. One definition, two functions: its dynamic initializer 0x142a46e90 and its atexit
// destructor 0x142baef70.
SettingT<GameSettingCollection> sHarvest("sHarvest", "Harvest");
}   // namespace f4m_142a46e90

// @f4 0x142a46ee0
// `dynamic initializer for 'sHealth''   menugamesettings.cpp:147
namespace f4m_142a46ef0 {
// src: PC_PDB_2019 0x142a46ef0: sHealth. One definition, two functions: its dynamic initializer 0x142a46ef0 and its atexit
// destructor 0x142baefb0.
SettingT<GameSettingCollection> sHealth("sHealth", "HP");
}   // namespace f4m_142a46ef0

// @f4 0x142a46f40
// `dynamic initializer for 'sHeavyArmorNoJump''   menugamesettings.cpp:598
namespace f4m_142a46f50 {
// src: PC_PDB_2019 0x142a46f50: sHeavyArmorNoJump. One definition, two functions: its dynamic initializer 0x142a46f50 and its atexit
// destructor 0x142baeff0.
SettingT<GameSettingCollection> sHeavyArmorNoJump("sHeavyArmorNoJump", "Your heavy armor prevents you from jumping.");
}   // namespace f4m_142a46f50

// @f4 0x142a46fa0
// `dynamic initializer for 'sHeavyArmorSink''   menugamesettings.cpp:599
namespace f4m_142a46fb0 {
// src: PC_PDB_2019 0x142a46fb0: sHeavyArmorSink. One definition, two functions: its dynamic initializer 0x142a46fb0 and its atexit
// destructor 0x142baf030.
SettingT<GameSettingCollection> sHeavyArmorSink("sHeavyArmorSink", "Your heavy armor is causing you to sink.");
}   // namespace f4m_142a46fb0

// @f4 0x142a47000
// `dynamic initializer for 'sHide''   menugamesettings.cpp:917
namespace f4m_142a47010 {
// src: PC_PDB_2019 0x142a47010: sHide. One definition, two functions: its dynamic initializer 0x142a47010 and its atexit
// destructor 0x142baf070.
SettingT<GameSettingCollection> sHide("sHide", "HIDE");
}   // namespace f4m_142a47010

// @f4 0x142a47060
// `dynamic initializer for 'sHigh''   menugamesettings.cpp:104
namespace f4m_142a47070 {
// src: PC_PDB_2019 0x142a47070: sHigh. One definition, two functions: its dynamic initializer 0x142a47070 and its atexit
// destructor 0x142baf0b0.
SettingT<GameSettingCollection> sHigh("sHigh", "High");
}   // namespace f4m_142a47070

// @f4 0x142a470c0
// `dynamic initializer for 'sHolotape''   menugamesettings.cpp:113
namespace f4m_142a470d0 {
// src: PC_PDB_2019 0x142a470d0: sHolotape. One definition, two functions: its dynamic initializer 0x142a470d0 and its atexit
// destructor 0x142baf0f0.
SettingT<GameSettingCollection> sHolotape("sHolotape", "Holotape");
}   // namespace f4m_142a470d0

// @f4 0x142a47120
// `dynamic initializer for 'sIllusion''   menugamesettings.cpp:173
namespace f4m_142a47130 {
// src: PC_PDB_2019 0x142a47130: sIllusion. One definition, two functions: its dynamic initializer 0x142a47130 and its atexit
// destructor 0x142baf130.
SettingT<GameSettingCollection> sIllusion("sIllusion", "ILLUSION");
}   // namespace f4m_142a47130

// @f4 0x142a47180
// `dynamic initializer for 'sImmortalModeDeath''   menugamesettings.cpp:1074
namespace f4m_142a47190 {
// src: PC_PDB_2019 0x142a47190: sImmortalModeDeath. One definition, two functions: its dynamic initializer 0x142a47190 and its atexit
// destructor 0x142baf170.
SettingT<GameSettingCollection> sImmortalModeDeath("sImmortalModeDeath", "Player would have died.");
}   // namespace f4m_142a47190

// @f4 0x142a471e0
// `dynamic initializer for 'sImperial''   menugamesettings.cpp:913
namespace f4m_142a471f0 {
// src: PC_PDB_2019 0x142a471f0: sImperial. One definition, two functions: its dynamic initializer 0x142a471f0 and its atexit
// destructor 0x142baf1b0.
SettingT<GameSettingCollection> sImperial("sImperial", "IMPERIAL");
}   // namespace f4m_142a471f0

// @f4 0x142a47240
// `dynamic initializer for 'sImpossibleLock''   menugamesettings.cpp:607
namespace f4m_142a47250 {
// src: PC_PDB_2019 0x142a47250: sImpossibleLock. One definition, two functions: its dynamic initializer 0x142a47250 and its atexit
// destructor 0x142baf1f0.
SettingT<GameSettingCollection> sImpossibleLock("sImpossibleLock", "This lock cannot be picked. It requires a key to open.");
}   // namespace f4m_142a47250

// @f4 0x142a472a0
// `dynamic initializer for 'sImprovement''   menugamesettings.cpp:927
namespace f4m_142a472b0 {
// src: PC_PDB_2019 0x142a472b0: sImprovement. One definition, two functions: its dynamic initializer 0x142a472b0 and its atexit
// destructor 0x142baf230.
SettingT<GameSettingCollection> sImprovement("sImprovement", "Improvement");
}   // namespace f4m_142a472b0

// @f4 0x142a47300
// `dynamic initializer for 'sInaccessible''   menugamesettings.cpp:289
namespace f4m_142a47310 {
// src: PC_PDB_2019 0x142a47310: sInaccessible. One definition, two functions: its dynamic initializer 0x142a47310 and its atexit
// destructor 0x142baf270.
SettingT<GameSettingCollection> sInaccessible("sInaccessible", "[INACCESSIBLE]");
}   // namespace f4m_142a47310

// @f4 0x142a47360
// `dynamic initializer for 'sIngredient''   menugamesettings.cpp:967
namespace f4m_142a47370 {
// src: PC_PDB_2019 0x142a47370: sIngredient. One definition, two functions: its dynamic initializer 0x142a47370 and its atexit
// destructor 0x142baf2b0.
SettingT<GameSettingCollection> sIngredient("sIngredient", "Ingredient");
}   // namespace f4m_142a47370

// @f4 0x142a473c0
// `dynamic initializer for 'sIngredientFail''   menugamesettings.cpp:746
namespace f4m_142a473d0 {
// src: PC_PDB_2019 0x142a473d0: sIngredientFail. One definition, two functions: its dynamic initializer 0x142a473d0 and its atexit
// destructor 0x142baf2f0.
SettingT<GameSettingCollection> sIngredientFail("sIngredientFail", " Ingredient had no effect.");
}   // namespace f4m_142a473d0

// @f4 0x142a47420
// `dynamic initializer for 'sIngredients''   menugamesettings.cpp:165
namespace f4m_142a47430 {
// src: PC_PDB_2019 0x142a47430: sIngredients. One definition, two functions: its dynamic initializer 0x142a47430 and its atexit
// destructor 0x142baf330.
SettingT<GameSettingCollection> sIngredients("sIngredients", "INGREDIENTS");
}   // namespace f4m_142a47430

// @f4 0x142a47480
// `dynamic initializer for 'sInsufficientGoldToTrain''   menugamesettings.cpp:976
namespace f4m_142a47490 {
// src: PC_PDB_2019 0x142a47490: sInsufficientGoldToTrain. One definition, two functions: its dynamic initializer 0x142a47490 and its atexit
// destructor 0x142baf370.
SettingT<GameSettingCollection> sInsufficientGoldToTrain("sInsufficientGoldToTrain", "You have insufficient gold to train.");
}   // namespace f4m_142a47490

// @f4 0x142a474e0
// `dynamic initializer for 'sInvalidPickpocket''   menugamesettings.cpp:763
namespace f4m_142a474f0 {
// src: PC_PDB_2019 0x142a474f0: sInvalidPickpocket. One definition, two functions: its dynamic initializer 0x142a474f0 and its atexit
// destructor 0x142baf3b0.
SettingT<GameSettingCollection> sInvalidPickpocket("sInvalidPickpocket", "You cannot place items in a container while pickpocketing.");
}   // namespace f4m_142a474f0

// @f4 0x142a47540
// `dynamic initializer for 'sInventoryPlayerArmor''   menugamesettings.cpp:332
namespace f4m_142a47550 {
// src: PC_PDB_2019 0x142a47550: sInventoryPlayerArmor. One definition, two functions: its dynamic initializer 0x142a47550 and its atexit
// destructor 0x142baf3f0.
SettingT<GameSettingCollection> sInventoryPlayerArmor("sInventoryPlayerArmor", "DR");
}   // namespace f4m_142a47550

// @f4 0x142a475a0
// `dynamic initializer for 'sInventoryPlayerDamage''   menugamesettings.cpp:331
namespace f4m_142a475b0 {
// src: PC_PDB_2019 0x142a475b0: sInventoryPlayerDamage. One definition, two functions: its dynamic initializer 0x142a475b0 and its atexit
// destructor 0x142baf430.
SettingT<GameSettingCollection> sInventoryPlayerDamage("sInventoryPlayerDamage", "Damage");
}   // namespace f4m_142a475b0

// @f4 0x142a47600
// `dynamic initializer for 'sInventoryPlayerMoney''   menugamesettings.cpp:333
namespace f4m_142a47610 {
// src: PC_PDB_2019 0x142a47610: sInventoryPlayerMoney. One definition, two functions: its dynamic initializer 0x142a47610 and its atexit
// destructor 0x142baf470.
SettingT<GameSettingCollection> sInventoryPlayerMoney("sInventoryPlayerMoney", "Caps");
}   // namespace f4m_142a47610

// @f4 0x142a47660
// `dynamic initializer for 'sInventoryPlayerMoneySingularLabel''   menugamesettings.cpp:334
namespace f4m_142a47670 {
// src: PC_PDB_2019 0x142a47670: sInventoryPlayerMoneySingularLabel. One definition, two functions: its dynamic initializer 0x142a47670 and its atexit
// destructor 0x142baf4b0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularLabel("sInventoryPlayerMoneySingularLabel", "cap");
}   // namespace f4m_142a47670

// @f4 0x142a476c0
// `dynamic initializer for 'sInventoryPlayerMoneySingularList''   menugamesettings.cpp:335
namespace f4m_142a476d0 {
// src: PC_PDB_2019 0x142a476d0: sInventoryPlayerMoneySingularList. One definition, two functions: its dynamic initializer 0x142a476d0 and its atexit
// destructor 0x142baf4f0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularList("sInventoryPlayerMoneySingularList", "Bottle Cap");
}   // namespace f4m_142a476d0

// @f4 0x142a47720
// `dynamic initializer for 'sInventoryPlayerWeight''   menugamesettings.cpp:330
namespace f4m_142a47730 {
// src: PC_PDB_2019 0x142a47730: sInventoryPlayerWeight. One definition, two functions: its dynamic initializer 0x142a47730 and its atexit
// destructor 0x142baf530.
SettingT<GameSettingCollection> sInventoryPlayerWeight("sInventoryPlayerWeight", "Weight");
}   // namespace f4m_142a47730

// @f4 0x142a47780
// `dynamic initializer for 'sInvestConfirm''   menugamesettings.cpp:115
namespace f4m_142a47790 {
// src: PC_PDB_2019 0x142a47790: sInvestConfirm. One definition, two functions: its dynamic initializer 0x142a47790 and its atexit
// destructor 0x142baf570.
SettingT<GameSettingCollection> sInvestConfirm("sInvestConfirm", "Invest %u caps?");
}   // namespace f4m_142a47790

// @f4 0x142a477e0
// `dynamic initializer for 'sInvestedInStore''   menugamesettings.cpp:127
namespace f4m_142a477f0 {
// src: PC_PDB_2019 0x142a477f0: sInvestedInStore. One definition, two functions: its dynamic initializer 0x142a477f0 and its atexit
// destructor 0x142baf5b0.
SettingT<GameSettingCollection> sInvestedInStore("sInvestedInStore", "You've invested in this store.");
}   // namespace f4m_142a477f0

// @f4 0x142a47840
// `dynamic initializer for 'sIron''   menugamesettings.cpp:915
namespace f4m_142a47850 {
// src: PC_PDB_2019 0x142a47850: sIron. One definition, two functions: its dynamic initializer 0x142a47850 and its atexit
// destructor 0x142baf5f0.
SettingT<GameSettingCollection> sIron("sIron", "IRON");
}   // namespace f4m_142a47850

// @f4 0x142a478a0
// `dynamic initializer for 'sItem''   menugamesettings.cpp:941
namespace f4m_142a478b0 {
// src: PC_PDB_2019 0x142a478b0: sItem. One definition, two functions: its dynamic initializer 0x142a478b0 and its atexit
// destructor 0x142baf630.
SettingT<GameSettingCollection> sItem("sItem", "Item");
}   // namespace f4m_142a478b0

// @f4 0x142a47900
// `dynamic initializer for 'sItemCardACC''   menugamesettings.cpp:360
namespace f4m_142a47910 {
// src: PC_PDB_2019 0x142a47910: sItemCardACC. One definition, two functions: its dynamic initializer 0x142a47910 and its atexit
// destructor 0x142baf670.
SettingT<GameSettingCollection> sItemCardACC("sItemCardACC", "acc");
}   // namespace f4m_142a47910

// @f4 0x142a47960
// `dynamic initializer for 'sItemCardAMMO''   menugamesettings.cpp:359
namespace f4m_142a47970 {
// src: PC_PDB_2019 0x142a47970: sItemCardAMMO. One definition, two functions: its dynamic initializer 0x142a47970 and its atexit
// destructor 0x142baf6b0.
SettingT<GameSettingCollection> sItemCardAMMO("sItemCardAMMO", "ammo");
}   // namespace f4m_142a47970

// @f4 0x142a479c0
// `dynamic initializer for 'sItemCardAR''   menugamesettings.cpp:352
namespace f4m_142a479d0 {
// src: PC_PDB_2019 0x142a479d0: sItemCardAR. One definition, two functions: its dynamic initializer 0x142a479d0 and its atexit
// destructor 0x142baf6f0.
SettingT<GameSettingCollection> sItemCardAR("sItemCardAR", "dr");
}   // namespace f4m_142a479d0

// @f4 0x142a47a20
// `dynamic initializer for 'sItemCardCND''   menugamesettings.cpp:353
namespace f4m_142a47a30 {
// src: PC_PDB_2019 0x142a47a30: sItemCardCND. One definition, two functions: its dynamic initializer 0x142a47a30 and its atexit
// destructor 0x142baf730.
SettingT<GameSettingCollection> sItemCardCND("sItemCardCND", "cnd");
}   // namespace f4m_142a47a30

// @f4 0x142a47a80
// `dynamic initializer for 'sItemCardCarryWt''   menugamesettings.cpp:364
namespace f4m_142a47a90 {
// src: PC_PDB_2019 0x142a47a90: sItemCardCarryWt. One definition, two functions: its dynamic initializer 0x142a47a90 and its atexit
// destructor 0x142baf770.
SettingT<GameSettingCollection> sItemCardCarryWt("sItemCardCarryWt", "Carry Weight");
}   // namespace f4m_142a47a90

// @f4 0x142a47ae0
// `dynamic initializer for 'sItemCardCharge''   menugamesettings.cpp:363
namespace f4m_142a47af0 {
// src: PC_PDB_2019 0x142a47af0: sItemCardCharge. One definition, two functions: its dynamic initializer 0x142a47af0 and its atexit
// destructor 0x142baf7b0.
SettingT<GameSettingCollection> sItemCardCharge("sItemCardCharge", "charge");
}   // namespace f4m_142a47af0

// @f4 0x142a47b40
// `dynamic initializer for 'sItemCardDMG''   menugamesettings.cpp:355
namespace f4m_142a47b50 {
// src: PC_PDB_2019 0x142a47b50: sItemCardDMG. One definition, two functions: its dynamic initializer 0x142a47b50 and its atexit
// destructor 0x142baf7f0.
SettingT<GameSettingCollection> sItemCardDMG("sItemCardDMG", "dmg");
}   // namespace f4m_142a47b50

// @f4 0x142a47ba0
// `dynamic initializer for 'sItemCardDR''   menugamesettings.cpp:354
namespace f4m_142a47bb0 {
// src: PC_PDB_2019 0x142a47bb0: sItemCardDR. One definition, two functions: its dynamic initializer 0x142a47bb0 and its atexit
// destructor 0x142baf830.
SettingT<GameSettingCollection> sItemCardDR("sItemCardDR", "dr");
}   // namespace f4m_142a47bb0

// @f4 0x142a47c00
// `dynamic initializer for 'sItemCardMax''   menugamesettings.cpp:351
namespace f4m_142a47c10 {
// src: PC_PDB_2019 0x142a47c10: sItemCardMax. One definition, two functions: its dynamic initializer 0x142a47c10 and its atexit
// destructor 0x142baf870.
SettingT<GameSettingCollection> sItemCardMax("sItemCardMax", "Max %s");
}   // namespace f4m_142a47c10

// @f4 0x142a47c60
// `dynamic initializer for 'sItemCardRNG''   menugamesettings.cpp:361
namespace f4m_142a47c70 {
// src: PC_PDB_2019 0x142a47c70: sItemCardRNG. One definition, two functions: its dynamic initializer 0x142a47c70 and its atexit
// destructor 0x142baf8b0.
SettingT<GameSettingCollection> sItemCardRNG("sItemCardRNG", "rng");
}   // namespace f4m_142a47c70

// @f4 0x142a47cc0
// `dynamic initializer for 'sItemCardROF''   menugamesettings.cpp:362
namespace f4m_142a47cd0 {
// src: PC_PDB_2019 0x142a47cd0: sItemCardROF. One definition, two functions: its dynamic initializer 0x142a47cd0 and its atexit
// destructor 0x142baf8f0.
SettingT<GameSettingCollection> sItemCardROF("sItemCardROF", "ROF");
}   // namespace f4m_142a47cd0

// @f4 0x142a47d20
// `dynamic initializer for 'sItemCardStolen''   menugamesettings.cpp:356
namespace f4m_142a47d30 {
// src: PC_PDB_2019 0x142a47d30: sItemCardStolen. One definition, two functions: its dynamic initializer 0x142a47d30 and its atexit
// destructor 0x142baf930.
SettingT<GameSettingCollection> sItemCardStolen("sItemCardStolen", "stolen");
}   // namespace f4m_142a47d30

// @f4 0x142a47d80
// `dynamic initializer for 'sItemCardVAL''   menugamesettings.cpp:357
namespace f4m_142a47d90 {
// src: PC_PDB_2019 0x142a47d90: sItemCardVAL. One definition, two functions: its dynamic initializer 0x142a47d90 and its atexit
// destructor 0x142baf970.
SettingT<GameSettingCollection> sItemCardVAL("sItemCardVAL", "val");
}   // namespace f4m_142a47d90

// @f4 0x142a47de0
// `dynamic initializer for 'sItemCardWT''   menugamesettings.cpp:358
namespace f4m_142a47df0 {
// src: PC_PDB_2019 0x142a47df0: sItemCardWT. One definition, two functions: its dynamic initializer 0x142a47df0 and its atexit
// destructor 0x142baf9b0.
SettingT<GameSettingCollection> sItemCardWT("sItemCardWT", "wt");
}   // namespace f4m_142a47df0

// @f4 0x142a47e40
// `dynamic initializer for 'sItemTooExpensive''   menugamesettings.cpp:124
namespace f4m_142a47e50 {
// src: PC_PDB_2019 0x142a47e50: sItemTooExpensive. One definition, two functions: its dynamic initializer 0x142a47e50 and its atexit
// destructor 0x142baf9f0.
SettingT<GameSettingCollection> sItemTooExpensive("sItemTooExpensive", "You don't have enough gold.");
}   // namespace f4m_142a47e50

// @f4 0x142a47ea0
// `dynamic initializer for 'sItemTooHeavy''   menugamesettings.cpp:123
namespace f4m_142a47eb0 {
// src: PC_PDB_2019 0x142a47eb0: sItemTooHeavy. One definition, two functions: its dynamic initializer 0x142a47eb0 and its atexit
// destructor 0x142bafa30.
SettingT<GameSettingCollection> sItemTooHeavy("sItemTooHeavy", "The item is too heavy to carry.");
}   // namespace f4m_142a47eb0

// @f4 0x142a47f00
// `dynamic initializer for 'sJewelry''   menugamesettings.cpp:919
namespace f4m_142a47f10 {
// src: PC_PDB_2019 0x142a47f10: sJewelry. One definition, two functions: its dynamic initializer 0x142a47f10 and its atexit
// destructor 0x142bafa70.
SettingT<GameSettingCollection> sJewelry("sJewelry", "JEWELRY");
}   // namespace f4m_142a47f10

// @f4 0x142a47f60
// `dynamic initializer for 'sJourneyman''   menugamesettings.cpp:977
namespace f4m_142a47f70 {
// src: PC_PDB_2019 0x142a47f70: sJourneyman. One definition, two functions: its dynamic initializer 0x142a47f70 and its atexit
// destructor 0x142bafab0.
SettingT<GameSettingCollection> sJourneyman("sJourneyman", "Journeyman");
}   // namespace f4m_142a47f70

// @f4 0x142a47fc0
// `dynamic initializer for 'sJourneymanDisplayName''   menugamesettings.cpp:983
namespace f4m_142a47fd0 {
// src: PC_PDB_2019 0x142a47fd0: sJourneymanDisplayName. One definition, two functions: its dynamic initializer 0x142a47fd0 and its atexit
// destructor 0x142bafaf0.
SettingT<GameSettingCollection> sJourneymanDisplayName("sJourneymanDisplayName", "Journeyman");
}   // namespace f4m_142a47fd0

// @f4 0x142a48020
// `dynamic initializer for 'sJunk''   menugamesettings.cpp:154
namespace f4m_142a48030 {
// src: PC_PDB_2019 0x142a48030: sJunk. One definition, two functions: its dynamic initializer 0x142a48030 and its atexit
// destructor 0x142bafb30.
SettingT<GameSettingCollection> sJunk("sJunk", "Junk");
}   // namespace f4m_142a48030

// @f4 0x142a48080
// `dynamic initializer for 'sKeys''   menugamesettings.cpp:169
namespace f4m_142a48090 {
// src: PC_PDB_2019 0x142a48090: sKeys. One definition, two functions: its dynamic initializer 0x142a48090 and its atexit
// destructor 0x142bafb70.
SettingT<GameSettingCollection> sKeys("sKeys", "KEYS");
}   // namespace f4m_142a48090

// @f4 0x142a480e0
// `dynamic initializer for 'sKinectAllyTooFarToTrade''   menugamesettings.cpp:839
namespace f4m_142a480f0 {
// src: PC_PDB_2019 0x142a480f0: sKinectAllyTooFarToTrade. One definition, two functions: its dynamic initializer 0x142a480f0 and its atexit
// destructor 0x142bafbb0.
SettingT<GameSettingCollection> sKinectAllyTooFarToTrade("sKinectAllyTooFarToTrade", "Your follower is too far to trade with.");
}   // namespace f4m_142a480f0

// @f4 0x142a48140
// `dynamic initializer for 'sKinectCantInit''   menugamesettings.cpp:841
namespace f4m_142a48150 {
// src: PC_PDB_2019 0x142a48150: sKinectCantInit. One definition, two functions: its dynamic initializer 0x142a48150 and its atexit
// destructor 0x142bafbf0.
SettingT<GameSettingCollection> sKinectCantInit("sKinectCantInit", "The Kinect Sensor has failed to initialize. Voice commands have been disabled. Ensure that your Kinect Sensor is connected and updated.");
}   // namespace f4m_142a48150

// @f4 0x142a481a0
// `dynamic initializer for 'sKinectNotCalibrated''   menugamesettings.cpp:840
namespace f4m_142a481b0 {
// src: PC_PDB_2019 0x142a481b0: sKinectNotCalibrated. One definition, two functions: its dynamic initializer 0x142a481b0 and its atexit
// destructor 0x142bafc30.
SettingT<GameSettingCollection> sKinectNotCalibrated("sKinectNotCalibrated", "Your Kinect Sensor has not been calibrated. Voice commands have been disabled. Please use the Kinect Tuner to calibrate your Kinect Sensor.");
}   // namespace f4m_142a481b0

// @f4 0x142a48200
// `dynamic initializer for 'sKnownEffects''   menugamesettings.cpp:733
namespace f4m_142a48210 {
// src: PC_PDB_2019 0x142a48210: sKnownEffects. One definition, two functions: its dynamic initializer 0x142a48210 and its atexit
// destructor 0x142bafc70.
SettingT<GameSettingCollection> sKnownEffects("sKnownEffects", "Known Effects");
}   // namespace f4m_142a48210

// @f4 0x142a48260
// `dynamic initializer for 'sLackRequiredPerkToImproveMagical''   menugamesettings.cpp:931
namespace f4m_142a48270 {
// src: PC_PDB_2019 0x142a48270: sLackRequiredPerkToImproveMagical. One definition, two functions: its dynamic initializer 0x142a48270 and its atexit
// destructor 0x142bafcb0.
SettingT<GameSettingCollection> sLackRequiredPerkToImproveMagical("sLackRequiredPerkToImproveMagical", "You lack the perk to improve magical items");
}   // namespace f4m_142a48270

// @f4 0x142a482c0
// `dynamic initializer for 'sLackRequiredPerksToImprove''   menugamesettings.cpp:930
namespace f4m_142a482d0 {
// src: PC_PDB_2019 0x142a482d0: sLackRequiredPerksToImprove. One definition, two functions: its dynamic initializer 0x142a482d0 and its atexit
// destructor 0x142bafcf0.
SettingT<GameSettingCollection> sLackRequiredPerksToImprove("sLackRequiredPerksToImprove", "You lack the required perks to improve this item");
}   // namespace f4m_142a482d0

// @f4 0x142a48320
// `dynamic initializer for 'sLackRequiredSkillToImprove''   menugamesettings.cpp:929
namespace f4m_142a48330 {
// src: PC_PDB_2019 0x142a48330: sLackRequiredSkillToImprove. One definition, two functions: its dynamic initializer 0x142a48330 and its atexit
// destructor 0x142bafd30.
SettingT<GameSettingCollection> sLackRequiredSkillToImprove("sLackRequiredSkillToImprove", "You lack the required skill to improve this item");
}   // namespace f4m_142a48330

// @f4 0x142a48380
// `dynamic initializer for 'sLackRequiredToCreate''   menugamesettings.cpp:900
namespace f4m_142a48390 {
// src: PC_PDB_2019 0x142a48390: sLackRequiredToCreate. One definition, two functions: its dynamic initializer 0x142a48390 and its atexit
// destructor 0x142bafd70.
SettingT<GameSettingCollection> sLackRequiredToCreate("sLackRequiredToCreate", "You lack the required components to create this item");
}   // namespace f4m_142a48390

// @f4 0x142a483e0
// `dynamic initializer for 'sLackRequiredToImprove''   menugamesettings.cpp:928
namespace f4m_142a483f0 {
// src: PC_PDB_2019 0x142a483f0: sLackRequiredToImprove. One definition, two functions: its dynamic initializer 0x142a483f0 and its atexit
// destructor 0x142bafdb0.
SettingT<GameSettingCollection> sLackRequiredToImprove("sLackRequiredToImprove", "You lack the required components to improve this item");
}   // namespace f4m_142a483f0

// @f4 0x142a48440
// `dynamic initializer for 'sLarge''   menugamesettings.cpp:79
namespace f4m_142a48450 {
// src: PC_PDB_2019 0x142a48450: sLarge. One definition, two functions: its dynamic initializer 0x142a48450 and its atexit
// destructor 0x142bafdf0.
SettingT<GameSettingCollection> sLarge("sLarge", "Large");
}   // namespace f4m_142a48450

// @f4 0x142a484a0
// `dynamic initializer for 'sLearn''   menugamesettings.cpp:949
namespace f4m_142a484b0 {
// src: PC_PDB_2019 0x142a484b0: sLearn. One definition, two functions: its dynamic initializer 0x142a484b0 and its atexit
// destructor 0x142bafe30.
SettingT<GameSettingCollection> sLearn("sLearn", "Learn");
}   // namespace f4m_142a484b0

// @f4 0x142a48500
// `dynamic initializer for 'sLearningEnchantments''   menugamesettings.cpp:950
namespace f4m_142a48510 {
// src: PC_PDB_2019 0x142a48510: sLearningEnchantments. One definition, two functions: its dynamic initializer 0x142a48510 and its atexit
// destructor 0x142bafe70.
SettingT<GameSettingCollection> sLearningEnchantments("sLearningEnchantments", "Learning Enchantments");
}   // namespace f4m_142a48510

// @f4 0x142a48560
// `dynamic initializer for 'sLeather''   menugamesettings.cpp:911
namespace f4m_142a48570 {
// src: PC_PDB_2019 0x142a48570: sLeather. One definition, two functions: its dynamic initializer 0x142a48570 and its atexit
// destructor 0x142bafeb0.
SettingT<GameSettingCollection> sLeather("sLeather", "LEATHER");
}   // namespace f4m_142a48570

// @f4 0x142a485c0
// `dynamic initializer for 'sLevelAbbrev''   menugamesettings.cpp:372
namespace f4m_142a485d0 {
// src: PC_PDB_2019 0x142a485d0: sLevelAbbrev. One definition, two functions: its dynamic initializer 0x142a485d0 and its atexit
// destructor 0x142bafef0.
SettingT<GameSettingCollection> sLevelAbbrev("sLevelAbbrev", "Level");
}   // namespace f4m_142a485d0

// @f4 0x142a48620
// `dynamic initializer for 'sLevelProgress''   menugamesettings.cpp:132
namespace f4m_142a48630 {
// src: PC_PDB_2019 0x142a48630: sLevelProgress. One definition, two functions: its dynamic initializer 0x142a48630 and its atexit
// destructor 0x142baff30.
SettingT<GameSettingCollection> sLevelProgress("sLevelProgress", "Level Progress");
}   // namespace f4m_142a48630

// @f4 0x142a48680
// `dynamic initializer for 'sLevelUpAvailable''   menugamesettings.cpp:229
namespace f4m_142a48690 {
// src: PC_PDB_2019 0x142a48690: sLevelUpAvailable. One definition, two functions: its dynamic initializer 0x142a48690 and its atexit
// destructor 0x142baff70.
SettingT<GameSettingCollection> sLevelUpAvailable("sLevelUpAvailable", "Open the Perks menu to level up.");
}   // namespace f4m_142a48690

// @f4 0x142a486e0
// `dynamic initializer for 'sLevelUpPromptText''   menugamesettings.cpp:374
namespace f4m_142a486f0 {
// src: PC_PDB_2019 0x142a486f0: sLevelUpPromptText. One definition, two functions: its dynamic initializer 0x142a486f0 and its atexit
// destructor 0x142baffb0.
SettingT<GameSettingCollection> sLevelUpPromptText("sLevelUpPromptText", "Hold [Pipboy] to open Perks menu.");
}   // namespace f4m_142a486f0

// @f4 0x142a48740
// `dynamic initializer for 'sLoadFromMainMenu''   menugamesettings.cpp:685
namespace f4m_142a48750 {
// src: PC_PDB_2019 0x142a48750: sLoadFromMainMenu. One definition, two functions: its dynamic initializer 0x142a48750 and its atexit
// destructor 0x142bafff0.
SettingT<GameSettingCollection> sLoadFromMainMenu("sLoadFromMainMenu", "Are you sure you want to load this game?");
}   // namespace f4m_142a48750

// @f4 0x142a487a0
// `dynamic initializer for 'sLoadWhilePlaying''   menugamesettings.cpp:686
namespace f4m_142a487b0 {
// src: PC_PDB_2019 0x142a487b0: sLoadWhilePlaying. One definition, two functions: its dynamic initializer 0x142a487b0 and its atexit
// destructor 0x142bb0030.
SettingT<GameSettingCollection> sLoadWhilePlaying("sLoadWhilePlaying", "Are you sure you want to load this game?  All unsaved progress will be lost.");
}   // namespace f4m_142a487b0

// @f4 0x142a48800
// `dynamic initializer for 'sLoading''   menugamesettings.cpp:697
namespace f4m_142a48810 {
// src: PC_PDB_2019 0x142a48810: sLoading. One definition, two functions: its dynamic initializer 0x142a48810 and its atexit
// destructor 0x142bb0070.
SettingT<GameSettingCollection> sLoading("sLoading", "Loading...");
}   // namespace f4m_142a48810

// @f4 0x142a48860
// `dynamic initializer for 'sLoadingArea''   menugamesettings.cpp:789
namespace f4m_142a48870 {
// src: PC_PDB_2019 0x142a48870: sLoadingArea. One definition, two functions: its dynamic initializer 0x142a48870 and its atexit
// destructor 0x142bb00b0.
SettingT<GameSettingCollection> sLoadingArea("sLoadingArea", "Loading area...");
}   // namespace f4m_142a48870

// @f4 0x142a488c0
// `dynamic initializer for 'sLoadingContentMessage''   menugamesettings.cpp:709
namespace f4m_142a488d0 {
// src: PC_PDB_2019 0x142a488d0: sLoadingContentMessage. One definition, two functions: its dynamic initializer 0x142a488d0 and its atexit
// destructor 0x142bb00f0.
SettingT<GameSettingCollection> sLoadingContentMessage("sLoadingContentMessage", "Loading extra content. Please wait.");
}   // namespace f4m_142a488d0

// @f4 0x142a48920
// `dynamic initializer for 'sLockBroken''   menugamesettings.cpp:612
namespace f4m_142a48930 {
// src: PC_PDB_2019 0x142a48930: sLockBroken. One definition, two functions: its dynamic initializer 0x142a48930 and its atexit
// destructor 0x142bb0130.
SettingT<GameSettingCollection> sLockBroken("sLockBroken", "The lock has been broken.");
}   // namespace f4m_142a48930

// @f4 0x142a48980
// `dynamic initializer for 'sLocked''   menugamesettings.cpp:613
namespace f4m_142a48990 {
// src: PC_PDB_2019 0x142a48990: sLocked. One definition, two functions: its dynamic initializer 0x142a48990 and its atexit
// destructor 0x142bb0170.
SettingT<GameSettingCollection> sLocked("sLocked", "Locked");
}   // namespace f4m_142a48990

// @f4 0x142a489e0
// `dynamic initializer for 'sLockpickInsufficientPerks''   menugamesettings.cpp:608
namespace f4m_142a489f0 {
// src: PC_PDB_2019 0x142a489f0: sLockpickInsufficientPerks. One definition, two functions: its dynamic initializer 0x142a489f0 and its atexit
// destructor 0x142bb01b0.
SettingT<GameSettingCollection> sLockpickInsufficientPerks("sLockpickInsufficientPerks", "You lack the required perk to pick this lock.");
}   // namespace f4m_142a489f0

// @f4 0x142a48a40
// `dynamic initializer for 'sLockpickingCaught''   menugamesettings.cpp:835
namespace f4m_142a48a50 {
// src: PC_PDB_2019 0x142a48a50: sLockpickingCaught. One definition, two functions: its dynamic initializer 0x142a48a50 and its atexit
// destructor 0x142bb01f0.
SettingT<GameSettingCollection> sLockpickingCaught("sLockpickingCaught", "You've been caught lockpicking. The owner is now hostile.");
}   // namespace f4m_142a48a50

// @f4 0x142a48aa0
// `dynamic initializer for 'sLostController''   menugamesettings.cpp:602
namespace f4m_142a48ab0 {
// src: PC_PDB_2019 0x142a48ab0: sLostController. One definition, two functions: its dynamic initializer 0x142a48ab0 and its atexit
// destructor 0x142bb0230.
SettingT<GameSettingCollection> sLostController("sLostController", "The controller has been disconnected. Click OK to use the Keyboard/Mouse, or reconnect the controller and press the A Button.");
}   // namespace f4m_142a48ab0

// @f4 0x142a48b00
// `dynamic initializer for 'sLow''   menugamesettings.cpp:103
namespace f4m_142a48b10 {
// src: PC_PDB_2019 0x142a48b10: sLow. One definition, two functions: its dynamic initializer 0x142a48b10 and its atexit
// destructor 0x142bb0270.
SettingT<GameSettingCollection> sLow("sLow", "Low");
}   // namespace f4m_142a48b10

// @f4 0x142a48b60
// `dynamic initializer for 'sMagicEffectNotApplied''   menugamesettings.cpp:817
namespace f4m_142a48b70 {
// src: PC_PDB_2019 0x142a48b70: sMagicEffectNotApplied. One definition, two functions: its dynamic initializer 0x142a48b70 and its atexit
// destructor 0x142bb02b0.
SettingT<GameSettingCollection> sMagicEffectNotApplied("sMagicEffectNotApplied", "%s is immune to %s.");
}   // namespace f4m_142a48b70

// @f4 0x142a48bc0
// `dynamic initializer for 'sMagicEffectResisted''   menugamesettings.cpp:816
namespace f4m_142a48bd0 {
// src: PC_PDB_2019 0x142a48bd0: sMagicEffectResisted. One definition, two functions: its dynamic initializer 0x142a48bd0 and its atexit
// destructor 0x142bb02f0.
SettingT<GameSettingCollection> sMagicEffectResisted("sMagicEffectResisted", "%s is too powerful for %s.");
}   // namespace f4m_142a48bd0

// @f4 0x142a48c20
// `dynamic initializer for 'sMagicEnhanceWeaponNoWeapon''   menugamesettings.cpp:822
namespace f4m_142a48c30 {
// src: PC_PDB_2019 0x142a48c30: sMagicEnhanceWeaponNoWeapon. One definition, two functions: its dynamic initializer 0x142a48c30 and its atexit
// destructor 0x142bb0330.
SettingT<GameSettingCollection> sMagicEnhanceWeaponNoWeapon("sMagicEnhanceWeaponNoWeapon", "You must have a weapon drawn.");
}   // namespace f4m_142a48c30

// @f4 0x142a48c80
// `dynamic initializer for 'sMagicEnhanceWeaponWeaponEnchanted''   menugamesettings.cpp:823
namespace f4m_142a48c90 {
// src: PC_PDB_2019 0x142a48c90: sMagicEnhanceWeaponWeaponEnchanted. One definition, two functions: its dynamic initializer 0x142a48c90 and its atexit
// destructor 0x142bb0370.
SettingT<GameSettingCollection> sMagicEnhanceWeaponWeaponEnchanted("sMagicEnhanceWeaponWeaponEnchanted", "Your current weapon is already enchanted.");
}   // namespace f4m_142a48c90

// @f4 0x142a48ce0
// `dynamic initializer for 'sMagnitudeIsLevelText''   menugamesettings.cpp:737
namespace f4m_142a48cf0 {
// src: PC_PDB_2019 0x142a48cf0: sMagnitudeIsLevelText. One definition, two functions: its dynamic initializer 0x142a48cf0 and its atexit
// destructor 0x142bb03b0.
SettingT<GameSettingCollection> sMagnitudeIsLevelText("sMagnitudeIsLevelText", "Target Level");
}   // namespace f4m_142a48cf0

// @f4 0x142a48d40
// `dynamic initializer for 'sMagnitudeText''   menugamesettings.cpp:735
namespace f4m_142a48d50 {
// src: PC_PDB_2019 0x142a48d50: sMagnitudeText. One definition, two functions: its dynamic initializer 0x142a48d50 and its atexit
// destructor 0x142bb03f0.
SettingT<GameSettingCollection> sMagnitudeText("sMagnitudeText", "Magnitude");
}   // namespace f4m_142a48d50

// @f4 0x142a48da0
// `dynamic initializer for 'sMapMarkerAdded''   menugamesettings.cpp:378
namespace f4m_142a48db0 {
// src: PC_PDB_2019 0x142a48db0: sMapMarkerAdded. One definition, two functions: its dynamic initializer 0x142a48db0 and its atexit
// destructor 0x142bb0430.
SettingT<GameSettingCollection> sMapMarkerAdded("sMapMarkerAdded", "Map marker added.");
}   // namespace f4m_142a48db0

// @f4 0x142a48e00
// `dynamic initializer for 'sMaster''   menugamesettings.cpp:979
namespace f4m_142a48e10 {
// src: PC_PDB_2019 0x142a48e10: sMaster. One definition, two functions: its dynamic initializer 0x142a48e10 and its atexit
// destructor 0x142bb0470.
SettingT<GameSettingCollection> sMaster("sMaster", "Master");
}   // namespace f4m_142a48e10

// @f4 0x142a48e60
// `dynamic initializer for 'sMasterDisplayName''   menugamesettings.cpp:985
namespace f4m_142a48e70 {
// src: PC_PDB_2019 0x142a48e70: sMasterDisplayName. One definition, two functions: its dynamic initializer 0x142a48e70 and its atexit
// destructor 0x142bb04b0.
SettingT<GameSettingCollection> sMasterDisplayName("sMasterDisplayName", "Master");
}   // namespace f4m_142a48e70

// @f4 0x142a48ec0
// `dynamic initializer for 'sMedium''   menugamesettings.cpp:78
namespace f4m_142a48ed0 {
// src: PC_PDB_2019 0x142a48ed0: sMedium. One definition, two functions: its dynamic initializer 0x142a48ed0 and its atexit
// destructor 0x142bb04f0.
SettingT<GameSettingCollection> sMedium("sMedium", "Medium");
}   // namespace f4m_142a48ed0

// @f4 0x142a48f20
// `dynamic initializer for 'sMenuDispalyDayAbbreviation''   menugamesettings.cpp:671
namespace f4m_142a48f30 {
// src: PC_PDB_2019 0x142a48f30: sMenuDispalyDayAbbreviation. One definition, two functions: its dynamic initializer 0x142a48f30 and its atexit
// destructor 0x142bb0530.
SettingT<GameSettingCollection> sMenuDispalyDayAbbreviation("sMenuDispalyDayAbbreviation", "d");
}   // namespace f4m_142a48f30

// @f4 0x142a48f80
// `dynamic initializer for 'sMenuDispalyDays''   menugamesettings.cpp:674
namespace f4m_142a48f90 {
// src: PC_PDB_2019 0x142a48f90: sMenuDispalyDays. One definition, two functions: its dynamic initializer 0x142a48f90 and its atexit
// destructor 0x142bb0570.
SettingT<GameSettingCollection> sMenuDispalyDays("sMenuDispalyDays", " days");
}   // namespace f4m_142a48f90

// @f4 0x142a48fe0
// `dynamic initializer for 'sMenuDispalyHourAbbreviation''   menugamesettings.cpp:672
namespace f4m_142a48ff0 {
// src: PC_PDB_2019 0x142a48ff0: sMenuDispalyHourAbbreviation. One definition, two functions: its dynamic initializer 0x142a48ff0 and its atexit
// destructor 0x142bb05b0.
SettingT<GameSettingCollection> sMenuDispalyHourAbbreviation("sMenuDispalyHourAbbreviation", "h");
}   // namespace f4m_142a48ff0

// @f4 0x142a49040
// `dynamic initializer for 'sMenuDispalyHours''   menugamesettings.cpp:675
namespace f4m_142a49050 {
// src: PC_PDB_2019 0x142a49050: sMenuDispalyHours. One definition, two functions: its dynamic initializer 0x142a49050 and its atexit
// destructor 0x142bb05f0.
SettingT<GameSettingCollection> sMenuDispalyHours("sMenuDispalyHours", " hours");
}   // namespace f4m_142a49050

// @f4 0x142a490a0
// `dynamic initializer for 'sMenuDispalyMinuteAbbreviation''   menugamesettings.cpp:673
namespace f4m_142a490b0 {
// src: PC_PDB_2019 0x142a490b0: sMenuDispalyMinuteAbbreviation. One definition, two functions: its dynamic initializer 0x142a490b0 and its atexit
// destructor 0x142bb0630.
SettingT<GameSettingCollection> sMenuDispalyMinuteAbbreviation("sMenuDispalyMinuteAbbreviation", "m");
}   // namespace f4m_142a490b0

// @f4 0x142a49100
// `dynamic initializer for 'sMenuDispalyMinutes''   menugamesettings.cpp:676
namespace f4m_142a49110 {
// src: PC_PDB_2019 0x142a49110: sMenuDispalyMinutes. One definition, two functions: its dynamic initializer 0x142a49110 and its atexit
// destructor 0x142bb0670.
SettingT<GameSettingCollection> sMenuDispalyMinutes("sMenuDispalyMinutes", " minutes");
}   // namespace f4m_142a49110

// @f4 0x142a49160
// `dynamic initializer for 'sMenuDisplayAutosaveName''   menugamesettings.cpp:667
namespace f4m_142a49170 {
// src: PC_PDB_2019 0x142a49170: sMenuDisplayAutosaveName. One definition, two functions: its dynamic initializer 0x142a49170 and its atexit
// destructor 0x142bb06b0.
SettingT<GameSettingCollection> sMenuDisplayAutosaveName("sMenuDisplayAutosaveName", "Autosave");
}   // namespace f4m_142a49170

// @f4 0x142a491c0
// `dynamic initializer for 'sMenuDisplayDayString''   menugamesettings.cpp:670
namespace f4m_142a491d0 {
// src: PC_PDB_2019 0x142a491d0: sMenuDisplayDayString. One definition, two functions: its dynamic initializer 0x142a491d0 and its atexit
// destructor 0x142bb06f0.
SettingT<GameSettingCollection> sMenuDisplayDayString("sMenuDisplayDayString", "Day");
}   // namespace f4m_142a491d0

// @f4 0x142a49220
// `dynamic initializer for 'sMenuDisplayExitsaveName''   menugamesettings.cpp:665
namespace f4m_142a49230 {
// src: PC_PDB_2019 0x142a49230: sMenuDisplayExitsaveName. One definition, two functions: its dynamic initializer 0x142a49230 and its atexit
// destructor 0x142bb0730.
SettingT<GameSettingCollection> sMenuDisplayExitsaveName("sMenuDisplayExitsaveName", "Exitsave");
}   // namespace f4m_142a49230

// @f4 0x142a49280
// `dynamic initializer for 'sMenuDisplayLevelString''   menugamesettings.cpp:668
namespace f4m_142a49290 {
// src: PC_PDB_2019 0x142a49290: sMenuDisplayLevelString. One definition, two functions: its dynamic initializer 0x142a49290 and its atexit
// destructor 0x142bb0770.
SettingT<GameSettingCollection> sMenuDisplayLevelString("sMenuDisplayLevelString", "Level");
}   // namespace f4m_142a49290

// @f4 0x142a492e0
// `dynamic initializer for 'sMenuDisplayNewSave''   menugamesettings.cpp:664
namespace f4m_142a492f0 {
// src: PC_PDB_2019 0x142a492f0: sMenuDisplayNewSave. One definition, two functions: its dynamic initializer 0x142a492f0 and its atexit
// destructor 0x142bb07b0.
SettingT<GameSettingCollection> sMenuDisplayNewSave("sMenuDisplayNewSave", "New Save");
}   // namespace f4m_142a492f0

// @f4 0x142a49340
// `dynamic initializer for 'sMenuDisplayNoSaves''   menugamesettings.cpp:663
namespace f4m_142a49350 {
// src: PC_PDB_2019 0x142a49350: sMenuDisplayNoSaves. One definition, two functions: its dynamic initializer 0x142a49350 and its atexit
// destructor 0x142bb07f0.
SettingT<GameSettingCollection> sMenuDisplayNoSaves("sMenuDisplayNoSaves", "No saved games.");
}   // namespace f4m_142a49350

// @f4 0x142a493a0
// `dynamic initializer for 'sMenuDisplayPlayTime''   menugamesettings.cpp:662
namespace f4m_142a493b0 {
// src: PC_PDB_2019 0x142a493b0: sMenuDisplayPlayTime. One definition, two functions: its dynamic initializer 0x142a493b0 and its atexit
// destructor 0x142bb0830.
SettingT<GameSettingCollection> sMenuDisplayPlayTime("sMenuDisplayPlayTime", "Play Time");
}   // namespace f4m_142a493b0

// @f4 0x142a49400
// `dynamic initializer for 'sMenuDisplayQuicksaveName''   menugamesettings.cpp:666
namespace f4m_142a49410 {
// src: PC_PDB_2019 0x142a49410: sMenuDisplayQuicksaveName. One definition, two functions: its dynamic initializer 0x142a49410 and its atexit
// destructor 0x142bb0870.
SettingT<GameSettingCollection> sMenuDisplayQuicksaveName("sMenuDisplayQuicksaveName", "Quicksave");
}   // namespace f4m_142a49410

// @f4 0x142a49460
// `dynamic initializer for 'sMenuDisplaySave''   menugamesettings.cpp:661
namespace f4m_142a49470 {
// src: PC_PDB_2019 0x142a49470: sMenuDisplaySave. One definition, two functions: its dynamic initializer 0x142a49470 and its atexit
// destructor 0x142bb08b0.
SettingT<GameSettingCollection> sMenuDisplaySave("sMenuDisplaySave", "Save");
}   // namespace f4m_142a49470

// @f4 0x142a494c0
// `dynamic initializer for 'sMenuDisplayShortXBoxSaveMessage''   menugamesettings.cpp:660
namespace f4m_142a494d0 {
// src: PC_PDB_2019 0x142a494d0: sMenuDisplayShortXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a494d0 and its atexit
// destructor 0x142bb08f0.
SettingT<GameSettingCollection> sMenuDisplayShortXBoxSaveMessage("sMenuDisplayShortXBoxSaveMessage", "Saving...");
}   // namespace f4m_142a494d0

// @f4 0x142a49520
// `dynamic initializer for 'sMenuDisplayUnknownLocationString''   menugamesettings.cpp:669
namespace f4m_142a49530 {
// src: PC_PDB_2019 0x142a49530: sMenuDisplayUnknownLocationString. One definition, two functions: its dynamic initializer 0x142a49530 and its atexit
// destructor 0x142bb0930.
SettingT<GameSettingCollection> sMenuDisplayUnknownLocationString("sMenuDisplayUnknownLocationString", "Unknown Location");
}   // namespace f4m_142a49530

// @f4 0x142a49580
// `dynamic initializer for 'sMenuDisplayXBoxSaveMessage''   menugamesettings.cpp:659
namespace f4m_142a49590 {
// src: PC_PDB_2019 0x142a49590: sMenuDisplayXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a49590 and its atexit
// destructor 0x142bb0970.
SettingT<GameSettingCollection> sMenuDisplayXBoxSaveMessage("sMenuDisplayXBoxSaveMessage", "Saving content. Please don't turn off your console.");
}   // namespace f4m_142a49590

// @f4 0x142a495e0
// `dynamic initializer for 'sMisc''   menugamesettings.cpp:167
namespace f4m_142a495f0 {
// src: PC_PDB_2019 0x142a495f0: sMisc. One definition, two functions: its dynamic initializer 0x142a495f0 and its atexit
// destructor 0x142bb09b0.
SettingT<GameSettingCollection> sMisc("sMisc", "MISC");
}   // namespace f4m_142a495f0

// @f4 0x142a49640
// `dynamic initializer for 'sMiscConstantEffect''   menugamesettings.cpp:745
namespace f4m_142a49650 {
// src: PC_PDB_2019 0x142a49650: sMiscConstantEffect. One definition, two functions: its dynamic initializer 0x142a49650 and its atexit
// destructor 0x142bb09f0.
SettingT<GameSettingCollection> sMiscConstantEffect("sMiscConstantEffect", "Constant Effect");
}   // namespace f4m_142a49650

// @f4 0x142a496a0
// `dynamic initializer for 'sMiscPlayerDeadLoadOption''   menugamesettings.cpp:808
namespace f4m_142a496b0 {
// src: PC_PDB_2019 0x142a496b0: sMiscPlayerDeadLoadOption. One definition, two functions: its dynamic initializer 0x142a496b0 and its atexit
// destructor 0x142bb0a30.
SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption("sMiscPlayerDeadLoadOption", "Reload");
}   // namespace f4m_142a496b0

// @f4 0x142a49700
// `dynamic initializer for 'sMiscPlayerDeadMenuOption''   menugamesettings.cpp:809
namespace f4m_142a49710 {
// src: PC_PDB_2019 0x142a49710: sMiscPlayerDeadMenuOption. One definition, two functions: its dynamic initializer 0x142a49710 and its atexit
// destructor 0x142bb0a70.
SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption("sMiscPlayerDeadMenuOption", "Main Menu");
}   // namespace f4m_142a49710

// @f4 0x142a49760
// `dynamic initializer for 'sMiscPlayerDeadMessage''   menugamesettings.cpp:807
namespace f4m_142a49770 {
// src: PC_PDB_2019 0x142a49770: sMiscPlayerDeadMessage. One definition, two functions: its dynamic initializer 0x142a49770 and its atexit
// destructor 0x142bb0ab0.
SettingT<GameSettingCollection> sMiscPlayerDeadMessage("sMiscPlayerDeadMessage", "Reloading the most recent save game");
}   // namespace f4m_142a49770

// @f4 0x142a497c0
// `dynamic initializer for 'sMiscQuestDescription''   menugamesettings.cpp:97
namespace f4m_142a497d0 {
// src: PC_PDB_2019 0x142a497d0: sMiscQuestDescription. One definition, two functions: its dynamic initializer 0x142a497d0 and its atexit
// destructor 0x142bb0af0.
SettingT<GameSettingCollection> sMiscQuestDescription("sMiscQuestDescription", "Miscellaneous quests!");
}   // namespace f4m_142a497d0

// @f4 0x142a49820
// `dynamic initializer for 'sMiscQuestName''   menugamesettings.cpp:96
namespace f4m_142a49830 {
// src: PC_PDB_2019 0x142a49830: sMiscQuestName. One definition, two functions: its dynamic initializer 0x142a49830 and its atexit
// destructor 0x142bb0b30.
SettingT<GameSettingCollection> sMiscQuestName("sMiscQuestName", "Miscellaneous");
}   // namespace f4m_142a49830

// @f4 0x142a49880
// `dynamic initializer for 'sMiscUnknownEffect''   menugamesettings.cpp:744
namespace f4m_142a49890 {
// src: PC_PDB_2019 0x142a49890: sMiscUnknownEffect. One definition, two functions: its dynamic initializer 0x142a49890 and its atexit
// destructor 0x142bb0b70.
SettingT<GameSettingCollection> sMiscUnknownEffect("sMiscUnknownEffect", "(Unknown Effect)");
}   // namespace f4m_142a49890

// @f4 0x142a498e0
// `dynamic initializer for 'sMissingImage''   menugamesettings.cpp:101
namespace f4m_142a498f0 {
// src: PC_PDB_2019 0x142a498f0: sMissingImage. One definition, two functions: its dynamic initializer 0x142a498f0 and its atexit
// destructor 0x142bb0bb0.
SettingT<GameSettingCollection> sMissingImage("sMissingImage", "Data\\Textures\\Interface\\Shared\\missing_image.dds");
}   // namespace f4m_142a498f0

// @f4 0x142a49940
// `dynamic initializer for 'sMissingName''   menugamesettings.cpp:100
namespace f4m_142a49950 {
// src: PC_PDB_2019 0x142a49950: sMissingName. One definition, two functions: its dynamic initializer 0x142a49950 and its atexit
// destructor 0x142bb0bf0.
SettingT<GameSettingCollection> sMissingName("sMissingName", "[Missing Name]");
}   // namespace f4m_142a49950

// @f4 0x142a499a0
// `dynamic initializer for 'sModMenuCannotBuild''   menugamesettings.cpp:1122
namespace f4m_142a499b0 {
// src: PC_PDB_2019 0x142a499b0: sModMenuCannotBuild. One definition, two functions: its dynamic initializer 0x142a499b0 and its atexit
// destructor 0x142bb0c30.
SettingT<GameSettingCollection> sModMenuCannotBuild("sModMenuCannotBuild", "Requirements not met.");
}   // namespace f4m_142a499b0

// @f4 0x142a49a00
// `dynamic initializer for 'sModMenuCannotDetach''   menugamesettings.cpp:1115
namespace f4m_142a49a10 {
// src: PC_PDB_2019 0x142a49a10: sModMenuCannotDetach. One definition, two functions: its dynamic initializer 0x142a49a10 and its atexit
// destructor 0x142bb0c70.
SettingT<GameSettingCollection> sModMenuCannotDetach("sModMenuCannotDetach", "Mod cannot be detached.");
}   // namespace f4m_142a49a10

// @f4 0x142a49a60
// `dynamic initializer for 'sModMenuNoArmorToMod''   menugamesettings.cpp:1117
namespace f4m_142a49a70 {
// src: PC_PDB_2019 0x142a49a70: sModMenuNoArmorToMod. One definition, two functions: its dynamic initializer 0x142a49a70 and its atexit
// destructor 0x142bb0cb0.
SettingT<GameSettingCollection> sModMenuNoArmorToMod("sModMenuNoArmorToMod", "You have no armor to modify.");
}   // namespace f4m_142a49a70

// @f4 0x142a49ac0
// `dynamic initializer for 'sModMenuNoPowerArmorToMod''   menugamesettings.cpp:1119
namespace f4m_142a49ad0 {
// src: PC_PDB_2019 0x142a49ad0: sModMenuNoPowerArmorToMod. One definition, two functions: its dynamic initializer 0x142a49ad0 and its atexit
// destructor 0x142bb0cf0.
SettingT<GameSettingCollection> sModMenuNoPowerArmorToMod("sModMenuNoPowerArmorToMod", "No pieces equipped on Power Armor to modify.");
}   // namespace f4m_142a49ad0

// @f4 0x142a49b20
// `dynamic initializer for 'sModMenuNoWeaponsToMod''   menugamesettings.cpp:1118
namespace f4m_142a49b30 {
// src: PC_PDB_2019 0x142a49b30: sModMenuNoWeaponsToMod. One definition, two functions: its dynamic initializer 0x142a49b30 and its atexit
// destructor 0x142bb0d30.
SettingT<GameSettingCollection> sModMenuNoWeaponsToMod("sModMenuNoWeaponsToMod", "You have no weapons to modify.");
}   // namespace f4m_142a49b30

// @f4 0x142a49b80
// `dynamic initializer for 'sModMenuNone''   menugamesettings.cpp:1116
namespace f4m_142a49b90 {
// src: PC_PDB_2019 0x142a49b90: sModMenuNone. One definition, two functions: its dynamic initializer 0x142a49b90 and its atexit
// destructor 0x142bb0d70.
SettingT<GameSettingCollection> sModMenuNone("sModMenuNone", "None");
}   // namespace f4m_142a49b90

// @f4 0x142a49be0
// `dynamic initializer for 'sModdedString''   menugamesettings.cpp:531
namespace f4m_142a49bf0 {
// src: PC_PDB_2019 0x142a49bf0: sModdedString. One definition, two functions: its dynamic initializer 0x142a49bf0 and its atexit
// destructor 0x142bb0db0.
SettingT<GameSettingCollection> sModdedString("sModdedString", "Modded");
}   // namespace f4m_142a49bf0

// @f4 0x142a49c40
// `dynamic initializer for 'sMustBuildBaseBot''   menugamesettings.cpp:889
namespace f4m_142a49c50 {
// src: PC_PDB_2019 0x142a49c50: sMustBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a49c50 and its atexit
// destructor 0x142bb0df0.
SettingT<GameSettingCollection> sMustBuildBaseBot("sMustBuildBaseBot", "You must build the base bot first");
}   // namespace f4m_142a49c50

// @f4 0x142a49ca0
// `dynamic initializer for 'sName''   menugamesettings.cpp:145
namespace f4m_142a49cb0 {
// src: PC_PDB_2019 0x142a49cb0: sName. One definition, two functions: its dynamic initializer 0x142a49cb0 and its atexit
// destructor 0x142bb0e30.
SettingT<GameSettingCollection> sName("sName", "Name");
}   // namespace f4m_142a49cb0

// @f4 0x142a49d00
// `dynamic initializer for 'sNext''   menugamesettings.cpp:71
namespace f4m_142a49d10 {
// src: PC_PDB_2019 0x142a49d10: sNext. One definition, two functions: its dynamic initializer 0x142a49d10 and its atexit
// destructor 0x142bb0e70.
SettingT<GameSettingCollection> sNext("sNext", "Next");
}   // namespace f4m_142a49d10

// @f4 0x142a49d60
// `dynamic initializer for 'sNextRankAvailableText''   menugamesettings.cpp:370
namespace f4m_142a49d70 {
// src: PC_PDB_2019 0x142a49d70: sNextRankAvailableText. One definition, two functions: its dynamic initializer 0x142a49d70 and its atexit
// destructor 0x142bb0eb0.
SettingT<GameSettingCollection> sNextRankAvailableText("sNextRankAvailableText", "NEXT RANK AVAILABLE!");
}   // namespace f4m_142a49d70

// @f4 0x142a49dc0
// `dynamic initializer for 'sNo''   menugamesettings.cpp:68
namespace f4m_142a49dd0 {
// src: PC_PDB_2019 0x142a49dd0: sNo. One definition, two functions: its dynamic initializer 0x142a49dd0 and its atexit
// destructor 0x142bb0ef0.
SettingT<GameSettingCollection> sNo("sNo", "No");
}   // namespace f4m_142a49dd0

// @f4 0x142a49e20
// `dynamic initializer for 'sNoAmmo''   menugamesettings.cpp:111
namespace f4m_142a49e30 {
// src: PC_PDB_2019 0x142a49e30: sNoAmmo. One definition, two functions: its dynamic initializer 0x142a49e30 and its atexit
// destructor 0x142bb0f30.
SettingT<GameSettingCollection> sNoAmmo("sNoAmmo", "Missing required ammo.");
}   // namespace f4m_142a49e30

// @f4 0x142a49e80
// `dynamic initializer for 'sNoChildUse''   menugamesettings.cpp:759
namespace f4m_142a49e90 {
// src: PC_PDB_2019 0x142a49e90: sNoChildUse. One definition, two functions: its dynamic initializer 0x142a49e90 and its atexit
// destructor 0x142bb0f70.
SettingT<GameSettingCollection> sNoChildUse("sNoChildUse", "Children cannot use that.");
}   // namespace f4m_142a49e90

// @f4 0x142a49ee0
// `dynamic initializer for 'sNoEatItem''   menugamesettings.cpp:767
namespace f4m_142a49ef0 {
// src: PC_PDB_2019 0x142a49ef0: sNoEatItem. One definition, two functions: its dynamic initializer 0x142a49ef0 and its atexit
// destructor 0x142bb0fb0.
SettingT<GameSettingCollection> sNoEatItem("sNoEatItem", "You shouldn't eat that.");
}   // namespace f4m_142a49ef0

// @f4 0x142a49f40
// `dynamic initializer for 'sNoEatQuestItem''   menugamesettings.cpp:766
namespace f4m_142a49f50 {
// src: PC_PDB_2019 0x142a49f50: sNoEatQuestItem. One definition, two functions: its dynamic initializer 0x142a49f50 and its atexit
// destructor 0x142bb0ff0.
SettingT<GameSettingCollection> sNoEatQuestItem("sNoEatQuestItem", "You can not eat quest items.");
}   // namespace f4m_142a49f50

// @f4 0x142a49fa0
// `dynamic initializer for 'sNoFastTravelAlarm''   menugamesettings.cpp:783
namespace f4m_142a49fb0 {
// src: PC_PDB_2019 0x142a49fb0: sNoFastTravelAlarm. One definition, two functions: its dynamic initializer 0x142a49fb0 and its atexit
// destructor 0x142bb1030.
SettingT<GameSettingCollection> sNoFastTravelAlarm("sNoFastTravelAlarm", "You cannot fast travel while guards are pursuing you.");
}   // namespace f4m_142a49fb0

// @f4 0x142a4a000
// `dynamic initializer for 'sNoFastTravelCell''   menugamesettings.cpp:778
namespace f4m_142a4a010 {
// src: PC_PDB_2019 0x142a4a010: sNoFastTravelCell. One definition, two functions: its dynamic initializer 0x142a4a010 and its atexit
// destructor 0x142bb1070.
SettingT<GameSettingCollection> sNoFastTravelCell("sNoFastTravelCell", "You cannot fast travel from this location.");
}   // namespace f4m_142a4a010

// @f4 0x142a4a060
// `dynamic initializer for 'sNoFastTravelCombat''   menugamesettings.cpp:776
namespace f4m_142a4a070 {
// src: PC_PDB_2019 0x142a4a070: sNoFastTravelCombat. One definition, two functions: its dynamic initializer 0x142a4a070 and its atexit
// destructor 0x142bb10b0.
SettingT<GameSettingCollection> sNoFastTravelCombat("sNoFastTravelCombat", "You cannot fast travel during combat!");
}   // namespace f4m_142a4a070

// @f4 0x142a4a0c0
// `dynamic initializer for 'sNoFastTravelDefault''   menugamesettings.cpp:775
namespace f4m_142a4a0d0 {
// src: PC_PDB_2019 0x142a4a0d0: sNoFastTravelDefault. One definition, two functions: its dynamic initializer 0x142a4a0d0 and its atexit
// destructor 0x142bb10f0.
SettingT<GameSettingCollection> sNoFastTravelDefault("sNoFastTravelDefault", "You cannot fast travel at this time.");
}   // namespace f4m_142a4a0d0

// @f4 0x142a4a120
// `dynamic initializer for 'sNoFastTravelHostileActorsNear''   menugamesettings.cpp:777
namespace f4m_142a4a130 {
// src: PC_PDB_2019 0x142a4a130: sNoFastTravelHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a130 and its atexit
// destructor 0x142bb1130.
SettingT<GameSettingCollection> sNoFastTravelHostileActorsNear("sNoFastTravelHostileActorsNear", "You cannot fast travel when enemies are nearby.");
}   // namespace f4m_142a4a130

// @f4 0x142a4a180
// `dynamic initializer for 'sNoFastTravelInAir''   menugamesettings.cpp:784
namespace f4m_142a4a190 {
// src: PC_PDB_2019 0x142a4a190: sNoFastTravelInAir. One definition, two functions: its dynamic initializer 0x142a4a190 and its atexit
// destructor 0x142bb1170.
SettingT<GameSettingCollection> sNoFastTravelInAir("sNoFastTravelInAir", "You can't fast travel while jumping or falling.");
}   // namespace f4m_142a4a190

// @f4 0x142a4a1e0
// `dynamic initializer for 'sNoFastTravelOverencumbered''   menugamesettings.cpp:780
namespace f4m_142a4a1f0 {
// src: PC_PDB_2019 0x142a4a1f0: sNoFastTravelOverencumbered. One definition, two functions: its dynamic initializer 0x142a4a1f0 and its atexit
// destructor 0x142bb11b0.
SettingT<GameSettingCollection> sNoFastTravelOverencumbered("sNoFastTravelOverencumbered", "You cannot fast travel while overencumbered.");
}   // namespace f4m_142a4a1f0

// @f4 0x142a4a240
// `dynamic initializer for 'sNoFastTravelScriptBlock''   menugamesettings.cpp:779
namespace f4m_142a4a250 {
// src: PC_PDB_2019 0x142a4a250: sNoFastTravelScriptBlock. One definition, two functions: its dynamic initializer 0x142a4a250 and its atexit
// destructor 0x142bb11f0.
SettingT<GameSettingCollection> sNoFastTravelScriptBlock("sNoFastTravelScriptBlock", "Fast travel is currently unavailable from this location.");
}   // namespace f4m_142a4a250

// @f4 0x142a4a2a0
// `dynamic initializer for 'sNoFastTravelSurvivalMode''   menugamesettings.cpp:786
namespace f4m_142a4a2b0 {
// src: PC_PDB_2019 0x142a4a2b0: sNoFastTravelSurvivalMode. One definition, two functions: its dynamic initializer 0x142a4a2b0 and its atexit
// destructor 0x142bb1230.
SettingT<GameSettingCollection> sNoFastTravelSurvivalMode("sNoFastTravelSurvivalMode", "You cannot fast travel to this location.");
}   // namespace f4m_142a4a2b0

// @f4 0x142a4a300
// `dynamic initializer for 'sNoFastTravelSurvivalModeOfferToPlaceMarker''   menugamesettings.cpp:787
namespace f4m_142a4a310 {
// src: PC_PDB_2019 0x142a4a310: sNoFastTravelSurvivalModeOfferToPlaceMarker. One definition, two functions: its dynamic initializer 0x142a4a310 and its atexit
// destructor 0x142bb1270.
SettingT<GameSettingCollection> sNoFastTravelSurvivalModeOfferToPlaceMarker("sNoFastTravelSurvivalModeOfferToPlaceMarker", "You cannot fast travel to this location. Place marker?");
}   // namespace f4m_142a4a310

// @f4 0x142a4a360
// `dynamic initializer for 'sNoFastTravelUndiscovered''   menugamesettings.cpp:782
namespace f4m_142a4a370 {
// src: PC_PDB_2019 0x142a4a370: sNoFastTravelUndiscovered. One definition, two functions: its dynamic initializer 0x142a4a370 and its atexit
// destructor 0x142bb12b0.
SettingT<GameSettingCollection> sNoFastTravelUndiscovered("sNoFastTravelUndiscovered", "You have not discovered this location yet.");
}   // namespace f4m_142a4a370

// @f4 0x142a4a3c0
// `dynamic initializer for 'sNoFastTravelVertibirdExterior''   menugamesettings.cpp:785
namespace f4m_142a4a3d0 {
// src: PC_PDB_2019 0x142a4a3d0: sNoFastTravelVertibirdExterior. One definition, two functions: its dynamic initializer 0x142a4a3d0 and its atexit
// destructor 0x142bb12f0.
SettingT<GameSettingCollection> sNoFastTravelVertibirdExterior("sNoFastTravelVertibirdExterior", "You can only travel to an exterior location on a Vertibird.");
}   // namespace f4m_142a4a3d0

// @f4 0x142a4a420
// `dynamic initializer for 'sNoItemsToRepair''   menugamesettings.cpp:496
namespace f4m_142a4a430 {
// src: PC_PDB_2019 0x142a4a430: sNoItemsToRepair. One definition, two functions: its dynamic initializer 0x142a4a430 and its atexit
// destructor 0x142bb1330.
SettingT<GameSettingCollection> sNoItemsToRepair("sNoItemsToRepair", "No items to repair");
}   // namespace f4m_142a4a430

// @f4 0x142a4a480
// `dynamic initializer for 'sNoJumpWarning''   menugamesettings.cpp:580
namespace f4m_142a4a490 {
// src: PC_PDB_2019 0x142a4a490: sNoJumpWarning. One definition, two functions: its dynamic initializer 0x142a4a490 and its atexit
// destructor 0x142bb1370.
SettingT<GameSettingCollection> sNoJumpWarning("sNoJumpWarning", "You can not drop objects while in the air.");
}   // namespace f4m_142a4a490

// @f4 0x142a4a4e0
// `dynamic initializer for 'sNoKeyDropWarning''   menugamesettings.cpp:581
namespace f4m_142a4a4f0 {
// src: PC_PDB_2019 0x142a4a4f0: sNoKeyDropWarning. One definition, two functions: its dynamic initializer 0x142a4a4f0 and its atexit
// destructor 0x142bb13b0.
SettingT<GameSettingCollection> sNoKeyDropWarning("sNoKeyDropWarning", "You cannot drop keys.");
}   // namespace f4m_142a4a4f0

// @f4 0x142a4a540
// `dynamic initializer for 'sNoLockPickIfCrimeAlert''   menugamesettings.cpp:610
namespace f4m_142a4a550 {
// src: PC_PDB_2019 0x142a4a550: sNoLockPickIfCrimeAlert. One definition, two functions: its dynamic initializer 0x142a4a550 and its atexit
// destructor 0x142bb13f0.
SettingT<GameSettingCollection> sNoLockPickIfCrimeAlert("sNoLockPickIfCrimeAlert", "You can't pick a lock while being pursued by guards.");
}   // namespace f4m_142a4a550

// @f4 0x142a4a5a0
// `dynamic initializer for 'sNoMoreFollowers''   menugamesettings.cpp:768
namespace f4m_142a4a5b0 {
// src: PC_PDB_2019 0x142a4a5b0: sNoMoreFollowers. One definition, two functions: its dynamic initializer 0x142a4a5b0 and its atexit
// destructor 0x142bb1430.
SettingT<GameSettingCollection> sNoMoreFollowers("sNoMoreFollowers", "You have too many followers.");
}   // namespace f4m_142a4a5b0

// @f4 0x142a4a600
// `dynamic initializer for 'sNoNeedToRepairMessage''   menugamesettings.cpp:850
namespace f4m_142a4a610 {
// src: PC_PDB_2019 0x142a4a610: sNoNeedToRepairMessage. One definition, two functions: its dynamic initializer 0x142a4a610 and its atexit
// destructor 0x142bb1470.
SettingT<GameSettingCollection> sNoNeedToRepairMessage("sNoNeedToRepairMessage", "This item does not need to be repaired.");
}   // namespace f4m_142a4a610

// @f4 0x142a4a660
// `dynamic initializer for 'sNoPickpocketAgain''   menugamesettings.cpp:758
namespace f4m_142a4a670 {
// src: PC_PDB_2019 0x142a4a670: sNoPickpocketAgain. One definition, two functions: its dynamic initializer 0x142a4a670 and its atexit
// destructor 0x142bb14b0.
SettingT<GameSettingCollection> sNoPickpocketAgain("sNoPickPocketAgain", " has already caught you.");
}   // namespace f4m_142a4a670

// @f4 0x142a4a6c0
// `dynamic initializer for 'sNoRepairHostileActorsNear''   menugamesettings.cpp:501
namespace f4m_142a4a6d0 {
// src: PC_PDB_2019 0x142a4a6d0: sNoRepairHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a6d0 and its atexit
// destructor 0x142bb14f0.
SettingT<GameSettingCollection> sNoRepairHostileActorsNear("sNoRepairHostileActorsNear", "You cannot repair items when enemies are nearby.");
}   // namespace f4m_142a4a6d0

// @f4 0x142a4a720
// `dynamic initializer for 'sNoRepairInCombat''   menugamesettings.cpp:500
namespace f4m_142a4a730 {
// src: PC_PDB_2019 0x142a4a730: sNoRepairInCombat. One definition, two functions: its dynamic initializer 0x142a4a730 and its atexit
// destructor 0x142bb1530.
SettingT<GameSettingCollection> sNoRepairInCombat("sNoRepairInCombat", "You cannot repair items while in combat.");
}   // namespace f4m_142a4a730

// @f4 0x142a4a780
// `dynamic initializer for 'sNoRestart''   menugamesettings.cpp:704
namespace f4m_142a4a790 {
// src: PC_PDB_2019 0x142a4a790: sNoRestart. One definition, two functions: its dynamic initializer 0x142a4a790 and its atexit
// destructor 0x142bb1570.
SettingT<GameSettingCollection> sNoRestart("sNoRestart", "No, keep playing.");
}   // namespace f4m_142a4a790

// @f4 0x142a4a7e0
// `dynamic initializer for 'sNoSitOnOwnedFurniture''   menugamesettings.cpp:760
namespace f4m_142a4a7f0 {
// src: PC_PDB_2019 0x142a4a7f0: sNoSitOnOwnedFurniture. One definition, two functions: its dynamic initializer 0x142a4a7f0 and its atexit
// destructor 0x142bb15b0.
SettingT<GameSettingCollection> sNoSitOnOwnedFurniture("sNoSitOnOwnedFurniture", "You cannot sit on owned furniture.");
}   // namespace f4m_142a4a7f0

// @f4 0x142a4a840
// `dynamic initializer for 'sNoSleepDefault''   menugamesettings.cpp:513
namespace f4m_142a4a850 {
// src: PC_PDB_2019 0x142a4a850: sNoSleepDefault. One definition, two functions: its dynamic initializer 0x142a4a850 and its atexit
// destructor 0x142bb15f0.
SettingT<GameSettingCollection> sNoSleepDefault("sNoSleepDefault", "You cannot sleep at this time.");
}   // namespace f4m_142a4a850

// @f4 0x142a4a8a0
// `dynamic initializer for 'sNoSleepHostileActorsNear''   menugamesettings.cpp:516
namespace f4m_142a4a8b0 {
// src: PC_PDB_2019 0x142a4a8b0: sNoSleepHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a8b0 and its atexit
// destructor 0x142bb1630.
SettingT<GameSettingCollection> sNoSleepHostileActorsNear("sNoSleepHostileActorsNear", "You cannot sleep when enemies are nearby.");
}   // namespace f4m_142a4a8b0

// @f4 0x142a4a900
// `dynamic initializer for 'sNoSleepInAir''   menugamesettings.cpp:517
namespace f4m_142a4a910 {
// src: PC_PDB_2019 0x142a4a910: sNoSleepInAir. One definition, two functions: its dynamic initializer 0x142a4a910 and its atexit
// destructor 0x142bb1670.
SettingT<GameSettingCollection> sNoSleepInAir("sNoSleepInAir", "You cannot sleep in the air.");
}   // namespace f4m_142a4a910

// @f4 0x142a4a960
// `dynamic initializer for 'sNoSleepInCell''   menugamesettings.cpp:518
namespace f4m_142a4a970 {
// src: PC_PDB_2019 0x142a4a970: sNoSleepInCell. One definition, two functions: its dynamic initializer 0x142a4a970 and its atexit
// destructor 0x142bb16b0.
SettingT<GameSettingCollection> sNoSleepInCell("sNoSleepInCell", "You cannot sleep in this location.");
}   // namespace f4m_142a4a970

// @f4 0x142a4a9c0
// `dynamic initializer for 'sNoSleepInOwnedBed''   menugamesettings.cpp:522
namespace f4m_142a4a9d0 {
// src: PC_PDB_2019 0x142a4a9d0: sNoSleepInOwnedBed. One definition, two functions: its dynamic initializer 0x142a4a9d0 and its atexit
// destructor 0x142bb16f0.
SettingT<GameSettingCollection> sNoSleepInOwnedBed("sNoSleepInOwnedBed", "You cannot sleep in an owned bed.");
}   // namespace f4m_142a4a9d0

// @f4 0x142a4aa20
// `dynamic initializer for 'sNoSleepTakingHealthDamage''   menugamesettings.cpp:519
namespace f4m_142a4aa30 {
// src: PC_PDB_2019 0x142a4aa30: sNoSleepTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aa30 and its atexit
// destructor 0x142bb1730.
SettingT<GameSettingCollection> sNoSleepTakingHealthDamage("sNoSleepTakingHealthDamage", "You cannot sleep while taking health damage.");
}   // namespace f4m_142a4aa30

// @f4 0x142a4aa80
// `dynamic initializer for 'sNoSleepTakingRadDamage''   menugamesettings.cpp:520
namespace f4m_142a4aa90 {
// src: PC_PDB_2019 0x142a4aa90: sNoSleepTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4aa90 and its atexit
// destructor 0x142bb1770.
SettingT<GameSettingCollection> sNoSleepTakingRadDamage("sNoSleepTakingRadDamage", "You cannot sleep while taking radiation damage.");
}   // namespace f4m_142a4aa90

// @f4 0x142a4aae0
// `dynamic initializer for 'sNoSleepTrespass''   menugamesettings.cpp:514
namespace f4m_142a4aaf0 {
// src: PC_PDB_2019 0x142a4aaf0: sNoSleepTrespass. One definition, two functions: its dynamic initializer 0x142a4aaf0 and its atexit
// destructor 0x142bb17b0.
SettingT<GameSettingCollection> sNoSleepTrespass("sNoSleepTrespass", "You cannot sleep while trespassing.");
}   // namespace f4m_142a4aaf0

// @f4 0x142a4ab40
// `dynamic initializer for 'sNoSleepWarnToLeave''   menugamesettings.cpp:515
namespace f4m_142a4ab50 {
// src: PC_PDB_2019 0x142a4ab50: sNoSleepWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4ab50 and its atexit
// destructor 0x142bb17f0.
SettingT<GameSettingCollection> sNoSleepWarnToLeave("sNoSleepWarnToLeave", "You cannot sleep while being asked to leave.");
}   // namespace f4m_142a4ab50

// @f4 0x142a4aba0
// `dynamic initializer for 'sNoSleepWhileAlarm''   menugamesettings.cpp:521
namespace f4m_142a4abb0 {
// src: PC_PDB_2019 0x142a4abb0: sNoSleepWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4abb0 and its atexit
// destructor 0x142bb1830.
SettingT<GameSettingCollection> sNoSleepWhileAlarm("sNoSleepWhileAlarm", "You cannot sleep while guards are pursuing you.");
}   // namespace f4m_142a4abb0

// @f4 0x142a4ac00
// `dynamic initializer for 'sNoSpareParts''   menugamesettings.cpp:497
namespace f4m_142a4ac10 {
// src: PC_PDB_2019 0x142a4ac10: sNoSpareParts. One definition, two functions: its dynamic initializer 0x142a4ac10 and its atexit
// destructor 0x142bb1870.
SettingT<GameSettingCollection> sNoSpareParts("sNoSpareParts", "NO USABLE SPARE PARTS");
}   // namespace f4m_142a4ac10

// @f4 0x142a4ac60
// `dynamic initializer for 'sNoTalkFleeing''   menugamesettings.cpp:757
namespace f4m_142a4ac70 {
// src: PC_PDB_2019 0x142a4ac70: sNoTalkFleeing. One definition, two functions: its dynamic initializer 0x142a4ac70 and its atexit
// destructor 0x142bb18b0.
SettingT<GameSettingCollection> sNoTalkFleeing("sNoTalkFleeing", " is fleeing for their life.");
}   // namespace f4m_142a4ac70

// @f4 0x142a4acc0
// `dynamic initializer for 'sNoTalkUnConscious''   menugamesettings.cpp:756
namespace f4m_142a4acd0 {
// src: PC_PDB_2019 0x142a4acd0: sNoTalkUnConscious. One definition, two functions: its dynamic initializer 0x142a4acd0 and its atexit
// destructor 0x142bb18f0.
SettingT<GameSettingCollection> sNoTalkUnConscious("sNoTalkUnConscious", " is unconscious.");
}   // namespace f4m_142a4acd0

// @f4 0x142a4ad20
// `dynamic initializer for 'sNoWaitDefault''   menugamesettings.cpp:504
namespace f4m_142a4ad30 {
// src: PC_PDB_2019 0x142a4ad30: sNoWaitDefault. One definition, two functions: its dynamic initializer 0x142a4ad30 and its atexit
// destructor 0x142bb1930.
SettingT<GameSettingCollection> sNoWaitDefault("sNoWaitDefault", "You cannot wait at this time.");
}   // namespace f4m_142a4ad30

// @f4 0x142a4ad80
// `dynamic initializer for 'sNoWaitHostileActorsNear''   menugamesettings.cpp:507
namespace f4m_142a4ad90 {
// src: PC_PDB_2019 0x142a4ad90: sNoWaitHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4ad90 and its atexit
// destructor 0x142bb1970.
SettingT<GameSettingCollection> sNoWaitHostileActorsNear("sNoWaitHostileActorsNear", "You cannot wait when enemies are nearby.");
}   // namespace f4m_142a4ad90

// @f4 0x142a4ade0
// `dynamic initializer for 'sNoWaitInAir''   menugamesettings.cpp:508
namespace f4m_142a4adf0 {
// src: PC_PDB_2019 0x142a4adf0: sNoWaitInAir. One definition, two functions: its dynamic initializer 0x142a4adf0 and its atexit
// destructor 0x142bb19b0.
SettingT<GameSettingCollection> sNoWaitInAir("sNoWaitInAir", "You cannot wait in the air.");
}   // namespace f4m_142a4adf0

// @f4 0x142a4ae40
// `dynamic initializer for 'sNoWaitInCell''   menugamesettings.cpp:509
namespace f4m_142a4ae50 {
// src: PC_PDB_2019 0x142a4ae50: sNoWaitInCell. One definition, two functions: its dynamic initializer 0x142a4ae50 and its atexit
// destructor 0x142bb19f0.
SettingT<GameSettingCollection> sNoWaitInCell("sNoWaitInCell", "You cannot wait in this location.");
}   // namespace f4m_142a4ae50

// @f4 0x142a4aea0
// `dynamic initializer for 'sNoWaitTakingHealthDamage''   menugamesettings.cpp:510
namespace f4m_142a4aeb0 {
// src: PC_PDB_2019 0x142a4aeb0: sNoWaitTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aeb0 and its atexit
// destructor 0x142bb1a30.
SettingT<GameSettingCollection> sNoWaitTakingHealthDamage("sNoWaitTakingHealthDamage", "You cannot wait while taking health damage.");
}   // namespace f4m_142a4aeb0

// @f4 0x142a4af00
// `dynamic initializer for 'sNoWaitTakingRadDamage''   menugamesettings.cpp:511
namespace f4m_142a4af10 {
// src: PC_PDB_2019 0x142a4af10: sNoWaitTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4af10 and its atexit
// destructor 0x142bb1a70.
SettingT<GameSettingCollection> sNoWaitTakingRadDamage("sNoWaitTakingRadDamage", "You cannot wait while taking radiation damage.");
}   // namespace f4m_142a4af10

// @f4 0x142a4af60
// `dynamic initializer for 'sNoWaitTrespass''   menugamesettings.cpp:505
namespace f4m_142a4af70 {
// src: PC_PDB_2019 0x142a4af70: sNoWaitTrespass. One definition, two functions: its dynamic initializer 0x142a4af70 and its atexit
// destructor 0x142bb1ab0.
SettingT<GameSettingCollection> sNoWaitTrespass("sNoWaitTrespass", "You cannot wait while trespassing.");
}   // namespace f4m_142a4af70

// @f4 0x142a4afc0
// `dynamic initializer for 'sNoWaitWarnToLeave''   menugamesettings.cpp:506
namespace f4m_142a4afd0 {
// src: PC_PDB_2019 0x142a4afd0: sNoWaitWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4afd0 and its atexit
// destructor 0x142bb1af0.
SettingT<GameSettingCollection> sNoWaitWarnToLeave("sNoWaitWarnToLeave", "You cannot wait while being asked to leave.");
}   // namespace f4m_142a4afd0

// @f4 0x142a4b020
// `dynamic initializer for 'sNoWaitWhileAlarm''   menugamesettings.cpp:512
namespace f4m_142a4b030 {
// src: PC_PDB_2019 0x142a4b030: sNoWaitWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4b030 and its atexit
// destructor 0x142bb1b30.
SettingT<GameSettingCollection> sNoWaitWhileAlarm("sNoWaitWhileAlarm", "You cannot wait while guards are pursuing you.");
}   // namespace f4m_142a4b030

// @f4 0x142a4b080
// `dynamic initializer for 'sNone''   menugamesettings.cpp:82
namespace f4m_142a4b090 {
// src: PC_PDB_2019 0x142a4b090: sNone. One definition, two functions: its dynamic initializer 0x142a4b090 and its atexit
// destructor 0x142bb1b70.
SettingT<GameSettingCollection> sNone("sNone", "None");
}   // namespace f4m_142a4b090

// @f4 0x142a4b0e0
// `dynamic initializer for 'sNotAllowedToUseAutoDoorsWhileonHorse''   menugamesettings.cpp:799
namespace f4m_142a4b0f0 {
// src: PC_PDB_2019 0x142a4b0f0: sNotAllowedToUseAutoDoorsWhileonHorse. One definition, two functions: its dynamic initializer 0x142a4b0f0 and its atexit
// destructor 0x142bb1bb0.
SettingT<GameSettingCollection> sNotAllowedToUseAutoDoorsWhileonHorse("sNotAllowedToUseAutoDoorsWhileonHorse", "Dismount Horse before going through door.");
}   // namespace f4m_142a4b0f0

// @f4 0x142a4b140
// `dynamic initializer for 'sNotEnoughRoomWarning''   menugamesettings.cpp:579
namespace f4m_142a4b150 {
// src: PC_PDB_2019 0x142a4b150: sNotEnoughRoomWarning. One definition, two functions: its dynamic initializer 0x142a4b150 and its atexit
// destructor 0x142bb1bf0.
SettingT<GameSettingCollection> sNotEnoughRoomWarning("sNotEnoughRoomWarning", "You do not have enough room to drop this object.");
}   // namespace f4m_142a4b150

// @f4 0x142a4b1a0
// `dynamic initializer for 'sNotEnoughVendorGold''   menugamesettings.cpp:122
namespace f4m_142a4b1b0 {
// src: PC_PDB_2019 0x142a4b1b0: sNotEnoughVendorGold. One definition, two functions: its dynamic initializer 0x142a4b1b0 and its atexit
// destructor 0x142bb1c30.
SettingT<GameSettingCollection> sNotEnoughVendorGold("sNotEnoughVendorGold", "Transaction value: %d gold.\nVendor only has %d gold.");
}   // namespace f4m_142a4b1b0

// @f4 0x142a4b200
// `dynamic initializer for 'sNoviceDisplayName''   menugamesettings.cpp:981
namespace f4m_142a4b210 {
// src: PC_PDB_2019 0x142a4b210: sNoviceDisplayName. One definition, two functions: its dynamic initializer 0x142a4b210 and its atexit
// destructor 0x142bb1c70.
SettingT<GameSettingCollection> sNoviceDisplayName("sNoviceDisplayName", "Novice");
}   // namespace f4m_142a4b210

// @f4 0x142a4b260
// `dynamic initializer for 'sNumberAbbrev''   menugamesettings.cpp:134
namespace f4m_142a4b270 {
// src: PC_PDB_2019 0x142a4b270: sNumberAbbrev. One definition, two functions: its dynamic initializer 0x142a4b270 and its atexit
// destructor 0x142bb1cb0.
SettingT<GameSettingCollection> sNumberAbbrev("sNumberAbbrev", "No.");
}   // namespace f4m_142a4b270

// @f4 0x142a4b2c0
// `dynamic initializer for 'sObjectInUse''   menugamesettings.cpp:108
namespace f4m_142a4b2d0 {
// src: PC_PDB_2019 0x142a4b2d0: sObjectInUse. One definition, two functions: its dynamic initializer 0x142a4b2d0 and its atexit
// destructor 0x142bb1cf0.
SettingT<GameSettingCollection> sObjectInUse("sObjectInUse", "This object is already in use by someone else.");
}   // namespace f4m_142a4b2d0

// @f4 0x142a4b320
// `dynamic initializer for 'sOf''   menugamesettings.cpp:524
namespace f4m_142a4b330 {
// src: PC_PDB_2019 0x142a4b330: sOf. One definition, two functions: its dynamic initializer 0x142a4b330 and its atexit
// destructor 0x142bb1d30.
SettingT<GameSettingCollection> sOf("sOf", " of ");
}   // namespace f4m_142a4b330

// @f4 0x142a4b380
// `dynamic initializer for 'sOff''   menugamesettings.cpp:85
namespace f4m_142a4b390 {
// src: PC_PDB_2019 0x142a4b390: sOff. One definition, two functions: its dynamic initializer 0x142a4b390 and its atexit
// destructor 0x142bb1d70.
SettingT<GameSettingCollection> sOff("sOff", "OFF");
}   // namespace f4m_142a4b390

// @f4 0x142a4b3e0
// `dynamic initializer for 'sOk''   menugamesettings.cpp:66
namespace f4m_142a4b3f0 {
// src: PC_PDB_2019 0x142a4b3f0: sOk. One definition, two functions: its dynamic initializer 0x142a4b3f0 and its atexit
// destructor 0x142bb1db0.
SettingT<GameSettingCollection> sOk("sOk", "OK");
}   // namespace f4m_142a4b3f0

// @f4 0x142a4b440
// `dynamic initializer for 'sOn''   menugamesettings.cpp:84
namespace f4m_142a4b450 {
// src: PC_PDB_2019 0x142a4b450: sOn. One definition, two functions: its dynamic initializer 0x142a4b450 and its atexit
// destructor 0x142bb1df0.
SettingT<GameSettingCollection> sOn("sOn", "ON");
}   // namespace f4m_142a4b450

// @f4 0x142a4b4a0
// `dynamic initializer for 'sOpen''   menugamesettings.cpp:211
namespace f4m_142a4b4b0 {
// src: PC_PDB_2019 0x142a4b4b0: sOpen. One definition, two functions: its dynamic initializer 0x142a4b4b0 and its atexit
// destructor 0x142bb1e30.
SettingT<GameSettingCollection> sOpen("sOpen", "Open");
}   // namespace f4m_142a4b4b0

// @f4 0x142a4b500
// `dynamic initializer for 'sOpenWithKey''   menugamesettings.cpp:609
namespace f4m_142a4b510 {
// src: PC_PDB_2019 0x142a4b510: sOpenWithKey. One definition, two functions: its dynamic initializer 0x142a4b510 and its atexit
// destructor 0x142bb1e70.
SettingT<GameSettingCollection> sOpenWithKey("sOpenWithKey", "Unlocked with %s.");
}   // namespace f4m_142a4b510

// @f4 0x142a4b560
// `dynamic initializer for 'sOpenedContainer''   menugamesettings.cpp:762
namespace f4m_142a4b570 {
// src: PC_PDB_2019 0x142a4b570: sOpenedContainer. One definition, two functions: its dynamic initializer 0x142a4b570 and its atexit
// destructor 0x142bb1eb0.
SettingT<GameSettingCollection> sOpenedContainer("sOpenedContainer", "Opened the container with a key.");
}   // namespace f4m_142a4b570

// @f4 0x142a4b5c0
// `dynamic initializer for 'sOptional''   menugamesettings.cpp:968
namespace f4m_142a4b5d0 {
// src: PC_PDB_2019 0x142a4b5d0: sOptional. One definition, two functions: its dynamic initializer 0x142a4b5d0 and its atexit
// destructor 0x142bb1ef0.
SettingT<GameSettingCollection> sOptional("sOptional", "Optional");
}   // namespace f4m_142a4b5d0

// @f4 0x142a4b620
// `dynamic initializer for 'sOr''   menugamesettings.cpp:240
namespace f4m_142a4b630 {
// src: PC_PDB_2019 0x142a4b630: sOr. One definition, two functions: its dynamic initializer 0x142a4b630 and its atexit
// destructor 0x142bb1f30.
SettingT<GameSettingCollection> sOr("sOr", "OR");
}   // namespace f4m_142a4b630

// @f4 0x142a4b680
// `dynamic initializer for 'sOrcish''   menugamesettings.cpp:907
namespace f4m_142a4b690 {
// src: PC_PDB_2019 0x142a4b690: sOrcish. One definition, two functions: its dynamic initializer 0x142a4b690 and its atexit
// destructor 0x142bb1f70.
SettingT<GameSettingCollection> sOrcish("sOrcish", "ORCISH");
}   // namespace f4m_142a4b690

// @f4 0x142a4b6e0
// `dynamic initializer for 'sOutOfLockpicks''   menugamesettings.cpp:611
namespace f4m_142a4b6f0 {
// src: PC_PDB_2019 0x142a4b6f0: sOutOfLockpicks. One definition, two functions: its dynamic initializer 0x142a4b6f0 and its atexit
// destructor 0x142bb1fb0.
SettingT<GameSettingCollection> sOutOfLockpicks("sOutOfLockpicks", "You are out of lockpicks.");
}   // namespace f4m_142a4b6f0

// @f4 0x142a4b740
// `dynamic initializer for 'sOutOfUserDiskSpace''   menugamesettings.cpp:711
namespace f4m_142a4b750 {
// src: PC_PDB_2019 0x142a4b750: sOutOfUserDiskSpace. One definition, two functions: its dynamic initializer 0x142a4b750 and its atexit
// destructor 0x142bb1ff0.
SettingT<GameSettingCollection> sOutOfUserDiskSpace("sOutOfUserDiskSpace", "The maximum number of saves has been reached. Please delete older saves in order to be able to create a new one.");
}   // namespace f4m_142a4b750

// @f4 0x142a4b7a0
// `dynamic initializer for 'sOverEncumbered''   menugamesettings.cpp:597
namespace f4m_142a4b7b0 {
// src: PC_PDB_2019 0x142a4b7b0: sOverEncumbered. One definition, two functions: its dynamic initializer 0x142a4b7b0 and its atexit
// destructor 0x142bb2030.
SettingT<GameSettingCollection> sOverEncumbered("sOverEncumbered", "You are carrying too much to be able to run.");
}   // namespace f4m_142a4b7b0

// @f4 0x142a4b800
// `dynamic initializer for 'sOwned''   menugamesettings.cpp:223
namespace f4m_142a4b810 {
// src: PC_PDB_2019 0x142a4b810: sOwned. One definition, two functions: its dynamic initializer 0x142a4b810 and its atexit
// destructor 0x142bb2070.
SettingT<GameSettingCollection> sOwned("sOwned", "Owned");
}   // namespace f4m_142a4b810

// @f4 0x142a4b860
// `dynamic initializer for 'sPADisallowed''   menugamesettings.cpp:109
namespace f4m_142a4b870 {
// src: PC_PDB_2019 0x142a4b870: sPADisallowed. One definition, two functions: its dynamic initializer 0x142a4b870 and its atexit
// destructor 0x142bb20b0.
SettingT<GameSettingCollection> sPADisallowed("sPADisallowed", "You can't do that while in Power Armor.");
}   // namespace f4m_142a4b870

// @f4 0x142a4b8c0
// `dynamic initializer for 'sPANoPowerExitPrompt''   menugamesettings.cpp:260
namespace f4m_142a4b8d0 {
// src: PC_PDB_2019 0x142a4b8d0: sPANoPowerExitPrompt. One definition, two functions: its dynamic initializer 0x142a4b8d0 and its atexit
// destructor 0x142bb20f0.
SettingT<GameSettingCollection> sPANoPowerExitPrompt("sPANoPowerExitPrompt", "No Power. Hold [Activate] to Exit.");
}   // namespace f4m_142a4b8d0

// @f4 0x142a4b920
// `dynamic initializer for 'sPARequired''   menugamesettings.cpp:117
namespace f4m_142a4b930 {
// src: PC_PDB_2019 0x142a4b930: sPARequired. One definition, two functions: its dynamic initializer 0x142a4b930 and its atexit
// destructor 0x142bb2130.
SettingT<GameSettingCollection> sPARequired("sPARequred", "You must be in Power Armor to use this.");
}   // namespace f4m_142a4b930

// @f4 0x142a4b980
// `dynamic initializer for 'sPCRelationshipNegativeChangeText''   menugamesettings.cpp:827
namespace f4m_142a4b990 {
// src: PC_PDB_2019 0x142a4b990: sPCRelationshipNegativeChangeText. One definition, two functions: its dynamic initializer 0x142a4b990 and its atexit
// destructor 0x142bb2170.
SettingT<GameSettingCollection> sPCRelationshipNegativeChangeText("sPCRelationshipNegativeChangeText", " is no longer your ");
}   // namespace f4m_142a4b990

// @f4 0x142a4b9e0
// `dynamic initializer for 'sPCRelationshipPositiveChangeText''   menugamesettings.cpp:826
namespace f4m_142a4b9f0 {
// src: PC_PDB_2019 0x142a4b9f0: sPCRelationshipPositiveChangeText. One definition, two functions: its dynamic initializer 0x142a4b9f0 and its atexit
// destructor 0x142bb21b0.
SettingT<GameSettingCollection> sPCRelationshipPositiveChangeText("sPCRelationshipPositiveChangeText", " is now your ");
}   // namespace f4m_142a4b9f0

// @f4 0x142a4ba40
// `dynamic initializer for 'sPerkAdded''   menugamesettings.cpp:258
namespace f4m_142a4ba50 {
// src: PC_PDB_2019 0x142a4ba50: sPerkAdded. One definition, two functions: its dynamic initializer 0x142a4ba50 and its atexit
// destructor 0x142bb21f0.
SettingT<GameSettingCollection> sPerkAdded("sPerkAdded", "%s Added");
}   // namespace f4m_142a4ba50

// @f4 0x142a4baa0
// `dynamic initializer for 'sPickpocket''   menugamesettings.cpp:770
namespace f4m_142a4bab0 {
// src: PC_PDB_2019 0x142a4bab0: sPickpocket. One definition, two functions: its dynamic initializer 0x142a4bab0 and its atexit
// destructor 0x142bb2230.
SettingT<GameSettingCollection> sPickpocket("sPickpocket", "Pickpocket");
}   // namespace f4m_142a4bab0

// @f4 0x142a4bb00
// `dynamic initializer for 'sPickpocketFail''   menugamesettings.cpp:155
namespace f4m_142a4bb10 {
// src: PC_PDB_2019 0x142a4bb10: sPickpocketFail. One definition, two functions: its dynamic initializer 0x142a4bb10 and its atexit
// destructor 0x142bb2270.
SettingT<GameSettingCollection> sPickpocketFail("sPickpocketFail", "You've been caught pickpocketing.");
}   // namespace f4m_142a4bb10

// @f4 0x142a4bb60
// `dynamic initializer for 'sPipboyUnavailable''   menugamesettings.cpp:326
namespace f4m_142a4bb70 {
// src: PC_PDB_2019 0x142a4bb70: sPipboyUnavailable. One definition, two functions: its dynamic initializer 0x142a4bb70 and its atexit
// destructor 0x142bb22b0.
SettingT<GameSettingCollection> sPipboyUnavailable("sPipboyUnavailable", "The Pip-Boy is unavailable.");
}   // namespace f4m_142a4bb70

// @f4 0x142a4bbc0
// `dynamic initializer for 'sPlayTape''   menugamesettings.cpp:640
namespace f4m_142a4bbd0 {
// src: PC_PDB_2019 0x142a4bbd0: sPlayTape. One definition, two functions: its dynamic initializer 0x142a4bbd0 and its atexit
// destructor 0x142bb22f0.
SettingT<GameSettingCollection> sPlayTape("sPlayTape", "Play Tape");
}   // namespace f4m_142a4bbd0

// @f4 0x142a4bc20
// `dynamic initializer for 'sPlayTime''   menugamesettings.cpp:533
namespace f4m_142a4bc30 {
// src: PC_PDB_2019 0x142a4bc30: sPlayTime. One definition, two functions: its dynamic initializer 0x142a4bc30 and its atexit
// destructor 0x142bb2330.
SettingT<GameSettingCollection> sPlayTime("sPlayTime", "Play Time");
}   // namespace f4m_142a4bc30

// @f4 0x142a4bc80
// `dynamic initializer for 'sPlayerDisarmedMessage''   menugamesettings.cpp:227
namespace f4m_142a4bc90 {
// src: PC_PDB_2019 0x142a4bc90: sPlayerDisarmedMessage. One definition, two functions: its dynamic initializer 0x142a4bc90 and its atexit
// destructor 0x142bb2370.
SettingT<GameSettingCollection> sPlayerDisarmedMessage("sPlayerDisarmedMessage", "You have been disarmed!");
}   // namespace f4m_142a4bc90

// @f4 0x142a4bce0
// `dynamic initializer for 'sPlayerLeavingBorderRegion''   menugamesettings.cpp:788
namespace f4m_142a4bcf0 {
// src: PC_PDB_2019 0x142a4bcf0: sPlayerLeavingBorderRegion. One definition, two functions: its dynamic initializer 0x142a4bcf0 and its atexit
// destructor 0x142bb23b0.
SettingT<GameSettingCollection> sPlayerLeavingBorderRegion("sPlayerLeavingBorderRegion", "You cannot go that way.");
}   // namespace f4m_142a4bcf0

// @f4 0x142a4bd40
// `dynamic initializer for 'sPlayerSetMarkerName''   menugamesettings.cpp:377
namespace f4m_142a4bd50 {
// src: PC_PDB_2019 0x142a4bd50: sPlayerSetMarkerName. One definition, two functions: its dynamic initializer 0x142a4bd50 and its atexit
// destructor 0x142bb23f0.
SettingT<GameSettingCollection> sPlayerSetMarkerName("sPlayerSetMarkerName", "Custom Destination");
}   // namespace f4m_142a4bd50

// @f4 0x142a4bda0
// `dynamic initializer for 'sPleaseWaitHolotape''   menugamesettings.cpp:643
namespace f4m_142a4bdb0 {
// src: PC_PDB_2019 0x142a4bdb0: sPleaseWaitHolotape. One definition, two functions: its dynamic initializer 0x142a4bdb0 and its atexit
// destructor 0x142bb2430.
SettingT<GameSettingCollection> sPleaseWaitHolotape("sPleaseWaitHolotape", "Loading holotape.  Please wait...");
}   // namespace f4m_142a4bdb0

// @f4 0x142a4be00
// `dynamic initializer for 'sPleaseWaitLogin''   menugamesettings.cpp:644
namespace f4m_142a4be10 {
// src: PC_PDB_2019 0x142a4be10: sPleaseWaitLogin. One definition, two functions: its dynamic initializer 0x142a4be10 and its atexit
// destructor 0x142bb2470.
SettingT<GameSettingCollection> sPleaseWaitLogin("sPleaseWaitLogin", "Accessing system.  Please wait...");
}   // namespace f4m_142a4be10

// @f4 0x142a4be60
// `dynamic initializer for 'sPoisonAlreadyPoisonedMessage''   menugamesettings.cpp:715
namespace f4m_142a4be70 {
// src: PC_PDB_2019 0x142a4be70: sPoisonAlreadyPoisonedMessage. One definition, two functions: its dynamic initializer 0x142a4be70 and its atexit
// destructor 0x142bb24b0.
SettingT<GameSettingCollection> sPoisonAlreadyPoisonedMessage("sPoisonAlreadyPoisonedMessage", "The current weapon is already poisoned.");
}   // namespace f4m_142a4be70

// @f4 0x142a4bec0
// `dynamic initializer for 'sPoisonBowConfirmMessage''   menugamesettings.cpp:717
namespace f4m_142a4bed0 {
// src: PC_PDB_2019 0x142a4bed0: sPoisonBowConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bed0 and its atexit
// destructor 0x142bb24f0.
SettingT<GameSettingCollection> sPoisonBowConfirmMessage("sPoisonBowConfirmMessage", "Do you want to poison your next shot with the ");
}   // namespace f4m_142a4bed0

// @f4 0x142a4bf20
// `dynamic initializer for 'sPoisonConfirmMessage''   menugamesettings.cpp:716
namespace f4m_142a4bf30 {
// src: PC_PDB_2019 0x142a4bf30: sPoisonConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bf30 and its atexit
// destructor 0x142bb2530.
SettingT<GameSettingCollection> sPoisonConfirmMessage("sPoisonConfirmMessage", "Do you want to poison the ");
}   // namespace f4m_142a4bf30

// @f4 0x142a4bf80
// `dynamic initializer for 'sPoisonNoWeaponMessage''   menugamesettings.cpp:714
namespace f4m_142a4bf90 {
// src: PC_PDB_2019 0x142a4bf90: sPoisonNoWeaponMessage. One definition, two functions: its dynamic initializer 0x142a4bf90 and its atexit
// destructor 0x142bb2570.
SettingT<GameSettingCollection> sPoisonNoWeaponMessage("sPoisonNoWeaponMessage", "You must first equip a weapon to poison it.");
}   // namespace f4m_142a4bf90

// @f4 0x142a4bfe0
// `dynamic initializer for 'sPoisonUnableToPoison''   menugamesettings.cpp:718
namespace f4m_142a4bff0 {
// src: PC_PDB_2019 0x142a4bff0: sPoisonUnableToPoison. One definition, two functions: its dynamic initializer 0x142a4bff0 and its atexit
// destructor 0x142bb25b0.
SettingT<GameSettingCollection> sPoisonUnableToPoison("sPoisonUnableToPoison", "Current weapon cannot be poisoned.");
}   // namespace f4m_142a4bff0

// @f4 0x142a4c040
// `dynamic initializer for 'sPoisoned''   menugamesettings.cpp:815
namespace f4m_142a4c050 {
// src: PC_PDB_2019 0x142a4c050: sPoisoned. One definition, two functions: its dynamic initializer 0x142a4c050 and its atexit
// destructor 0x142bb25f0.
SettingT<GameSettingCollection> sPoisoned("sPoisoned", "You have been poisoned.");
}   // namespace f4m_142a4c050

// @f4 0x142a4c0a0
// `dynamic initializer for 'sPotionCreationFailed''   menugamesettings.cpp:962
namespace f4m_142a4c0b0 {
// src: PC_PDB_2019 0x142a4c0b0: sPotionCreationFailed. One definition, two functions: its dynamic initializer 0x142a4c0b0 and its atexit
// destructor 0x142bb2630.
SettingT<GameSettingCollection> sPotionCreationFailed("sPotionCreationFailed", "Potion creation failed");
}   // namespace f4m_142a4c0b0

// @f4 0x142a4c100
// `dynamic initializer for 'sPotions''   menugamesettings.cpp:164
namespace f4m_142a4c110 {
// src: PC_PDB_2019 0x142a4c110: sPotions. One definition, two functions: its dynamic initializer 0x142a4c110 and its atexit
// destructor 0x142bb2670.
SettingT<GameSettingCollection> sPotions("sPotions", "POTIONS");
}   // namespace f4m_142a4c110

// @f4 0x142a4c160
// `dynamic initializer for 'sPowerArmorNoBatteryMessage''   menugamesettings.cpp:772
namespace f4m_142a4c170 {
// src: PC_PDB_2019 0x142a4c170: sPowerArmorNoBatteryMessage. One definition, two functions: its dynamic initializer 0x142a4c170 and its atexit
// destructor 0x142bb26b0.
SettingT<GameSettingCollection> sPowerArmorNoBatteryMessage("sNoBatteryMessage", "Power armor requires a fusion cell to use.");
}   // namespace f4m_142a4c170

// @f4 0x142a4c1c0
// `dynamic initializer for 'sPowers''   menugamesettings.cpp:177
namespace f4m_142a4c1d0 {
// src: PC_PDB_2019 0x142a4c1d0: sPowers. One definition, two functions: its dynamic initializer 0x142a4c1d0 and its atexit
// destructor 0x142bb26f0.
SettingT<GameSettingCollection> sPowers("sPowers", "POWERS");
}   // namespace f4m_142a4c1d0

// @f4 0x142a4c220
// `dynamic initializer for 'sPresenceInMenu''   menugamesettings.cpp:1133
namespace f4m_142a4c230 {
// src: PC_PDB_2019 0x142a4c230: sPresenceInMenu. One definition, two functions: its dynamic initializer 0x142a4c230 and its atexit
// destructor 0x142bb2730.
SettingT<GameSettingCollection> sPresenceInMenu("sPresenceInMenu", "In Menu");
}   // namespace f4m_142a4c230

// @f4 0x142a4c280
// `dynamic initializer for 'sPresencePlayingLevel''   menugamesettings.cpp:1134
namespace f4m_142a4c290 {
// src: PC_PDB_2019 0x142a4c290: sPresencePlayingLevel. One definition, two functions: its dynamic initializer 0x142a4c290 and its atexit
// destructor 0x142bb2770.
SettingT<GameSettingCollection> sPresencePlayingLevel("sPresencePlayingLevel", "Level: %d");
}   // namespace f4m_142a4c290

// @f4 0x142a4c2e0
// `dynamic initializer for 'sPrevious''   menugamesettings.cpp:320
namespace f4m_142a4c2f0 {
// src: PC_PDB_2019 0x142a4c2f0: sPrevious. One definition, two functions: its dynamic initializer 0x142a4c2f0 and its atexit
// destructor 0x142bb27b0.
SettingT<GameSettingCollection> sPrevious("sPrevious", "Previous");
}   // namespace f4m_142a4c2f0

// @f4 0x142a4c340
// `dynamic initializer for 'sPreviousSelection''   menugamesettings.cpp:944
namespace f4m_142a4c350 {
// src: PC_PDB_2019 0x142a4c350: sPreviousSelection. One definition, two functions: its dynamic initializer 0x142a4c350 and its atexit
// destructor 0x142bb27f0.
SettingT<GameSettingCollection> sPreviousSelection("sPreviousSelection", "Previous Selection");
}   // namespace f4m_142a4c350

// @f4 0x142a4c3a0
// `dynamic initializer for 'sPrisoner''   menugamesettings.cpp:484
namespace f4m_142a4c3b0 {
// src: PC_PDB_2019 0x142a4c3b0: sPrisoner. One definition, two functions: its dynamic initializer 0x142a4c3b0 and its atexit
// destructor 0x142bb2830.
SettingT<GameSettingCollection> sPrisoner("sPrisoner", "Prisoner");
}   // namespace f4m_142a4c3b0

// @f4 0x142a4c400
// `dynamic initializer for 'sQuantity''   menugamesettings.cpp:146
namespace f4m_142a4c410 {
// src: PC_PDB_2019 0x142a4c410: sQuantity. One definition, two functions: its dynamic initializer 0x142a4c410 and its atexit
// destructor 0x142bb2870.
SettingT<GameSettingCollection> sQuantity("sQuantity", "Quantity");
}   // namespace f4m_142a4c410

// @f4 0x142a4c460
// `dynamic initializer for 'sQuestAdded''   menugamesettings.cpp:92
namespace f4m_142a4c470 {
// src: PC_PDB_2019 0x142a4c470: sQuestAdded. One definition, two functions: its dynamic initializer 0x142a4c470 and its atexit
// destructor 0x142bb28b0.
SettingT<GameSettingCollection> sQuestAdded("sQuestAddedText", "Quest added");
}   // namespace f4m_142a4c470

// @f4 0x142a4c4c0
// `dynamic initializer for 'sQuestCompleted''   menugamesettings.cpp:93
namespace f4m_142a4c4d0 {
// src: PC_PDB_2019 0x142a4c4d0: sQuestCompleted. One definition, two functions: its dynamic initializer 0x142a4c4d0 and its atexit
// destructor 0x142bb28f0.
SettingT<GameSettingCollection> sQuestCompleted("sQuestCompletedText", "Quest completed");
}   // namespace f4m_142a4c4d0

// @f4 0x142a4c520
// `dynamic initializer for 'sQuestFailed''   menugamesettings.cpp:95
namespace f4m_142a4c530 {
// src: PC_PDB_2019 0x142a4c530: sQuestFailed. One definition, two functions: its dynamic initializer 0x142a4c530 and its atexit
// destructor 0x142bb2930.
SettingT<GameSettingCollection> sQuestFailed("sQuestFailed", "Quest FAILED");
}   // namespace f4m_142a4c530

// @f4 0x142a4c580
// `dynamic initializer for 'sQuestTitle''   menugamesettings.cpp:98
namespace f4m_142a4c590 {
// src: PC_PDB_2019 0x142a4c590: sQuestTitle. One definition, two functions: its dynamic initializer 0x142a4c590 and its atexit
// destructor 0x142bb2970.
SettingT<GameSettingCollection> sQuestTitle("sQuestTitle", "QUESTS");
}   // namespace f4m_142a4c590

// @f4 0x142a4c5e0
// `dynamic initializer for 'sQuestUpdated''   menugamesettings.cpp:94
namespace f4m_142a4c5f0 {
// src: PC_PDB_2019 0x142a4c5f0: sQuestUpdated. One definition, two functions: its dynamic initializer 0x142a4c5f0 and its atexit
// destructor 0x142bb29b0.
SettingT<GameSettingCollection> sQuestUpdated("sQuestUpdatedText", "Quest updated");
}   // namespace f4m_142a4c5f0

// @f4 0x142a4c640
// `dynamic initializer for 'sQuickLoading''   menugamesettings.cpp:689
namespace f4m_142a4c650 {
// src: PC_PDB_2019 0x142a4c650: sQuickLoading. One definition, two functions: its dynamic initializer 0x142a4c650 and its atexit
// destructor 0x142bb29f0.
SettingT<GameSettingCollection> sQuickLoading("sQuickLoading", "Quickloading...");
}   // namespace f4m_142a4c650

// @f4 0x142a4c6a0
// `dynamic initializer for 'sQuickSaving''   menugamesettings.cpp:688
namespace f4m_142a4c6b0 {
// src: PC_PDB_2019 0x142a4c6b0: sQuickSaving. One definition, two functions: its dynamic initializer 0x142a4c6b0 and its atexit
// destructor 0x142bb2a30.
SettingT<GameSettingCollection> sQuickSaving("sQuickSaving", "Quicksaving...");
}   // namespace f4m_142a4c6b0

// @f4 0x142a4c700
// `dynamic initializer for 'sQuicksaveAbbrev''   menugamesettings.cpp:528
namespace f4m_142a4c710 {
// src: PC_PDB_2019 0x142a4c710: sQuicksaveAbbrev. One definition, two functions: its dynamic initializer 0x142a4c710 and its atexit
// destructor 0x142bb2a70.
SettingT<GameSettingCollection> sQuicksaveAbbrev("sQuicksaveAbbrev", "QUICK");
}   // namespace f4m_142a4c710

// @f4 0x142a4c760
// `dynamic initializer for 'sQuitAlchemy''   menugamesettings.cpp:971
namespace f4m_142a4c770 {
// src: PC_PDB_2019 0x142a4c770: sQuitAlchemy. One definition, two functions: its dynamic initializer 0x142a4c770 and its atexit
// destructor 0x142bb2ab0.
SettingT<GameSettingCollection> sQuitAlchemy("sQuitAlchemy", "Quit alchemy?");
}   // namespace f4m_142a4c770

// @f4 0x142a4c7c0
// `dynamic initializer for 'sQuitEnchanting''   menugamesettings.cpp:945
namespace f4m_142a4c7d0 {
// src: PC_PDB_2019 0x142a4c7d0: sQuitEnchanting. One definition, two functions: its dynamic initializer 0x142a4c7d0 and its atexit
// destructor 0x142bb2af0.
SettingT<GameSettingCollection> sQuitEnchanting("sQuitEnchanting", "Quit enchanting?");
}   // namespace f4m_142a4c7d0

// @f4 0x142a4c820
// `dynamic initializer for 'sRSMAge''   menugamesettings.cpp:388
namespace f4m_142a4c830 {
// src: PC_PDB_2019 0x142a4c830: sRSMAge. One definition, two functions: its dynamic initializer 0x142a4c830 and its atexit
// destructor 0x142bb2b30.
SettingT<GameSettingCollection> sRSMAge("sRSMAge", "Age");
}   // namespace f4m_142a4c830

// @f4 0x142a4c880
// `dynamic initializer for 'sRSMBody''   menugamesettings.cpp:442
namespace f4m_142a4c890 {
// src: PC_PDB_2019 0x142a4c890: sRSMBody. One definition, two functions: its dynamic initializer 0x142a4c890 and its atexit
// destructor 0x142bb2b70.
SettingT<GameSettingCollection> sRSMBody("sRSMBody", "Body");
}   // namespace f4m_142a4c890

// @f4 0x142a4c8e0
// `dynamic initializer for 'sRSMBrow''   menugamesettings.cpp:446
namespace f4m_142a4c8f0 {
// src: PC_PDB_2019 0x142a4c8f0: sRSMBrow. One definition, two functions: its dynamic initializer 0x142a4c8f0 and its atexit
// destructor 0x142bb2bb0.
SettingT<GameSettingCollection> sRSMBrow("sRSMBrow", "Brow");
}   // namespace f4m_142a4c8f0

// @f4 0x142a4c940
// `dynamic initializer for 'sRSMBrowForward''   menugamesettings.cpp:419
namespace f4m_142a4c950 {
// src: PC_PDB_2019 0x142a4c950: sRSMBrowForward. One definition, two functions: its dynamic initializer 0x142a4c950 and its atexit
// destructor 0x142bb2bf0.
SettingT<GameSettingCollection> sRSMBrowForward("sRSMBrowForward", "Brow Forward");
}   // namespace f4m_142a4c950

// @f4 0x142a4c9a0
// `dynamic initializer for 'sRSMBrowHeight''   menugamesettings.cpp:417
namespace f4m_142a4c9b0 {
// src: PC_PDB_2019 0x142a4c9b0: sRSMBrowHeight. One definition, two functions: its dynamic initializer 0x142a4c9b0 and its atexit
// destructor 0x142bb2c30.
SettingT<GameSettingCollection> sRSMBrowHeight("sRSMBrowHeight", "Brow Height");
}   // namespace f4m_142a4c9b0

// @f4 0x142a4ca00
// `dynamic initializer for 'sRSMBrowTypes''   menugamesettings.cpp:394
namespace f4m_142a4ca10 {
// src: PC_PDB_2019 0x142a4ca10: sRSMBrowTypes. One definition, two functions: its dynamic initializer 0x142a4ca10 and its atexit
// destructor 0x142bb2c70.
SettingT<GameSettingCollection> sRSMBrowTypes("sRSMBrowTypes", "Brow Type");
}   // namespace f4m_142a4ca10

// @f4 0x142a4ca60
// `dynamic initializer for 'sRSMBrowWidth''   menugamesettings.cpp:418
namespace f4m_142a4ca70 {
// src: PC_PDB_2019 0x142a4ca70: sRSMBrowWidth. One definition, two functions: its dynamic initializer 0x142a4ca70 and its atexit
// destructor 0x142bb2cb0.
SettingT<GameSettingCollection> sRSMBrowWidth("sRSMBrowWidth", "Brow Width");
}   // namespace f4m_142a4ca70

// @f4 0x142a4cac0
// `dynamic initializer for 'sRSMCheekColor''   menugamesettings.cpp:428
namespace f4m_142a4cad0 {
// src: PC_PDB_2019 0x142a4cad0: sRSMCheekColor. One definition, two functions: its dynamic initializer 0x142a4cad0 and its atexit
// destructor 0x142bb2cf0.
SettingT<GameSettingCollection> sRSMCheekColor("sRSMCheekColor", "Cheek Color");
}   // namespace f4m_142a4cad0

// @f4 0x142a4cb20
// `dynamic initializer for 'sRSMCheekColorLower''   menugamesettings.cpp:434
namespace f4m_142a4cb30 {
// src: PC_PDB_2019 0x142a4cb30: sRSMCheekColorLower. One definition, two functions: its dynamic initializer 0x142a4cb30 and its atexit
// destructor 0x142bb2d30.
SettingT<GameSettingCollection> sRSMCheekColorLower("sRSMCheekColorLower", "Cheek Color Lower");
}   // namespace f4m_142a4cb30

// @f4 0x142a4cb80
// `dynamic initializer for 'sRSMCheekboneHeight''   menugamesettings.cpp:413
namespace f4m_142a4cb90 {
// src: PC_PDB_2019 0x142a4cb90: sRSMCheekboneHeight. One definition, two functions: its dynamic initializer 0x142a4cb90 and its atexit
// destructor 0x142bb2d70.
SettingT<GameSettingCollection> sRSMCheekboneHeight("sRSMCheekboneHeight", "Cheekbone Height");
}   // namespace f4m_142a4cb90

// @f4 0x142a4cbe0
// `dynamic initializer for 'sRSMCheekboneWidth''   menugamesettings.cpp:414
namespace f4m_142a4cbf0 {
// src: PC_PDB_2019 0x142a4cbf0: sRSMCheekboneWidth. One definition, two functions: its dynamic initializer 0x142a4cbf0 and its atexit
// destructor 0x142bb2db0.
SettingT<GameSettingCollection> sRSMCheekboneWidth("sRSMCheekboneWidth", "Cheekbone Width");
}   // namespace f4m_142a4cbf0

// @f4 0x142a4cc40
// `dynamic initializer for 'sRSMChinColor''   menugamesettings.cpp:436
namespace f4m_142a4cc50 {
// src: PC_PDB_2019 0x142a4cc50: sRSMChinColor. One definition, two functions: its dynamic initializer 0x142a4cc50 and its atexit
// destructor 0x142bb2df0.
SettingT<GameSettingCollection> sRSMChinColor("sRSMChinColor", "Chin Color");
}   // namespace f4m_142a4cc50

// @f4 0x142a4cca0
// `dynamic initializer for 'sRSMChinForward''   menugamesettings.cpp:424
namespace f4m_142a4ccb0 {
// src: PC_PDB_2019 0x142a4ccb0: sRSMChinForward. One definition, two functions: its dynamic initializer 0x142a4ccb0 and its atexit
// destructor 0x142bb2e30.
SettingT<GameSettingCollection> sRSMChinForward("sRSMChinForward", "Chin Forward");
}   // namespace f4m_142a4ccb0

// @f4 0x142a4cd00
// `dynamic initializer for 'sRSMChinLength''   menugamesettings.cpp:423
namespace f4m_142a4cd10 {
// src: PC_PDB_2019 0x142a4cd10: sRSMChinLength. One definition, two functions: its dynamic initializer 0x142a4cd10 and its atexit
// destructor 0x142bb2e70.
SettingT<GameSettingCollection> sRSMChinLength("sRSMChinLength", "Chin Length");
}   // namespace f4m_142a4cd10

// @f4 0x142a4cd60
// `dynamic initializer for 'sRSMChinWidth''   menugamesettings.cpp:422
namespace f4m_142a4cd70 {
// src: PC_PDB_2019 0x142a4cd70: sRSMChinWidth. One definition, two functions: its dynamic initializer 0x142a4cd70 and its atexit
// destructor 0x142bb2eb0.
SettingT<GameSettingCollection> sRSMChinWidth("sRSMChinWidth", "Chin Width");
}   // namespace f4m_142a4cd70

// @f4 0x142a4cdc0
// `dynamic initializer for 'sRSMComplexion''   menugamesettings.cpp:403
namespace f4m_142a4cdd0 {
// src: PC_PDB_2019 0x142a4cdd0: sRSMComplexion. One definition, two functions: its dynamic initializer 0x142a4cdd0 and its atexit
// destructor 0x142bb2ef0.
SettingT<GameSettingCollection> sRSMComplexion("sRSMComplexion", "Complexion");
}   // namespace f4m_142a4cdd0

// @f4 0x142a4ce20
// `dynamic initializer for 'sRSMComplexionColor''   menugamesettings.cpp:404
namespace f4m_142a4ce30 {
// src: PC_PDB_2019 0x142a4ce30: sRSMComplexionColor. One definition, two functions: its dynamic initializer 0x142a4ce30 and its atexit
// destructor 0x142bb2f30.
SettingT<GameSettingCollection> sRSMComplexionColor("sRSMComplexionColor", "Complexion Color");
}   // namespace f4m_142a4ce30

// @f4 0x142a4ce80
// `dynamic initializer for 'sRSMConfirm''   menugamesettings.cpp:383
namespace f4m_142a4ce90 {
// src: PC_PDB_2019 0x142a4ce90: sRSMConfirm. One definition, two functions: its dynamic initializer 0x142a4ce90 and its atexit
// destructor 0x142bb2f70.
SettingT<GameSettingCollection> sRSMConfirm("sRSMConfirm", "Are you sure you want to be this character?");
}   // namespace f4m_142a4ce90

// @f4 0x142a4cee0
// `dynamic initializer for 'sRSMConfirmDestruction''   menugamesettings.cpp:384
namespace f4m_142a4cef0 {
// src: PC_PDB_2019 0x142a4cef0: sRSMConfirmDestruction. One definition, two functions: its dynamic initializer 0x142a4cef0 and its atexit
// destructor 0x142bb2fb0.
SettingT<GameSettingCollection> sRSMConfirmDestruction("sRSMConfirmDestruction", "Change preset and lose your changes?");
}   // namespace f4m_142a4cef0

// @f4 0x142a4cf40
// `dynamic initializer for 'sRSMDirt''   menugamesettings.cpp:405
namespace f4m_142a4cf50 {
// src: PC_PDB_2019 0x142a4cf50: sRSMDirt. One definition, two functions: its dynamic initializer 0x142a4cf50 and its atexit
// destructor 0x142bb2ff0.
SettingT<GameSettingCollection> sRSMDirt("sRSMDirt", "Dirt");
}   // namespace f4m_142a4cf50

// @f4 0x142a4cfa0
// `dynamic initializer for 'sRSMDirtColor''   menugamesettings.cpp:406
namespace f4m_142a4cfb0 {
// src: PC_PDB_2019 0x142a4cfb0: sRSMDirtColor. One definition, two functions: its dynamic initializer 0x142a4cfb0 and its atexit
// destructor 0x142bb3030.
SettingT<GameSettingCollection> sRSMDirtColor("sRSMDirtColor", "Dirt Color");
}   // namespace f4m_142a4cfb0

// @f4 0x142a4d000
// `dynamic initializer for 'sRSMEyeColor''   menugamesettings.cpp:393
namespace f4m_142a4d010 {
// src: PC_PDB_2019 0x142a4d010: sRSMEyeColor. One definition, two functions: its dynamic initializer 0x142a4d010 and its atexit
// destructor 0x142bb3070.
SettingT<GameSettingCollection> sRSMEyeColor("sRSMEyeColor", "Eye Color");
}   // namespace f4m_142a4d010

// @f4 0x142a4d060
// `dynamic initializer for 'sRSMEyeDepth''   menugamesettings.cpp:425
namespace f4m_142a4d070 {
// src: PC_PDB_2019 0x142a4d070: sRSMEyeDepth. One definition, two functions: its dynamic initializer 0x142a4d070 and its atexit
// destructor 0x142bb30b0.
SettingT<GameSettingCollection> sRSMEyeDepth("sRSMEyeDepth", "Eye Depth");
}   // namespace f4m_142a4d070

// @f4 0x142a4d0c0
// `dynamic initializer for 'sRSMEyeHeight''   menugamesettings.cpp:416
namespace f4m_142a4d0d0 {
// src: PC_PDB_2019 0x142a4d0d0: sRSMEyeHeight. One definition, two functions: its dynamic initializer 0x142a4d0d0 and its atexit
// destructor 0x142bb30f0.
SettingT<GameSettingCollection> sRSMEyeHeight("sRSMEyeHeight", "Eye Height");
}   // namespace f4m_142a4d0d0

// @f4 0x142a4d120
// `dynamic initializer for 'sRSMEyeSocketLowerColor''   menugamesettings.cpp:431
namespace f4m_142a4d130 {
// src: PC_PDB_2019 0x142a4d130: sRSMEyeSocketLowerColor. One definition, two functions: its dynamic initializer 0x142a4d130 and its atexit
// destructor 0x142bb3130.
SettingT<GameSettingCollection> sRSMEyeSocketLowerColor("sRSMEyeSocketLowerColor", "Eye Tint");
}   // namespace f4m_142a4d130

// @f4 0x142a4d180
// `dynamic initializer for 'sRSMEyeSocketUpperColor''   menugamesettings.cpp:430
namespace f4m_142a4d190 {
// src: PC_PDB_2019 0x142a4d190: sRSMEyeSocketUpperColor. One definition, two functions: its dynamic initializer 0x142a4d190 and its atexit
// destructor 0x142bb3170.
SettingT<GameSettingCollection> sRSMEyeSocketUpperColor("sRSMEyeSocketUpperColor", "Eye Shadow");
}   // namespace f4m_142a4d190

// @f4 0x142a4d1e0
// `dynamic initializer for 'sRSMEyeTypes''   menugamesettings.cpp:392
namespace f4m_142a4d1f0 {
// src: PC_PDB_2019 0x142a4d1f0: sRSMEyeTypes. One definition, two functions: its dynamic initializer 0x142a4d1f0 and its atexit
// destructor 0x142bb31b0.
SettingT<GameSettingCollection> sRSMEyeTypes("sRSMEyeTypes", "Eye Shape");
}   // namespace f4m_142a4d1f0

// @f4 0x142a4d240
// `dynamic initializer for 'sRSMEyeWidth''   menugamesettings.cpp:415
namespace f4m_142a4d250 {
// src: PC_PDB_2019 0x142a4d250: sRSMEyeWidth. One definition, two functions: its dynamic initializer 0x142a4d250 and its atexit
// destructor 0x142bb31f0.
SettingT<GameSettingCollection> sRSMEyeWidth("sRSMEyeWidth", "Eye Width");
}   // namespace f4m_142a4d250

// @f4 0x142a4d2a0
// `dynamic initializer for 'sRSMEyelinerColor''   menugamesettings.cpp:429
namespace f4m_142a4d2b0 {
// src: PC_PDB_2019 0x142a4d2b0: sRSMEyelinerColor. One definition, two functions: its dynamic initializer 0x142a4d2b0 and its atexit
// destructor 0x142bb3230.
SettingT<GameSettingCollection> sRSMEyelinerColor("sRSMEyelinerColor", "Eyeliner Color");
}   // namespace f4m_142a4d2b0

// @f4 0x142a4d300
// `dynamic initializer for 'sRSMEyes''   menugamesettings.cpp:445
namespace f4m_142a4d310 {
// src: PC_PDB_2019 0x142a4d310: sRSMEyes. One definition, two functions: its dynamic initializer 0x142a4d310 and its atexit
// destructor 0x142bb3270.
SettingT<GameSettingCollection> sRSMEyes("sRSMEyes", "Eyes");
}   // namespace f4m_142a4d310

// @f4 0x142a4d360
// `dynamic initializer for 'sRSMFace''   menugamesettings.cpp:444
namespace f4m_142a4d370 {
// src: PC_PDB_2019 0x142a4d370: sRSMFace. One definition, two functions: its dynamic initializer 0x142a4d370 and its atexit
// destructor 0x142bb32b0.
SettingT<GameSettingCollection> sRSMFace("sRSMFace", "Face");
}   // namespace f4m_142a4d370

// @f4 0x142a4d3c0
// `dynamic initializer for 'sRSMFacialHairColorPresets''   menugamesettings.cpp:399
namespace f4m_142a4d3d0 {
// src: PC_PDB_2019 0x142a4d3d0: sRSMFacialHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d3d0 and its atexit
// destructor 0x142bb32f0.
SettingT<GameSettingCollection> sRSMFacialHairColorPresets("sRSMFacialHairColorPresets", "Facial Hair Color");
}   // namespace f4m_142a4d3d0

// @f4 0x142a4d420
// `dynamic initializer for 'sRSMFacialHairPresets''   menugamesettings.cpp:398
namespace f4m_142a4d430 {
// src: PC_PDB_2019 0x142a4d430: sRSMFacialHairPresets. One definition, two functions: its dynamic initializer 0x142a4d430 and its atexit
// destructor 0x142bb3330.
SettingT<GameSettingCollection> sRSMFacialHairPresets("sRSMFacialHairPresets", "Facial Hair");
}   // namespace f4m_142a4d430

// @f4 0x142a4d480
// `dynamic initializer for 'sRSMForeheadColor''   menugamesettings.cpp:438
namespace f4m_142a4d490 {
// src: PC_PDB_2019 0x142a4d490: sRSMForeheadColor. One definition, two functions: its dynamic initializer 0x142a4d490 and its atexit
// destructor 0x142bb3370.
SettingT<GameSettingCollection> sRSMForeheadColor("sRSMForeheadColor", "Forehead Color");
}   // namespace f4m_142a4d490

// @f4 0x142a4d4e0
// `dynamic initializer for 'sRSMHair''   menugamesettings.cpp:448
namespace f4m_142a4d4f0 {
// src: PC_PDB_2019 0x142a4d4f0: sRSMHair. One definition, two functions: its dynamic initializer 0x142a4d4f0 and its atexit
// destructor 0x142bb33b0.
SettingT<GameSettingCollection> sRSMHair("sRSMHair", "Hair");
}   // namespace f4m_142a4d4f0

// @f4 0x142a4d540
// `dynamic initializer for 'sRSMHairColorPresets''   menugamesettings.cpp:397
namespace f4m_142a4d550 {
// src: PC_PDB_2019 0x142a4d550: sRSMHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d550 and its atexit
// destructor 0x142bb33f0.
SettingT<GameSettingCollection> sRSMHairColorPresets("sRSMHairColorPresets", "Hair Color");
}   // namespace f4m_142a4d550

// @f4 0x142a4d5a0
// `dynamic initializer for 'sRSMHairPresets''   menugamesettings.cpp:396
namespace f4m_142a4d5b0 {
// src: PC_PDB_2019 0x142a4d5b0: sRSMHairPresets. One definition, two functions: its dynamic initializer 0x142a4d5b0 and its atexit
// destructor 0x142bb3430.
SettingT<GameSettingCollection> sRSMHairPresets("sRSMHairPresets", "Hair");
}   // namespace f4m_142a4d5b0

// @f4 0x142a4d600
// `dynamic initializer for 'sRSMHead''   menugamesettings.cpp:443
namespace f4m_142a4d610 {
// src: PC_PDB_2019 0x142a4d610: sRSMHead. One definition, two functions: its dynamic initializer 0x142a4d610 and its atexit
// destructor 0x142bb3470.
SettingT<GameSettingCollection> sRSMHead("sRSMHead", "Head");
}   // namespace f4m_142a4d610

// @f4 0x142a4d660
// `dynamic initializer for 'sRSMHeadPresets''   menugamesettings.cpp:389
namespace f4m_142a4d670 {
// src: PC_PDB_2019 0x142a4d670: sRSMHeadPresets. One definition, two functions: its dynamic initializer 0x142a4d670 and its atexit
// destructor 0x142bb34b0.
SettingT<GameSettingCollection> sRSMHeadPresets("sRSMHeadPresets", "Presets");
}   // namespace f4m_142a4d670

// @f4 0x142a4d6c0
// `dynamic initializer for 'sRSMJawForward''   menugamesettings.cpp:412
namespace f4m_142a4d6d0 {
// src: PC_PDB_2019 0x142a4d6d0: sRSMJawForward. One definition, two functions: its dynamic initializer 0x142a4d6d0 and its atexit
// destructor 0x142bb34f0.
SettingT<GameSettingCollection> sRSMJawForward("sRSMJawForward", "Jaw Forward");
}   // namespace f4m_142a4d6d0

// @f4 0x142a4d720
// `dynamic initializer for 'sRSMJawHeight''   menugamesettings.cpp:411
namespace f4m_142a4d730 {
// src: PC_PDB_2019 0x142a4d730: sRSMJawHeight. One definition, two functions: its dynamic initializer 0x142a4d730 and its atexit
// destructor 0x142bb3530.
SettingT<GameSettingCollection> sRSMJawHeight("sRSMJawHeight", "Jaw Height");
}   // namespace f4m_142a4d730

// @f4 0x142a4d780
// `dynamic initializer for 'sRSMJawWidth''   menugamesettings.cpp:410
namespace f4m_142a4d790 {
// src: PC_PDB_2019 0x142a4d790: sRSMJawWidth. One definition, two functions: its dynamic initializer 0x142a4d790 and its atexit
// destructor 0x142bb3570.
SettingT<GameSettingCollection> sRSMJawWidth("sRSMJawWidth", "Jaw Width");
}   // namespace f4m_142a4d790

// @f4 0x142a4d7e0
// `dynamic initializer for 'sRSMLaughLines''   menugamesettings.cpp:433
namespace f4m_142a4d7f0 {
// src: PC_PDB_2019 0x142a4d7f0: sRSMLaughLines. One definition, two functions: its dynamic initializer 0x142a4d7f0 and its atexit
// destructor 0x142bb35b0.
SettingT<GameSettingCollection> sRSMLaughLines("sRSMLaughLines", "Laugh Lines");
}   // namespace f4m_142a4d7f0

// @f4 0x142a4d840
// `dynamic initializer for 'sRSMLipColor''   menugamesettings.cpp:427
namespace f4m_142a4d850 {
// src: PC_PDB_2019 0x142a4d850: sRSMLipColor. One definition, two functions: its dynamic initializer 0x142a4d850 and its atexit
// destructor 0x142bb35f0.
SettingT<GameSettingCollection> sRSMLipColor("sRSMLipColor", "Lip Color");
}   // namespace f4m_142a4d850

// @f4 0x142a4d8a0
// `dynamic initializer for 'sRSMMouth''   menugamesettings.cpp:447
namespace f4m_142a4d8b0 {
// src: PC_PDB_2019 0x142a4d8b0: sRSMMouth. One definition, two functions: its dynamic initializer 0x142a4d8b0 and its atexit
// destructor 0x142bb3630.
SettingT<GameSettingCollection> sRSMMouth("sRSMMouth", "Mouth");
}   // namespace f4m_142a4d8b0

// @f4 0x142a4d900
// `dynamic initializer for 'sRSMMouthForward''   menugamesettings.cpp:421
namespace f4m_142a4d910 {
// src: PC_PDB_2019 0x142a4d910: sRSMMouthForward. One definition, two functions: its dynamic initializer 0x142a4d910 and its atexit
// destructor 0x142bb3670.
SettingT<GameSettingCollection> sRSMMouthForward("sRSMMouthForward", "Mouth Forward");
}   // namespace f4m_142a4d910

// @f4 0x142a4d960
// `dynamic initializer for 'sRSMMouthHeight''   menugamesettings.cpp:420
namespace f4m_142a4d970 {
// src: PC_PDB_2019 0x142a4d970: sRSMMouthHeight. One definition, two functions: its dynamic initializer 0x142a4d970 and its atexit
// destructor 0x142bb36b0.
SettingT<GameSettingCollection> sRSMMouthHeight("sRSMMouthHeight", "Mouth Height");
}   // namespace f4m_142a4d970

// @f4 0x142a4d9c0
// `dynamic initializer for 'sRSMMouthTypes''   menugamesettings.cpp:395
namespace f4m_142a4d9d0 {
// src: PC_PDB_2019 0x142a4d9d0: sRSMMouthTypes. One definition, two functions: its dynamic initializer 0x142a4d9d0 and its atexit
// destructor 0x142bb36f0.
SettingT<GameSettingCollection> sRSMMouthTypes("sRSMMouthTypes", "Mouth Shape");
}   // namespace f4m_142a4d9d0

// @f4 0x142a4da20
// `dynamic initializer for 'sRSMName''   menugamesettings.cpp:440
namespace f4m_142a4da30 {
// src: PC_PDB_2019 0x142a4da30: sRSMName. One definition, two functions: its dynamic initializer 0x142a4da30 and its atexit
// destructor 0x142bb3730.
SettingT<GameSettingCollection> sRSMName("sRSMName", "Name");
}   // namespace f4m_142a4da30

// @f4 0x142a4da80
// `dynamic initializer for 'sRSMNameWarning''   menugamesettings.cpp:385
namespace f4m_142a4da90 {
// src: PC_PDB_2019 0x142a4da90: sRSMNameWarning. One definition, two functions: its dynamic initializer 0x142a4da90 and its atexit
// destructor 0x142bb3770.
SettingT<GameSettingCollection> sRSMNameWarning("sRSMNameWarning", "Rename character.");
}   // namespace f4m_142a4da90

// @f4 0x142a4dae0
// `dynamic initializer for 'sRSMNeckColor''   menugamesettings.cpp:437
namespace f4m_142a4daf0 {
// src: PC_PDB_2019 0x142a4daf0: sRSMNeckColor. One definition, two functions: its dynamic initializer 0x142a4daf0 and its atexit
// destructor 0x142bb37b0.
SettingT<GameSettingCollection> sRSMNeckColor("sRSMNeckColor", "Neck Color");
}   // namespace f4m_142a4daf0

// @f4 0x142a4db40
// `dynamic initializer for 'sRSMNoseColor''   menugamesettings.cpp:435
namespace f4m_142a4db50 {
// src: PC_PDB_2019 0x142a4db50: sRSMNoseColor. One definition, two functions: its dynamic initializer 0x142a4db50 and its atexit
// destructor 0x142bb37f0.
SettingT<GameSettingCollection> sRSMNoseColor("sRSMNoseColor", "Nose Color");
}   // namespace f4m_142a4db50

// @f4 0x142a4dba0
// `dynamic initializer for 'sRSMNoseHeight''   menugamesettings.cpp:409
namespace f4m_142a4dbb0 {
// src: PC_PDB_2019 0x142a4dbb0: sRSMNoseHeight. One definition, two functions: its dynamic initializer 0x142a4dbb0 and its atexit
// destructor 0x142bb3830.
SettingT<GameSettingCollection> sRSMNoseHeight("sRSMNoseHeight", "Nose Height");
}   // namespace f4m_142a4dbb0

// @f4 0x142a4dc00
// `dynamic initializer for 'sRSMNoseLength''   menugamesettings.cpp:408
namespace f4m_142a4dc10 {
// src: PC_PDB_2019 0x142a4dc10: sRSMNoseLength. One definition, two functions: its dynamic initializer 0x142a4dc10 and its atexit
// destructor 0x142bb3870.
SettingT<GameSettingCollection> sRSMNoseLength("sRSMNoseLength", "Nose Length");
}   // namespace f4m_142a4dc10

// @f4 0x142a4dc60
// `dynamic initializer for 'sRSMNoseTypes''   menugamesettings.cpp:391
namespace f4m_142a4dc70 {
// src: PC_PDB_2019 0x142a4dc70: sRSMNoseTypes. One definition, two functions: its dynamic initializer 0x142a4dc70 and its atexit
// destructor 0x142bb38b0.
SettingT<GameSettingCollection> sRSMNoseTypes("sRSMNoseTypes", "Nose Type");
}   // namespace f4m_142a4dc70

// @f4 0x142a4dcc0
// `dynamic initializer for 'sRSMPaint''   menugamesettings.cpp:401
namespace f4m_142a4dcd0 {
// src: PC_PDB_2019 0x142a4dcd0: sRSMPaint. One definition, two functions: its dynamic initializer 0x142a4dcd0 and its atexit
// destructor 0x142bb38f0.
SettingT<GameSettingCollection> sRSMPaint("sRSMPaint", "War Paint");
}   // namespace f4m_142a4dcd0

// @f4 0x142a4dd20
// `dynamic initializer for 'sRSMPaintColor''   menugamesettings.cpp:402
namespace f4m_142a4dd30 {
// src: PC_PDB_2019 0x142a4dd30: sRSMPaintColor. One definition, two functions: its dynamic initializer 0x142a4dd30 and its atexit
// destructor 0x142bb3930.
SettingT<GameSettingCollection> sRSMPaintColor("sRSMPaintColor", "War Paint Color");
}   // namespace f4m_142a4dd30

// @f4 0x142a4dd80
// `dynamic initializer for 'sRSMRace''   menugamesettings.cpp:441
namespace f4m_142a4dd90 {
// src: PC_PDB_2019 0x142a4dd90: sRSMRace. One definition, two functions: its dynamic initializer 0x142a4dd90 and its atexit
// destructor 0x142bb3970.
SettingT<GameSettingCollection> sRSMRace("sRSMRace", "Race");
}   // namespace f4m_142a4dd90

// @f4 0x142a4dde0
// `dynamic initializer for 'sRSMScars''   menugamesettings.cpp:400
namespace f4m_142a4ddf0 {
// src: PC_PDB_2019 0x142a4ddf0: sRSMScars. One definition, two functions: its dynamic initializer 0x142a4ddf0 and its atexit
// destructor 0x142bb39b0.
SettingT<GameSettingCollection> sRSMScars("sRSMScars", "Scars");
}   // namespace f4m_142a4ddf0

// @f4 0x142a4de40
// `dynamic initializer for 'sRSMSex''   menugamesettings.cpp:386
namespace f4m_142a4de50 {
// src: PC_PDB_2019 0x142a4de50: sRSMSex. One definition, two functions: its dynamic initializer 0x142a4de50 and its atexit
// destructor 0x142bb39f0.
SettingT<GameSettingCollection> sRSMSex("sRSMSex", "Sex");
}   // namespace f4m_142a4de50

// @f4 0x142a4dea0
// `dynamic initializer for 'sRSMSkinColor''   menugamesettings.cpp:432
namespace f4m_142a4deb0 {
// src: PC_PDB_2019 0x142a4deb0: sRSMSkinColor. One definition, two functions: its dynamic initializer 0x142a4deb0 and its atexit
// destructor 0x142bb3a30.
SettingT<GameSettingCollection> sRSMSkinColor("sRSMSkinColor", "Skin Tone");
}   // namespace f4m_142a4deb0

// @f4 0x142a4df00
// `dynamic initializer for 'sRSMTone''   menugamesettings.cpp:390
namespace f4m_142a4df10 {
// src: PC_PDB_2019 0x142a4df10: sRSMTone. One definition, two functions: its dynamic initializer 0x142a4df10 and its atexit
// destructor 0x142bb3a70.
SettingT<GameSettingCollection> sRSMTone("sRSMTone", "Skin Tone");
}   // namespace f4m_142a4df10

// @f4 0x142a4df60
// `dynamic initializer for 'sRSMWeight''   menugamesettings.cpp:387
namespace f4m_142a4df70 {
// src: PC_PDB_2019 0x142a4df70: sRSMWeight. One definition, two functions: its dynamic initializer 0x142a4df70 and its atexit
// destructor 0x142bb3ab0.
SettingT<GameSettingCollection> sRSMWeight("sRSMWeight", "Weight");
}   // namespace f4m_142a4df70

// @f4 0x142a4dfc0
// `dynamic initializer for 'sRadSoundTierThresholds''   menugamesettings.cpp:259
namespace f4m_142a4dfd0 {
// src: PC_PDB_2019 0x142a4dfd0: sRadSoundTierThresholds. One definition, two functions: its dynamic initializer 0x142a4dfd0 and its atexit
// destructor 0x142bb3af0.
SettingT<GameSettingCollection> sRadSoundTierThresholds("sRadSoundTierThresholds", "1,5,10,17,25,35");
}   // namespace f4m_142a4dfd0

// @f4 0x142a4e020
// `dynamic initializer for 'sRadioSignalLost''   menugamesettings.cpp:802
namespace f4m_142a4e030 {
// src: PC_PDB_2019 0x142a4e030: sRadioSignalLost. One definition, two functions: its dynamic initializer 0x142a4e030 and its atexit
// destructor 0x142bb3b30.
SettingT<GameSettingCollection> sRadioSignalLost("sRadioSignalLost", "%s signal lost.");
}   // namespace f4m_142a4e030

// @f4 0x142a4e080
// `dynamic initializer for 'sRadioStationDefaultName''   menugamesettings.cpp:804
namespace f4m_142a4e090 {
// src: PC_PDB_2019 0x142a4e090: sRadioStationDefaultName. One definition, two functions: its dynamic initializer 0x142a4e090 and its atexit
// destructor 0x142bb3b70.
SettingT<GameSettingCollection> sRadioStationDefaultName("sRadioStationDefaultName", "Radio");
}   // namespace f4m_142a4e090

// @f4 0x142a4e0e0
// `dynamic initializer for 'sRadioStationDiscovered''   menugamesettings.cpp:803
namespace f4m_142a4e0f0 {
// src: PC_PDB_2019 0x142a4e0f0: sRadioStationDiscovered. One definition, two functions: its dynamic initializer 0x142a4e0f0 and its atexit
// destructor 0x142bb3bb0.
SettingT<GameSettingCollection> sRadioStationDiscovered("sRadioStationDiscovered", "%s signal found.");
}   // namespace f4m_142a4e0f0

// @f4 0x142a4e140
// `dynamic initializer for 'sRangeText''   menugamesettings.cpp:739
namespace f4m_142a4e150 {
// src: PC_PDB_2019 0x142a4e150: sRangeText. One definition, two functions: its dynamic initializer 0x142a4e150 and its atexit
// destructor 0x142bb3bf0.
SettingT<GameSettingCollection> sRangeText("sRangeText", "Range");
}   // namespace f4m_142a4e150

// @f4 0x142a4e1a0
// `dynamic initializer for 'sRanksText''   menugamesettings.cpp:371
namespace f4m_142a4e1b0 {
// src: PC_PDB_2019 0x142a4e1b0: sRanksText. One definition, two functions: its dynamic initializer 0x142a4e1b0 and its atexit
// destructor 0x142bb3c30.
SettingT<GameSettingCollection> sRanksText("sRanksText", "Ranks");
}   // namespace f4m_142a4e1b0

// @f4 0x142a4e200
// `dynamic initializer for 'sRead''   menugamesettings.cpp:213
namespace f4m_142a4e210 {
// src: PC_PDB_2019 0x142a4e210: sRead. One definition, two functions: its dynamic initializer 0x142a4e210 and its atexit
// destructor 0x142bb3c70.
SettingT<GameSettingCollection> sRead("sRead", "Read");
}   // namespace f4m_142a4e210

// @f4 0x142a4e260
// `dynamic initializer for 'sRemoteActivation''   menugamesettings.cpp:106
namespace f4m_142a4e270 {
// src: PC_PDB_2019 0x142a4e270: sRemoteActivation. One definition, two functions: its dynamic initializer 0x142a4e270 and its atexit
// destructor 0x142bb3cb0.
SettingT<GameSettingCollection> sRemoteActivation("sRemoteActivation", "This object is activated from somewhere else.");
}   // namespace f4m_142a4e270

// @f4 0x142a4e2c0
// `dynamic initializer for 'sRemove''   menugamesettings.cpp:970
namespace f4m_142a4e2d0 {
// src: PC_PDB_2019 0x142a4e2d0: sRemove. One definition, two functions: its dynamic initializer 0x142a4e2d0 and its atexit
// destructor 0x142bb3cf0.
SettingT<GameSettingCollection> sRemove("sRemove", "Remove");
}   // namespace f4m_142a4e2d0

// @f4 0x142a4e320
// `dynamic initializer for 'sRemoveCrimeGold''   menugamesettings.cpp:831
namespace f4m_142a4e330 {
// src: PC_PDB_2019 0x142a4e330: sRemoveCrimeGold. One definition, two functions: its dynamic initializer 0x142a4e330 and its atexit
// destructor 0x142bb3d30.
SettingT<GameSettingCollection> sRemoveCrimeGold("sRemoveCrimeGold", "crimegold removed from");
}   // namespace f4m_142a4e330

// @f4 0x142a4e380
// `dynamic initializer for 'sRemoveItemfromInventory''   menugamesettings.cpp:88
namespace f4m_142a4e390 {
// src: PC_PDB_2019 0x142a4e390: sRemoveItemfromInventory. One definition, two functions: its dynamic initializer 0x142a4e390 and its atexit
// destructor 0x142bb3d70.
SettingT<GameSettingCollection> sRemoveItemfromInventory("sRemoveItemfromInventory", "Removed");
}   // namespace f4m_142a4e390

// @f4 0x142a4e3e0
// `dynamic initializer for 'sRenameItem''   menugamesettings.cpp:947
namespace f4m_142a4e3f0 {
// src: PC_PDB_2019 0x142a4e3f0: sRenameItem. One definition, two functions: its dynamic initializer 0x142a4e3f0 and its atexit
// destructor 0x142bb3db0.
SettingT<GameSettingCollection> sRenameItem("sRenameItem", "Rename Item");
}   // namespace f4m_142a4e3f0

// @f4 0x142a4e440
// `dynamic initializer for 'sRepair''   menugamesettings.cpp:490
namespace f4m_142a4e450 {
// src: PC_PDB_2019 0x142a4e450: sRepair. One definition, two functions: its dynamic initializer 0x142a4e450 and its atexit
// destructor 0x142bb3df0.
SettingT<GameSettingCollection> sRepair("sRepair", "REPAIR");
}   // namespace f4m_142a4e450

// @f4 0x142a4e4a0
// `dynamic initializer for 'sRepairAllItems''   menugamesettings.cpp:495
namespace f4m_142a4e4b0 {
// src: PC_PDB_2019 0x142a4e4b0: sRepairAllItems. One definition, two functions: its dynamic initializer 0x142a4e4b0 and its atexit
// destructor 0x142bb3e30.
SettingT<GameSettingCollection> sRepairAllItems("sRepairAllItems", "Repair All (%d)");
}   // namespace f4m_142a4e4b0

// @f4 0x142a4e500
// `dynamic initializer for 'sRepairCost''   menugamesettings.cpp:493
namespace f4m_142a4e510 {
// src: PC_PDB_2019 0x142a4e510: sRepairCost. One definition, two functions: its dynamic initializer 0x142a4e510 and its atexit
// destructor 0x142bb3e70.
SettingT<GameSettingCollection> sRepairCost("sRepairCost", "Cost: %d caps");
}   // namespace f4m_142a4e510

// @f4 0x142a4e560
// `dynamic initializer for 'sRepairItem''   menugamesettings.cpp:494
namespace f4m_142a4e570 {
// src: PC_PDB_2019 0x142a4e570: sRepairItem. One definition, two functions: its dynamic initializer 0x142a4e570 and its atexit
// destructor 0x142bb3eb0.
SettingT<GameSettingCollection> sRepairItem("sRepairItem", "Repair");
}   // namespace f4m_142a4e570

// @f4 0x142a4e5c0
// `dynamic initializer for 'sRepairServicesTitle''   menugamesettings.cpp:491
namespace f4m_142a4e5d0 {
// src: PC_PDB_2019 0x142a4e5d0: sRepairServicesTitle. One definition, two functions: its dynamic initializer 0x142a4e5d0 and its atexit
// destructor 0x142bb3ef0.
SettingT<GameSettingCollection> sRepairServicesTitle("sRepairServicesTitle", "Repair Services");
}   // namespace f4m_142a4e5d0

// @f4 0x142a4e620
// `dynamic initializer for 'sRepairSkill''   menugamesettings.cpp:492
namespace f4m_142a4e630 {
// src: PC_PDB_2019 0x142a4e630: sRepairSkill. One definition, two functions: its dynamic initializer 0x142a4e630 and its atexit
// destructor 0x142bb3f30.
SettingT<GameSettingCollection> sRepairSkill("sRepairSkill", "Repair Skill");
}   // namespace f4m_142a4e630

// @f4 0x142a4e680
// `dynamic initializer for 'sRepairSkillTooLow''   menugamesettings.cpp:498
namespace f4m_142a4e690 {
// src: PC_PDB_2019 0x142a4e690: sRepairSkillTooLow. One definition, two functions: its dynamic initializer 0x142a4e690 and its atexit
// destructor 0x142bb3f70.
SettingT<GameSettingCollection> sRepairSkillTooLow("sRepairSkillTooLow", "%d%s REPAIR SKILL NEEDED");
}   // namespace f4m_142a4e690

// @f4 0x142a4e6e0
// `dynamic initializer for 'sRequiredComponents''   menugamesettings.cpp:893
namespace f4m_142a4e6f0 {
// src: PC_PDB_2019 0x142a4e6f0: sRequiredComponents. One definition, two functions: its dynamic initializer 0x142a4e6f0 and its atexit
// destructor 0x142bb3fb0.
SettingT<GameSettingCollection> sRequiredComponents("sRequiredComponents", "Required Components");
}   // namespace f4m_142a4e6f0

// @f4 0x142a4e740
// `dynamic initializer for 'sRequirements''   menugamesettings.cpp:845
namespace f4m_142a4e750 {
// src: PC_PDB_2019 0x142a4e750: sRequirements. One definition, two functions: its dynamic initializer 0x142a4e750 and its atexit
// destructor 0x142bb3ff0.
SettingT<GameSettingCollection> sRequirements("sRequirements", "Requirements");
}   // namespace f4m_142a4e750

// @f4 0x142a4e7a0
// `dynamic initializer for 'sRequirementsNone''   menugamesettings.cpp:369
namespace f4m_142a4e7b0 {
// src: PC_PDB_2019 0x142a4e7b0: sRequirementsNone. One definition, two functions: its dynamic initializer 0x142a4e7b0 and its atexit
// destructor 0x142bb4030.
SettingT<GameSettingCollection> sRequirementsNone("sRequirementsNone", "none");
}   // namespace f4m_142a4e7b0

// @f4 0x142a4e800
// `dynamic initializer for 'sRequirementsText''   menugamesettings.cpp:368
namespace f4m_142a4e810 {
// src: PC_PDB_2019 0x142a4e810: sRequirementsText. One definition, two functions: its dynamic initializer 0x142a4e810 and its atexit
// destructor 0x142bb4070.
SettingT<GameSettingCollection> sRequirementsText("sRequirementsText", "Requires: ");
}   // namespace f4m_142a4e810

// @f4 0x142a4e860
// `dynamic initializer for 'sRestartBecauseContentRemoved''   menugamesettings.cpp:707
namespace f4m_142a4e870 {
// src: PC_PDB_2019 0x142a4e870: sRestartBecauseContentRemoved. One definition, two functions: its dynamic initializer 0x142a4e870 and its atexit
// destructor 0x142bb40b0.
SettingT<GameSettingCollection> sRestartBecauseContentRemoved("sRestartBecauseContentRemoved", "The game must restart now because downloaded content has been removed.");
}   // namespace f4m_142a4e870

// @f4 0x142a4e8c0
// `dynamic initializer for 'sRestartSignedOut''   menugamesettings.cpp:708
namespace f4m_142a4e8d0 {
// src: PC_PDB_2019 0x142a4e8d0: sRestartSignedOut. One definition, two functions: its dynamic initializer 0x142a4e8d0 and its atexit
// destructor 0x142bb40f0.
SettingT<GameSettingCollection> sRestartSignedOut("sRestartSignedOut", "You have signed out of your profile and will now be returned to the main menu.");
}   // namespace f4m_142a4e8d0

// @f4 0x142a4e920
// `dynamic initializer for 'sRestartToUseNewContent''   menugamesettings.cpp:702
namespace f4m_142a4e930 {
// src: PC_PDB_2019 0x142a4e930: sRestartToUseNewContent. One definition, two functions: its dynamic initializer 0x142a4e930 and its atexit
// destructor 0x142bb4130.
SettingT<GameSettingCollection> sRestartToUseNewContent("sRestartToUseNewContent", "New content has been added.  You will need to restart to use this content.  All unsaved progress will be lost.");
}   // namespace f4m_142a4e930

// @f4 0x142a4e980
// `dynamic initializer for 'sRestartToUseProfileContent''   menugamesettings.cpp:706
namespace f4m_142a4e990 {
// src: PC_PDB_2019 0x142a4e990: sRestartToUseProfileContent. One definition, two functions: its dynamic initializer 0x142a4e990 and its atexit
// destructor 0x142bb4170.
SettingT<GameSettingCollection> sRestartToUseProfileContent("sRestartToUseProfileContent", "In order to use the downloaded content associated with this profile, you will need to restart.");
}   // namespace f4m_142a4e990

// @f4 0x142a4e9e0
// `dynamic initializer for 'sRestoration''   menugamesettings.cpp:176
namespace f4m_142a4e9f0 {
// src: PC_PDB_2019 0x142a4e9f0: sRestoration. One definition, two functions: its dynamic initializer 0x142a4e9f0 and its atexit
// destructor 0x142bb41b0.
SettingT<GameSettingCollection> sRestoration("sRestoration", "RESTORATION");
}   // namespace f4m_142a4e9f0

// @f4 0x142a4ea40
// `dynamic initializer for 'sReturn''   menugamesettings.cpp:83
namespace f4m_142a4ea50 {
// src: PC_PDB_2019 0x142a4ea50: sReturn. One definition, two functions: its dynamic initializer 0x142a4ea50 and its atexit
// destructor 0x142bb41f0.
SettingT<GameSettingCollection> sReturn("sReturn", "Return");
}   // namespace f4m_142a4ea50

// @f4 0x142a4eaa0
// `dynamic initializer for 'sRewardXP''   menugamesettings.cpp:818
namespace f4m_142a4eab0 {
// src: PC_PDB_2019 0x142a4eab0: sRewardXP. One definition, two functions: its dynamic initializer 0x142a4eab0 and its atexit
// destructor 0x142bb4230.
SettingT<GameSettingCollection> sRewardXP("sRewardXP", "Experience Points Earned");
}   // namespace f4m_142a4eab0

// @f4 0x142a4eb00
// `dynamic initializer for 'sRewardXPIcon''   menugamesettings.cpp:819
namespace f4m_142a4eb10 {
// src: PC_PDB_2019 0x142a4eb10: sRewardXPIcon. One definition, two functions: its dynamic initializer 0x142a4eb10 and its atexit
// destructor 0x142bb4270.
SettingT<GameSettingCollection> sRewardXPIcon("sRewardXPIcon", "Interface\\Shared\\Messages\\glow_XP_Gain.dds");
}   // namespace f4m_142a4eb10

// @f4 0x142a4eb60
// `dynamic initializer for 'sRide''   menugamesettings.cpp:221
namespace f4m_142a4eb70 {
// src: PC_PDB_2019 0x142a4eb70: sRide. One definition, two functions: its dynamic initializer 0x142a4eb70 and its atexit
// destructor 0x142bb42b0.
SettingT<GameSettingCollection> sRide("sRide", "Ride");
}   // namespace f4m_142a4eb70

// @f4 0x142a4ebc0
// `dynamic initializer for 'sSaveFailed''   menugamesettings.cpp:699
namespace f4m_142a4ebd0 {
// src: PC_PDB_2019 0x142a4ebd0: sSaveFailed. One definition, two functions: its dynamic initializer 0x142a4ebd0 and its atexit
// destructor 0x142bb42f0.
SettingT<GameSettingCollection> sSaveFailed("sSaveFailed", "Save failed.");
}   // namespace f4m_142a4ebd0

// @f4 0x142a4ec20
// `dynamic initializer for 'sSaveGameContentIsMissing''   menugamesettings.cpp:657
namespace f4m_142a4ec30 {
// src: PC_PDB_2019 0x142a4ec30: sSaveGameContentIsMissing. One definition, two functions: its dynamic initializer 0x142a4ec30 and its atexit
// destructor 0x142bb4330.
SettingT<GameSettingCollection> sSaveGameContentIsMissing("sSaveGameContentIsMissing", "This save relies on content that is no longer present. Some objects may no longer be available. Continue Loading?");
}   // namespace f4m_142a4ec30

// @f4 0x142a4ec80
// `dynamic initializer for 'sSaveGameCorrupt''   menugamesettings.cpp:679
namespace f4m_142a4ec90 {
// src: PC_PDB_2019 0x142a4ec90: sSaveGameCorrupt. One definition, two functions: its dynamic initializer 0x142a4ec90 and its atexit
// destructor 0x142bb4370.
SettingT<GameSettingCollection> sSaveGameCorrupt("sSaveGameCorrupt", "SAVE CORRUPT");
}   // namespace f4m_142a4ec90

// @f4 0x142a4ece0
// `dynamic initializer for 'sSaveGameCorruptMenuMessage''   menugamesettings.cpp:682
namespace f4m_142a4ecf0 {
// src: PC_PDB_2019 0x142a4ecf0: sSaveGameCorruptMenuMessage. One definition, two functions: its dynamic initializer 0x142a4ecf0 and its atexit
// destructor 0x142bb43b0.
SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage("sSaveGameCorruptMenuMessage", "The save game is corrupt and cannot be loaded.");
}   // namespace f4m_142a4ecf0

// @f4 0x142a4ed40
// `dynamic initializer for 'sSaveGameIsCorrupt''   menugamesettings.cpp:678
namespace f4m_142a4ed50 {
// src: PC_PDB_2019 0x142a4ed50: sSaveGameIsCorrupt. One definition, two functions: its dynamic initializer 0x142a4ed50 and its atexit
// destructor 0x142bb43f0.
SettingT<GameSettingCollection> sSaveGameIsCorrupt("sSaveGameIsCorrupt", "The save game is corrupt.  Returning to game.");
}   // namespace f4m_142a4ed50

// @f4 0x142a4eda0
// `dynamic initializer for 'sSaveGameNoLongerAvailable''   menugamesettings.cpp:681
namespace f4m_142a4edb0 {
// src: PC_PDB_2019 0x142a4edb0: sSaveGameNoLongerAvailable. One definition, two functions: its dynamic initializer 0x142a4edb0 and its atexit
// destructor 0x142bb4430.
SettingT<GameSettingCollection> sSaveGameNoLongerAvailable("sSaveGameNoLongerAvailable", "The save game is no longer available.  Returning to game.");
}   // namespace f4m_142a4edb0

// @f4 0x142a4ee00
// `dynamic initializer for 'sSaveGameNoMasterFilesFound''   menugamesettings.cpp:677
namespace f4m_142a4ee10 {
// src: PC_PDB_2019 0x142a4ee10: sSaveGameNoMasterFilesFound. One definition, two functions: its dynamic initializer 0x142a4ee10 and its atexit
// destructor 0x142bb4470.
SettingT<GameSettingCollection> sSaveGameNoMasterFilesFound("sSaveGameNoMasterFilesFound", "None of the master files used in this save game are loaded.  Returning to game.");
}   // namespace f4m_142a4ee10

// @f4 0x142a4ee60
// `dynamic initializer for 'sSaveGameOldVersion''   menugamesettings.cpp:680
namespace f4m_142a4ee70 {
// src: PC_PDB_2019 0x142a4ee70: sSaveGameOldVersion. One definition, two functions: its dynamic initializer 0x142a4ee70 and its atexit
// destructor 0x142bb44b0.
SettingT<GameSettingCollection> sSaveGameOldVersion("sSaveGameOldVersion", "SAVE OBSOLETE");
}   // namespace f4m_142a4ee70

// @f4 0x142a4eec0
// `dynamic initializer for 'sSaveNotAvailable''   menugamesettings.cpp:658
namespace f4m_142a4eed0 {
// src: PC_PDB_2019 0x142a4eed0: sSaveNotAvailable. One definition, two functions: its dynamic initializer 0x142a4eed0 and its atexit
// destructor 0x142bb44f0.
SettingT<GameSettingCollection> sSaveNotAvailable("sSaveNotAvailable", "No valid save game found.");
}   // namespace f4m_142a4eed0

// @f4 0x142a4ef20
// `dynamic initializer for 'sSaveOverSaveGame''   menugamesettings.cpp:683
namespace f4m_142a4ef30 {
// src: PC_PDB_2019 0x142a4ef30: sSaveOverSaveGame. One definition, two functions: its dynamic initializer 0x142a4ef30 and its atexit
// destructor 0x142bb4530.
SettingT<GameSettingCollection> sSaveOverSaveGame("sSaveOverSaveGame", "Are you sure you want to overwrite this save game?");
}   // namespace f4m_142a4ef30

// @f4 0x142a4ef80
// `dynamic initializer for 'sSaveSuccessful''   menugamesettings.cpp:698
namespace f4m_142a4ef90 {
// src: PC_PDB_2019 0x142a4ef90: sSaveSuccessful. One definition, two functions: its dynamic initializer 0x142a4ef90 and its atexit
// destructor 0x142bb4570.
SettingT<GameSettingCollection> sSaveSuccessful("sSaveSuccessful", "Save successful.");
}   // namespace f4m_142a4ef90

// @f4 0x142a4efe0
// `dynamic initializer for 'sSceneBlockingActorActivation''   menugamesettings.cpp:791
namespace f4m_142a4eff0 {
// src: PC_PDB_2019 0x142a4eff0: sSceneBlockingActorActivation. One definition, two functions: its dynamic initializer 0x142a4eff0 and its atexit
// destructor 0x142bb45b0.
SettingT<GameSettingCollection> sSceneBlockingActorActivation("sSceneBlockingActorActivation", "This person is in a conversation.");
}   // namespace f4m_142a4eff0

// @f4 0x142a4f040
// `dynamic initializer for 'sScrapItem''   menugamesettings.cpp:1120
namespace f4m_142a4f050 {
// src: PC_PDB_2019 0x142a4f050: sScrapItem. One definition, two functions: its dynamic initializer 0x142a4f050 and its atexit
// destructor 0x142bb45f0.
SettingT<GameSettingCollection> sScrapItem("sScrapItem", "Scrap item?");
}   // namespace f4m_142a4f050

// @f4 0x142a4f0a0
// `dynamic initializer for 'sScrollEquipped''   menugamesettings.cpp:90
namespace f4m_142a4f0b0 {
// src: PC_PDB_2019 0x142a4f0b0: sScrollEquipped. One definition, two functions: its dynamic initializer 0x142a4f0b0 and its atexit
// destructor 0x142bb4630.
SettingT<GameSettingCollection> sScrollEquipped("sScrollEquipped", " equipped.");
}   // namespace f4m_142a4f0b0

// @f4 0x142a4f100
// `dynamic initializer for 'sScrolls''   menugamesettings.cpp:166
namespace f4m_142a4f110 {
// src: PC_PDB_2019 0x142a4f110: sScrolls. One definition, two functions: its dynamic initializer 0x142a4f110 and its atexit
// destructor 0x142bb4670.
SettingT<GameSettingCollection> sScrolls("sScrolls", "SCROLLS");
}   // namespace f4m_142a4f110

// @f4 0x142a4f160
// `dynamic initializer for 'sSearch''   menugamesettings.cpp:220
namespace f4m_142a4f170 {
// src: PC_PDB_2019 0x142a4f170: sSearch. One definition, two functions: its dynamic initializer 0x142a4f170 and its atexit
// destructor 0x142bb46b0.
SettingT<GameSettingCollection> sSearch("sSearch", "Search");
}   // namespace f4m_142a4f170

// @f4 0x142a4f1c0
// `dynamic initializer for 'sSelect''   menugamesettings.cpp:151
namespace f4m_142a4f1d0 {
// src: PC_PDB_2019 0x142a4f1d0: sSelect. One definition, two functions: its dynamic initializer 0x142a4f1d0 and its atexit
// destructor 0x142bb46f0.
SettingT<GameSettingCollection> sSelect("sSelect", "Select");
}   // namespace f4m_142a4f1d0

// @f4 0x142a4f220
// `dynamic initializer for 'sSelectBotToMod''   menugamesettings.cpp:1130
namespace f4m_142a4f230 {
// src: PC_PDB_2019 0x142a4f230: sSelectBotToMod. One definition, two functions: its dynamic initializer 0x142a4f230 and its atexit
// destructor 0x142bb4730.
SettingT<GameSettingCollection> sSelectBotToMod("sSelectBotToMod", "Select Bot:");
}   // namespace f4m_142a4f230

// @f4 0x142a4f280
// `dynamic initializer for 'sSelectItemToRepair''   menugamesettings.cpp:489
namespace f4m_142a4f290 {
// src: PC_PDB_2019 0x142a4f290: sSelectItemToRepair. One definition, two functions: its dynamic initializer 0x142a4f290 and its atexit
// destructor 0x142bb4770.
SettingT<GameSettingCollection> sSelectItemToRepair("sSelectItemToRepair", "CHOOSE ITEM TO REPAIR WITH");
}   // namespace f4m_142a4f290

// @f4 0x142a4f2e0
// `dynamic initializer for 'sSelfRange''   menugamesettings.cpp:740
namespace f4m_142a4f2f0 {
// src: PC_PDB_2019 0x142a4f2f0: sSelfRange. One definition, two functions: its dynamic initializer 0x142a4f2f0 and its atexit
// destructor 0x142bb47b0.
SettingT<GameSettingCollection> sSelfRange("sSelfRange", "Self");
}   // namespace f4m_142a4f2f0

// @f4 0x142a4f340
// `dynamic initializer for 'sServeSentenceQuestion''   menugamesettings.cpp:523
namespace f4m_142a4f350 {
// src: PC_PDB_2019 0x142a4f350: sServeSentenceQuestion. One definition, two functions: its dynamic initializer 0x142a4f350 and its atexit
// destructor 0x142bb47f0.
SettingT<GameSettingCollection> sServeSentenceQuestion("sServeSentenceQuestion", "Do you want to serve your time in jail?");
}   // namespace f4m_142a4f350

// @f4 0x142a4f3a0
// `dynamic initializer for 'sServeTimeQuestion''   menugamesettings.cpp:761
namespace f4m_142a4f3b0 {
// src: PC_PDB_2019 0x142a4f3b0: sServeTimeQuestion. One definition, two functions: its dynamic initializer 0x142a4f3b0 and its atexit
// destructor 0x142bb4830.
SettingT<GameSettingCollection> sServeTimeQuestion("sServeTimeQuestion", "Do you just want to serve your time?");
}   // namespace f4m_142a4f3b0

// @f4 0x142a4f400
// `dynamic initializer for 'sSexFemale''   menugamesettings.cpp:42
namespace f4m_142a4f410 {
// src: PC_PDB_2019 0x142a4f410: sSexFemale. One definition, two functions: its dynamic initializer 0x142a4f410 and its atexit
// destructor 0x142bb4870.
SettingT<GameSettingCollection> sSexFemale("sSexFemale", "female");
}   // namespace f4m_142a4f410

// @f4 0x142a4f460
// `dynamic initializer for 'sSexFemalePossessive''   menugamesettings.cpp:49
namespace f4m_142a4f470 {
// src: PC_PDB_2019 0x142a4f470: sSexFemalePossessive. One definition, two functions: its dynamic initializer 0x142a4f470 and its atexit
// destructor 0x142bb48b0.
SettingT<GameSettingCollection> sSexFemalePossessive("sSexFemalePossessive", "her");
}   // namespace f4m_142a4f470

// @f4 0x142a4f4c0
// `dynamic initializer for 'sSexFemalePronoun''   menugamesettings.cpp:56
namespace f4m_142a4f4d0 {
// src: PC_PDB_2019 0x142a4f4d0: sSexFemalePronoun. One definition, two functions: its dynamic initializer 0x142a4f4d0 and its atexit
// destructor 0x142bb48f0.
SettingT<GameSettingCollection> sSexFemalePronoun("sSexFemalePronoun", "she");
}   // namespace f4m_142a4f4d0

// @f4 0x142a4f520
// `dynamic initializer for 'sSexMale''   menugamesettings.cpp:41
namespace f4m_142a4f530 {
// src: PC_PDB_2019 0x142a4f530: sSexMale. One definition, two functions: its dynamic initializer 0x142a4f530 and its atexit
// destructor 0x142bb4930.
SettingT<GameSettingCollection> sSexMale("sSexMale", "male");
}   // namespace f4m_142a4f530

// @f4 0x142a4f580
// `dynamic initializer for 'sSexMalePossessive''   menugamesettings.cpp:48
namespace f4m_142a4f590 {
// src: PC_PDB_2019 0x142a4f590: sSexMalePossessive. One definition, two functions: its dynamic initializer 0x142a4f590 and its atexit
// destructor 0x142bb4970.
SettingT<GameSettingCollection> sSexMalePossessive("sSexMalePossessive", "his");
}   // namespace f4m_142a4f590

// @f4 0x142a4f5e0
// `dynamic initializer for 'sSexMalePronoun''   menugamesettings.cpp:55
namespace f4m_142a4f5f0 {
// src: PC_PDB_2019 0x142a4f5f0: sSexMalePronoun. One definition, two functions: its dynamic initializer 0x142a4f5f0 and its atexit
// destructor 0x142bb49b0.
SettingT<GameSettingCollection> sSexMalePronoun("sSexMalePronoun", "he");
}   // namespace f4m_142a4f5f0

// @f4 0x142a4f640
// `dynamic initializer for 'sShoutAdded''   menugamesettings.cpp:536
namespace f4m_142a4f650 {
// src: PC_PDB_2019 0x142a4f650: sShoutAdded. One definition, two functions: its dynamic initializer 0x142a4f650 and its atexit
// destructor 0x142bb49f0.
SettingT<GameSettingCollection> sShoutAdded("sShoutAdded", "Word of Power Learned");
}   // namespace f4m_142a4f650

// @f4 0x142a4f6a0
// `dynamic initializer for 'sShouts''   menugamesettings.cpp:178
namespace f4m_142a4f6b0 {
// src: PC_PDB_2019 0x142a4f6b0: sShouts. One definition, two functions: its dynamic initializer 0x142a4f6b0 and its atexit
// destructor 0x142bb4a30.
SettingT<GameSettingCollection> sShouts("sShouts", "SHOUTS");
}   // namespace f4m_142a4f6b0

// @f4 0x142a4f700
// `dynamic initializer for 'sSit''   menugamesettings.cpp:218
namespace f4m_142a4f710 {
// src: PC_PDB_2019 0x142a4f710: sSit. One definition, two functions: its dynamic initializer 0x142a4f710 and its atexit
// destructor 0x142bb4a70.
SettingT<GameSettingCollection> sSit("sSit", "Sit");
}   // namespace f4m_142a4f710

// @f4 0x142a4f760
// `dynamic initializer for 'sSkillIncreased''   menugamesettings.cpp:367
namespace f4m_142a4f770 {
// src: PC_PDB_2019 0x142a4f770: sSkillIncreased. One definition, two functions: its dynamic initializer 0x142a4f770 and its atexit
// destructor 0x142bb4ab0.
SettingT<GameSettingCollection> sSkillIncreased("sSkillIncreased", "%s Increased to %i");
}   // namespace f4m_142a4f770

// @f4 0x142a4f7c0
// `dynamic initializer for 'sSmall''   menugamesettings.cpp:77
namespace f4m_142a4f7d0 {
// src: PC_PDB_2019 0x142a4f7d0: sSmall. One definition, two functions: its dynamic initializer 0x142a4f7d0 and its atexit
// destructor 0x142bb4af0.
SettingT<GameSettingCollection> sSmall("sSmall", "Small");
}   // namespace f4m_142a4f7d0

// @f4 0x142a4f820
// `dynamic initializer for 'sSmithingConfirm''   menugamesettings.cpp:932
namespace f4m_142a4f830 {
// src: PC_PDB_2019 0x142a4f830: sSmithingConfirm. One definition, two functions: its dynamic initializer 0x142a4f830 and its atexit
// destructor 0x142bb4b30.
SettingT<GameSettingCollection> sSmithingConfirm("sSmithingConfirm", "Do you want to improve this item?");
}   // namespace f4m_142a4f830

// @f4 0x142a4f880
// `dynamic initializer for 'sSmithingMenuDescription''   menugamesettings.cpp:926
namespace f4m_142a4f890 {
// src: PC_PDB_2019 0x142a4f890: sSmithingMenuDescription. One definition, two functions: its dynamic initializer 0x142a4f890 and its atexit
// destructor 0x142bb4b70.
SettingT<GameSettingCollection> sSmithingMenuDescription("sSmithingMenuDescription", "Choose an item to improve");
}   // namespace f4m_142a4f890

// @f4 0x142a4f8e0
// `dynamic initializer for 'sSneakAttack''   menugamesettings.cpp:730
namespace f4m_142a4f8f0 {
// src: PC_PDB_2019 0x142a4f8f0: sSneakAttack. One definition, two functions: its dynamic initializer 0x142a4f8f0 and its atexit
// destructor 0x142bb4bb0.
SettingT<GameSettingCollection> sSneakAttack("sSneakAttack", "Sneak Attack on");
}   // namespace f4m_142a4f8f0

// @f4 0x142a4f940
// `dynamic initializer for 'sSneakCaution''   menugamesettings.cpp:287
namespace f4m_142a4f950 {
// src: PC_PDB_2019 0x142a4f950: sSneakCaution. One definition, two functions: its dynamic initializer 0x142a4f950 and its atexit
// destructor 0x142bb4bf0.
SettingT<GameSettingCollection> sSneakCaution("sSneakCaution", "CAUTION");
}   // namespace f4m_142a4f950

// @f4 0x142a4f9a0
// `dynamic initializer for 'sSneakDanger''   menugamesettings.cpp:288
namespace f4m_142a4f9b0 {
// src: PC_PDB_2019 0x142a4f9b0: sSneakDanger. One definition, two functions: its dynamic initializer 0x142a4f9b0 and its atexit
// destructor 0x142bb4c30.
SettingT<GameSettingCollection> sSneakDanger("sSneakDanger", "DANGER");
}   // namespace f4m_142a4f9b0

// @f4 0x142a4fa00
// `dynamic initializer for 'sSneakDetected''   menugamesettings.cpp:286
namespace f4m_142a4fa10 {
// src: PC_PDB_2019 0x142a4fa10: sSneakDetected. One definition, two functions: its dynamic initializer 0x142a4fa10 and its atexit
// destructor 0x142bb4c70.
SettingT<GameSettingCollection> sSneakDetected("sSneakDetected", "DETECTED");
}   // namespace f4m_142a4fa10

// @f4 0x142a4fa60
// `dynamic initializer for 'sSneakHidden''   menugamesettings.cpp:285
namespace f4m_142a4fa70 {
// src: PC_PDB_2019 0x142a4fa70: sSneakHidden. One definition, two functions: its dynamic initializer 0x142a4fa70 and its atexit
// destructor 0x142bb4cb0.
SettingT<GameSettingCollection> sSneakHidden("sSneakHidden", "HIDDEN");
}   // namespace f4m_142a4fa70

// @f4 0x142a4fac0
// `dynamic initializer for 'sSortMethod''   menugamesettings.cpp:144
namespace f4m_142a4fad0 {
// src: PC_PDB_2019 0x142a4fad0: sSortMethod. One definition, two functions: its dynamic initializer 0x142a4fad0 and its atexit
// destructor 0x142bb4cf0.
SettingT<GameSettingCollection> sSortMethod("sSortMethod", "Sort");
}   // namespace f4m_142a4fad0

// @f4 0x142a4fb20
// `dynamic initializer for 'sSoulCaptured''   menugamesettings.cpp:753
namespace f4m_142a4fb30 {
// src: PC_PDB_2019 0x142a4fb30: sSoulCaptured. One definition, two functions: its dynamic initializer 0x142a4fb30 and its atexit
// destructor 0x142bb4d30.
SettingT<GameSettingCollection> sSoulCaptured("sSoulCaptured", "You have captured a soul!");
}   // namespace f4m_142a4fb30

// @f4 0x142a4fb80
// `dynamic initializer for 'sSoulGem''   menugamesettings.cpp:943
namespace f4m_142a4fb90 {
// src: PC_PDB_2019 0x142a4fb90: sSoulGem. One definition, two functions: its dynamic initializer 0x142a4fb90 and its atexit
// destructor 0x142bb4d70.
SettingT<GameSettingCollection> sSoulGem("sSoulGem", "Soul Gem");
}   // namespace f4m_142a4fb90

// @f4 0x142a4fbe0
// `dynamic initializer for 'sSoulGemTooSmall''   menugamesettings.cpp:752
namespace f4m_142a4fbf0 {
// src: PC_PDB_2019 0x142a4fbf0: sSoulGemTooSmall. One definition, two functions: its dynamic initializer 0x142a4fbf0 and its atexit
// destructor 0x142bb4db0.
SettingT<GameSettingCollection> sSoulGemTooSmall("sSoulGemTooSmall", "There is no Soul Gem large enough to capture the soul.");
}   // namespace f4m_142a4fbf0

// @f4 0x142a4fc40
// `dynamic initializer for 'sSoulGems''   menugamesettings.cpp:937
namespace f4m_142a4fc50 {
// src: PC_PDB_2019 0x142a4fc50: sSoulGems. One definition, two functions: its dynamic initializer 0x142a4fc50 and its atexit
// destructor 0x142bb4df0.
SettingT<GameSettingCollection> sSoulGems("sSoulGems", "SOUL GEMS");
}   // namespace f4m_142a4fc50

// @f4 0x142a4fca0
// `dynamic initializer for 'sSpace''   menugamesettings.cpp:65
namespace f4m_142a4fcb0 {
// src: PC_PDB_2019 0x142a4fcb0: sSpace. One definition, two functions: its dynamic initializer 0x142a4fcb0 and its atexit
// destructor 0x142bb4e30.
SettingT<GameSettingCollection> sSpace("sSpace", " ");
}   // namespace f4m_142a4fcb0

// @f4 0x142a4fd00
// `dynamic initializer for 'sSpeechChallengeFailed''   menugamesettings.cpp:197
namespace f4m_142a4fd10 {
// src: PC_PDB_2019 0x142a4fd10: sSpeechChallengeFailed. One definition, two functions: its dynamic initializer 0x142a4fd10 and its atexit
// destructor 0x142bb4e70.
SettingT<GameSettingCollection> sSpeechChallengeFailed("sSpeechChallengeFailed", "Persuasion Attempt Failed");
}   // namespace f4m_142a4fd10

// @f4 0x142a4fd60
// `dynamic initializer for 'sSpellAdded''   menugamesettings.cpp:537
namespace f4m_142a4fd70 {
// src: PC_PDB_2019 0x142a4fd70: sSpellAdded. One definition, two functions: its dynamic initializer 0x142a4fd70 and its atexit
// destructor 0x142bb4eb0.
SettingT<GameSettingCollection> sSpellAdded("sSpellAdded", "New Spell Learned");
}   // namespace f4m_142a4fd70

// @f4 0x142a4fdc0
// `dynamic initializer for 'sStatsPlayerAP''   menugamesettings.cpp:337
namespace f4m_142a4fdd0 {
// src: PC_PDB_2019 0x142a4fdd0: sStatsPlayerAP. One definition, two functions: its dynamic initializer 0x142a4fdd0 and its atexit
// destructor 0x142bb4ef0.
SettingT<GameSettingCollection> sStatsPlayerAP("sStatsPlayerAP", "AP");
}   // namespace f4m_142a4fdd0

// @f4 0x142a4fe20
// `dynamic initializer for 'sStatsPlayerHealth''   menugamesettings.cpp:336
namespace f4m_142a4fe30 {
// src: PC_PDB_2019 0x142a4fe30: sStatsPlayerHealth. One definition, two functions: its dynamic initializer 0x142a4fe30 and its atexit
// destructor 0x142bb4f30.
SettingT<GameSettingCollection> sStatsPlayerHealth("sStatsPlayerHealth", "HP");
}   // namespace f4m_142a4fe30

// @f4 0x142a4fe80
// `dynamic initializer for 'sStatsPlayerLevel''   menugamesettings.cpp:338
namespace f4m_142a4fe90 {
// src: PC_PDB_2019 0x142a4fe90: sStatsPlayerLevel. One definition, two functions: its dynamic initializer 0x142a4fe90 and its atexit
// destructor 0x142bb4f70.
SettingT<GameSettingCollection> sStatsPlayerLevel("sStatsPlayerLevel", "Level");
}   // namespace f4m_142a4fe90

// @f4 0x142a4fee0
// `dynamic initializer for 'sStatsPlayerXP''   menugamesettings.cpp:339
namespace f4m_142a4fef0 {
// src: PC_PDB_2019 0x142a4fef0: sStatsPlayerXP. One definition, two functions: its dynamic initializer 0x142a4fef0 and its atexit
// destructor 0x142bb4fb0.
SettingT<GameSettingCollection> sStatsPlayerXP("sStatsPlayerXP", "XP");
}   // namespace f4m_142a4fef0

// @f4 0x142a4ff40
// `dynamic initializer for 'sSteal''   menugamesettings.cpp:769
namespace f4m_142a4ff50 {
// src: PC_PDB_2019 0x142a4ff50: sSteal. One definition, two functions: its dynamic initializer 0x142a4ff50 and its atexit
// destructor 0x142bb4ff0.
SettingT<GameSettingCollection> sSteal("sSteal", "Steal");
}   // namespace f4m_142a4ff50

// @f4 0x142a4ffa0
// `dynamic initializer for 'sStealAttack''   menugamesettings.cpp:833
namespace f4m_142a4ffb0 {
// src: PC_PDB_2019 0x142a4ffb0: sStealAttack. One definition, two functions: its dynamic initializer 0x142a4ffb0 and its atexit
// destructor 0x142bb5030.
SettingT<GameSettingCollection> sStealAttack("sStealAttack", "You've been caught stealing. The owner is now hostile.");
}   // namespace f4m_142a4ffb0

// @f4 0x142a50000
// `dynamic initializer for 'sStealFrom''   menugamesettings.cpp:225
namespace f4m_142a50010 {
// src: PC_PDB_2019 0x142a50010: sStealFrom. One definition, two functions: its dynamic initializer 0x142a50010 and its atexit
// destructor 0x142bb5070.
SettingT<GameSettingCollection> sStealFrom("sStealFrom", "Steal from");
}   // namespace f4m_142a50010

// @f4 0x142a50060
// `dynamic initializer for 'sStealHorse''   menugamesettings.cpp:764
namespace f4m_142a50070 {
// src: PC_PDB_2019 0x142a50070: sStealHorse. One definition, two functions: its dynamic initializer 0x142a50070 and its atexit
// destructor 0x142bb50b0.
SettingT<GameSettingCollection> sStealHorse("sStealHorse", "Do you want to steal this horse?");
}   // namespace f4m_142a50070

// @f4 0x142a500c0
// `dynamic initializer for 'sStealTakeBack''   menugamesettings.cpp:832
namespace f4m_142a500d0 {
// src: PC_PDB_2019 0x142a500d0: sStealTakeBack. One definition, two functions: its dynamic initializer 0x142a500d0 and its atexit
// destructor 0x142bb50f0.
SettingT<GameSettingCollection> sStealTakeBack("sStealTakeBack", "You've been caught stealing. The owner will try to take the item back.");
}   // namespace f4m_142a500d0

// @f4 0x142a50120
// `dynamic initializer for 'sSteel''   menugamesettings.cpp:912
namespace f4m_142a50130 {
// src: PC_PDB_2019 0x142a50130: sSteel. One definition, two functions: its dynamic initializer 0x142a50130 and its atexit
// destructor 0x142bb5130.
SettingT<GameSettingCollection> sSteel("sSteel", "STEEL");
}   // namespace f4m_142a50130

// @f4 0x142a50180
// `dynamic initializer for 'sStopTape''   menugamesettings.cpp:641
namespace f4m_142a50190 {
// src: PC_PDB_2019 0x142a50190: sStopTape. One definition, two functions: its dynamic initializer 0x142a50190 and its atexit
// destructor 0x142bb5170.
SettingT<GameSettingCollection> sStopTape("sStopTape", "Stop Tape");
}   // namespace f4m_142a50190

// @f4 0x142a501e0
// `dynamic initializer for 'sStudded''   menugamesettings.cpp:914
namespace f4m_142a501f0 {
// src: PC_PDB_2019 0x142a501f0: sStudded. One definition, two functions: its dynamic initializer 0x142a501f0 and its atexit
// destructor 0x142bb51b0.
SettingT<GameSettingCollection> sStudded("sStudded", "STUDDED");
}   // namespace f4m_142a501f0

// @f4 0x142a50240
// `dynamic initializer for 'sSuccessfulSneakAttackEnd''   menugamesettings.cpp:728
namespace f4m_142a50250 {
// src: PC_PDB_2019 0x142a50250: sSuccessfulSneakAttackEnd. One definition, two functions: its dynamic initializer 0x142a50250 and its atexit
// destructor 0x142bb51f0.
SettingT<GameSettingCollection> sSuccessfulSneakAttackEnd("sSuccessfulSneakAttackEnd", "X damage!");
}   // namespace f4m_142a50250

// @f4 0x142a502a0
// `dynamic initializer for 'sSuccessfulSneakAttackMain''   menugamesettings.cpp:727
namespace f4m_142a502b0 {
// src: PC_PDB_2019 0x142a502b0: sSuccessfulSneakAttackMain. One definition, two functions: its dynamic initializer 0x142a502b0 and its atexit
// destructor 0x142bb5230.
SettingT<GameSettingCollection> sSuccessfulSneakAttackMain("sSuccessfulSneakAttackMain", "Sneak attack for ");
}   // namespace f4m_142a502b0

// @f4 0x142a50300
// `dynamic initializer for 'sSurvivalString''   menugamesettings.cpp:532
namespace f4m_142a50310 {
// src: PC_PDB_2019 0x142a50310: sSurvivalString. One definition, two functions: its dynamic initializer 0x142a50310 and its atexit
// destructor 0x142bb5270.
SettingT<GameSettingCollection> sSurvivalString("sSurvivalString", "Survival");
}   // namespace f4m_142a50310

// @f4 0x142a50360
// `dynamic initializer for 'sTake''   menugamesettings.cpp:215
namespace f4m_142a50370 {
// src: PC_PDB_2019 0x142a50370: sTake. One definition, two functions: its dynamic initializer 0x142a50370 and its atexit
// destructor 0x142bb52b0.
SettingT<GameSettingCollection> sTake("sTake", "Take");
}   // namespace f4m_142a50370

// @f4 0x142a503c0
// `dynamic initializer for 'sTakeAll''   menugamesettings.cpp:150
namespace f4m_142a503d0 {
// src: PC_PDB_2019 0x142a503d0: sTakeAll. One definition, two functions: its dynamic initializer 0x142a503d0 and its atexit
// destructor 0x142bb52f0.
SettingT<GameSettingCollection> sTakeAll("sTakeAll", "Take All");
}   // namespace f4m_142a503d0

// @f4 0x142a50420
// `dynamic initializer for 'sTalk''   menugamesettings.cpp:219
namespace f4m_142a50430 {
// src: PC_PDB_2019 0x142a50430: sTalk. One definition, two functions: its dynamic initializer 0x142a50430 and its atexit
// destructor 0x142bb5330.
SettingT<GameSettingCollection> sTalk("sTalk", "Talk");
}   // namespace f4m_142a50430

// @f4 0x142a50480
// `dynamic initializer for 'sTargetRange''   menugamesettings.cpp:741
namespace f4m_142a50490 {
// src: PC_PDB_2019 0x142a50490: sTargetRange. One definition, two functions: its dynamic initializer 0x142a50490 and its atexit
// destructor 0x142bb5370.
SettingT<GameSettingCollection> sTargetRange("sTargetRange", "Target");
}   // namespace f4m_142a50490

// @f4 0x142a504e0
// `dynamic initializer for 'sTeammateCantGiveOutfit''   menugamesettings.cpp:158
namespace f4m_142a504f0 {
// src: PC_PDB_2019 0x142a504f0: sTeammateCantGiveOutfit. One definition, two functions: its dynamic initializer 0x142a504f0 and its atexit
// destructor 0x142bb53b0.
SettingT<GameSettingCollection> sTeammateCantGiveOutfit("sTeammateCantGiveOutfit", "Your teammate already owns that armor.");
}   // namespace f4m_142a504f0

// @f4 0x142a50540
// `dynamic initializer for 'sTeammateCantTakeOutfit''   menugamesettings.cpp:157
namespace f4m_142a50550 {
// src: PC_PDB_2019 0x142a50550: sTeammateCantTakeOutfit. One definition, two functions: its dynamic initializer 0x142a50550 and its atexit
// destructor 0x142bb53f0.
SettingT<GameSettingCollection> sTeammateCantTakeOutfit("sTeammateCantTakeOutfit", "You can't take your teammate's starting armor.");
}   // namespace f4m_142a50550

// @f4 0x142a505a0
// `dynamic initializer for 'sTeammateOverencumbered''   menugamesettings.cpp:156
namespace f4m_142a505b0 {
// src: PC_PDB_2019 0x142a505b0: sTeammateOverencumbered. One definition, two functions: its dynamic initializer 0x142a505b0 and its atexit
// destructor 0x142bb5430.
SettingT<GameSettingCollection> sTeammateOverencumbered("sTeammateOverencumbered", "can't carry any more.");
}   // namespace f4m_142a505b0

// @f4 0x142a50600
// `dynamic initializer for 'sTerminalChooseHolotape''   menugamesettings.cpp:648
namespace f4m_142a50610 {
// src: PC_PDB_2019 0x142a50610: sTerminalChooseHolotape. One definition, two functions: its dynamic initializer 0x142a50610 and its atexit
// destructor 0x142bb5470.
SettingT<GameSettingCollection> sTerminalChooseHolotape("sTerminalChooseHolotape", "Choose Holotape To Load");
}   // namespace f4m_142a50610

// @f4 0x142a50660
// `dynamic initializer for 'sTerminalLoadHolotape''   menugamesettings.cpp:650
namespace f4m_142a50670 {
// src: PC_PDB_2019 0x142a50670: sTerminalLoadHolotape. One definition, two functions: its dynamic initializer 0x142a50670 and its atexit
// destructor 0x142bb54b0.
SettingT<GameSettingCollection> sTerminalLoadHolotape("sTerminalLoadHolotape", "Load Holotape");
}   // namespace f4m_142a50670

// @f4 0x142a506c0
// `dynamic initializer for 'sTerminalLockout''   menugamesettings.cpp:629
namespace f4m_142a506d0 {
// src: PC_PDB_2019 0x142a506d0: sTerminalLockout. One definition, two functions: its dynamic initializer 0x142a506d0 and its atexit
// destructor 0x142bb54f0.
SettingT<GameSettingCollection> sTerminalLockout("sTerminalLockout", "This terminal has locked you out.");
}   // namespace f4m_142a506d0

// @f4 0x142a50720
// `dynamic initializer for 'sTerminalLogin''   menugamesettings.cpp:645
namespace f4m_142a50730 {
// src: PC_PDB_2019 0x142a50730: sTerminalLogin. One definition, two functions: its dynamic initializer 0x142a50730 and its atexit
// destructor 0x142bb5530.
SettingT<GameSettingCollection> sTerminalLogin("sTerminalLogin", "LOGIN ADMIN");
}   // namespace f4m_142a50730

// @f4 0x142a50780
// `dynamic initializer for 'sTerminalNoHolotapes''   menugamesettings.cpp:649
namespace f4m_142a50790 {
// src: PC_PDB_2019 0x142a50790: sTerminalNoHolotapes. One definition, two functions: its dynamic initializer 0x142a50790 and its atexit
// destructor 0x142bb5570.
SettingT<GameSettingCollection> sTerminalNoHolotapes("sTerminalNoHolotapes", "You have no holotapes in your inventory.");
}   // namespace f4m_142a50790

// @f4 0x142a507e0
// `dynamic initializer for 'sTerminalPasswordRequired''   menugamesettings.cpp:639
namespace f4m_142a507f0 {
// src: PC_PDB_2019 0x142a507f0: sTerminalPasswordRequired. One definition, two functions: its dynamic initializer 0x142a507f0 and its atexit
// destructor 0x142bb55b0.
SettingT<GameSettingCollection> sTerminalPasswordRequired("sTerminalPasswordRequired", "Password Required");
}   // namespace f4m_142a507f0

// @f4 0x142a50840
// `dynamic initializer for 'sTo''   menugamesettings.cpp:74
namespace f4m_142a50850 {
// src: PC_PDB_2019 0x142a50850: sTo. One definition, two functions: its dynamic initializer 0x142a50850 and its atexit
// destructor 0x142bb55f0.
SettingT<GameSettingCollection> sTo("sTo", "To");
}   // namespace f4m_142a50850

// @f4 0x142a508a0
// `dynamic initializer for 'sTouchRange''   menugamesettings.cpp:742
namespace f4m_142a508b0 {
// src: PC_PDB_2019 0x142a508b0: sTouchRange. One definition, two functions: its dynamic initializer 0x142a508b0 and its atexit
// destructor 0x142bb5630.
SettingT<GameSettingCollection> sTouchRange("sTouchRange", "Strike");
}   // namespace f4m_142a508b0

// @f4 0x142a50900
// `dynamic initializer for 'sTrespassing''   menugamesettings.cpp:834
namespace f4m_142a50910 {
// src: PC_PDB_2019 0x142a50910: sTrespassing. One definition, two functions: its dynamic initializer 0x142a50910 and its atexit
// destructor 0x142bb5670.
SettingT<GameSettingCollection> sTrespassing("sTrespassing", "You're currently trespassing. Owner will become hostile if you stay.");
}   // namespace f4m_142a50910

// @f4 0x142a50960
// `dynamic initializer for 'sUnequipItemOnPlayer''   menugamesettings.cpp:91
namespace f4m_142a50970 {
// src: PC_PDB_2019 0x142a50970: sUnequipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a50970 and its atexit
// destructor 0x142bb56b0.
SettingT<GameSettingCollection> sUnequipItemOnPlayer("sUnequipItemOnPlayer", "was unequipped");
}   // namespace f4m_142a50970

// @f4 0x142a509c0
// `dynamic initializer for 'sUnlock''   menugamesettings.cpp:210
namespace f4m_142a509d0 {
// src: PC_PDB_2019 0x142a509d0: sUnlock. One definition, two functions: its dynamic initializer 0x142a509d0 and its atexit
// destructor 0x142bb56f0.
SettingT<GameSettingCollection> sUnlock("sUnlock", "Unlock");
}   // namespace f4m_142a509d0

// @f4 0x142a50a20
// `dynamic initializer for 'sUse''   menugamesettings.cpp:216
namespace f4m_142a50a30 {
// src: PC_PDB_2019 0x142a50a30: sUse. One definition, two functions: its dynamic initializer 0x142a50a30 and its atexit
// destructor 0x142bb5730.
SettingT<GameSettingCollection> sUse("sUse", "Use");
}   // namespace f4m_142a50a30

// @f4 0x142a50a80
// `dynamic initializer for 'sVATSMessageLowAP''   menugamesettings.cpp:551
namespace f4m_142a50a90 {
// src: PC_PDB_2019 0x142a50a90: sVATSMessageLowAP. One definition, two functions: its dynamic initializer 0x142a50a90 and its atexit
// destructor 0x142bb5770.
SettingT<GameSettingCollection> sVATSMessageLowAP("sVATSMessageLowAP", "Not enough AP.");
}   // namespace f4m_142a50a90

// @f4 0x142a50ae0
// `dynamic initializer for 'sVATSMessageNoAmmo''   menugamesettings.cpp:554
namespace f4m_142a50af0 {
// src: PC_PDB_2019 0x142a50af0: sVATSMessageNoAmmo. One definition, two functions: its dynamic initializer 0x142a50af0 and its atexit
// destructor 0x142bb57b0.
SettingT<GameSettingCollection> sVATSMessageNoAmmo("sVATSMessageNoAmmo", "You don't have enough ammo.");
}   // namespace f4m_142a50af0

// @f4 0x142a50b40
// `dynamic initializer for 'sVATSMessageZeroChance''   menugamesettings.cpp:553
namespace f4m_142a50b50 {
// src: PC_PDB_2019 0x142a50b50: sVATSMessageZeroChance. One definition, two functions: its dynamic initializer 0x142a50b50 and its atexit
// destructor 0x142bb57f0.
SettingT<GameSettingCollection> sVATSMessageZeroChance("sVATSMessageZeroChance", "You have zero chance to hit.");
}   // namespace f4m_142a50b50

// @f4 0x142a50ba0
// `dynamic initializer for 'sVATSMsgRemoveMeleeCommand''   menugamesettings.cpp:552
namespace f4m_142a50bb0 {
// src: PC_PDB_2019 0x142a50bb0: sVATSMsgRemoveMeleeCommand. One definition, two functions: its dynamic initializer 0x142a50bb0 and its atexit
// destructor 0x142bb5830.
SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand("sVATSMsgRemoveMeleeCommand", "Melee target out of range. Removing attack commands.");
}   // namespace f4m_142a50bb0

// @f4 0x142a50c00
// `dynamic initializer for 'sVATSRestrictedTarget''   menugamesettings.cpp:555
namespace f4m_142a50c10 {
// src: PC_PDB_2019 0x142a50c10: sVATSRestrictedTarget. One definition, two functions: its dynamic initializer 0x142a50c10 and its atexit
// destructor 0x142bb5870.
SettingT<GameSettingCollection> sVATSRestrictedTarget("sVATSFollowerTarget", "Invalid Target.");
}   // namespace f4m_142a50c10

// @f4 0x142a50c60
// `dynamic initializer for 'sVDSGManual''   menugamesettings.cpp:323
namespace f4m_142a50c70 {
// src: PC_PDB_2019 0x142a50c70: sVDSGManual. One definition, two functions: its dynamic initializer 0x142a50c70 and its atexit
// destructor 0x142bb58b0.
SettingT<GameSettingCollection> sVDSGManual("sVDSGManual", "VDSG MANUAL");
}   // namespace f4m_142a50c70

// @f4 0x142a50cc0
// `dynamic initializer for 'sVDSGPlate''   menugamesettings.cpp:133
namespace f4m_142a50cd0 {
// src: PC_PDB_2019 0x142a50cd0: sVDSGPlate. One definition, two functions: its dynamic initializer 0x142a50cd0 and its atexit
// destructor 0x142bb58f0.
SettingT<GameSettingCollection> sVDSGPlate("sVDSGPlate", "VDSG Plate");
}   // namespace f4m_142a50cd0

// @f4 0x142a50d20
// `dynamic initializer for 'sValue''   menugamesettings.cpp:149
namespace f4m_142a50d30 {
// src: PC_PDB_2019 0x142a50d30: sValue. One definition, two functions: its dynamic initializer 0x142a50d30 and its atexit
// destructor 0x142bb5930.
SettingT<GameSettingCollection> sValue("sValue", "Value");
}   // namespace f4m_142a50d30

// @f4 0x142a50d80
// `dynamic initializer for 'sVatsAimed''   menugamesettings.cpp:542
namespace f4m_142a50d90 {
// src: PC_PDB_2019 0x142a50d90: sVatsAimed. One definition, two functions: its dynamic initializer 0x142a50d90 and its atexit
// destructor 0x142bb5970.
SettingT<GameSettingCollection> sVatsAimed("sVatsAimed", "Aimed");
}   // namespace f4m_142a50d90

// @f4 0x142a50de0
// `dynamic initializer for 'sVatsAiming''   menugamesettings.cpp:541
namespace f4m_142a50df0 {
// src: PC_PDB_2019 0x142a50df0: sVatsAiming. One definition, two functions: its dynamic initializer 0x142a50df0 and its atexit
// destructor 0x142bb59b0.
SettingT<GameSettingCollection> sVatsAiming("sVatsAiming", "Aiming");
}   // namespace f4m_142a50df0

// @f4 0x142a50e40
// `dynamic initializer for 'sVatsBodyPart''   menugamesettings.cpp:543
namespace f4m_142a50e50 {
// src: PC_PDB_2019 0x142a50e50: sVatsBodyPart. One definition, two functions: its dynamic initializer 0x142a50e50 and its atexit
// destructor 0x142bb59f0.
SettingT<GameSettingCollection> sVatsBodyPart("sVatsBodyPart", "Body Part");
}   // namespace f4m_142a50e50

// @f4 0x142a50ea0
// `dynamic initializer for 'sVatsSelect''   menugamesettings.cpp:545
namespace f4m_142a50eb0 {
// src: PC_PDB_2019 0x142a50eb0: sVatsSelect. One definition, two functions: its dynamic initializer 0x142a50eb0 and its atexit
// destructor 0x142bb5a30.
SettingT<GameSettingCollection> sVatsSelect("sVatsSelect", "Select");
}   // namespace f4m_142a50eb0

// @f4 0x142a50f00
// `dynamic initializer for 'sVatsTarget''   menugamesettings.cpp:544
namespace f4m_142a50f10 {
// src: PC_PDB_2019 0x142a50f10: sVatsTarget. One definition, two functions: its dynamic initializer 0x142a50f10 and its atexit
// destructor 0x142bb5a70.
SettingT<GameSettingCollection> sVatsTarget("sVatsTarget", "Target");
}   // namespace f4m_142a50f10

// @f4 0x142a50f60
// `dynamic initializer for 'sWNPCConfirmCaravan''   menugamesettings.cpp:792
namespace f4m_142a50f70 {
// src: PC_PDB_2019 0x142a50f70: sWNPCConfirmCaravan. One definition, two functions: its dynamic initializer 0x142a50f70 and its atexit
// destructor 0x142bb5ab0.
SettingT<GameSettingCollection> sWNPCConfirmCaravan("sWorkshopNPCConfirmCaravan", "Assign caravan to %s?");
}   // namespace f4m_142a50f70

// @f4 0x142a50fc0
// `dynamic initializer for 'sWNPCConfirmDefault''   menugamesettings.cpp:795
namespace f4m_142a50fd0 {
// src: PC_PDB_2019 0x142a50fd0: sWNPCConfirmDefault. One definition, two functions: its dynamic initializer 0x142a50fd0 and its atexit
// destructor 0x142bb5af0.
SettingT<GameSettingCollection> sWNPCConfirmDefault("sWorkshopNPCConfirmDefault", "Confirm travel?");
}   // namespace f4m_142a50fd0

// @f4 0x142a51020
// `dynamic initializer for 'sWNPCConfirmNewHome''   menugamesettings.cpp:793
namespace f4m_142a51030 {
// src: PC_PDB_2019 0x142a51030: sWNPCConfirmNewHome. One definition, two functions: its dynamic initializer 0x142a51030 and its atexit
// destructor 0x142bb5b30.
SettingT<GameSettingCollection> sWNPCConfirmNewHome("sWorkshopNPCConfirmNewHome", "Set %s as new home?");
}   // namespace f4m_142a51030

// @f4 0x142a51080
// `dynamic initializer for 'sWNPCSendTo''   menugamesettings.cpp:794
namespace f4m_142a51090 {
// src: PC_PDB_2019 0x142a51090: sWNPCSendTo. One definition, two functions: its dynamic initializer 0x142a51090 and its atexit
// destructor 0x142bb5b70.
SettingT<GameSettingCollection> sWNPCSendTo("sWNPCSendTo", "SEND %s TO");
}   // namespace f4m_142a51090

// @f4 0x142a510e0
// `dynamic initializer for 'sWaitHere''   menugamesettings.cpp:224
namespace f4m_142a510f0 {
// src: PC_PDB_2019 0x142a510f0: sWaitHere. One definition, two functions: its dynamic initializer 0x142a510f0 and its atexit
// destructor 0x142bb5bb0.
SettingT<GameSettingCollection> sWaitHere("sWaitHere", "Wait Here");
}   // namespace f4m_142a510f0

// @f4 0x142a51140
// `dynamic initializer for 'sWeaponBreak''   menugamesettings.cpp:575
namespace f4m_142a51150 {
// src: PC_PDB_2019 0x142a51150: sWeaponBreak. One definition, two functions: its dynamic initializer 0x142a51150 and its atexit
// destructor 0x142bb5bf0.
SettingT<GameSettingCollection> sWeaponBreak("sWeaponBreak", "Your weapon has broken.");
}   // namespace f4m_142a51150

// @f4 0x142a511a0
// `dynamic initializer for 'sWeaponEnchantments''   menugamesettings.cpp:935
namespace f4m_142a511b0 {
// src: PC_PDB_2019 0x142a511b0: sWeaponEnchantments. One definition, two functions: its dynamic initializer 0x142a511b0 and its atexit
// destructor 0x142bb5c30.
SettingT<GameSettingCollection> sWeaponEnchantments("sWeaponEnchantments", "WEAPON ENCHANTMENTS");
}   // namespace f4m_142a511b0

// @f4 0x142a51200
// `dynamic initializer for 'sWeaponSmithing''   menugamesettings.cpp:924
namespace f4m_142a51210 {
// src: PC_PDB_2019 0x142a51210: sWeaponSmithing. One definition, two functions: its dynamic initializer 0x142a51210 and its atexit
// destructor 0x142bb5c70.
SettingT<GameSettingCollection> sWeaponSmithing("sWeaponSmithing", "Weapon Smithing");
}   // namespace f4m_142a51210

// @f4 0x142a51260
// `dynamic initializer for 'sWeapons''   menugamesettings.cpp:161
namespace f4m_142a51270 {
// src: PC_PDB_2019 0x142a51270: sWeapons. One definition, two functions: its dynamic initializer 0x142a51270 and its atexit
// destructor 0x142bb5cb0.
SettingT<GameSettingCollection> sWeapons("sWeapons", "WEAPONS");
}   // namespace f4m_142a51270

// @f4 0x142a512c0
// `dynamic initializer for 'sWeight''   menugamesettings.cpp:148
namespace f4m_142a512d0 {
// src: PC_PDB_2019 0x142a512d0: sWeight. One definition, two functions: its dynamic initializer 0x142a512d0 and its atexit
// destructor 0x142bb5cf0.
SettingT<GameSettingCollection> sWeight("sWeight", "Weight");
}   // namespace f4m_142a512d0

// @f4 0x142a51320
// `dynamic initializer for 'sWitnessKilled''   menugamesettings.cpp:830
namespace f4m_142a51330 {
// src: PC_PDB_2019 0x142a51330: sWitnessKilled. One definition, two functions: its dynamic initializer 0x142a51330 and its atexit
// destructor 0x142bb5d30.
SettingT<GameSettingCollection> sWitnessKilled("sWitnessKilled", "Last witness killed.");
}   // namespace f4m_142a51330

// @f4 0x142a51380
// `dynamic initializer for 'sWood''   menugamesettings.cpp:918
namespace f4m_142a51390 {
// src: PC_PDB_2019 0x142a51390: sWood. One definition, two functions: its dynamic initializer 0x142a51390 and its atexit
// destructor 0x142bb5d70.
SettingT<GameSettingCollection> sWood("sWood", "WOOD");
}   // namespace f4m_142a51390

// @f4 0x142a513e0
// `dynamic initializer for 'sWorkshopAutExitCanceledMessage''   menugamesettings.cpp:882
namespace f4m_142a513f0 {
// src: PC_PDB_2019 0x142a513f0: sWorkshopAutExitCanceledMessage. One definition, two functions: its dynamic initializer 0x142a513f0 and its atexit
// destructor 0x142bb5db0.
SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage("sWorkshopAutExitCanceledMessage", "Workshop auto exit canceled.");
}   // namespace f4m_142a513f0

// @f4 0x142a51440
// `dynamic initializer for 'sWorkshopCanBuildNoMore''   menugamesettings.cpp:878
namespace f4m_142a51450 {
// src: PC_PDB_2019 0x142a51450: sWorkshopCanBuildNoMore. One definition, two functions: its dynamic initializer 0x142a51450 and its atexit
// destructor 0x142bb5df0.
SettingT<GameSettingCollection> sWorkshopCanBuildNoMore("sWorkshopCanBuildNoMore", "Nothing more can be built.");
}   // namespace f4m_142a51450

// @f4 0x142a514a0
// `dynamic initializer for 'sWorkshopLeaveWorkshopModeMessage''   menugamesettings.cpp:881
namespace f4m_142a514b0 {
// src: PC_PDB_2019 0x142a514b0: sWorkshopLeaveWorkshopModeMessage. One definition, two functions: its dynamic initializer 0x142a514b0 and its atexit
// destructor 0x142bb5e30.
SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage("sWorkshopLeaveWorkshopModeMessage", "Leaving Workshop mode.");
}   // namespace f4m_142a514b0

// @f4 0x142a51500
// `dynamic initializer for 'sWorkshopMenuPromptText''   menugamesettings.cpp:847
namespace f4m_142a51510 {
// src: PC_PDB_2019 0x142a51510: sWorkshopMenuPromptText. One definition, two functions: its dynamic initializer 0x142a51510 and its atexit
// destructor 0x142bb5e70.
SettingT<GameSettingCollection> sWorkshopMenuPromptText("sWorkshopMenuPromptText", "Hold [TogglePOV] to open Workshop menu.");
}   // namespace f4m_142a51510

// @f4 0x142a51560
// `dynamic initializer for 'sWorkshopNPCCaravanFail''   menugamesettings.cpp:798
namespace f4m_142a51570 {
// src: PC_PDB_2019 0x142a51570: sWorkshopNPCCaravanFail. One definition, two functions: its dynamic initializer 0x142a51570 and its atexit
// destructor 0x142bb5eb0.
SettingT<GameSettingCollection> sWorkshopNPCCaravanFail("sWorkshopNPCCaravanFail", "This person cannot be assigned to a caravan.");
}   // namespace f4m_142a51570

// @f4 0x142a515c0
// `dynamic initializer for 'sWorkshopNPCCommandFail''   menugamesettings.cpp:797
namespace f4m_142a515d0 {
// src: PC_PDB_2019 0x142a515d0: sWorkshopNPCCommandFail. One definition, two functions: its dynamic initializer 0x142a515d0 and its atexit
// destructor 0x142bb5ef0.
SettingT<GameSettingCollection> sWorkshopNPCCommandFail("sWorkshopNPCCommandFail", "This person cannot be commanded by you.");
}   // namespace f4m_142a515d0

// @f4 0x142a51620
// `dynamic initializer for 'sWorkshopNPCMoveFail''   menugamesettings.cpp:796
namespace f4m_142a51630 {
// src: PC_PDB_2019 0x142a51630: sWorkshopNPCMoveFail. One definition, two functions: its dynamic initializer 0x142a51630 and its atexit
// destructor 0x142bb5f30.
SettingT<GameSettingCollection> sWorkshopNPCMoveFail("sWorkshopNPCMoveFail", "This person cannot be moved from this settlement.");
}   // namespace f4m_142a51630

// @f4 0x142a51680
// `dynamic initializer for 'sWorkshopNotEnoughCopper''   menugamesettings.cpp:877
namespace f4m_142a51690 {
// src: PC_PDB_2019 0x142a51690: sWorkshopNotEnoughCopper. One definition, two functions: its dynamic initializer 0x142a51690 and its atexit
// destructor 0x142bb5f70.
SettingT<GameSettingCollection> sWorkshopNotEnoughCopper("sWorkshopNotEnoughCopper", "You lack the required copper to string wire.");
}   // namespace f4m_142a51690

// @f4 0x142a516e0
// `dynamic initializer for 'sWorkshopOutsideBuildableAreaMessage''   menugamesettings.cpp:880
namespace f4m_142a516f0 {
// src: PC_PDB_2019 0x142a516f0: sWorkshopOutsideBuildableAreaMessage. One definition, two functions: its dynamic initializer 0x142a516f0 and its atexit
// destructor 0x142bb5fb0.
SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage("sWorkshopOutsideBuildableAreaMessage", "Outside buildable area. Workshop Auto exit in %.0fs.");
}   // namespace f4m_142a516f0

// @f4 0x142a51740
// `dynamic initializer for 'sWorkshopThousandsAbbreviation''   menugamesettings.cpp:876
namespace f4m_142a51750 {
// src: PC_PDB_2019 0x142a51750: sWorkshopThousandsAbbreviation. One definition, two functions: its dynamic initializer 0x142a51750 and its atexit
// destructor 0x142bb5ff0.
SettingT<GameSettingCollection> sWorkshopThousandsAbbreviation("sWorkshopThousandsAbbreviation", "K");
}   // namespace f4m_142a51750

// @f4 0x142a517a0
// `dynamic initializer for 'sYes''   menugamesettings.cpp:67
namespace f4m_142a517b0 {
// src: PC_PDB_2019 0x142a517b0: sYes. One definition, two functions: its dynamic initializer 0x142a517b0 and its atexit
// destructor 0x142bb6030.
SettingT<GameSettingCollection> sYes("sYes", "Yes");
}   // namespace f4m_142a517b0

// @f4 0x142a51800
// `dynamic initializer for 'sYesRestart''   menugamesettings.cpp:703
namespace f4m_142a51810 {
// src: PC_PDB_2019 0x142a51810: sYesRestart. One definition, two functions: its dynamic initializer 0x142a51810 and its atexit
// destructor 0x142bb6070.
SettingT<GameSettingCollection> sYesRestart("sYesRestart", "Yes, restart the game.");
}   // namespace f4m_142a51810

// @f4 0x142a51860
// `dynamic initializer for 'sYour''   menugamesettings.cpp:76
namespace f4m_142a51870 {
// src: PC_PDB_2019 0x142a51870: sYour. One definition, two functions: its dynamic initializer 0x142a51870 and its atexit
// destructor 0x142bb60b0.
SettingT<GameSettingCollection> sYour("sYour", "Your");
}   // namespace f4m_142a51870

// @f4 0x142a518c0
// `dynamic initializer for 'uPerkVaultBoyCooldownTimeMS''   menugamesettings.cpp:262
namespace f4m_142a518d0 {
// src: PC_PDB_2019 0x142a518d0: uPerkVaultBoyCooldownTimeMS. One definition, two functions: its dynamic initializer 0x142a518d0 and its atexit
// destructor 0x142bb60f0.
SettingT<GameSettingCollection> uPerkVaultBoyCooldownTimeMS("uPerkVaultBoyCooldownTimeMS:Interface", 1000u);
}   // namespace f4m_142a518d0

// @f4 0x142a51920
// `dynamic initializer for 'uSPECIALPoints''   menugamesettings.cpp:119
namespace f4m_142a51930 {
// src: PC_PDB_2019 0x142a51930: uSPECIALPoints. One definition, two functions: its dynamic initializer 0x142a51930 and its atexit
// destructor 0x142bb6130.
SettingT<GameSettingCollection> uSPECIALPoints("uSPECIALPoints", 35u);
}   // namespace f4m_142a51930

// @f4 0x142ba91d0
// `anonymous namespace'::`dynamic atexit destructor for 'AtomicCommand_HolotapeGame_DO''
namespace f4m_142ba91e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459de2f8;
void BGSDefaultObject_dtor(void *object);

void destroy_AtomicCommand_HolotapeGame_DO() { BGSDefaultObject_dtor(&DAT_1459de2f8); }
}   // namespace f4m_142ba91e0

// @f4 0x142ba91e0
// `dynamic atexit destructor for 'AutoLoadHolotape_DO''
namespace f4m_142ba91f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AutoLoadHolotape_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_AutoLoadHolotape_DO() { BGSDefaultObject_dtor(&AutoLoadHolotape_DO_f); }
}   // namespace f4m_142ba91f0

// @f4 0x142ba91f0
// `anonymous namespace'::`dynamic atexit destructor for 'DLC_HolotapeGame1_DO''
namespace f4m_142ba9200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459de410;
void BGSDefaultObject_dtor(void *object);

void destroy_DLC_HolotapeGame1_DO() { BGSDefaultObject_dtor(&DAT_1459de410); }
}   // namespace f4m_142ba9200

// @f4 0x142ba9200
// `dynamic atexit destructor for 'FastTravelSkipEncumberanceTest_DO''
namespace f4m_142ba9210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FastTravelSkipEncumberanceTest_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FastTravelSkipEncumberanceTest_DO() { BGSDefaultObject_dtor(&FastTravelSkipEncumberanceTest_DO_f); }
}   // namespace f4m_142ba9210

// @f4 0x142ba9210
// `anonymous namespace'::`dynamic atexit destructor for 'Grognak_HolotapeGame_DO''
namespace f4m_142ba9220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459de3d8;
void BGSDefaultObject_dtor(void *object);

void destroy_Grognak_HolotapeGame_DO() { BGSDefaultObject_dtor(&DAT_1459de3d8); }
}   // namespace f4m_142ba9220

// @f4 0x142ba9220
// `dynamic atexit destructor for 'HC_ActorValueCausesAlchemyItemRepopulateList''
namespace f4m_142ba9230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HC_ActorValueCausesAlchemyItemRepopulateList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HC_ActorValueCausesAlchemyItemRepopulateList() { BGSDefaultObject_dtor(&HC_ActorValueCausesAlchemyItemRepopulateList_f); }
}   // namespace f4m_142ba9230

// @f4 0x142ba9230
// `dynamic atexit destructor for 'HardcoreAdrenalineEffectKeyword_DO''
namespace f4m_142ba9240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreAdrenalineEffectKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreAdrenalineEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreAdrenalineEffectKeyword_DO_f); }
}   // namespace f4m_142ba9240

// @f4 0x142ba9240
// `dynamic atexit destructor for 'HardcoreAllowFastTravelGlobal_DO''
namespace f4m_142ba9250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreAllowFastTravelGlobal_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreAllowFastTravelGlobal_DO() { BGSDefaultObject_dtor(&HardcoreAllowFastTravelGlobal_DO_f); }
}   // namespace f4m_142ba9250

// @f4 0x142ba9250
// `dynamic atexit destructor for 'HardcoreAllowFastTravelList_DO''
namespace f4m_142ba9260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreAllowFastTravelList_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreAllowFastTravelList_DO() { BGSDefaultObject_dtor(&HardcoreAllowFastTravelList_DO_f); }
}   // namespace f4m_142ba9260

// @f4 0x142ba9260
// `dynamic atexit destructor for 'HardcoreDiseaseEffectKeyword_DO''
namespace f4m_142ba9270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreDiseaseEffectKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreDiseaseEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreDiseaseEffectKeyword_DO_f); }
}   // namespace f4m_142ba9270

// @f4 0x142ba9270
// `dynamic atexit destructor for 'HardcoreHungerEffectKeyword_DO''
namespace f4m_142ba9280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreHungerEffectKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreHungerEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreHungerEffectKeyword_DO_f); }
}   // namespace f4m_142ba9280

// @f4 0x142ba9280
// `dynamic atexit destructor for 'HardcoreIconColorKeywordOrange_DO''
namespace f4m_142ba9290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreIconColorKeywordOrange_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreIconColorKeywordOrange_DO() { BGSDefaultObject_dtor(&HardcoreIconColorKeywordOrange_DO_f); }
}   // namespace f4m_142ba9290

// @f4 0x142ba9290
// `dynamic atexit destructor for 'HardcoreIconColorKeywordRed_DO''
namespace f4m_142ba92a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreIconColorKeywordRed_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreIconColorKeywordRed_DO() { BGSDefaultObject_dtor(&HardcoreIconColorKeywordRed_DO_f); }
}   // namespace f4m_142ba92a0

// @f4 0x142ba92a0
// `dynamic atexit destructor for 'HardcoreIconColorKeywordYellow_DO''
namespace f4m_142ba92b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreIconColorKeywordYellow_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreIconColorKeywordYellow_DO_2() { BGSDefaultObject_dtor(&HardcoreIconColorKeywordYellow_DO_f); }
}   // namespace f4m_142ba92b0

// @f4 0x142ba92b0
// `dynamic atexit destructor for 'HardcoreModeSettingsFormList''
namespace f4m_142ba92c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreModeSettingsFormList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreModeSettingsFormList() { BGSDefaultObject_dtor(&HardcoreModeSettingsFormList_f); }
}   // namespace f4m_142ba92c0

// @f4 0x142ba92c0
// `dynamic atexit destructor for 'HardcoreSleepEffectKeyword_DO''
namespace f4m_142ba92d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreSleepEffectKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreSleepEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreSleepEffectKeyword_DO_f); }
}   // namespace f4m_142ba92d0

// @f4 0x142ba92d0
// `dynamic atexit destructor for 'HardcoreThirstEffectKeyword_DO''
namespace f4m_142ba92e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreThirstEffectKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HardcoreThirstEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreThirstEffectKeyword_DO_f); }
}   // namespace f4m_142ba92e0

// @f4 0x142ba92e0
// `dynamic atexit destructor for 'HoloTapeFSound_DO''
namespace f4m_142ba92f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HoloTapeFSound_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_HoloTapeFSound_DO() { BGSDefaultObject_dtor(&HoloTapeFSound_DO_f); }
}   // namespace f4m_142ba92f0

// @f4 0x142ba92f0
// `dynamic atexit destructor for 'ImmortalModeKillSound_DO''
namespace f4m_142ba9300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ImmortalModeKillSound_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ImmortalModeKillSound_DO() { BGSDefaultObject_dtor(&ImmortalModeKillSound_DO_f); }
}   // namespace f4m_142ba9300

// @f4 0x142ba9300
// `dynamic atexit destructor for 'IronSightsSoundDefaultIn''
namespace f4m_142ba9310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundDefaultIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundDefaultIn() { BGSDefaultObject_dtor(&IronSightsSoundDefaultIn_f); }
}   // namespace f4m_142ba9310

// @f4 0x142ba9310
// `dynamic atexit destructor for 'IronSightsSoundDefaultOut''
namespace f4m_142ba9320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundDefaultOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundDefaultOut() { BGSDefaultObject_dtor(&IronSightsSoundDefaultOut_f); }
}   // namespace f4m_142ba9320

// @f4 0x142ba9320
// `dynamic atexit destructor for 'IronSightsSoundWeaponAIn''
namespace f4m_142ba9330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponAIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponAIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponAIn_f); }
}   // namespace f4m_142ba9330

// @f4 0x142ba9330
// `dynamic atexit destructor for 'IronSightsSoundWeaponAKeyword''
namespace f4m_142ba9340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponAKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponAKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponAKeyword_f); }
}   // namespace f4m_142ba9340

// @f4 0x142ba9340
// `dynamic atexit destructor for 'IronSightsSoundWeaponAOut''
namespace f4m_142ba9350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponAOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponAOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponAOut_f); }
}   // namespace f4m_142ba9350

// @f4 0x142ba9350
// `dynamic atexit destructor for 'IronSightsSoundWeaponBIn''
namespace f4m_142ba9360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponBIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponBIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponBIn_f); }
}   // namespace f4m_142ba9360

// @f4 0x142ba9360
// `dynamic atexit destructor for 'IronSightsSoundWeaponBKeyword''
namespace f4m_142ba9370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponBKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponBKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponBKeyword_f); }
}   // namespace f4m_142ba9370

// @f4 0x142ba9370
// `dynamic atexit destructor for 'IronSightsSoundWeaponBOut''
namespace f4m_142ba9380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponBOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponBOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponBOut_f); }
}   // namespace f4m_142ba9380

// @f4 0x142ba9380
// `dynamic atexit destructor for 'IronSightsSoundWeaponCIn''
namespace f4m_142ba9390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponCIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponCIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponCIn_f); }
}   // namespace f4m_142ba9390

// @f4 0x142ba9390
// `dynamic atexit destructor for 'IronSightsSoundWeaponCKeyword''
namespace f4m_142ba93a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponCKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponCKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponCKeyword_f); }
}   // namespace f4m_142ba93a0

// @f4 0x142ba93a0
// `dynamic atexit destructor for 'IronSightsSoundWeaponCOut''
namespace f4m_142ba93b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponCOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponCOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponCOut_f); }
}   // namespace f4m_142ba93b0

// @f4 0x142ba93b0
// `dynamic atexit destructor for 'IronSightsSoundWeaponDIn''
namespace f4m_142ba93c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponDIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponDIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponDIn_f); }
}   // namespace f4m_142ba93c0

// @f4 0x142ba93c0
// `dynamic atexit destructor for 'IronSightsSoundWeaponDKeyword''
namespace f4m_142ba93d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponDKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponDKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponDKeyword_f); }
}   // namespace f4m_142ba93d0

// @f4 0x142ba93d0
// `dynamic atexit destructor for 'IronSightsSoundWeaponDOut''
namespace f4m_142ba93e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponDOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponDOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponDOut_f); }
}   // namespace f4m_142ba93e0

// @f4 0x142ba93e0
// `dynamic atexit destructor for 'IronSightsSoundWeaponEIn''
namespace f4m_142ba93f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponEIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponEIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponEIn_f); }
}   // namespace f4m_142ba93f0

// @f4 0x142ba93f0
// `dynamic atexit destructor for 'IronSightsSoundWeaponEKeyword''
namespace f4m_142ba9400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponEKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponEKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponEKeyword_f); }
}   // namespace f4m_142ba9400

// @f4 0x142ba9400
// `dynamic atexit destructor for 'IronSightsSoundWeaponEOut''
namespace f4m_142ba9410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponEOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponEOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponEOut_f); }
}   // namespace f4m_142ba9410

// @f4 0x142ba9410
// `dynamic atexit destructor for 'IronSightsSoundWeaponFIn''
namespace f4m_142ba9420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponFIn_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponFIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponFIn_f); }
}   // namespace f4m_142ba9420

// @f4 0x142ba9420
// `dynamic atexit destructor for 'IronSightsSoundWeaponFKeyword''
namespace f4m_142ba9430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponFKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponFKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponFKeyword_f); }
}   // namespace f4m_142ba9430

// @f4 0x142ba9430
// `dynamic atexit destructor for 'IronSightsSoundWeaponFOut''
namespace f4m_142ba9440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponFOut_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IronSightsSoundWeaponFOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponFOut_f); }
}   // namespace f4m_142ba9440

// @f4 0x142ba9440
// `dynamic atexit destructor for 'IsCircularTerminal_DO''
namespace f4m_142ba9450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsCircularTerminal_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_IsCircularTerminal_DO() { BGSDefaultObject_dtor(&IsCircularTerminal_DO_f); }
}   // namespace f4m_142ba9450

// @f4 0x142ba9450
// `dynamic atexit destructor for 'Keyword1HMeleeWeap_DO''
namespace f4m_142ba9460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Keyword1HMeleeWeap_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_Keyword1HMeleeWeap_DO() { BGSDefaultObject_dtor(&Keyword1HMeleeWeap_DO_f); }
}   // namespace f4m_142ba9460

// @f4 0x142ba9460
// `dynamic atexit destructor for 'Keyword2HMeleeWeap_DO''
namespace f4m_142ba9470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Keyword2HMeleeWeap_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_Keyword2HMeleeWeap_DO() { BGSDefaultObject_dtor(&Keyword2HMeleeWeap_DO_f); }
}   // namespace f4m_142ba9470

// @f4 0x142ba9470
// `dynamic atexit destructor for 'KeywordAlienBlaster_DO''
namespace f4m_142ba9480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordAlienBlaster_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordAlienBlaster_DO() { BGSDefaultObject_dtor(&KeywordAlienBlaster_DO_f); }
}   // namespace f4m_142ba9480

// @f4 0x142ba9480
// `dynamic atexit destructor for 'KeywordAssaultRifle_DO''
namespace f4m_142ba9490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordAssaultRifle_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordAssaultRifle_DO() { BGSDefaultObject_dtor(&KeywordAssaultRifle_DO_f); }
}   // namespace f4m_142ba9490

// @f4 0x142ba9490
// `dynamic atexit destructor for 'KeywordBasicPistol_DO''
namespace f4m_142ba94a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordBasicPistol_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordBasicPistol_DO() { BGSDefaultObject_dtor(&KeywordBasicPistol_DO_f); }
}   // namespace f4m_142ba94a0

// @f4 0x142ba94a0
// `dynamic atexit destructor for 'KeywordBasicRifle_DO''
namespace f4m_142ba94b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordBasicRifle_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordBasicRifle_DO() { BGSDefaultObject_dtor(&KeywordBasicRifle_DO_f); }
}   // namespace f4m_142ba94b0

// @f4 0x142ba94b0
// `dynamic atexit destructor for 'KeywordBottlecapMine_DO''
namespace f4m_142ba94c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordBottlecapMine_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordBottlecapMine_DO_2() { BGSDefaultObject_dtor(&KeywordBottlecapMine_DO_f); }
}   // namespace f4m_142ba94c0

// @f4 0x142ba94c0
// `dynamic atexit destructor for 'KeywordBroadsider_DO''
namespace f4m_142ba94d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordBroadsider_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordBroadsider_DO() { BGSDefaultObject_dtor(&KeywordBroadsider_DO_f); }
}   // namespace f4m_142ba94d0

// @f4 0x142ba94d0
// `dynamic atexit destructor for 'KeywordCryoGrenade_DO''
namespace f4m_142ba94e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCryoGrenade_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordCryoGrenade_DO() { BGSDefaultObject_dtor(&KeywordCryoGrenade_DO_f); }
}   // namespace f4m_142ba94e0

// @f4 0x142ba94e0
// `dynamic atexit destructor for 'KeywordCryoMine_DO''
namespace f4m_142ba94f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCryoMine_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordCryoMine_DO() { BGSDefaultObject_dtor(&KeywordCryoMine_DO_f); }
}   // namespace f4m_142ba94f0

// @f4 0x142ba94f0
// `dynamic atexit destructor for 'KeywordCryolator_DO''
namespace f4m_142ba9500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCryolator_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordCryolator_DO() { BGSDefaultObject_dtor(&KeywordCryolator_DO_f); }
}   // namespace f4m_142ba9500

// @f4 0x142ba9500
// `dynamic atexit destructor for 'KeywordFatman_DO''
namespace f4m_142ba9510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordFatman_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordFatman_DO() { BGSDefaultObject_dtor(&KeywordFatman_DO_f); }
}   // namespace f4m_142ba9510

// @f4 0x142ba9510
// `dynamic atexit destructor for 'KeywordFlamer_DO''
namespace f4m_142ba9520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordFlamer_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordFlamer_DO() { BGSDefaultObject_dtor(&KeywordFlamer_DO_f); }
}   // namespace f4m_142ba9520

// @f4 0x142ba9520
// `dynamic atexit destructor for 'KeywordFlareGun_DO''
namespace f4m_142ba9530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordFlareGun_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordFlareGun_DO() { BGSDefaultObject_dtor(&KeywordFlareGun_DO_f); }
}   // namespace f4m_142ba9530

// @f4 0x142ba9530
// `dynamic atexit destructor for 'KeywordGammaGun_DO''
namespace f4m_142ba9540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordGammaGun_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordGammaGun_DO() { BGSDefaultObject_dtor(&KeywordGammaGun_DO_f); }
}   // namespace f4m_142ba9540

// @f4 0x142ba9540
// `dynamic atexit destructor for 'KeywordGatlingLaser_DO''
namespace f4m_142ba9550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordGatlingLaser_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordGatlingLaser_DO() { BGSDefaultObject_dtor(&KeywordGatlingLaser_DO_f); }
}   // namespace f4m_142ba9550

// @f4 0x142ba9550
// `dynamic atexit destructor for 'KeywordGaussRifle_DO''
namespace f4m_142ba9560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordGaussRifle_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordGaussRifle_DO() { BGSDefaultObject_dtor(&KeywordGaussRifle_DO_f); }
}   // namespace f4m_142ba9560

// @f4 0x142ba9560
// `dynamic atexit destructor for 'KeywordH2HWeap_DO''
namespace f4m_142ba9570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordH2HWeap_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordH2HWeap_DO_2() { BGSDefaultObject_dtor(&KeywordH2HWeap_DO_f); }
}   // namespace f4m_142ba9570

// @f4 0x142ba9570
// `dynamic atexit destructor for 'KeywordJunkJet_DO''
namespace f4m_142ba9580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordJunkJet_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordJunkJet_DO() { BGSDefaultObject_dtor(&KeywordJunkJet_DO_f); }
}   // namespace f4m_142ba9580

// @f4 0x142ba9580
// `dynamic atexit destructor for 'KeywordLaserMusket_DO''
namespace f4m_142ba9590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordLaserMusket_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordLaserMusket_DO() { BGSDefaultObject_dtor(&KeywordLaserMusket_DO_f); }
}   // namespace f4m_142ba9590

// @f4 0x142ba9590
// `dynamic atexit destructor for 'KeywordLaserType_DO''
namespace f4m_142ba95a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordLaserType_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordLaserType_DO() { BGSDefaultObject_dtor(&KeywordLaserType_DO_f); }
}   // namespace f4m_142ba95a0

// @f4 0x142ba95a0
// `dynamic atexit destructor for 'KeywordMinigun_DO''
namespace f4m_142ba95b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordMinigun_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordMinigun_DO() { BGSDefaultObject_dtor(&KeywordMinigun_DO_f); }
}   // namespace f4m_142ba95b0

// @f4 0x142ba95b0
// `dynamic atexit destructor for 'KeywordMissileLauncher_DO''
namespace f4m_142ba95c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordMissileLauncher_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordMissileLauncher_DO() { BGSDefaultObject_dtor(&KeywordMissileLauncher_DO_f); }
}   // namespace f4m_142ba95c0

// @f4 0x142ba95c0
// `dynamic atexit destructor for 'KeywordMolotovCocktail_DO''
namespace f4m_142ba95d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordMolotovCocktail_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordMolotovCocktail_DO() { BGSDefaultObject_dtor(&KeywordMolotovCocktail_DO_f); }
}   // namespace f4m_142ba95d0

// @f4 0x142ba95d0
// `dynamic atexit destructor for 'KeywordNukaGrenade_DO''
namespace f4m_142ba95e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordNukaGrenade_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordNukaGrenade_DO() { BGSDefaultObject_dtor(&KeywordNukaGrenade_DO_f); }
}   // namespace f4m_142ba95e0

// @f4 0x142ba95e0
// `dynamic atexit destructor for 'KeywordNukaMine_DO''
namespace f4m_142ba95f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordNukaMine_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordNukaMine_DO() { BGSDefaultObject_dtor(&KeywordNukaMine_DO_f); }
}   // namespace f4m_142ba95f0

// @f4 0x142ba95f0
// `dynamic atexit destructor for 'KeywordPlasmaGrenade_DO''
namespace f4m_142ba9600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlasmaGrenade_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordPlasmaGrenade_DO() { BGSDefaultObject_dtor(&KeywordPlasmaGrenade_DO_f); }
}   // namespace f4m_142ba9600

// @f4 0x142ba9600
// `dynamic atexit destructor for 'KeywordPlasmaMine_DO''
namespace f4m_142ba9610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlasmaMine_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordPlasmaMine_DO() { BGSDefaultObject_dtor(&KeywordPlasmaMine_DO_f); }
}   // namespace f4m_142ba9610

// @f4 0x142ba9610
// `dynamic atexit destructor for 'KeywordPlasmaType_DO''
namespace f4m_142ba9620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlasmaType_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordPlasmaType_DO() { BGSDefaultObject_dtor(&KeywordPlasmaType_DO_f); }
}   // namespace f4m_142ba9620

// @f4 0x142ba9620
// `dynamic atexit destructor for 'KeywordPlayerCanRepairKit''
namespace f4m_142ba9630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlayerCanRepairKit_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordPlayerCanRepairKit() { BGSDefaultObject_dtor(&KeywordPlayerCanRepairKit_f); }
}   // namespace f4m_142ba9630

// @f4 0x142ba9630
// `dynamic atexit destructor for 'KeywordPulseGrenade_DO''
namespace f4m_142ba9640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPulseGrenade_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordPulseGrenade_DO() { BGSDefaultObject_dtor(&KeywordPulseGrenade_DO_f); }
}   // namespace f4m_142ba9640

// @f4 0x142ba9640
// `dynamic atexit destructor for 'KeywordPulseMine_DO''
namespace f4m_142ba9650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPulseMine_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordPulseMine_DO() { BGSDefaultObject_dtor(&KeywordPulseMine_DO_f); }
}   // namespace f4m_142ba9650

// @f4 0x142ba9650
// `dynamic atexit destructor for 'KeywordRailwayRifle_DO''
namespace f4m_142ba9660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordRailwayRifle_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordRailwayRifle_DO() { BGSDefaultObject_dtor(&KeywordRailwayRifle_DO_f); }
}   // namespace f4m_142ba9660

// @f4 0x142ba9660
// `dynamic atexit destructor for 'KeywordRepairKitObject''
namespace f4m_142ba9670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordRepairKitObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordRepairKitObject() { BGSDefaultObject_dtor(&KeywordRepairKitObject_f); }
}   // namespace f4m_142ba9670

// @f4 0x142ba9670
// `dynamic atexit destructor for 'KeywordRipper_DO''
namespace f4m_142ba9680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordRipper_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordRipper_DO() { BGSDefaultObject_dtor(&KeywordRipper_DO_f); }
}   // namespace f4m_142ba9680

// @f4 0x142ba9680
// `dynamic atexit destructor for 'KeywordShishkebab_DO''
namespace f4m_142ba9690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordShishkebab_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordShishkebab_DO() { BGSDefaultObject_dtor(&KeywordShishkebab_DO_f); }
}   // namespace f4m_142ba9690

// @f4 0x142ba9690
// `dynamic atexit destructor for 'KeywordShotgun_DO''
namespace f4m_142ba96a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordShotgun_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordShotgun_DO() { BGSDefaultObject_dtor(&KeywordShotgun_DO_f); }
}   // namespace f4m_142ba96a0

// @f4 0x142ba96a0
// `dynamic atexit destructor for 'KeywordStimpakObject''
namespace f4m_142ba96b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordStimpakObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordStimpakObject() { BGSDefaultObject_dtor(&KeywordStimpakObject_f); }
}   // namespace f4m_142ba96b0

// @f4 0x142ba96b0
// `dynamic atexit destructor for 'KeywordSyringer_DO''
namespace f4m_142ba96c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordSyringer_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_KeywordSyringer_DO() { BGSDefaultObject_dtor(&KeywordSyringer_DO_f); }
}   // namespace f4m_142ba96c0

// @f4 0x142ba96c0
// `dynamic atexit destructor for 'MapMarkerAlwaysExclude_DO''
namespace f4m_142ba96d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMarkerAlwaysExclude_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MapMarkerAlwaysExclude_DO() { BGSDefaultObject_dtor(&MapMarkerAlwaysExclude_DO_f); }
}   // namespace f4m_142ba96d0

// @f4 0x142ba96d0
// `dynamic atexit destructor for 'MapMarkerRaider_DO''
namespace f4m_142ba96e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMarkerRaider_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MapMarkerRaider_DO() { BGSDefaultObject_dtor(&MapMarkerRaider_DO_f); }
}   // namespace f4m_142ba96e0

// @f4 0x142ba96e0
// `dynamic atexit destructor for 'MapMarkerRefType_DO''
namespace f4m_142ba96f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMarkerRefType_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MapMarkerRefType_DO() { BGSDefaultObject_dtor(&MapMarkerRefType_DO_f); }
}   // namespace f4m_142ba96f0

// @f4 0x142ba96f0
// `dynamic atexit destructor for 'MapMarkerVassal_DO''
namespace f4m_142ba9700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMarkerVassal_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_MapMarkerVassal_DO() { BGSDefaultObject_dtor(&MapMarkerVassal_DO_f); }
}   // namespace f4m_142ba9700

// @f4 0x142ba9700
// `dynamic atexit destructor for 'ModMenuSlotKeywordList''
namespace f4m_142ba9710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ModMenuSlotKeywordList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ModMenuSlotKeywordList() { BGSDefaultObject_dtor(&ModMenuSlotKeywordList_f); }
}   // namespace f4m_142ba9710

// @f4 0x142ba9710
// `dynamic atexit destructor for 'ModdableBotKeyword''
namespace f4m_142ba9720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ModdableBotKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ModdableBotKeyword() { BGSDefaultObject_dtor(&ModdableBotKeyword_f); }
}   // namespace f4m_142ba9720

// @f4 0x142ba9720
// `dynamic atexit destructor for 'NoDetachKeyword''
namespace f4m_142ba9730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoDetachKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_NoDetachKeyword() { BGSDefaultObject_dtor(&NoDetachKeyword_f); }
}   // namespace f4m_142ba9730

// @f4 0x142ba9730
// `dynamic atexit destructor for 'NoFirstTimeLootKeyword_DO''
namespace f4m_142ba9740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoFirstTimeLootKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_NoFirstTimeLootKeyword_DO() { BGSDefaultObject_dtor(&NoFirstTimeLootKeyword_DO_f); }
}   // namespace f4m_142ba9740

// @f4 0x142ba9740
// `dynamic atexit destructor for 'PerkBulletPenetration''
namespace f4m_142ba9750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkBulletPenetration_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PerkBulletPenetration() { BGSDefaultObject_dtor(&PerkBulletPenetration_f); }
}   // namespace f4m_142ba9750

// @f4 0x142ba9750
// `dynamic atexit destructor for 'PerkImmuneCold''
namespace f4m_142ba9760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkImmuneCold_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PerkImmuneCold() { BGSDefaultObject_dtor(&PerkImmuneCold_f); }
}   // namespace f4m_142ba9760

// @f4 0x142ba9760
// `dynamic atexit destructor for 'PerkImmuneFire''
namespace f4m_142ba9770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkImmuneFire_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PerkImmuneFire() { BGSDefaultObject_dtor(&PerkImmuneFire_f); }
}   // namespace f4m_142ba9770

// @f4 0x142ba9770
// `dynamic atexit destructor for 'PerkImmunePoison''
namespace f4m_142ba9780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkImmunePoison_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PerkImmunePoison() { BGSDefaultObject_dtor(&PerkImmunePoison_f); }
}   // namespace f4m_142ba9780

// @f4 0x142ba9780
// `dynamic atexit destructor for 'PerkImmuneRadiation''
namespace f4m_142ba9790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkImmuneRadiation_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PerkImmuneRadiation() { BGSDefaultObject_dtor(&PerkImmuneRadiation_f); }
}   // namespace f4m_142ba9790

// @f4 0x142ba9790
// `dynamic atexit destructor for 'PipboyClean''
namespace f4m_142ba97a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyClean_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PipboyClean() { BGSDefaultObject_dtor(&PipboyClean_f); }
}   // namespace f4m_142ba97a0

// @f4 0x142ba97a0
// `dynamic atexit destructor for 'PipboyDusty''
namespace f4m_142ba97b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDusty_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PipboyDusty() { BGSDefaultObject_dtor(&PipboyDusty_f); }
}   // namespace f4m_142ba97b0

// @f4 0x142ba97b0
// `anonymous namespace'::`dynamic atexit destructor for 'Pipfall_HolotapeGame_DO''
namespace f4m_142ba97c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459de368;
void BGSDefaultObject_dtor(void *object);

void destroy_Pipfall_HolotapeGame_DO() { BGSDefaultObject_dtor(&DAT_1459de368); }
}   // namespace f4m_142ba97c0

// @f4 0x142ba97c0
// `dynamic atexit destructor for 'PlayAnimOnActivateKeyword''
namespace f4m_142ba97d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayAnimOnActivateKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayAnimOnActivateKeyword() { BGSDefaultObject_dtor(&PlayAnimOnActivateKeyword_f); }
}   // namespace f4m_142ba97d0

// @f4 0x142ba97d0
// `dynamic atexit destructor for 'PlayerCannotEquipKeyword''
namespace f4m_142ba97e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCannotEquipKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerCannotEquipKeyword() { BGSDefaultObject_dtor(&PlayerCannotEquipKeyword_f); }
}   // namespace f4m_142ba97e0

// @f4 0x142ba97e0
// `dynamic atexit destructor for 'RadAwayObject''
namespace f4m_142ba97f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadAwayObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RadAwayObject() { BGSDefaultObject_dtor(&RadAwayObject_f); }
}   // namespace f4m_142ba97f0

// @f4 0x142ba97f0
// `dynamic atexit destructor for 'RadXObject''
namespace f4m_142ba9800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadXObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RadXObject() { BGSDefaultObject_dtor(&RadXObject_f); }
}   // namespace f4m_142ba9800

// @f4 0x142ba9800
// `anonymous namespace'::`dynamic atexit destructor for 'RedMenace_HolotapeGame_DO''
namespace f4m_142ba9810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459de3a0;
void BGSDefaultObject_dtor(void *object);

void destroy_RedMenace_HolotapeGame_DO() { BGSDefaultObject_dtor(&DAT_1459de3a0); }
}   // namespace f4m_142ba9810

// @f4 0x142ba9810
// `dynamic atexit destructor for 'RepairKitObject''
namespace f4m_142ba9820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RepairKitObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RepairKitObject() { BGSDefaultObject_dtor(&RepairKitObject_f); }
}   // namespace f4m_142ba9820

// @f4 0x142ba9820
// `dynamic atexit destructor for 'RobotModMenuBaseBot''
namespace f4m_142ba9830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotModMenuBaseBot_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotModMenuBaseBot() { BGSDefaultObject_dtor(&RobotModMenuBaseBot_f); }
}   // namespace f4m_142ba9830

// @f4 0x142ba9830
// `dynamic atexit destructor for 'RobotWorkBench_Codsworth''
namespace f4m_142ba9840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_Codsworth_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_Codsworth() { BGSDefaultObject_dtor(&RobotWorkBench_Codsworth_f); }
}   // namespace f4m_142ba9840

// @f4 0x142ba9840
// `dynamic atexit destructor for 'RobotWorkBench_CodsworthOriginalModList''
namespace f4m_142ba9850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_CodsworthOriginalModList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_CodsworthOriginalModList() { BGSDefaultObject_dtor(&RobotWorkBench_CodsworthOriginalModList_f); }
}   // namespace f4m_142ba9850

// @f4 0x142ba9850
// `dynamic atexit destructor for 'RobotWorkBench_CodsworthReplacementModList''
namespace f4m_142ba9860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_CodsworthReplacementModList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_CodsworthReplacementModList() { BGSDefaultObject_dtor(&RobotWorkBench_CodsworthReplacementModList_f); }
}   // namespace f4m_142ba9860

// @f4 0x142ba9860
// `dynamic atexit destructor for 'RobotWorkBench_Curie''
namespace f4m_142ba9870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_Curie_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_Curie() { BGSDefaultObject_dtor(&RobotWorkBench_Curie_f); }
}   // namespace f4m_142ba9870

// @f4 0x142ba9870
// `dynamic atexit destructor for 'RobotWorkBench_CurieOriginalModList''
namespace f4m_142ba9880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_CurieOriginalModList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_CurieOriginalModList() { BGSDefaultObject_dtor(&RobotWorkBench_CurieOriginalModList_f); }
}   // namespace f4m_142ba9880

// @f4 0x142ba9880
// `dynamic atexit destructor for 'RobotWorkBench_CurieReplacementModList''
namespace f4m_142ba9890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_CurieReplacementModList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_CurieReplacementModList() { BGSDefaultObject_dtor(&RobotWorkBench_CurieReplacementModList_f); }
}   // namespace f4m_142ba9890

// @f4 0x142ba9890
// `dynamic atexit destructor for 'RobotWorkBench_DefaultBotRecipe''
namespace f4m_142ba98a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_DefaultBotRecipe_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_DefaultBotRecipe() { BGSDefaultObject_dtor(&RobotWorkBench_DefaultBotRecipe_f); }
}   // namespace f4m_142ba98a0

// @f4 0x142ba98a0
// `dynamic atexit destructor for 'RobotWorkBench_EquipWeapFirstKeywordList''
namespace f4m_142ba98b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_EquipWeapFirstKeywordList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_EquipWeapFirstKeywordList() { BGSDefaultObject_dtor(&RobotWorkBench_EquipWeapFirstKeywordList_f); }
}   // namespace f4m_142ba98b0

// @f4 0x142ba98b0
// `dynamic atexit destructor for 'RobotWorkBench_LegsKeyword''
namespace f4m_142ba98c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_LegsKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_LegsKeyword() { BGSDefaultObject_dtor(&RobotWorkBench_LegsKeyword_f); }
}   // namespace f4m_142ba98c0

// @f4 0x142ba98c0
// `dynamic atexit destructor for 'RobotWorkBench_ModExclusionList''
namespace f4m_142ba98d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModExclusionList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_ModExclusionList() { BGSDefaultObject_dtor(&RobotWorkBench_ModExclusionList_f); }
}   // namespace f4m_142ba98d0

// @f4 0x142ba98d0
// `dynamic atexit destructor for 'RobotWorkBench_ModExclusionRemovalList''
namespace f4m_142ba98e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModExclusionRemovalList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_ModExclusionRemovalList() { BGSDefaultObject_dtor(&RobotWorkBench_ModExclusionRemovalList_f); }
}   // namespace f4m_142ba98e0

// @f4 0x142ba98e0
// `dynamic atexit destructor for 'RobotWorkBench_ModIndexAssignmentList''
namespace f4m_142ba98f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModIndexAssignmentList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_ModIndexAssignmentList() { BGSDefaultObject_dtor(&RobotWorkBench_ModIndexAssignmentList_f); }
}   // namespace f4m_142ba98f0

// @f4 0x142ba98f0
// `dynamic atexit destructor for 'RobotWorkBench_ModIndexPrefixLists''
namespace f4m_142ba9900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModIndexPrefixLists_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_ModIndexPrefixLists() { BGSDefaultObject_dtor(&RobotWorkBench_ModIndexPrefixLists_f); }
}   // namespace f4m_142ba9900

// @f4 0x142ba9900
// `dynamic atexit destructor for 'RobotWorkBench_ModIndexPrefix_ModSlotOnly''
namespace f4m_142ba9910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModIndexPrefix_ModSlotOnly_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_ModIndexPrefix_ModSlotOnly() { BGSDefaultObject_dtor(&RobotWorkBench_ModIndexPrefix_ModSlotOnly_f); }
}   // namespace f4m_142ba9910

// @f4 0x142ba9910
// `dynamic atexit destructor for 'RobotWorkBench_ModRaceChangeList''
namespace f4m_142ba9920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModRaceChangeList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_ModRaceChangeList_2() { BGSDefaultObject_dtor(&RobotWorkBench_ModRaceChangeList_f); }
}   // namespace f4m_142ba9920

// @f4 0x142ba9920
// `dynamic atexit destructor for 'RobotWorkBench_RaceChangeList''
namespace f4m_142ba9930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_RaceChangeList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_RaceChangeList() { BGSDefaultObject_dtor(&RobotWorkBench_RaceChangeList_f); }
}   // namespace f4m_142ba9930

// @f4 0x142ba9930
// `dynamic atexit destructor for 'RobotWorkBench_SlotSubLists''
namespace f4m_142ba9940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_SlotSubLists_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_SlotSubLists() { BGSDefaultObject_dtor(&RobotWorkBench_SlotSubLists_f); }
}   // namespace f4m_142ba9940

// @f4 0x142ba9940
// `dynamic atexit destructor for 'RobotWorkBench_TopSlotList''
namespace f4m_142ba9950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_TopSlotList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_TopSlotList() { BGSDefaultObject_dtor(&RobotWorkBench_TopSlotList_f); }
}   // namespace f4m_142ba9950

// @f4 0x142ba9950
// `dynamic atexit destructor for 'RobotWorkBench_TorsoKeyword''
namespace f4m_142ba9960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_TorsoKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RobotWorkBench_TorsoKeyword() { BGSDefaultObject_dtor(&RobotWorkBench_TorsoKeyword_f); }
}   // namespace f4m_142ba9960

// @f4 0x142ba9960
// `dynamic atexit destructor for 'ShowWornItemsKeyword_DO''
namespace f4m_142ba9970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ShowWornItemsKeyword_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ShowWornItemsKeyword_DO() { BGSDefaultObject_dtor(&ShowWornItemsKeyword_DO_f); }
}   // namespace f4m_142ba9970

// @f4 0x142ba9970
// `dynamic atexit destructor for 'StealthBoyObject''
namespace f4m_142ba9980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StealthBoyObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_StealthBoyObject() { BGSDefaultObject_dtor(&StealthBoyObject_f); }
}   // namespace f4m_142ba9980

// @f4 0x142ba9980
// `dynamic atexit destructor for 'StimpakObject''
namespace f4m_142ba9990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StimpakObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_StimpakObject() { BGSDefaultObject_dtor(&StimpakObject_f); }
}   // namespace f4m_142ba9990

// @f4 0x142ba9990
// `dynamic atexit destructor for 'SuperStimpakObject''
namespace f4m_142ba99a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SuperStimpakObject_f;
void BGSDefaultObject_dtor(void *object);

void destroy_SuperStimpakObject() { BGSDefaultObject_dtor(&SuperStimpakObject_f); }
}   // namespace f4m_142ba99a0

// @f4 0x142ba99a0
// `dynamic atexit destructor for 'UltraLegendaryObject_DO''
namespace f4m_142ba99b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UltraLegendaryObject_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_UltraLegendaryObject_DO() { BGSDefaultObject_dtor(&UltraLegendaryObject_DO_f); }
}   // namespace f4m_142ba99b0

// @f4 0x142ba99b0
// `dynamic atexit destructor for 'UnarmedPlayerWeapon_DO''
namespace f4m_142ba99c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UnarmedPlayerWeapon_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_UnarmedPlayerWeapon_DO() { BGSDefaultObject_dtor(&UnarmedPlayerWeapon_DO_f); }
}   // namespace f4m_142ba99c0

// @f4 0x142ba99c0
// `dynamic atexit destructor for 'UnscrappableObject_DO''
namespace f4m_142ba99d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UnscrappableObject_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_UnscrappableObject_DO() { BGSDefaultObject_dtor(&UnscrappableObject_DO_f); }
}   // namespace f4m_142ba99d0

// @f4 0x142ba99d0
// `dynamic atexit destructor for 'VATSApplyCriticalImageSpaceModifier''
namespace f4m_142ba99e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSApplyCriticalImageSpaceModifier_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSApplyCriticalImageSpaceModifier() { BGSDefaultObject_dtor(&VATSApplyCriticalImageSpaceModifier_f); }
}   // namespace f4m_142ba99e0

// @f4 0x142ba99e0
// `dynamic atexit destructor for 'VATSCriticalButtonImageSpaceModifier''
namespace f4m_142ba99f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSCriticalButtonImageSpaceModifier_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSCriticalButtonImageSpaceModifier() { BGSDefaultObject_dtor(&VATSCriticalButtonImageSpaceModifier_f); }
}   // namespace f4m_142ba99f0

// @f4 0x142ba99f0
// `dynamic atexit destructor for 'VATSGlassOccludeMaterial''
namespace f4m_142ba9a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSGlassOccludeMaterial_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSGlassOccludeMaterial() { BGSDefaultObject_dtor(&VATSGlassOccludeMaterial_f); }
}   // namespace f4m_142ba9a00

// @f4 0x142ba9a00
// `dynamic atexit destructor for 'VATSLongBurstKeyword''
namespace f4m_142ba9a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSLongBurstKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSLongBurstKeyword() { BGSDefaultObject_dtor(&VATSLongBurstKeyword_f); }
}   // namespace f4m_142ba9a10

// @f4 0x142ba9a10
// `dynamic atexit destructor for 'VATSMenuImageSpaceModifier''
namespace f4m_142ba9a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMenuImageSpaceModifier_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSMenuImageSpaceModifier() { BGSDefaultObject_dtor(&VATSMenuImageSpaceModifier_f); }
}   // namespace f4m_142ba9a20

// @f4 0x142ba9a20
// `dynamic atexit destructor for 'VATSMysteriousStranger''
namespace f4m_142ba9a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMysteriousStranger_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSMysteriousStranger() { BGSDefaultObject_dtor(&VATSMysteriousStranger_f); }
}   // namespace f4m_142ba9a30

// @f4 0x142ba9a30
// `dynamic atexit destructor for 'VATSMysteriousStrangerPerk''
namespace f4m_142ba9a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMysteriousStrangerPerk_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSMysteriousStrangerPerk() { BGSDefaultObject_dtor(&VATSMysteriousStrangerPerk_f); }
}   // namespace f4m_142ba9a40

// @f4 0x142ba9a40
// `dynamic atexit destructor for 'VATSMysteriousStrangerSoundCategorySnapshot''
namespace f4m_142ba9a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMysteriousStrangerSoundCategorySnapshot_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSMysteriousStrangerSoundCategorySnapshot_2() { BGSDefaultObject_dtor(&VATSMysteriousStrangerSoundCategorySnapshot_f); }
}   // namespace f4m_142ba9a50

// @f4 0x142ba9a50
// `dynamic atexit destructor for 'VATSRestrictedTarget_DO''
namespace f4m_142ba9a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSRestrictedTarget_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSRestrictedTarget_DO() { BGSDefaultObject_dtor(&VATSRestrictedTarget_DO_f); }
}   // namespace f4m_142ba9a60

// @f4 0x142ba9a60
// `dynamic atexit destructor for 'VATSWeakSpotPerk''
namespace f4m_142ba9a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSWeakSpotPerk_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VATSWeakSpotPerk() { BGSDefaultObject_dtor(&VATSWeakSpotPerk_f); }
}   // namespace f4m_142ba9a70

// @f4 0x142ba9a70
// `dynamic atexit destructor for 'VaultSuit_DO''
namespace f4m_142ba9a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VaultSuit_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VaultSuit_DO() { BGSDefaultObject_dtor(&VaultSuit_DO_f); }
}   // namespace f4m_142ba9a80

// @f4 0x142ba9a80
// `dynamic atexit destructor for 'WorkbenchScrappableKeyword''
namespace f4m_142ba9a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkbenchScrappableKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkbenchScrappableKeyword() { BGSDefaultObject_dtor(&WorkbenchScrappableKeyword_f); }
}   // namespace f4m_142ba9a90

// @f4 0x142ba9a90
// `dynamic atexit destructor for 'WorkshopBonusHappiness_DO''
namespace f4m_142ba9aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopBonusHappiness_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopBonusHappiness_DO() { BGSDefaultObject_dtor(&WorkshopBonusHappiness_DO_f); }
}   // namespace f4m_142ba9aa0

// @f4 0x142ba9aa0
// `dynamic atexit destructor for 'WorkshopHappiness_DO''
namespace f4m_142ba9ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopHappiness_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopHappiness_DO() { BGSDefaultObject_dtor(&WorkshopHappiness_DO_f); }
}   // namespace f4m_142ba9ab0

// @f4 0x142ba9ab0
// `dynamic atexit destructor for 'WorkshopLocRefType_DO''
namespace f4m_142ba9ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopLocRefType_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopLocRefType_DO() { BGSDefaultObject_dtor(&WorkshopLocRefType_DO_f); }
}   // namespace f4m_142ba9ac0

// @f4 0x142ba9ac0
// `dynamic atexit destructor for 'WorkshopPopulationNoBed_DO''
namespace f4m_142ba9ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopPopulationNoBed_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopPopulationNoBed_DO() { BGSDefaultObject_dtor(&WorkshopPopulationNoBed_DO_f); }
}   // namespace f4m_142ba9ad0

// @f4 0x142ba9ad0
// `dynamic atexit destructor for 'WorkshopPopulation_DO''
namespace f4m_142ba9ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopPopulation_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopPopulation_DO() { BGSDefaultObject_dtor(&WorkshopPopulation_DO_f); }
}   // namespace f4m_142ba9ae0

// @f4 0x142ba9ae0
// `dynamic atexit destructor for 'WorkshopRatingHappinessTarget_DO''
namespace f4m_142ba9af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopRatingHappinessTarget_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopRatingHappinessTarget_DO() { BGSDefaultObject_dtor(&WorkshopRatingHappinessTarget_DO_f); }
}   // namespace f4m_142ba9af0

// @f4 0x142ba9af0
// `dynamic atexit destructor for 'WorkshopRatingMissingFood_DO''
namespace f4m_142ba9b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopRatingMissingFood_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopRatingMissingFood_DO() { BGSDefaultObject_dtor(&WorkshopRatingMissingFood_DO_f); }
}   // namespace f4m_142ba9b00

// @f4 0x142ba9b00
// `dynamic atexit destructor for 'WorkshopRatingMissingWater_DO''
namespace f4m_142ba9b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopRatingMissingWater_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_WorkshopRatingMissingWater_DO_2() { BGSDefaultObject_dtor(&WorkshopRatingMissingWater_DO_f); }
}   // namespace f4m_142ba9b10

// @f4 0x142ba9b10
// `anonymous namespace'::`dynamic atexit destructor for 'ZetaInvaders_HolotapeGame_DO''
namespace f4m_142ba9b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459de330;
void BGSDefaultObject_dtor(void *object);

void destroy_ZetaInvaders_HolotapeGame_DO() { BGSDefaultObject_dtor(&DAT_1459de330); }
}   // namespace f4m_142ba9b20

// @f4 0x142ba9b20
// `dynamic atexit destructor for 'bEnableConsoleMenuDuringSurvival''
namespace f4m_142ba9b30 {
// src: PC_PDB_2019 0x142a3ec20: bEnableConsoleMenuDuringSurvival. One definition, two functions: its dynamic initializer 0x142a3ec20 and its atexit
// destructor 0x142ba9b30.
SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival("bEnableConsoleMenuDuringSurvival", false);
}   // namespace f4m_142ba9b30

// @f4 0x142ba9b60
// `dynamic atexit destructor for 'fArbUnits''
namespace f4m_142ba9b70 {
// src: PC_PDB_2019 0x142a3ec80: fArbUnits. One definition, two functions: its dynamic initializer 0x142a3ec80 and its atexit
// destructor 0x142ba9b70.
SettingT<GameSettingCollection> fArbUnits("fArbUnits", 100.0f);
}   // namespace f4m_142ba9b70

// @f4 0x142ba9ba0
// `dynamic atexit destructor for 'fCookingExpBase''
namespace f4m_142ba9bb0 {
// src: PC_PDB_2019 0x142a3ecf0: fCookingExpBase. One definition, two functions: its dynamic initializer 0x142a3ecf0 and its atexit
// destructor 0x142ba9bb0.
SettingT<GameSettingCollection> fCookingExpBase("fCookingExpBase", 0.0f);
}   // namespace f4m_142ba9bb0

// @f4 0x142ba9be0
// `dynamic atexit destructor for 'fCookingExpMax''
namespace f4m_142ba9bf0 {
// src: PC_PDB_2019 0x142a3ed60: fCookingExpMax. One definition, two functions: its dynamic initializer 0x142a3ed60 and its atexit
// destructor 0x142ba9bf0.
SettingT<GameSettingCollection> fCookingExpMax("fCookingExpMax", 200.0f);
}   // namespace f4m_142ba9bf0

// @f4 0x142ba9c20
// `dynamic atexit destructor for 'fCookingExpMult''
namespace f4m_142ba9c30 {
// src: PC_PDB_2019 0x142a3edd0: fCookingExpMult. One definition, two functions: its dynamic initializer 0x142a3edd0 and its atexit
// destructor 0x142ba9c30.
SettingT<GameSettingCollection> fCookingExpMult("fCookingExpMult", 0.5f);
}   // namespace f4m_142ba9c30

// @f4 0x142ba9c60
// `dynamic atexit destructor for 'fCreditsScrollSpeed''
namespace f4m_142ba9c70 {
// src: PC_PDB_2019 0x142a3ee40: fCreditsScrollSpeed. One definition, two functions: its dynamic initializer 0x142a3ee40 and its atexit
// destructor 0x142ba9c70.
SettingT<GameSettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed", 1.0f);
}   // namespace f4m_142ba9c70

// @f4 0x142ba9ca0
// `dynamic atexit destructor for 'fDialogFocalDepthRange''
namespace f4m_142ba9cb0 {
// src: PC_PDB_2019 0x142a3eeb0: fDialogFocalDepthRange. One definition, two functions: its dynamic initializer 0x142a3eeb0 and its atexit
// destructor 0x142ba9cb0.
SettingT<GameSettingCollection> fDialogFocalDepthRange("fDialogFocalDepthRange", 300.0f);
}   // namespace f4m_142ba9cb0

// @f4 0x142ba9ce0
// `dynamic atexit destructor for 'fDialogFocalDepthStrength''
namespace f4m_142ba9cf0 {
// src: PC_PDB_2019 0x142a3ef20: fDialogFocalDepthStrength. One definition, two functions: its dynamic initializer 0x142a3ef20 and its atexit
// destructor 0x142ba9cf0.
SettingT<GameSettingCollection> fDialogFocalDepthStrength("fDialogFocalDepthStrength", 0.65f);
}   // namespace f4m_142ba9cf0

// @f4 0x142ba9d20
// `dynamic atexit destructor for 'fDialogSpeechDelaySeconds''
namespace f4m_142ba9d30 {
// src: PC_PDB_2019 0x142a3ef90: fDialogSpeechDelaySeconds. One definition, two functions: its dynamic initializer 0x142a3ef90 and its atexit
// destructor 0x142ba9d30.
SettingT<GameSettingCollection> fDialogSpeechDelaySeconds("fDialogSpeechDelaySeconds", 2.0f);
}   // namespace f4m_142ba9d30

// @f4 0x142ba9d60
// `dynamic atexit destructor for 'fDialogZoomInSeconds''
namespace f4m_142ba9d70 {
// src: PC_PDB_2019 0x142a3f000: fDialogZoomInSeconds. One definition, two functions: its dynamic initializer 0x142a3f000 and its atexit
// destructor 0x142ba9d70.
SettingT<GameSettingCollection> fDialogZoomInSeconds("fDialogZoomInSeconds", 1.5f);
}   // namespace f4m_142ba9d70

// @f4 0x142ba9da0
// `dynamic atexit destructor for 'fDialogZoomOutSeconds''
namespace f4m_142ba9db0 {
// src: PC_PDB_2019 0x142a3f070: fDialogZoomOutSeconds. One definition, two functions: its dynamic initializer 0x142a3f070 and its atexit
// destructor 0x142ba9db0.
SettingT<GameSettingCollection> fDialogZoomOutSeconds("fDialogZoomOutSeconds", 0.5f);
}   // namespace f4m_142ba9db0

// @f4 0x142ba9de0
// `dynamic atexit destructor for 'fDoorMarkerDisplayHeight''
namespace f4m_142ba9df0 {
// src: PC_PDB_2019 0x142a3f0e0: fDoorMarkerDisplayHeight. One definition, two functions: its dynamic initializer 0x142a3f0e0 and its atexit
// destructor 0x142ba9df0.
SettingT<GameSettingCollection> fDoorMarkerDisplayHeight("fDoorMarkerDisplayHeight:Interface", 64.0f);
}   // namespace f4m_142ba9df0

// @f4 0x142ba9e20
// `dynamic atexit destructor for 'fDoorMarkerHeightDiffLimit''
namespace f4m_142ba9e30 {
// src: PC_PDB_2019 0x142a3f150: fDoorMarkerHeightDiffLimit. One definition, two functions: its dynamic initializer 0x142a3f150 and its atexit
// destructor 0x142ba9e30.
SettingT<GameSettingCollection> fDoorMarkerHeightDiffLimit("fDoorMarkerHeightDiffLimit:Interface", 1024.0f);
}   // namespace f4m_142ba9e30

// @f4 0x142ba9e60
// `dynamic atexit destructor for 'fFloatQuestMarkerFloatHeight''
namespace f4m_142ba9e70 {
// src: PC_PDB_2019 0x142a3f1c0: fFloatQuestMarkerFloatHeight. One definition, two functions: its dynamic initializer 0x142a3f1c0 and its atexit
// destructor 0x142ba9e70.
SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight("fFloatQuestMarkerFloatHeight", 20.0f);
}   // namespace f4m_142ba9e70

// @f4 0x142ba9ea0
// `dynamic atexit destructor for 'fFloatQuestMarkerMaxDistance''
namespace f4m_142ba9eb0 {
// src: PC_PDB_2019 0x142a3f230: fFloatQuestMarkerMaxDistance. One definition, two functions: its dynamic initializer 0x142a3f230 and its atexit
// destructor 0x142ba9eb0.
SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance("fFloatQuestMarkerMaxDistance", 2000.0f);
}   // namespace f4m_142ba9eb0

// @f4 0x142ba9ee0
// `dynamic atexit destructor for 'fFloatQuestMarkerMinDistance''
namespace f4m_142ba9ef0 {
// src: PC_PDB_2019 0x142a3f2a0: fFloatQuestMarkerMinDistance. One definition, two functions: its dynamic initializer 0x142a3f2a0 and its atexit
// destructor 0x142ba9ef0.
SettingT<GameSettingCollection> fFloatQuestMarkerMinDistance("fFloatQuestMarkerMinDistance", 1000.0f);
}   // namespace f4m_142ba9ef0

// @f4 0x142ba9f20
// `dynamic atexit destructor for 'fHUDCompassLocationMaxDist''
namespace f4m_142ba9f30 {
// src: PC_PDB_2019 0x142a3f310: fHUDCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a3f310 and its atexit
// destructor 0x142ba9f30.
SettingT<GameSettingCollection> fHUDCompassLocationMaxDist("fHUDCompassLocationMaxDist", 8000.0f);
}   // namespace f4m_142ba9f30

// @f4 0x142ba9f60
// `dynamic atexit destructor for 'fLoadingWheelScale''
namespace f4m_142ba9f70 {
// src: PC_PDB_2019 0x142a3f380: fLoadingWheelScale. One definition, two functions: its dynamic initializer 0x142a3f380 and its atexit
// destructor 0x142ba9f70.
SettingT<GameSettingCollection> fLoadingWheelScale("fLoadingWheelScale", 2.0f);
}   // namespace f4m_142ba9f70

// @f4 0x142ba9fa0
// `dynamic atexit destructor for 'fMapMarkerMaxPercentSize''
namespace f4m_142ba9fb0 {
// src: PC_PDB_2019 0x142a3f3f0: fMapMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3f3f0 and its atexit
// destructor 0x142ba9fb0.
SettingT<GameSettingCollection> fMapMarkerMaxPercentSize("fMapMarkerMaxPercentSize", 130.0f);
}   // namespace f4m_142ba9fb0

// @f4 0x142ba9fe0
// `dynamic atexit destructor for 'fMapMarkerMinFadeAlpha''
namespace f4m_142ba9ff0 {
// src: PC_PDB_2019 0x142a3f460: fMapMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3f460 and its atexit
// destructor 0x142ba9ff0.
SettingT<GameSettingCollection> fMapMarkerMinFadeAlpha("fMapMarkerMinFadeAlpha", 40.0f);
}   // namespace f4m_142ba9ff0

// @f4 0x142baa020
// `dynamic atexit destructor for 'fMapMarkerMinPercentSize''
namespace f4m_142baa030 {
// src: PC_PDB_2019 0x142a3f4d0: fMapMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3f4d0 and its atexit
// destructor 0x142baa030.
SettingT<GameSettingCollection> fMapMarkerMinPercentSize("fMapMarkerMinPercentSize", 90.0f);
}   // namespace f4m_142baa030

// @f4 0x142baa060
// `dynamic atexit destructor for 'fMaxSellMult''
namespace f4m_142baa070 {
// src: PC_PDB_2019 0x142a3f540: fMaxSellMult. One definition, two functions: its dynamic initializer 0x142a3f540 and its atexit
// destructor 0x142baa070.
SettingT<GameSettingCollection> fMaxSellMult("fMaxSellMult", 1.0f);
}   // namespace f4m_142baa070

// @f4 0x142baa0a0
// `dynamic atexit destructor for 'fMinBuyMult''
namespace f4m_142baa0b0 {
// src: PC_PDB_2019 0x142a3f5b0: fMinBuyMult. One definition, two functions: its dynamic initializer 0x142a3f5b0 and its atexit
// destructor 0x142baa0b0.
SettingT<GameSettingCollection> fMinBuyMult("fMinBuyMult", 1.0f);
}   // namespace f4m_142baa0b0

// @f4 0x142baa0e0
// `dynamic atexit destructor for 'fPerceptionCompassBase''
namespace f4m_142baa0f0 {
// src: PC_PDB_2019 0x142a3f620: fPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a3f620 and its atexit
// destructor 0x142baa0f0.
SettingT<GameSettingCollection> fPerceptionCompassBase("fPerceptionCompassBase", 768.0f);
}   // namespace f4m_142baa0f0

// @f4 0x142baa120
// `dynamic atexit destructor for 'fPerceptionCompassMult''
namespace f4m_142baa130 {
// src: PC_PDB_2019 0x142a3f690: fPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a3f690 and its atexit
// destructor 0x142baa130.
SettingT<GameSettingCollection> fPerceptionCompassMult("fPerceptionCompassMult", 128.0f);
}   // namespace f4m_142baa130

// @f4 0x142baa160
// `dynamic atexit destructor for 'fPipboyRotationInputScalar''
namespace f4m_142baa170 {
// src: PC_PDB_2019 0x142a3f700: fPipboyRotationInputScalar. One definition, two functions: its dynamic initializer 0x142a3f700 and its atexit
// destructor 0x142baa170.
SettingT<GameSettingCollection> fPipboyRotationInputScalar("fPipboyRoationInputScalar", 2.5f);
}   // namespace f4m_142baa170

// @f4 0x142baa1a0
// `dynamic atexit destructor for 'fPotentialVassalDistance''
namespace f4m_142baa1b0 {
// src: PC_PDB_2019 0x142a3f770: fPotentialVassalDistance. One definition, two functions: its dynamic initializer 0x142a3f770 and its atexit
// destructor 0x142baa1b0.
SettingT<GameSettingCollection> fPotentialVassalDistance("fPotentialVassalDistance", 50000.0f);
}   // namespace f4m_142baa1b0

// @f4 0x142baa1e0
// `dynamic atexit destructor for 'fQuestCinematicCharacterFadeIn''
namespace f4m_142baa1f0 {
// src: PC_PDB_2019 0x142a3f7e0: fQuestCinematicCharacterFadeIn. One definition, two functions: its dynamic initializer 0x142a3f7e0 and its atexit
// destructor 0x142baa1f0.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeIn("fQuestCinematicCharacterFadeIn", 2.0f);
}   // namespace f4m_142baa1f0

// @f4 0x142baa220
// `dynamic atexit destructor for 'fQuestCinematicCharacterFadeInDelay''
namespace f4m_142baa230 {
// src: PC_PDB_2019 0x142a3f850: fQuestCinematicCharacterFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3f850 and its atexit
// destructor 0x142baa230.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeInDelay("fQuestCinematicCharacterFadeInDelay", 0.1f);
}   // namespace f4m_142baa230

// @f4 0x142baa260
// `dynamic atexit destructor for 'fQuestCinematicCharacterFadeOut''
namespace f4m_142baa270 {
// src: PC_PDB_2019 0x142a3f8c0: fQuestCinematicCharacterFadeOut. One definition, two functions: its dynamic initializer 0x142a3f8c0 and its atexit
// destructor 0x142baa270.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeOut("fQuestCinematicCharacterFadeOut", 2.0f);
}   // namespace f4m_142baa270

// @f4 0x142baa2a0
// `dynamic atexit destructor for 'fQuestCinematicCharacterRemain''
namespace f4m_142baa2b0 {
// src: PC_PDB_2019 0x142a3f930: fQuestCinematicCharacterRemain. One definition, two functions: its dynamic initializer 0x142a3f930 and its atexit
// destructor 0x142baa2b0.
SettingT<GameSettingCollection> fQuestCinematicCharacterRemain("fQuestCinematicCharacterRemain", 4.0f);
}   // namespace f4m_142baa2b0

// @f4 0x142baa2e0
// `dynamic atexit destructor for 'fQuestCinematicObjectiveFadeIn''
namespace f4m_142baa2f0 {
// src: PC_PDB_2019 0x142a3f9a0: fQuestCinematicObjectiveFadeIn. One definition, two functions: its dynamic initializer 0x142a3f9a0 and its atexit
// destructor 0x142baa2f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeIn("fQuestCinematicObjectiveFadeIn", 0.5f);
}   // namespace f4m_142baa2f0

// @f4 0x142baa320
// `dynamic atexit destructor for 'fQuestCinematicObjectiveFadeInDelay''
namespace f4m_142baa330 {
// src: PC_PDB_2019 0x142a3fa10: fQuestCinematicObjectiveFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3fa10 and its atexit
// destructor 0x142baa330.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeInDelay("fQuestCinematicObjectiveFadeInDelay", 1.0f);
}   // namespace f4m_142baa330

// @f4 0x142baa360
// `dynamic atexit destructor for 'fQuestCinematicObjectiveFadeOut''
namespace f4m_142baa370 {
// src: PC_PDB_2019 0x142a3fa80: fQuestCinematicObjectiveFadeOut. One definition, two functions: its dynamic initializer 0x142a3fa80 and its atexit
// destructor 0x142baa370.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeOut("fQuestCinematicObjectiveFadeOut", 0.5f);
}   // namespace f4m_142baa370

// @f4 0x142baa3a0
// `dynamic atexit destructor for 'fQuestCinematicObjectivePauseTime''
namespace f4m_142baa3b0 {
// src: PC_PDB_2019 0x142a3faf0: fQuestCinematicObjectivePauseTime. One definition, two functions: its dynamic initializer 0x142a3faf0 and its atexit
// destructor 0x142baa3b0.
SettingT<GameSettingCollection> fQuestCinematicObjectivePauseTime("fQuestCinematicObjectivePauseTime", 3.0f);
}   // namespace f4m_142baa3b0

// @f4 0x142baa3e0
// `dynamic atexit destructor for 'fQuestCinematicObjectiveScrollTime''
namespace f4m_142baa3f0 {
// src: PC_PDB_2019 0x142a3fb60: fQuestCinematicObjectiveScrollTime. One definition, two functions: its dynamic initializer 0x142a3fb60 and its atexit
// destructor 0x142baa3f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveScrollTime("fQuestCinematicObjectiveScrollTime", 0.5f);
}   // namespace f4m_142baa3f0

// @f4 0x142baa420
// `dynamic atexit destructor for 'fQuestMarkerFullSizeDistance''
namespace f4m_142baa430 {
// src: PC_PDB_2019 0x142a3fbd0: fQuestMarkerFullSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fbd0 and its atexit
// destructor 0x142baa430.
SettingT<GameSettingCollection> fQuestMarkerFullSizeDistance("fQuestMarkerFullSizeDistance", 100.0f);
}   // namespace f4m_142baa430

// @f4 0x142baa460
// `dynamic atexit destructor for 'fQuestMarkerMaxPercentSize''
namespace f4m_142baa470 {
// src: PC_PDB_2019 0x142a3fc40: fQuestMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3fc40 and its atexit
// destructor 0x142baa470.
SettingT<GameSettingCollection> fQuestMarkerMaxPercentSize("fMapQuestMarkerMaxPercentSize", 100.0f);
}   // namespace f4m_142baa470

// @f4 0x142baa4a0
// `dynamic atexit destructor for 'fQuestMarkerMinFadeAlpha''
namespace f4m_142baa4b0 {
// src: PC_PDB_2019 0x142a3fcb0: fQuestMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3fcb0 and its atexit
// destructor 0x142baa4b0.
SettingT<GameSettingCollection> fQuestMarkerMinFadeAlpha("fQuestMarkerMinFadeAlpha", 90.0f);
}   // namespace f4m_142baa4b0

// @f4 0x142baa4e0
// `dynamic atexit destructor for 'fQuestMarkerMinPercentSize''
namespace f4m_142baa4f0 {
// src: PC_PDB_2019 0x142a3fd20: fQuestMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3fd20 and its atexit
// destructor 0x142baa4f0.
SettingT<GameSettingCollection> fQuestMarkerMinPercentSize("fQuestMarkerMinPercentSize", 67.0f);
}   // namespace f4m_142baa4f0

// @f4 0x142baa520
// `dynamic atexit destructor for 'fQuestMarkerMinSizeDistance''
namespace f4m_142baa530 {
// src: PC_PDB_2019 0x142a3fd90: fQuestMarkerMinSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fd90 and its atexit
// destructor 0x142baa530.
SettingT<GameSettingCollection> fQuestMarkerMinSizeDistance("fQuestMarkerMinSizeDistance", 150.0f);
}   // namespace f4m_142baa530

// @f4 0x142baa560
// `dynamic atexit destructor for 'fQuestMarkerZDiffThreshold''
namespace f4m_142baa570 {
// src: PC_PDB_2019 0x142a3fe00: fQuestMarkerZDiffThreshold. One definition, two functions: its dynamic initializer 0x142a3fe00 and its atexit
// destructor 0x142baa570.
SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold("fQuestMarkerZDiffThreshold:Interface", 250.0f);
}   // namespace f4m_142baa570

// @f4 0x142baa5a0
// `dynamic atexit destructor for 'fRobotExpBase''
namespace f4m_142baa5b0 {
// src: PC_PDB_2019 0x142a3fe70: fRobotExpBase. One definition, two functions: its dynamic initializer 0x142a3fe70 and its atexit
// destructor 0x142baa5b0.
SettingT<GameSettingCollection> fRobotExpBase("fRobotExpBase", 0.0f);
}   // namespace f4m_142baa5b0

// @f4 0x142baa5e0
// `dynamic atexit destructor for 'fRobotExpMax''
namespace f4m_142baa5f0 {
// src: PC_PDB_2019 0x142a3fee0: fRobotExpMax. One definition, two functions: its dynamic initializer 0x142a3fee0 and its atexit
// destructor 0x142baa5f0.
SettingT<GameSettingCollection> fRobotExpMax("fRobotExpMax", 200.0f);
}   // namespace f4m_142baa5f0

// @f4 0x142baa620
// `dynamic atexit destructor for 'fRobotExpMult''
namespace f4m_142baa630 {
// src: PC_PDB_2019 0x142a3ff50: fRobotExpMult. One definition, two functions: its dynamic initializer 0x142a3ff50 and its atexit
// destructor 0x142baa630.
SettingT<GameSettingCollection> fRobotExpMult("fRobotExpMult", 0.5f);
}   // namespace f4m_142baa630

// @f4 0x142baa660
// `dynamic atexit destructor for 'fScopeEnteringFadeInSec''
namespace f4m_142baa670 {
// src: PC_PDB_2019 0x142a3ffc0: fScopeEnteringFadeInSec. One definition, two functions: its dynamic initializer 0x142a3ffc0 and its atexit
// destructor 0x142baa670.
SettingT<GameSettingCollection> fScopeEnteringFadeInSec("fScopeEnteringFadeInSec", 0.25f);
}   // namespace f4m_142baa670

// @f4 0x142baa6a0
// `dynamic atexit destructor for 'fScopeEnteringFadeOutSec''
namespace f4m_142baa6b0 {
// src: PC_PDB_2019 0x142a40030: fScopeEnteringFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40030 and its atexit
// destructor 0x142baa6b0.
SettingT<GameSettingCollection> fScopeEnteringFadeOutSec("fScopeEnteringFadeOutSec", 0.75f);
}   // namespace f4m_142baa6b0

// @f4 0x142baa6e0
// `dynamic atexit destructor for 'fScopeExitingFadeInSec''
namespace f4m_142baa6f0 {
// src: PC_PDB_2019 0x142a400a0: fScopeExitingFadeInSec. One definition, two functions: its dynamic initializer 0x142a400a0 and its atexit
// destructor 0x142baa6f0.
SettingT<GameSettingCollection> fScopeExitingFadeInSec("fScopeExitingFadeInSec", 0.25f);
}   // namespace f4m_142baa6f0

// @f4 0x142baa720
// `dynamic atexit destructor for 'fScopeExitingFadeOutSec''
namespace f4m_142baa730 {
// src: PC_PDB_2019 0x142a40110: fScopeExitingFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40110 and its atexit
// destructor 0x142baa730.
SettingT<GameSettingCollection> fScopeExitingFadeOutSec("fScopeExitingFadeOutSec", 0.25f);
}   // namespace f4m_142baa730

// @f4 0x142baa760
// `dynamic atexit destructor for 'fSneakNoticeMin''
namespace f4m_142baa770 {
// src: PC_PDB_2019 0x142a40180: fSneakNoticeMin. One definition, two functions: its dynamic initializer 0x142a40180 and its atexit
// destructor 0x142baa770.
SettingT<GameSettingCollection> fSneakNoticeMin("fSneakNoticeMin", -20.0f);
}   // namespace f4m_142baa770

// @f4 0x142baa7a0
// `dynamic atexit destructor for 'fSubtitleSpeechDelay''
namespace f4m_142baa7b0 {
// src: PC_PDB_2019 0x142a401f0: fSubtitleSpeechDelay. One definition, two functions: its dynamic initializer 0x142a401f0 and its atexit
// destructor 0x142baa7b0.
SettingT<GameSettingCollection> fSubtitleSpeechDelay("fSubtitleSpeechDelay", 1.5f);
}   // namespace f4m_142baa7b0

// @f4 0x142baa7e0
// `dynamic atexit destructor for 'fSurvivalCompassLocationMaxDist''
namespace f4m_142baa7f0 {
// src: PC_PDB_2019 0x142a40260: fSurvivalCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a40260 and its atexit
// destructor 0x142baa7f0.
SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist("fSurvivalCompassLocationMaxDist", 5000.0f);
}   // namespace f4m_142baa7f0

// @f4 0x142baa820
// `dynamic atexit destructor for 'fSurvivalPerceptionCompassBase''
namespace f4m_142baa830 {
// src: PC_PDB_2019 0x142a402d0: fSurvivalPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a402d0 and its atexit
// destructor 0x142baa830.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase("fSurvivalPerceptionCompassBase", 0.0f);
}   // namespace f4m_142baa830

// @f4 0x142baa860
// `dynamic atexit destructor for 'fSurvivalPerceptionCompassMult''
namespace f4m_142baa870 {
// src: PC_PDB_2019 0x142a40340: fSurvivalPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a40340 and its atexit
// destructor 0x142baa870.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult("fSurvivalPerceptionCompassMult", 0.0f);
}   // namespace f4m_142baa870

// @f4 0x142baa8a0
// `dynamic atexit destructor for 'fTerminalHoldButtonClose''
namespace f4m_142baa8b0 {
// src: PC_PDB_2019 0x142a403b0: fTerminalHoldButtonClose. One definition, two functions: its dynamic initializer 0x142a403b0 and its atexit
// destructor 0x142baa8b0.
SettingT<GameSettingCollection> fTerminalHoldButtonClose("fTerminalHoldButtonClose", 0.5f);
}   // namespace f4m_142baa8b0

// @f4 0x142baa8e0
// `dynamic atexit destructor for 'fVATSCamZoomInTime''
namespace f4m_142baa8f0 {
// src: PC_PDB_2019 0x142a40420: fVATSCamZoomInTime. One definition, two functions: its dynamic initializer 0x142a40420 and its atexit
// destructor 0x142baa8f0.
SettingT<GameSettingCollection> fVATSCamZoomInTime("fVATSCamZoomInTime", 0.75f);
}   // namespace f4m_142baa8f0

// @f4 0x142baa920
// `dynamic atexit destructor for 'fVATSCriticalChargeLimit''
namespace f4m_142baa930 {
// src: PC_PDB_2019 0x142a40490: fVATSCriticalChargeLimit. One definition, two functions: its dynamic initializer 0x142a40490 and its atexit
// destructor 0x142baa930.
SettingT<GameSettingCollection> fVATSCriticalChargeLimit("fVATSCriticalChargeLimit", 100.0f);
}   // namespace f4m_142baa930

// @f4 0x142baa960
// `dynamic atexit destructor for 'fVATSLimbSelectCamPanTime''
namespace f4m_142baa970 {
// src: PC_PDB_2019 0x142a40500: fVATSLimbSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a40500 and its atexit
// destructor 0x142baa970.
SettingT<GameSettingCollection> fVATSLimbSelectCamPanTime("fVATSLimbSelectCamPanTime", 0.3f);
}   // namespace f4m_142baa970

// @f4 0x142baa9a0
// `dynamic atexit destructor for 'fVATSMaxEngageDistance''
namespace f4m_142baa9b0 {
// src: PC_PDB_2019 0x142a40570: fVATSMaxEngageDistance. One definition, two functions: its dynamic initializer 0x142a40570 and its atexit
// destructor 0x142baa9b0.
SettingT<GameSettingCollection> fVATSMaxEngageDistance("fVATSMaxEngageDistance", 5000.0f);
}   // namespace f4m_142baa9b0

// @f4 0x142baa9e0
// `dynamic atexit destructor for 'fVATSTargetSelectCamPanTime''
namespace f4m_142baa9f0 {
// src: PC_PDB_2019 0x142a405e0: fVATSTargetSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a405e0 and its atexit
// destructor 0x142baa9f0.
SettingT<GameSettingCollection> fVATSTargetSelectCamPanTime("fVATSTargetSelectCamPanTime", 0.75f);
}   // namespace f4m_142baa9f0

// @f4 0x142baaa20
// `dynamic atexit destructor for 'fVATSTimeMultEnter''
namespace f4m_142baaa30 {
// src: PC_PDB_2019 0x142a40650: fVATSTimeMultEnter. One definition, two functions: its dynamic initializer 0x142a40650 and its atexit
// destructor 0x142baaa30.
SettingT<GameSettingCollection> fVATSTimeMultEnter("fVATSTimeMultEnter", 1.0f);
}   // namespace f4m_142baaa30

// @f4 0x142baaa60
// `dynamic atexit destructor for 'fVATSTimeMultExit''
namespace f4m_142baaa70 {
// src: PC_PDB_2019 0x142a406c0: fVATSTimeMultExit. One definition, two functions: its dynamic initializer 0x142a406c0 and its atexit
// destructor 0x142baaa70.
SettingT<GameSettingCollection> fVATSTimeMultExit("fVATSTimeMultExit", 1.0f);
}   // namespace f4m_142baaa70

// @f4 0x142baaaa0
// `dynamic atexit destructor for 'fVATSTimeMultTargetSelect''
namespace f4m_142baaab0 {
// src: PC_PDB_2019 0x142a40730: fVATSTimeMultTargetSelect. One definition, two functions: its dynamic initializer 0x142a40730 and its atexit
// destructor 0x142baaab0.
SettingT<GameSettingCollection> fVATSTimeMultTargetSelect("fVATSTimeMultTargetSelect", 0.08f);
}   // namespace f4m_142baaab0

// @f4 0x142baaae0
// `dynamic atexit destructor for 'fWorkbenchExperienceBase''
namespace f4m_142baaaf0 {
// src: PC_PDB_2019 0x142a407a0: fWorkbenchExperienceBase. One definition, two functions: its dynamic initializer 0x142a407a0 and its atexit
// destructor 0x142baaaf0.
SettingT<GameSettingCollection> fWorkbenchExperienceBase("fWorkbenchExperienceBase", 0.0f);
}   // namespace f4m_142baaaf0

// @f4 0x142baab20
// `dynamic atexit destructor for 'fWorkbenchExperienceMax''
namespace f4m_142baab30 {
// src: PC_PDB_2019 0x142a40810: fWorkbenchExperienceMax. One definition, two functions: its dynamic initializer 0x142a40810 and its atexit
// destructor 0x142baab30.
SettingT<GameSettingCollection> fWorkbenchExperienceMax("fWorkbenchExperienceMax", 200.0f);
}   // namespace f4m_142baab30

// @f4 0x142baab60
// `dynamic atexit destructor for 'fWorkbenchExperienceMult''
namespace f4m_142baab70 {
// src: PC_PDB_2019 0x142a40880: fWorkbenchExperienceMult. One definition, two functions: its dynamic initializer 0x142a40880 and its atexit
// destructor 0x142baab70.
SettingT<GameSettingCollection> fWorkbenchExperienceMult("fWorkbenchExperienceMult", 0.5f);
}   // namespace f4m_142baab70

// @f4 0x142baaba0
// `dynamic atexit destructor for 'iAllowAlchemyDuringCombat''
namespace f4m_142baabb0 {
// src: PC_PDB_2019 0x142a408f0: iAllowAlchemyDuringCombat. One definition, two functions: its dynamic initializer 0x142a408f0 and its atexit
// destructor 0x142baabb0.
SettingT<GameSettingCollection> iAllowAlchemyDuringCombat("iAllowAlchemyDuringCombat", 0);
}   // namespace f4m_142baabb0

// @f4 0x142baabe0
// `dynamic atexit destructor for 'iAllowRechargeDuringCombat''
namespace f4m_142baabf0 {
// src: PC_PDB_2019 0x142a40950: iAllowRechargeDuringCombat. One definition, two functions: its dynamic initializer 0x142a40950 and its atexit
// destructor 0x142baabf0.
SettingT<GameSettingCollection> iAllowRechargeDuringCombat("iAllowRechargeDuringCombat", 1);
}   // namespace f4m_142baabf0

// @f4 0x142baac20
// `dynamic atexit destructor for 'iAllowRepairDuringCombat''
namespace f4m_142baac30 {
// src: PC_PDB_2019 0x142a409b0: iAllowRepairDuringCombat. One definition, two functions: its dynamic initializer 0x142a409b0 and its atexit
// destructor 0x142baac30.
SettingT<GameSettingCollection> iAllowRepairDuringCombat("iAllowRepairDuringCombat", 0);
}   // namespace f4m_142baac30

// @f4 0x142baac60
// `dynamic atexit destructor for 'iFeaturedItemMessageWaitTime''
namespace f4m_142baac70 {
// src: PC_PDB_2019 0x142a40a10: iFeaturedItemMessageWaitTime. One definition, two functions: its dynamic initializer 0x142a40a10 and its atexit
// destructor 0x142baac70.
SettingT<GameSettingCollection> iFeaturedItemMessageWaitTime("iFeaturedItemMessageWaitTime", 1500);
}   // namespace f4m_142baac70

// @f4 0x142baaca0
// `dynamic atexit destructor for 'iFeaturedItemVaultboyDisplayTime''
namespace f4m_142baacb0 {
// src: PC_PDB_2019 0x142a40a70: iFeaturedItemVaultboyDisplayTime. One definition, two functions: its dynamic initializer 0x142a40a70 and its atexit
// destructor 0x142baacb0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyDisplayTime("iFeaturedItemVaultboyDisplayTime", 4000);
}   // namespace f4m_142baacb0

// @f4 0x142baace0
// `dynamic atexit destructor for 'iFeaturedItemVaultboyWaitTime''
namespace f4m_142baacf0 {
// src: PC_PDB_2019 0x142a40ad0: iFeaturedItemVaultboyWaitTime. One definition, two functions: its dynamic initializer 0x142a40ad0 and its atexit
// destructor 0x142baacf0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime("iFeaturedItemVaultboyWaitTime", 500);
}   // namespace f4m_142baacf0

// @f4 0x142baad20
// `dynamic atexit destructor for 'iHUDEnemyHealthSkullIconLevelDifference''
namespace f4m_142baad30 {
// src: PC_PDB_2019 0x142a40b30: iHUDEnemyHealthSkullIconLevelDifference. One definition, two functions: its dynamic initializer 0x142a40b30 and its atexit
// destructor 0x142baad30.
SettingT<GameSettingCollection> iHUDEnemyHealthSkullIconLevelDifference("iHUDEnemyHealthSkullIconLevelDifference", 10);
}   // namespace f4m_142baad30

// @f4 0x142baad60
// `dynamic atexit destructor for 'iHairColor00''
namespace f4m_142baad70 {
// src: PC_PDB_2019 0x142a40b90: iHairColor00. One definition, two functions: its dynamic initializer 0x142a40b90 and its atexit
// destructor 0x142baad70.
SettingT<GameSettingCollection> iHairColor00("iHairColor00", 8289918);
}   // namespace f4m_142baad70

// @f4 0x142baada0
// `dynamic atexit destructor for 'iHairColor01''
namespace f4m_142baadb0 {
// src: PC_PDB_2019 0x142a40bf0: iHairColor01. One definition, two functions: its dynamic initializer 0x142a40bf0 and its atexit
// destructor 0x142baadb0.
SettingT<GameSettingCollection> iHairColor01("iHairColor01", 3618617);
}   // namespace f4m_142baadb0

// @f4 0x142baade0
// `dynamic atexit destructor for 'iHairColor02''
namespace f4m_142baadf0 {
// src: PC_PDB_2019 0x142a40c50: iHairColor02. One definition, two functions: its dynamic initializer 0x142a40c50 and its atexit
// destructor 0x142baadf0.
SettingT<GameSettingCollection> iHairColor02("iHairColor02", 2039585);
}   // namespace f4m_142baadf0

// @f4 0x142baae20
// `dynamic atexit destructor for 'iHairColor03''
namespace f4m_142baae30 {
// src: PC_PDB_2019 0x142a40cb0: iHairColor03. One definition, two functions: its dynamic initializer 0x142a40cb0 and its atexit
// destructor 0x142baae30.
SettingT<GameSettingCollection> iHairColor03("iHairColor03", 4289146);
}   // namespace f4m_142baae30

// @f4 0x142baae60
// `dynamic atexit destructor for 'iHairColor04''
namespace f4m_142baae70 {
// src: PC_PDB_2019 0x142a40d10: iHairColor04. One definition, two functions: its dynamic initializer 0x142a40d10 and its atexit
// destructor 0x142baae70.
SettingT<GameSettingCollection> iHairColor04("iHairColor04", 4680837);
}   // namespace f4m_142baae70

// @f4 0x142baaea0
// `dynamic atexit destructor for 'iHairColor05''
namespace f4m_142baaeb0 {
// src: PC_PDB_2019 0x142a40d70: iHairColor05. One definition, two functions: its dynamic initializer 0x142a40d70 and its atexit
// destructor 0x142baaeb0.
SettingT<GameSettingCollection> iHairColor05("iHairColor05", 3557724);
}   // namespace f4m_142baaeb0

// @f4 0x142baaee0
// `dynamic atexit destructor for 'iHairColor06''
namespace f4m_142baaef0 {
// src: PC_PDB_2019 0x142a40dd0: iHairColor06. One definition, two functions: its dynamic initializer 0x142a40dd0 and its atexit
// destructor 0x142baaef0.
SettingT<GameSettingCollection> iHairColor06("iHairColor06", 3360589);
}   // namespace f4m_142baaef0

// @f4 0x142baaf20
// `dynamic atexit destructor for 'iHairColor07''
namespace f4m_142baaf30 {
// src: PC_PDB_2019 0x142a40e30: iHairColor07. One definition, two functions: its dynamic initializer 0x142a40e30 and its atexit
// destructor 0x142baaf30.
SettingT<GameSettingCollection> iHairColor07("iHairColor07", 2830157);
}   // namespace f4m_142baaf30

// @f4 0x142baaf60
// `dynamic atexit destructor for 'iHairColor08''
namespace f4m_142baaf70 {
// src: PC_PDB_2019 0x142a40e90: iHairColor08. One definition, two functions: its dynamic initializer 0x142a40e90 and its atexit
// destructor 0x142baaf70.
SettingT<GameSettingCollection> iHairColor08("iHairColor08", 2965094);
}   // namespace f4m_142baaf70

// @f4 0x142baafa0
// `dynamic atexit destructor for 'iHairColor09''
namespace f4m_142baafb0 {
// src: PC_PDB_2019 0x142a40ef0: iHairColor09. One definition, two functions: its dynamic initializer 0x142a40ef0 and its atexit
// destructor 0x142baafb0.
SettingT<GameSettingCollection> iHairColor09("iHairColor09", 4287105);
}   // namespace f4m_142baafb0

// @f4 0x142baafe0
// `dynamic atexit destructor for 'iHairColor10''
namespace f4m_142baaff0 {
// src: PC_PDB_2019 0x142a40f50: iHairColor10. One definition, two functions: its dynamic initializer 0x142a40f50 and its atexit
// destructor 0x142baaff0.
SettingT<GameSettingCollection> iHairColor10("iHairColor10", 1000298);
}   // namespace f4m_142baaff0

// @f4 0x142bab020
// `dynamic atexit destructor for 'iHairColor11''
namespace f4m_142bab030 {
// src: PC_PDB_2019 0x142a40fb0: iHairColor11. One definition, two functions: its dynamic initializer 0x142a40fb0 and its atexit
// destructor 0x142bab030.
SettingT<GameSettingCollection> iHairColor11("iHairColor11", 1974080);
}   // namespace f4m_142bab030

// @f4 0x142bab060
// `dynamic atexit destructor for 'iHairColor12''
namespace f4m_142bab070 {
// src: PC_PDB_2019 0x142a41010: iHairColor12. One definition, two functions: its dynamic initializer 0x142a41010 and its atexit
// destructor 0x142bab070.
SettingT<GameSettingCollection> iHairColor12("iHairColor12", 2958114);
}   // namespace f4m_142bab070

// @f4 0x142bab0a0
// `dynamic atexit destructor for 'iHairColor13''
namespace f4m_142bab0b0 {
// src: PC_PDB_2019 0x142a41070: iHairColor13. One definition, two functions: its dynamic initializer 0x142a41070 and its atexit
// destructor 0x142bab0b0.
SettingT<GameSettingCollection> iHairColor13("iHairColor13", 2239537);
}   // namespace f4m_142bab0b0

// @f4 0x142bab0e0
// `dynamic atexit destructor for 'iHairColor14''
namespace f4m_142bab0f0 {
// src: PC_PDB_2019 0x142a410d0: iHairColor14. One definition, two functions: its dynamic initializer 0x142a410d0 and its atexit
// destructor 0x142bab0f0.
SettingT<GameSettingCollection> iHairColor14("iHairColor14", 7237230);
}   // namespace f4m_142bab0f0

// @f4 0x142bab120
// `dynamic atexit destructor for 'iHairColor15''
namespace f4m_142bab130 {
// src: PC_PDB_2019 0x142a41130: iHairColor15. One definition, two functions: its dynamic initializer 0x142a41130 and its atexit
// destructor 0x142bab130.
SettingT<GameSettingCollection> iHairColor15("iHairColor15", 5400188);
}   // namespace f4m_142bab130

// @f4 0x142bab160
// `dynamic atexit destructor for 'iInventoryAskQuantityAt''
namespace f4m_142bab170 {
// src: PC_PDB_2019 0x142a41190: iInventoryAskQuantityAt. One definition, two functions: its dynamic initializer 0x142a41190 and its atexit
// destructor 0x142bab170.
SettingT<GameSettingCollection> iInventoryAskQuantityAt("iInventoryAskQuantityAt", 5);
}   // namespace f4m_142bab170

// @f4 0x142bab1a0
// `dynamic atexit destructor for 'iLevelUpReminder''
namespace f4m_142bab1b0 {
// src: PC_PDB_2019 0x142a411f0: iLevelUpReminder. One definition, two functions: its dynamic initializer 0x142a411f0 and its atexit
// destructor 0x142bab1b0.
SettingT<GameSettingCollection> iLevelUpReminder("iLevelUpReminder", 300000);
}   // namespace f4m_142bab1b0

// @f4 0x142bab1e0
// `dynamic atexit destructor for 'iMapMarkerFadeStartDistance''
namespace f4m_142bab1f0 {
// src: PC_PDB_2019 0x142a41250: iMapMarkerFadeStartDistance. One definition, two functions: its dynamic initializer 0x142a41250 and its atexit
// destructor 0x142bab1f0.
SettingT<GameSettingCollection> iMapMarkerFadeStartDistance("iMapMarkerFadeStartDistance", 7500);
}   // namespace f4m_142bab1f0

// @f4 0x142bab220
// `dynamic atexit destructor for 'iMapMarkerFullAlphaDistance''
namespace f4m_142bab230 {
// src: PC_PDB_2019 0x142a412b0: iMapMarkerFullAlphaDistance. One definition, two functions: its dynamic initializer 0x142a412b0 and its atexit
// destructor 0x142bab230.
SettingT<GameSettingCollection> iMapMarkerFullAlphaDistance("iMapMarkerFullAlphaDistance", 100);
}   // namespace f4m_142bab230

// @f4 0x142bab260
// `dynamic atexit destructor for 'iMapMarkerRevealDistance''
namespace f4m_142bab270 {
// src: PC_PDB_2019 0x142a41310: iMapMarkerRevealDistance. One definition, two functions: its dynamic initializer 0x142a41310 and its atexit
// destructor 0x142bab270.
SettingT<GameSettingCollection> iMapMarkerRevealDistance("iMapMarkerRevealDistance", 1000);
}   // namespace f4m_142bab270

// @f4 0x142bab2a0
// `dynamic atexit destructor for 'iObjectivesWaitTime''
namespace f4m_142bab2b0 {
// src: PC_PDB_2019 0x142a41370: iObjectivesWaitTime. One definition, two functions: its dynamic initializer 0x142a41370 and its atexit
// destructor 0x142bab2b0.
SettingT<GameSettingCollection> iObjectivesWaitTime("iObjectivesWaitTime:Interface", 250);
}   // namespace f4m_142bab2b0

// @f4 0x142bab2e0
// `dynamic atexit destructor for 'iPipboyCategoryVariationChance''
namespace f4m_142bab2f0 {
// src: PC_PDB_2019 0x142a413d0: iPipboyCategoryVariationChance. One definition, two functions: its dynamic initializer 0x142a413d0 and its atexit
// destructor 0x142bab2f0.
SettingT<GameSettingCollection> iPipboyCategoryVariationChance("iPipboyCategoryVariationChance", 5);
}   // namespace f4m_142bab2f0

// @f4 0x142bab320
// `dynamic atexit destructor for 'iPipboyTabVariationChance''
namespace f4m_142bab330 {
// src: PC_PDB_2019 0x142a41430: iPipboyTabVariationChance. One definition, two functions: its dynamic initializer 0x142a41430 and its atexit
// destructor 0x142bab330.
SettingT<GameSettingCollection> iPipboyTabVariationChance("iPipboyTabVariationChance", 5);
}   // namespace f4m_142bab330

// @f4 0x142bab360
// `dynamic atexit destructor for 'iQuestReminderPipboyDisabledTime''
namespace f4m_142bab370 {
// src: PC_PDB_2019 0x142a41490: iQuestReminderPipboyDisabledTime. One definition, two functions: its dynamic initializer 0x142a41490 and its atexit
// destructor 0x142bab370.
SettingT<GameSettingCollection> iQuestReminderPipboyDisabledTime("iQuestReminderPipboyDisabledTime", 30);
}   // namespace f4m_142bab370

// @f4 0x142bab3a0
// `dynamic atexit destructor for 'iQuestUpdateTime''
namespace f4m_142bab3b0 {
// src: PC_PDB_2019 0x142a414f0: iQuestUpdateTime. One definition, two functions: its dynamic initializer 0x142a414f0 and its atexit
// destructor 0x142bab3b0.
SettingT<GameSettingCollection> iQuestUpdateTime("iQuestUpdateTime", 2000);
}   // namespace f4m_142bab3b0

// @f4 0x142bab3e0
// `dynamic atexit destructor for 'iQuestWaitTime''
namespace f4m_142bab3f0 {
// src: PC_PDB_2019 0x142a41550: iQuestWaitTime. One definition, two functions: its dynamic initializer 0x142a41550 and its atexit
// destructor 0x142bab3f0.
SettingT<GameSettingCollection> iQuestWaitTime("iQuestWaitTime:Interface", 1000);
}   // namespace f4m_142bab3f0

// @f4 0x142bab420
// `dynamic atexit destructor for 'iTerminalDisplayRate''
namespace f4m_142bab430 {
// src: PC_PDB_2019 0x142a415b0: iTerminalDisplayRate. One definition, two functions: its dynamic initializer 0x142a415b0 and its atexit
// destructor 0x142bab430.
SettingT<GameSettingCollection> iTerminalDisplayRate("iTerminalDisplayRate", 60);
}   // namespace f4m_142bab430

// @f4 0x142bab460
// `dynamic atexit destructor for 'iVATSConcentratedFireBonus''
namespace f4m_142bab470 {
// src: PC_PDB_2019 0x142a41610: iVATSConcentratedFireBonus. One definition, two functions: its dynamic initializer 0x142a41610 and its atexit
// destructor 0x142bab470.
SettingT<GameSettingCollection> iVATSConcentratedFireBonus("iVATSConcentratedFireBonus", 5);
}   // namespace f4m_142bab470

// @f4 0x142bab4a0
// `dynamic atexit destructor for 'iWorkshopSettlerPopulationMax''
namespace f4m_142bab4b0 {
// src: PC_PDB_2019 0x142a41670: iWorkshopSettlerPopulationMax. One definition, two functions: its dynamic initializer 0x142a41670 and its atexit
// destructor 0x142bab4b0.
SettingT<GameSettingCollection> iWorkshopSettlerPopulationMax("iWorkshopSettlerPopulationMax", 10);
}   // namespace f4m_142bab4b0

// @f4 0x142bab4e0
// `dynamic atexit destructor for 'sAccept''
namespace f4m_142bab4f0 {
// src: PC_PDB_2019 0x142a416d0: sAccept. One definition, two functions: its dynamic initializer 0x142a416d0 and its atexit
// destructor 0x142bab4f0.
SettingT<GameSettingCollection> sAccept("sAccept", "Accept");
}   // namespace f4m_142bab4f0

// @f4 0x142bab520
// `dynamic atexit destructor for 'sActivate''
namespace f4m_142bab530 {
// src: PC_PDB_2019 0x142a41730: sActivate. One definition, two functions: its dynamic initializer 0x142a41730 and its atexit
// destructor 0x142bab530.
SettingT<GameSettingCollection> sActivate("sActivate", "Activate");
}   // namespace f4m_142bab530

// @f4 0x142bab560
// `dynamic atexit destructor for 'sActivationChoiceMessage''
namespace f4m_142bab570 {
// src: PC_PDB_2019 0x142a41790: sActivationChoiceMessage. One definition, two functions: its dynamic initializer 0x142a41790 and its atexit
// destructor 0x142bab570.
SettingT<GameSettingCollection> sActivationChoiceMessage("sActivationChoiceMessage", "What would you like to do?");
}   // namespace f4m_142bab570

// @f4 0x142bab5a0
// `dynamic atexit destructor for 'sActiveEffects''
namespace f4m_142bab5b0 {
// src: PC_PDB_2019 0x142a417f0: sActiveEffects. One definition, two functions: its dynamic initializer 0x142a417f0 and its atexit
// destructor 0x142bab5b0.
SettingT<GameSettingCollection> sActiveEffects("sActiveEffects", "ACTIVE EFFECTS");
}   // namespace f4m_142bab5b0

// @f4 0x142bab5e0
// `dynamic atexit destructor for 'sActiveExplosiveDescription''
namespace f4m_142bab5f0 {
// src: PC_PDB_2019 0x142a41850: sActiveExplosiveDescription. One definition, two functions: its dynamic initializer 0x142a41850 and its atexit
// destructor 0x142bab5f0.
SettingT<GameSettingCollection> sActiveExplosiveDescription("sActiveExplosiveDescription", "Live");
}   // namespace f4m_142bab5f0

// @f4 0x142bab620
// `dynamic atexit destructor for 'sAdd''
namespace f4m_142bab630 {
// src: PC_PDB_2019 0x142a418b0: sAdd. One definition, two functions: its dynamic initializer 0x142a418b0 and its atexit
// destructor 0x142bab630.
SettingT<GameSettingCollection> sAdd("sAdd", "Add");
}   // namespace f4m_142bab630

// @f4 0x142bab660
// `dynamic atexit destructor for 'sAddCrimeGold''
namespace f4m_142bab670 {
// src: PC_PDB_2019 0x142a41910: sAddCrimeGold. One definition, two functions: its dynamic initializer 0x142a41910 and its atexit
// destructor 0x142bab670.
SettingT<GameSettingCollection> sAddCrimeGold("sAddCrimeGold", "crimegold added to");
}   // namespace f4m_142bab670

// @f4 0x142bab6a0
// `dynamic atexit destructor for 'sAddItemtoInventory''
namespace f4m_142bab6b0 {
// src: PC_PDB_2019 0x142a41970: sAddItemtoInventory. One definition, two functions: its dynamic initializer 0x142a41970 and its atexit
// destructor 0x142bab6b0.
SettingT<GameSettingCollection> sAddItemtoInventory("sAddItemtoInventory", "Added");
}   // namespace f4m_142bab6b0

// @f4 0x142bab6e0
// `dynamic atexit destructor for 'sAddItemtoSpellList''
namespace f4m_142bab6f0 {
// src: PC_PDB_2019 0x142a419d0: sAddItemtoSpellList. One definition, two functions: its dynamic initializer 0x142a419d0 and its atexit
// destructor 0x142bab6f0.
SettingT<GameSettingCollection> sAddItemtoSpellList("sAddItemtoSpellList", "added");
}   // namespace f4m_142bab6f0

// @f4 0x142bab720
// `dynamic atexit destructor for 'sAddedEffects''
namespace f4m_142bab730 {
// src: PC_PDB_2019 0x142a41a30: sAddedEffects. One definition, two functions: its dynamic initializer 0x142a41a30 and its atexit
// destructor 0x142bab730.
SettingT<GameSettingCollection> sAddedEffects("sAddedEffects", "Added Effects");
}   // namespace f4m_142bab730

// @f4 0x142bab760
// `dynamic atexit destructor for 'sAddedNote''
namespace f4m_142bab770 {
// src: PC_PDB_2019 0x142a41a90: sAddedNote. One definition, two functions: its dynamic initializer 0x142a41a90 and its atexit
// destructor 0x142bab770.
SettingT<GameSettingCollection> sAddedNote("sAddedNote", "Note Added: %s");
}   // namespace f4m_142bab770

// @f4 0x142bab7a0
// `dynamic atexit destructor for 'sAlchemy''
namespace f4m_142bab7b0 {
// src: PC_PDB_2019 0x142a41af0: sAlchemy. One definition, two functions: its dynamic initializer 0x142a41af0 and its atexit
// destructor 0x142bab7b0.
SettingT<GameSettingCollection> sAlchemy("sAlchemy", "Alchemy");
}   // namespace f4m_142bab7b0

// @f4 0x142bab7e0
// `dynamic atexit destructor for 'sAlchemyMenuDescription''
namespace f4m_142bab7f0 {
// src: PC_PDB_2019 0x142a41b50: sAlchemyMenuDescription. One definition, two functions: its dynamic initializer 0x142a41b50 and its atexit
// destructor 0x142bab7f0.
SettingT<GameSettingCollection> sAlchemyMenuDescription("sAlchemyMenuDescription", "Combine ingredients to make potions");
}   // namespace f4m_142bab7f0

// @f4 0x142bab820
// `dynamic atexit destructor for 'sAllItems''
namespace f4m_142bab830 {
// src: PC_PDB_2019 0x142a41bb0: sAllItems. One definition, two functions: its dynamic initializer 0x142a41bb0 and its atexit
// destructor 0x142bab830.
SettingT<GameSettingCollection> sAllItems("sAllItems", "ALL");
}   // namespace f4m_142bab830

// @f4 0x142bab860
// `dynamic atexit destructor for 'sAlreadyKnown''
namespace f4m_142bab870 {
// src: PC_PDB_2019 0x142a41c10: sAlreadyKnown. One definition, two functions: its dynamic initializer 0x142a41c10 and its atexit
// destructor 0x142bab870.
SettingT<GameSettingCollection> sAlreadyKnown("sAlreadyKnown", "You already know");
}   // namespace f4m_142bab870

// @f4 0x142bab8a0
// `dynamic atexit destructor for 'sAlreadyPlacedMine''
namespace f4m_142bab8b0 {
// src: PC_PDB_2019 0x142a41c70: sAlreadyPlacedMine. One definition, two functions: its dynamic initializer 0x142a41c70 and its atexit
// destructor 0x142bab8b0.
SettingT<GameSettingCollection> sAlreadyPlacedMine("sAlreadyPlacedMine", "An active mine has already been placed on this enemy.");
}   // namespace f4m_142bab8b0

// @f4 0x142bab8e0
// `dynamic atexit destructor for 'sAlteration''
namespace f4m_142bab8f0 {
// src: PC_PDB_2019 0x142a41cd0: sAlteration. One definition, two functions: its dynamic initializer 0x142a41cd0 and its atexit
// destructor 0x142bab8f0.
SettingT<GameSettingCollection> sAlteration("sAlteration", "ALTERATION");
}   // namespace f4m_142bab8f0

// @f4 0x142bab920
// `dynamic atexit destructor for 'sAnimationCanNotEquipArmor''
namespace f4m_142bab930 {
// src: PC_PDB_2019 0x142a41d30: sAnimationCanNotEquipArmor. One definition, two functions: its dynamic initializer 0x142a41d30 and its atexit
// destructor 0x142bab930.
SettingT<GameSettingCollection> sAnimationCanNotEquipArmor("sAnimationCanNotEquipArmor", "You cannot change armor while attacking.");
}   // namespace f4m_142bab930

// @f4 0x142bab960
// `dynamic atexit destructor for 'sAnimationCanNotEquipWeapon''
namespace f4m_142bab970 {
// src: PC_PDB_2019 0x142a41d90: sAnimationCanNotEquipWeapon. One definition, two functions: its dynamic initializer 0x142a41d90 and its atexit
// destructor 0x142bab970.
SettingT<GameSettingCollection> sAnimationCanNotEquipWeapon("sAnimationCanNotEquipWeapon", "You cannot change weapons while attacking.");
}   // namespace f4m_142bab970

// @f4 0x142bab9a0
// `dynamic atexit destructor for 'sAnimationCanNotUnequip''
namespace f4m_142bab9b0 {
// src: PC_PDB_2019 0x142a41df0: sAnimationCanNotUnequip. One definition, two functions: its dynamic initializer 0x142a41df0 and its atexit
// destructor 0x142bab9b0.
SettingT<GameSettingCollection> sAnimationCanNotUnequip("sAnimationCanNotUnequip", "You cannot change weapons while attacking.");
}   // namespace f4m_142bab9b0

// @f4 0x142bab9e0
// `dynamic atexit destructor for 'sAnimatonCanNotDropItem''
namespace f4m_142bab9f0 {
// src: PC_PDB_2019 0x142a41e50: sAnimatonCanNotDropItem. One definition, two functions: its dynamic initializer 0x142a41e50 and its atexit
// destructor 0x142bab9f0.
SettingT<GameSettingCollection> sAnimatonCanNotDropItem("sDropEquippedItemWarning", "You cannot drop an equipped item until you complete your current action.");
}   // namespace f4m_142bab9f0

// @f4 0x142baba20
// `dynamic atexit destructor for 'sApparel''
namespace f4m_142baba30 {
// src: PC_PDB_2019 0x142a41eb0: sApparel. One definition, two functions: its dynamic initializer 0x142a41eb0 and its atexit
// destructor 0x142baba30.
SettingT<GameSettingCollection> sApparel("sApparel", "APPAREL");
}   // namespace f4m_142baba30

// @f4 0x142baba60
// `dynamic atexit destructor for 'sApprenticeDisplayName''
namespace f4m_142baba70 {
// src: PC_PDB_2019 0x142a41f10: sApprenticeDisplayName. One definition, two functions: its dynamic initializer 0x142a41f10 and its atexit
// destructor 0x142baba70.
SettingT<GameSettingCollection> sApprenticeDisplayName("sApprenticeDisplayName", "Apprentice");
}   // namespace f4m_142baba70

// @f4 0x142babaa0
// `dynamic atexit destructor for 'sAreaText''
namespace f4m_142babab0 {
// src: PC_PDB_2019 0x142a41f70: sAreaText. One definition, two functions: its dynamic initializer 0x142a41f70 and its atexit
// destructor 0x142babab0.
SettingT<GameSettingCollection> sAreaText("sAreaText", "Area");
}   // namespace f4m_142babab0

// @f4 0x142babae0
// `dynamic atexit destructor for 'sArmor''
namespace f4m_142babaf0 {
// src: PC_PDB_2019 0x142a41fd0: sArmor. One definition, two functions: its dynamic initializer 0x142a41fd0 and its atexit
// destructor 0x142babaf0.
SettingT<GameSettingCollection> sArmor("sArmor", "ARMOR");
}   // namespace f4m_142babaf0

// @f4 0x142babb20
// `dynamic atexit destructor for 'sArmorEnchantments''
namespace f4m_142babb30 {
// src: PC_PDB_2019 0x142a42030: sArmorEnchantments. One definition, two functions: its dynamic initializer 0x142a42030 and its atexit
// destructor 0x142babb30.
SettingT<GameSettingCollection> sArmorEnchantments("sArmorEnchantments", "ARMOR ENCHANTMENTS");
}   // namespace f4m_142babb30

// @f4 0x142babb60
// `dynamic atexit destructor for 'sArmorRating''
namespace f4m_142babb70 {
// src: PC_PDB_2019 0x142a42090: sArmorRating. One definition, two functions: its dynamic initializer 0x142a42090 and its atexit
// destructor 0x142babb70.
SettingT<GameSettingCollection> sArmorRating("sArmorRating", "Armor Rating");
}   // namespace f4m_142babb70

// @f4 0x142babba0
// `dynamic atexit destructor for 'sArmorSmithing''
namespace f4m_142babbb0 {
// src: PC_PDB_2019 0x142a420f0: sArmorSmithing. One definition, two functions: its dynamic initializer 0x142a420f0 and its atexit
// destructor 0x142babbb0.
SettingT<GameSettingCollection> sArmorSmithing("sArmorSmithing", "Armor Smithing");
}   // namespace f4m_142babbb0

// @f4 0x142babbe0
// `dynamic atexit destructor for 'sAttack''
namespace f4m_142babbf0 {
// src: PC_PDB_2019 0x142a42150: sAttack. One definition, two functions: its dynamic initializer 0x142a42150 and its atexit
// destructor 0x142babbf0.
SettingT<GameSettingCollection> sAttack("sAttack", "Attack");
}   // namespace f4m_142babbf0

// @f4 0x142babc20
// `dynamic atexit destructor for 'sAttributeDamaged''
namespace f4m_142babc30 {
// src: PC_PDB_2019 0x142a421b0: sAttributeDamaged. One definition, two functions: its dynamic initializer 0x142a421b0 and its atexit
// destructor 0x142babc30.
SettingT<GameSettingCollection> sAttributeDamaged("sAttributeDamaged", "has been damaged");
}   // namespace f4m_142babc30

// @f4 0x142babc60
// `dynamic atexit destructor for 'sAttributeDrained''
namespace f4m_142babc70 {
// src: PC_PDB_2019 0x142a42210: sAttributeDrained. One definition, two functions: its dynamic initializer 0x142a42210 and its atexit
// destructor 0x142babc70.
SettingT<GameSettingCollection> sAttributeDrained("sAttributeDrained", "is being drained");
}   // namespace f4m_142babc70

// @f4 0x142babca0
// `dynamic atexit destructor for 'sAutoLoading''
namespace f4m_142babcb0 {
// src: PC_PDB_2019 0x142a42270: sAutoLoading. One definition, two functions: its dynamic initializer 0x142a42270 and its atexit
// destructor 0x142babcb0.
SettingT<GameSettingCollection> sAutoLoading("sAutoLoading", "Autoloading...");
}   // namespace f4m_142babcb0

// @f4 0x142babce0
// `dynamic atexit destructor for 'sAutoLockPickBrokePick''
namespace f4m_142babcf0 {
// src: PC_PDB_2019 0x142a422d0: sAutoLockPickBrokePick. One definition, two functions: its dynamic initializer 0x142a422d0 and its atexit
// destructor 0x142babcf0.
SettingT<GameSettingCollection> sAutoLockPickBrokePick("sAutoLockPickBrokePick", "You broke a bobby pin.");
}   // namespace f4m_142babcf0

// @f4 0x142babd20
// `dynamic atexit destructor for 'sAutoLockPickContainer''
namespace f4m_142babd30 {
// src: PC_PDB_2019 0x142a42330: sAutoLockPickContainer. One definition, two functions: its dynamic initializer 0x142a42330 and its atexit
// destructor 0x142babd30.
SettingT<GameSettingCollection> sAutoLockPickContainer("sAutoLockPickContainer", "You have unlocked the container.");
}   // namespace f4m_142babd30

// @f4 0x142babd60
// `dynamic atexit destructor for 'sAutoLockPickDoor''
namespace f4m_142babd70 {
// src: PC_PDB_2019 0x142a42390: sAutoLockPickDoor. One definition, two functions: its dynamic initializer 0x142a42390 and its atexit
// destructor 0x142babd70.
SettingT<GameSettingCollection> sAutoLockPickDoor("sAutoLockPickDoor", "You have unlocked the door.");
}   // namespace f4m_142babd70

// @f4 0x142babda0
// `dynamic atexit destructor for 'sAutoLockPickGateFail''
namespace f4m_142babdb0 {
// src: PC_PDB_2019 0x142a423f0: sAutoLockPickGateFail. One definition, two functions: its dynamic initializer 0x142a423f0 and its atexit
// destructor 0x142babdb0.
SettingT<GameSettingCollection> sAutoLockPickGateFail("sAutoLockPickGateFail", "Your perception is too low.");
}   // namespace f4m_142babdb0

// @f4 0x142babde0
// `dynamic atexit destructor for 'sAutoLockPickInaccessible''
namespace f4m_142babdf0 {
// src: PC_PDB_2019 0x142a42450: sAutoLockPickInaccessible. One definition, two functions: its dynamic initializer 0x142a42450 and its atexit
// destructor 0x142babdf0.
SettingT<GameSettingCollection> sAutoLockPickInaccessible("sAutoLockPickInaccessible", "This cannot be opened.");
}   // namespace f4m_142babdf0

// @f4 0x142babe20
// `dynamic atexit destructor for 'sAutoLockPickKeyOnly''
namespace f4m_142babe30 {
// src: PC_PDB_2019 0x142a424b0: sAutoLockPickKeyOnly. One definition, two functions: its dynamic initializer 0x142a424b0 and its atexit
// destructor 0x142babe30.
SettingT<GameSettingCollection> sAutoLockPickKeyOnly("sAutoLockPickKeyOnly", "Only %s can unlock.");
}   // namespace f4m_142babe30

// @f4 0x142babe60
// `dynamic atexit destructor for 'sAutoLockPickNoKey''
namespace f4m_142babe70 {
// src: PC_PDB_2019 0x142a42510: sAutoLockPickNoKey. One definition, two functions: its dynamic initializer 0x142a42510 and its atexit
// destructor 0x142babe70.
SettingT<GameSettingCollection> sAutoLockPickNoKey("sAutoLockPickNoKey", "This is unlocked elsewhere.");
}   // namespace f4m_142babe70

// @f4 0x142babea0
// `dynamic atexit destructor for 'sAutoLockPickNoPicks''
namespace f4m_142babeb0 {
// src: PC_PDB_2019 0x142a42570: sAutoLockPickNoPicks. One definition, two functions: its dynamic initializer 0x142a42570 and its atexit
// destructor 0x142babeb0.
SettingT<GameSettingCollection> sAutoLockPickNoPicks("sAutoLockPickNoPicks", "No bobby pins.");
}   // namespace f4m_142babeb0

// @f4 0x142babee0
// `dynamic atexit destructor for 'sAutoLockPickTerminal''
namespace f4m_142babef0 {
// src: PC_PDB_2019 0x142a425d0: sAutoLockPickTerminal. One definition, two functions: its dynamic initializer 0x142a425d0 and its atexit
// destructor 0x142babef0.
SettingT<GameSettingCollection> sAutoLockPickTerminal("sAutoLockPickTerminal", "This is opened with a terminal.");
}   // namespace f4m_142babef0

// @f4 0x142babf20
// `dynamic atexit destructor for 'sAutoSaveDisabledDueToLackOfSpace''
namespace f4m_142babf30 {
// src: PC_PDB_2019 0x142a42630: sAutoSaveDisabledDueToLackOfSpace. One definition, two functions: its dynamic initializer 0x142a42630 and its atexit
// destructor 0x142babf30.
SettingT<GameSettingCollection> sAutoSaveDisabledDueToLackOfSpace("sAutoSaveDisabledDueToLackOfSpace", "Save location full. Disabling Autosave.");
}   // namespace f4m_142babf30

// @f4 0x142babf60
// `dynamic atexit destructor for 'sAutoSaving''
namespace f4m_142babf70 {
// src: PC_PDB_2019 0x142a42690: sAutoSaving. One definition, two functions: its dynamic initializer 0x142a42690 and its atexit
// destructor 0x142babf70.
SettingT<GameSettingCollection> sAutoSaving("sAutoSaving", "Autosaving...");
}   // namespace f4m_142babf70

// @f4 0x142babfa0
// `dynamic atexit destructor for 'sAutoSavingLong''
namespace f4m_142babfb0 {
// src: PC_PDB_2019 0x142a426f0: sAutoSavingLong. One definition, two functions: its dynamic initializer 0x142a426f0 and its atexit
// destructor 0x142babfb0.
SettingT<GameSettingCollection> sAutoSavingLong("sAutoSavingLong", "Saving content. Please don't turn off your console.");
}   // namespace f4m_142babfb0

// @f4 0x142babfe0
// `dynamic atexit destructor for 'sAutosaveAbbrev''
namespace f4m_142babff0 {
// src: PC_PDB_2019 0x142a42750: sAutosaveAbbrev. One definition, two functions: its dynamic initializer 0x142a42750 and its atexit
// destructor 0x142babff0.
SettingT<GameSettingCollection> sAutosaveAbbrev("sAutosaveAbbrev", "AUTO");
}   // namespace f4m_142babff0

// @f4 0x142bac020
// `dynamic atexit destructor for 'sBack''
namespace f4m_142bac030 {
// src: PC_PDB_2019 0x142a427b0: sBack. One definition, two functions: its dynamic initializer 0x142a427b0 and its atexit
// destructor 0x142bac030.
SettingT<GameSettingCollection> sBack("sBack", "Back");
}   // namespace f4m_142bac030

// @f4 0x142bac060
// `dynamic atexit destructor for 'sBaseBot''
namespace f4m_142bac070 {
// src: PC_PDB_2019 0x142a42810: sBaseBot. One definition, two functions: its dynamic initializer 0x142a42810 and its atexit
// destructor 0x142bac070.
SettingT<GameSettingCollection> sBaseBot("sBaseBot", "Construct new bot.");
}   // namespace f4m_142bac070

// @f4 0x142bac0a0
// `dynamic atexit destructor for 'sBleedingOutMessage''
namespace f4m_142bac0b0 {
// src: PC_PDB_2019 0x142a42870: sBleedingOutMessage. One definition, two functions: its dynamic initializer 0x142a42870 and its atexit
// destructor 0x142bac0b0.
SettingT<GameSettingCollection> sBleedingOutMessage("sBleedingOutMessage", "You are bleeding out!");
}   // namespace f4m_142bac0b0

// @f4 0x142bac0e0
// `dynamic atexit destructor for 'sBooks''
namespace f4m_142bac0f0 {
// src: PC_PDB_2019 0x142a428d0: sBooks. One definition, two functions: its dynamic initializer 0x142a428d0 and its atexit
// destructor 0x142bac0f0.
SettingT<GameSettingCollection> sBooks("sBooks", "BOOKS");
}   // namespace f4m_142bac0f0

// @f4 0x142bac120
// `dynamic atexit destructor for 'sBroken''
namespace f4m_142bac130 {
// src: PC_PDB_2019 0x142a42930: sBroken. One definition, two functions: its dynamic initializer 0x142a42930 and its atexit
// destructor 0x142bac130.
SettingT<GameSettingCollection> sBroken("sBroken", "[Locked - Broken]");
}   // namespace f4m_142bac130

// @f4 0x142bac160
// `dynamic atexit destructor for 'sBuildBaseBot''
namespace f4m_142bac170 {
// src: PC_PDB_2019 0x142a42990: sBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42990 and its atexit
// destructor 0x142bac170.
SettingT<GameSettingCollection> sBuildBaseBot("sBuildBaseBot", "Build base bot?");
}   // namespace f4m_142bac170

// @f4 0x142bac1a0
// `dynamic atexit destructor for 'sCanNotEquipWornEnchantment''
namespace f4m_142bac1b0 {
// src: PC_PDB_2019 0x142a429f0: sCanNotEquipWornEnchantment. One definition, two functions: its dynamic initializer 0x142a429f0 and its atexit
// destructor 0x142bac1b0.
SettingT<GameSettingCollection> sCanNotEquipWornEnchantment("sCanNotEquipWornEnchantment", "You cannot equip this item right now.");
}   // namespace f4m_142bac1b0

// @f4 0x142bac1e0
// `dynamic atexit destructor for 'sCanNotReadBook''
namespace f4m_142bac1f0 {
// src: PC_PDB_2019 0x142a42a50: sCanNotReadBook. One definition, two functions: its dynamic initializer 0x142a42a50 and its atexit
// destructor 0x142bac1f0.
SettingT<GameSettingCollection> sCanNotReadBook("sCanNotReadBook", "You cannot read a book while in combat.");
}   // namespace f4m_142bac1f0

// @f4 0x142bac220
// `dynamic atexit destructor for 'sCanNotTrainAnymore''
namespace f4m_142bac230 {
// src: PC_PDB_2019 0x142a42ab0: sCanNotTrainAnymore. One definition, two functions: its dynamic initializer 0x142a42ab0 and its atexit
// destructor 0x142bac230.
SettingT<GameSettingCollection> sCanNotTrainAnymore("sCanNotTrainAnymore", "You have reached your training limit for your current level.");
}   // namespace f4m_142bac230

// @f4 0x142bac260
// `dynamic atexit destructor for 'sCanNotTrainHigher''
namespace f4m_142bac270 {
// src: PC_PDB_2019 0x142a42b10: sCanNotTrainHigher. One definition, two functions: its dynamic initializer 0x142a42b10 and its atexit
// destructor 0x142bac270.
SettingT<GameSettingCollection> sCanNotTrainHigher("sCanNotTrainHigher", "This NPC cannot help you train any higher.");
}   // namespace f4m_142bac270

// @f4 0x142bac2a0
// `dynamic atexit destructor for 'sCancel''
namespace f4m_142bac2b0 {
// src: PC_PDB_2019 0x142a42b70: sCancel. One definition, two functions: its dynamic initializer 0x142a42b70 and its atexit
// destructor 0x142bac2b0.
SettingT<GameSettingCollection> sCancel("sCancel", "Cancel");
}   // namespace f4m_142bac2b0

// @f4 0x142bac2e0
// `dynamic atexit destructor for 'sCannotBuildBaseBot''
namespace f4m_142bac2f0 {
// src: PC_PDB_2019 0x142a42bd0: sCannotBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42bd0 and its atexit
// destructor 0x142bac2f0.
SettingT<GameSettingCollection> sCannotBuildBaseBot("sCannotBuildBaseBot", "You lack the requirements to build the base bot.");
}   // namespace f4m_142bac2f0

// @f4 0x142bac320
// `dynamic atexit destructor for 'sCannotBuildMessage''
namespace f4m_142bac330 {
// src: PC_PDB_2019 0x142a42c30: sCannotBuildMessage. One definition, two functions: its dynamic initializer 0x142a42c30 and its atexit
// destructor 0x142bac330.
SettingT<GameSettingCollection> sCannotBuildMessage("sCannotBuildMessage", "You lack the requirements to create this item.");
}   // namespace f4m_142bac330

// @f4 0x142bac360
// `dynamic atexit destructor for 'sCannotRepairMessage''
namespace f4m_142bac370 {
// src: PC_PDB_2019 0x142a42c90: sCannotRepairMessage. One definition, two functions: its dynamic initializer 0x142a42c90 and its atexit
// destructor 0x142bac370.
SettingT<GameSettingCollection> sCannotRepairMessage("sCannotRepairMessage", "You lack the requirements to repair this item.");
}   // namespace f4m_142bac370

// @f4 0x142bac3a0
// `dynamic atexit destructor for 'sCannotScrap''
namespace f4m_142bac3b0 {
// src: PC_PDB_2019 0x142a42cf0: sCannotScrap. One definition, two functions: its dynamic initializer 0x142a42cf0 and its atexit
// destructor 0x142bac3b0.
SettingT<GameSettingCollection> sCannotScrap("sCannotScrap", "This item cannot be scrapped");
}   // namespace f4m_142bac3b0

// @f4 0x142bac3e0
// `dynamic atexit destructor for 'sCantEquipAttackCondition''
namespace f4m_142bac3f0 {
// src: PC_PDB_2019 0x142a42d50: sCantEquipAttackCondition. One definition, two functions: its dynamic initializer 0x142a42d50 and its atexit
// destructor 0x142bac3f0.
SettingT<GameSettingCollection> sCantEquipAttackCondition("sCantEquipAttackCondition", "Cannot equip weapon, your arm is damaged.");
}   // namespace f4m_142bac3f0

// @f4 0x142bac420
// `dynamic atexit destructor for 'sCantEquipBrokenItem''
namespace f4m_142bac430 {
// src: PC_PDB_2019 0x142a42db0: sCantEquipBrokenItem. One definition, two functions: its dynamic initializer 0x142a42db0 and its atexit
// destructor 0x142bac430.
SettingT<GameSettingCollection> sCantEquipBrokenItem("sCantEquipBrokenItem", "You must repair this item before equipping it.");
}   // namespace f4m_142bac430

// @f4 0x142bac460
// `dynamic atexit destructor for 'sCantEquipGeneric''
namespace f4m_142bac470 {
// src: PC_PDB_2019 0x142a42e10: sCantEquipGeneric. One definition, two functions: its dynamic initializer 0x142a42e10 and its atexit
// destructor 0x142bac470.
SettingT<GameSettingCollection> sCantEquipGeneric("sCantEquipGeneric", "You cannot equip this item.");
}   // namespace f4m_142bac470

// @f4 0x142bac4a0
// `dynamic atexit destructor for 'sCantEquipMods''
namespace f4m_142bac4b0 {
// src: PC_PDB_2019 0x142a42e70: sCantEquipMods. One definition, two functions: its dynamic initializer 0x142a42e70 and its atexit
// destructor 0x142bac4b0.
SettingT<GameSettingCollection> sCantEquipMods("sCantEquipMods", "Mods can only be attached at a workbench.");
}   // namespace f4m_142bac4b0

// @f4 0x142bac4e0
// `dynamic atexit destructor for 'sCantEquipNonPA''
namespace f4m_142bac4f0 {
// src: PC_PDB_2019 0x142a42ed0: sCantEquipNonPA. One definition, two functions: its dynamic initializer 0x142a42ed0 and its atexit
// destructor 0x142bac4f0.
SettingT<GameSettingCollection> sCantEquipNonPA("sCantEquipNonPA", "You cannot equip this while in Power Armor.");
}   // namespace f4m_142bac4f0

// @f4 0x142bac520
// `dynamic atexit destructor for 'sCantEquipPA''
namespace f4m_142bac530 {
// src: PC_PDB_2019 0x142a42f30: sCantEquipPA. One definition, two functions: its dynamic initializer 0x142a42f30 and its atexit
// destructor 0x142bac530.
SettingT<GameSettingCollection> sCantEquipPA("sCantEquipPA", "You must be in Power Armor to equip this.");
}   // namespace f4m_142bac530

// @f4 0x142bac560
// `dynamic atexit destructor for 'sCantEquipPowerArmor''
namespace f4m_142bac570 {
// src: PC_PDB_2019 0x142a42f90: sCantEquipPowerArmor. One definition, two functions: its dynamic initializer 0x142a42f90 and its atexit
// destructor 0x142bac570.
SettingT<GameSettingCollection> sCantEquipPowerArmor("sCantEquipPowerArmor", "Power armor training is required to equip this item.");
}   // namespace f4m_142bac570

// @f4 0x142bac5a0
// `dynamic atexit destructor for 'sCantExitPowerArmor''
namespace f4m_142bac5b0 {
// src: PC_PDB_2019 0x142a42ff0: sCantExitPowerArmor. One definition, two functions: its dynamic initializer 0x142a42ff0 and its atexit
// destructor 0x142bac5b0.
SettingT<GameSettingCollection> sCantExitPowerArmor("sCantExitPowerArmor", "You can't exit your armor here.");
}   // namespace f4m_142bac5b0

// @f4 0x142bac5e0
// `dynamic atexit destructor for 'sCantFavoriteItem''
namespace f4m_142bac5f0 {
// src: PC_PDB_2019 0x142a43050: sCantFavoriteItem. One definition, two functions: its dynamic initializer 0x142a43050 and its atexit
// destructor 0x142bac5f0.
SettingT<GameSettingCollection> sCantFavoriteItem("sCantFavoriteItem", "You cannot favorite that item.");
}   // namespace f4m_142bac5f0

// @f4 0x142bac620
// `dynamic atexit destructor for 'sCantFindQuickLoad''
namespace f4m_142bac630 {
// src: PC_PDB_2019 0x142a430b0: sCantFindQuickLoad. One definition, two functions: its dynamic initializer 0x142a430b0 and its atexit
// destructor 0x142bac630.
SettingT<GameSettingCollection> sCantFindQuickLoad("sCantFindQuickLoad", "No quicksave found.");
}   // namespace f4m_142bac630

// @f4 0x142bac660
// `dynamic atexit destructor for 'sCantPlaceItemInContainer''
namespace f4m_142bac670 {
// src: PC_PDB_2019 0x142a43110: sCantPlaceItemInContainer. One definition, two functions: its dynamic initializer 0x142a43110 and its atexit
// destructor 0x142bac670.
SettingT<GameSettingCollection> sCantPlaceItemInContainer("sCantPlaceItemInContainer", "You cannot store that here.");
}   // namespace f4m_142bac670

// @f4 0x142bac6a0
// `dynamic atexit destructor for 'sCantQuickLoad''
namespace f4m_142bac6b0 {
// src: PC_PDB_2019 0x142a43170: sCantQuickLoad. One definition, two functions: its dynamic initializer 0x142a43170 and its atexit
// destructor 0x142bac6b0.
SettingT<GameSettingCollection> sCantQuickLoad("sCantQuickLoad", "You can't Quickload while the game is paused.");
}   // namespace f4m_142bac6b0

// @f4 0x142bac6e0
// `dynamic atexit destructor for 'sCantQuickSave''
namespace f4m_142bac6f0 {
// src: PC_PDB_2019 0x142a431d0: sCantQuickSave. One definition, two functions: its dynamic initializer 0x142a431d0 and its atexit
// destructor 0x142bac6f0.
SettingT<GameSettingCollection> sCantQuickSave("sCantQuickSave", "You can't Quicksave while the game is paused.");
}   // namespace f4m_142bac6f0

// @f4 0x142bac720
// `dynamic atexit destructor for 'sCantRemoveWornItem''
namespace f4m_142bac730 {
// src: PC_PDB_2019 0x142a43230: sCantRemoveWornItem. One definition, two functions: its dynamic initializer 0x142a43230 and its atexit
// destructor 0x142bac730.
SettingT<GameSettingCollection> sCantRemoveWornItem("sCantRemoveWornItem", "Unable to remove the worn item.");
}   // namespace f4m_142bac730

// @f4 0x142bac760
// `dynamic atexit destructor for 'sCantRepairPastMax''
namespace f4m_142bac770 {
// src: PC_PDB_2019 0x142a43290: sCantRepairPastMax. One definition, two functions: its dynamic initializer 0x142a43290 and its atexit
// destructor 0x142bac770.
SettingT<GameSettingCollection> sCantRepairPastMax("sCantRepairPastMax", "CANNOT REPAIR PAST %.0f%s");
}   // namespace f4m_142bac770

// @f4 0x142bac7a0
// `dynamic atexit destructor for 'sCantSaveNow''
namespace f4m_142bac7b0 {
// src: PC_PDB_2019 0x142a432f0: sCantSaveNow. One definition, two functions: its dynamic initializer 0x142a432f0 and its atexit
// destructor 0x142bac7b0.
SettingT<GameSettingCollection> sCantSaveNow("sCantSaveNow", "You cannot save right now.");
}   // namespace f4m_142bac7b0

// @f4 0x142bac7e0
// `dynamic atexit destructor for 'sCantUnequipGeneric''
namespace f4m_142bac7f0 {
// src: PC_PDB_2019 0x142a43350: sCantUnequipGeneric. One definition, two functions: its dynamic initializer 0x142a43350 and its atexit
// destructor 0x142bac7f0.
SettingT<GameSettingCollection> sCantUnequipGeneric("sCantUnequipGeneric", "You cannot unequip this item.");
}   // namespace f4m_142bac7f0

// @f4 0x142bac820
// `dynamic atexit destructor for 'sChangeItemSelection''
namespace f4m_142bac830 {
// src: PC_PDB_2019 0x142a433b0: sChangeItemSelection. One definition, two functions: its dynamic initializer 0x142a433b0 and its atexit
// destructor 0x142bac830.
SettingT<GameSettingCollection> sChangeItemSelection("sChangeItemSelection", "Change Item Selection");
}   // namespace f4m_142bac830

// @f4 0x142bac860
// `dynamic atexit destructor for 'sCharGenControlsDisabled''
namespace f4m_142bac870 {
// src: PC_PDB_2019 0x142a43410: sCharGenControlsDisabled. One definition, two functions: its dynamic initializer 0x142a43410 and its atexit
// destructor 0x142bac870.
SettingT<GameSettingCollection> sCharGenControlsDisabled("sCharGenControlsDisabled", "Your hands are bound.");
}   // namespace f4m_142bac870

// @f4 0x142bac8a0
// `dynamic atexit destructor for 'sChemsAddicted''
namespace f4m_142bac8b0 {
// src: PC_PDB_2019 0x142a43470: sChemsAddicted. One definition, two functions: its dynamic initializer 0x142a43470 and its atexit
// destructor 0x142bac8b0.
SettingT<GameSettingCollection> sChemsAddicted("sChemsAddicted", "You have become addicted to %s.");
}   // namespace f4m_142bac8b0

// @f4 0x142bac8e0
// `dynamic atexit destructor for 'sChemsWithdrawal''
namespace f4m_142bac8f0 {
// src: PC_PDB_2019 0x142a434d0: sChemsWithdrawal. One definition, two functions: its dynamic initializer 0x142a434d0 and its atexit
// destructor 0x142bac8f0.
SettingT<GameSettingCollection> sChemsWithdrawal("sChemsWithdrawal", "You are suffering from %s withdrawal.");
}   // namespace f4m_142bac8f0

// @f4 0x142bac920
// `dynamic atexit destructor for 'sChemsWornOff''
namespace f4m_142bac930 {
// src: PC_PDB_2019 0x142a43530: sChemsWornOff. One definition, two functions: its dynamic initializer 0x142a43530 and its atexit
// destructor 0x142bac930.
SettingT<GameSettingCollection> sChemsWornOff("sChemsWornOff", "%s has worn off.");
}   // namespace f4m_142bac930

// @f4 0x142bac960
// `dynamic atexit destructor for 'sChoose''
namespace f4m_142bac970 {
// src: PC_PDB_2019 0x142a43590: sChoose. One definition, two functions: its dynamic initializer 0x142a43590 and its atexit
// destructor 0x142bac970.
SettingT<GameSettingCollection> sChoose("sChoose", "Choose");
}   // namespace f4m_142bac970

// @f4 0x142bac9a0
// `dynamic atexit destructor for 'sClearSelections''
namespace f4m_142bac9b0 {
// src: PC_PDB_2019 0x142a435f0: sClearSelections. One definition, two functions: its dynamic initializer 0x142a435f0 and its atexit
// destructor 0x142bac9b0.
SettingT<GameSettingCollection> sClearSelections("sClearSelections", "Clear Selections");
}   // namespace f4m_142bac9b0

// @f4 0x142bac9e0
// `dynamic atexit destructor for 'sCleared''
namespace f4m_142bac9f0 {
// src: PC_PDB_2019 0x142a43650: sCleared. One definition, two functions: its dynamic initializer 0x142a43650 and its atexit
// destructor 0x142bac9f0.
SettingT<GameSettingCollection> sCleared("sCleared", "Cleared");
}   // namespace f4m_142bac9f0

// @f4 0x142baca20
// `dynamic atexit destructor for 'sClose''
namespace f4m_142baca30 {
// src: PC_PDB_2019 0x142a436b0: sClose. One definition, two functions: its dynamic initializer 0x142a436b0 and its atexit
// destructor 0x142baca30.
SettingT<GameSettingCollection> sClose("sClose", "Close");
}   // namespace f4m_142baca30

// @f4 0x142baca60
// `dynamic atexit destructor for 'sCombatCannotActivate''
namespace f4m_142baca70 {
// src: PC_PDB_2019 0x142a43710: sCombatCannotActivate. One definition, two functions: its dynamic initializer 0x142a43710 and its atexit
// destructor 0x142baca70.
SettingT<GameSettingCollection> sCombatCannotActivate("sCombatCannotActivate", "You cannot use this while in combat.");
}   // namespace f4m_142baca70

// @f4 0x142bacaa0
// `dynamic atexit destructor for 'sConfirmAttribute''
namespace f4m_142bacab0 {
// src: PC_PDB_2019 0x142a43770: sConfirmAttribute. One definition, two functions: its dynamic initializer 0x142a43770 and its atexit
// destructor 0x142bacab0.
SettingT<GameSettingCollection> sConfirmAttribute("sConfirmAttribute", "Increase %s?");
}   // namespace f4m_142bacab0

// @f4 0x142bacae0
// `dynamic atexit destructor for 'sConfirmContainerTakeAll''
namespace f4m_142bacaf0 {
// src: PC_PDB_2019 0x142a437d0: sConfirmContainerTakeAll. One definition, two functions: its dynamic initializer 0x142a437d0 and its atexit
// destructor 0x142bacaf0.
SettingT<GameSettingCollection> sConfirmContainerTakeAll("sConfirmContainerTakeAll", "Are you sure you want to take all?");
}   // namespace f4m_142bacaf0

// @f4 0x142bacb20
// `dynamic atexit destructor for 'sConfirmDeleteContent''
namespace f4m_142bacb30 {
// src: PC_PDB_2019 0x142a43830: sConfirmDeleteContent. One definition, two functions: its dynamic initializer 0x142a43830 and its atexit
// destructor 0x142bacb30.
SettingT<GameSettingCollection> sConfirmDeleteContent("sConfirmDeleteContent", "Are you sure you want to delete this DLC? Game data will be reset.");
}   // namespace f4m_142bacb30

// @f4 0x142bacb60
// `dynamic atexit destructor for 'sConfirmDisenchant''
namespace f4m_142bacb70 {
// src: PC_PDB_2019 0x142a43890: sConfirmDisenchant. One definition, two functions: its dynamic initializer 0x142a43890 and its atexit
// destructor 0x142bacb70.
SettingT<GameSettingCollection> sConfirmDisenchant("sConfirmDisenchant", "Are you sure you want to destroy this item and learn its enchantment?");
}   // namespace f4m_142bacb70

// @f4 0x142bacba0
// `dynamic atexit destructor for 'sConfirmExitWorkshopMessage''
namespace f4m_142bacbb0 {
// src: PC_PDB_2019 0x142a438f0: sConfirmExitWorkshopMessage. One definition, two functions: its dynamic initializer 0x142a438f0 and its atexit
// destructor 0x142bacbb0.
SettingT<GameSettingCollection> sConfirmExitWorkshopMessage("sConfirmExitWorkshopMessage", "Do you want to exit Workshop mode?");
}   // namespace f4m_142bacbb0

// @f4 0x142bacbe0
// `dynamic atexit destructor for 'sConjuration''
namespace f4m_142bacbf0 {
// src: PC_PDB_2019 0x142a43950: sConjuration. One definition, two functions: its dynamic initializer 0x142a43950 and its atexit
// destructor 0x142bacbf0.
SettingT<GameSettingCollection> sConjuration("sConjuration", "CONJURATION");
}   // namespace f4m_142bacbf0

// @f4 0x142bacc20
// `dynamic atexit destructor for 'sConstructibleMenuConfirm''
namespace f4m_142bacc30 {
// src: PC_PDB_2019 0x142a439b0: sConstructibleMenuConfirm. One definition, two functions: its dynamic initializer 0x142a439b0 and its atexit
// destructor 0x142bacc30.
SettingT<GameSettingCollection> sConstructibleMenuConfirm("sConstructibleMenuConfirm", "Do you want to create this item?");
}   // namespace f4m_142bacc30

// @f4 0x142bacc60
// `dynamic atexit destructor for 'sConstructibleMenuDescription''
namespace f4m_142bacc70 {
// src: PC_PDB_2019 0x142a43a10: sConstructibleMenuDescription. One definition, two functions: its dynamic initializer 0x142a43a10 and its atexit
// destructor 0x142bacc70.
SettingT<GameSettingCollection> sConstructibleMenuDescription("sConstructibleMenuDescription", "Choose an item to create");
}   // namespace f4m_142bacc70

// @f4 0x142bacca0
// `dynamic atexit destructor for 'sContainerActivate''
namespace f4m_142baccb0 {
// src: PC_PDB_2019 0x142a43a70: sContainerActivate. One definition, two functions: its dynamic initializer 0x142a43a70 and its atexit
// destructor 0x142baccb0.
SettingT<GameSettingCollection> sContainerActivate("sContainerActivate", "[$OWNER]'s [$CONTAINER]");
}   // namespace f4m_142baccb0

// @f4 0x142bacce0
// `dynamic atexit destructor for 'sContainerItemsTitle''
namespace f4m_142baccf0 {
// src: PC_PDB_2019 0x142a43ad0: sContainerItemsTitle. One definition, two functions: its dynamic initializer 0x142a43ad0 and its atexit
// destructor 0x142baccf0.
SettingT<GameSettingCollection> sContainerItemsTitle("sContainerItemsTitle", "Inventory");
}   // namespace f4m_142baccf0

// @f4 0x142bacd20
// `dynamic atexit destructor for 'sContainerPlaceChance''
namespace f4m_142bacd30 {
// src: PC_PDB_2019 0x142a43b30: sContainerPlaceChance. One definition, two functions: its dynamic initializer 0x142a43b30 and its atexit
// destructor 0x142bacd30.
SettingT<GameSettingCollection> sContainerPlaceChance("sContainerPlaceChance", "TO PLACE");
}   // namespace f4m_142bacd30

// @f4 0x142bacd60
// `dynamic atexit destructor for 'sContainerStealChance''
namespace f4m_142bacd70 {
// src: PC_PDB_2019 0x142a43b90: sContainerStealChance. One definition, two functions: its dynamic initializer 0x142a43b90 and its atexit
// destructor 0x142bacd70.
SettingT<GameSettingCollection> sContainerStealChance("sContainerStealChance", "TO STEAL");
}   // namespace f4m_142bacd70

// @f4 0x142bacda0
// `dynamic atexit destructor for 'sContinue''
namespace f4m_142bacdb0 {
// src: PC_PDB_2019 0x142a43bf0: sContinue. One definition, two functions: its dynamic initializer 0x142a43bf0 and its atexit
// destructor 0x142bacdb0.
SettingT<GameSettingCollection> sContinue("sContinue", "Continue");
}   // namespace f4m_142bacdb0

// @f4 0x142bacde0
// `dynamic atexit destructor for 'sContractedDisease''
namespace f4m_142bacdf0 {
// src: PC_PDB_2019 0x142a43c50: sContractedDisease. One definition, two functions: its dynamic initializer 0x142a43c50 and its atexit
// destructor 0x142bacdf0.
SettingT<GameSettingCollection> sContractedDisease("sContractedDisease", "You have contracted");
}   // namespace f4m_142bacdf0

// @f4 0x142bace20
// `dynamic atexit destructor for 'sControllerOption''
namespace f4m_142bace30 {
// src: PC_PDB_2019 0x142a43cb0: sControllerOption. One definition, two functions: its dynamic initializer 0x142a43cb0 and its atexit
// destructor 0x142bace30.
SettingT<GameSettingCollection> sControllerOption("sControllerOption", "Turn off controller in the Controls section of the Settings menu to switch back to Keyboard/Mouse.");
}   // namespace f4m_142bace30

// @f4 0x142bace60
// `dynamic atexit destructor for 'sCorruptContentMessage''
namespace f4m_142bace70 {
// src: PC_PDB_2019 0x142a43d10: sCorruptContentMessage. One definition, two functions: its dynamic initializer 0x142a43d10 and its atexit
// destructor 0x142bace70.
SettingT<GameSettingCollection> sCorruptContentMessage("sCorruptContentMessage", "Some of your downloaded content is corrupt and could not be loaded.");
}   // namespace f4m_142bace70

// @f4 0x142bacea0
// `dynamic atexit destructor for 'sCraft''
namespace f4m_142baceb0 {
// src: PC_PDB_2019 0x142a43d70: sCraft. One definition, two functions: its dynamic initializer 0x142a43d70 and its atexit
// destructor 0x142baceb0.
SettingT<GameSettingCollection> sCraft("sCraft", "Craft");
}   // namespace f4m_142baceb0

// @f4 0x142bacee0
// `dynamic atexit destructor for 'sCreate''
namespace f4m_142bacef0 {
// src: PC_PDB_2019 0x142a43dd0: sCreate. One definition, two functions: its dynamic initializer 0x142a43dd0 and its atexit
// destructor 0x142bacef0.
SettingT<GameSettingCollection> sCreate("sCreate", "Create");
}   // namespace f4m_142bacef0

// @f4 0x142bacf20
// `dynamic atexit destructor for 'sCreated''
namespace f4m_142bacf30 {
// src: PC_PDB_2019 0x142a43e30: sCreated. One definition, two functions: its dynamic initializer 0x142a43e30 and its atexit
// destructor 0x142bacf30.
SettingT<GameSettingCollection> sCreated("sCreated", "Created");
}   // namespace f4m_142bacf30

// @f4 0x142bacf60
// `dynamic atexit destructor for 'sCreatedPoisonNamePrefix''
namespace f4m_142bacf70 {
// src: PC_PDB_2019 0x142a43e90: sCreatedPoisonNamePrefix. One definition, two functions: its dynamic initializer 0x142a43e90 and its atexit
// destructor 0x142bacf70.
SettingT<GameSettingCollection> sCreatedPoisonNamePrefix("sCreatedPoisonNamePrefix", "Poison of ");
}   // namespace f4m_142bacf70

// @f4 0x142bacfa0
// `dynamic atexit destructor for 'sCreatedPotionNamePrefix''
namespace f4m_142bacfb0 {
// src: PC_PDB_2019 0x142a43ef0: sCreatedPotionNamePrefix. One definition, two functions: its dynamic initializer 0x142a43ef0 and its atexit
// destructor 0x142bacfb0.
SettingT<GameSettingCollection> sCreatedPotionNamePrefix("sCreatedPotionNamePrefix", "Potion of ");
}   // namespace f4m_142bacfb0

// @f4 0x142bacfe0
// `dynamic atexit destructor for 'sCriticalStrike''
namespace f4m_142bacff0 {
// src: PC_PDB_2019 0x142a43f50: sCriticalStrike. One definition, two functions: its dynamic initializer 0x142a43f50 and its atexit
// destructor 0x142bacff0.
SettingT<GameSettingCollection> sCriticalStrike("sCriticalStrike", "Critical Strike on");
}   // namespace f4m_142bacff0

// @f4 0x142bad020
// `dynamic atexit destructor for 'sCurrentLocation''
namespace f4m_142bad030 {
// src: PC_PDB_2019 0x142a43fb0: sCurrentLocation. One definition, two functions: its dynamic initializer 0x142a43fb0 and its atexit
// destructor 0x142bad030.
SettingT<GameSettingCollection> sCurrentLocation("sCurrentLocation", "Current Location");
}   // namespace f4m_142bad030

// @f4 0x142bad060
// `dynamic atexit destructor for 'sCurrentObjective''
namespace f4m_142bad070 {
// src: PC_PDB_2019 0x142a44010: sCurrentObjective. One definition, two functions: its dynamic initializer 0x142a44010 and its atexit
// destructor 0x142bad070.
SettingT<GameSettingCollection> sCurrentObjective("sCurrentObjective", "CURRENT OBJECTIVE");
}   // namespace f4m_142bad070

// @f4 0x142bad0a0
// `dynamic atexit destructor for 'sCursorFilename''
namespace f4m_142bad0b0 {
// src: PC_PDB_2019 0x142a44070: sCursorFilename. One definition, two functions: its dynamic initializer 0x142a44070 and its atexit
// destructor 0x142bad0b0.
SettingT<GameSettingCollection> sCursorFilename("sCursorFilename", "Interface\\Icons\\Misc\\cursor.dds");
}   // namespace f4m_142bad0b0

// @f4 0x142bad0e0
// `dynamic atexit destructor for 'sDaedric''
namespace f4m_142bad0f0 {
// src: PC_PDB_2019 0x142a440d0: sDaedric. One definition, two functions: its dynamic initializer 0x142a440d0 and its atexit
// destructor 0x142bad0f0.
SettingT<GameSettingCollection> sDaedric("sDaedric", "DAEDRIC");
}   // namespace f4m_142bad0f0

// @f4 0x142bad120
// `dynamic atexit destructor for 'sDamage''
namespace f4m_142bad130 {
// src: PC_PDB_2019 0x142a44130: sDamage. One definition, two functions: its dynamic initializer 0x142a44130 and its atexit
// destructor 0x142bad130.
SettingT<GameSettingCollection> sDamage("sDamage", "Damage");
}   // namespace f4m_142bad130

// @f4 0x142bad160
// `dynamic atexit destructor for 'sDefaultMessage''
namespace f4m_142bad170 {
// src: PC_PDB_2019 0x142a44190: sDefaultMessage. One definition, two functions: its dynamic initializer 0x142a44190 and its atexit
// destructor 0x142bad170.
SettingT<GameSettingCollection> sDefaultMessage("sDefaultMessage", "DEFAULT MESSAGE TEXT");
}   // namespace f4m_142bad170

// @f4 0x142bad1a0
// `dynamic atexit destructor for 'sDefaultPlayerName''
namespace f4m_142bad1b0 {
// src: PC_PDB_2019 0x142a441f0: sDefaultPlayerName. One definition, two functions: its dynamic initializer 0x142a441f0 and its atexit
// destructor 0x142bad1b0.
SettingT<GameSettingCollection> sDefaultPlayerName("sDefaultPlayerName", "Player Name");
}   // namespace f4m_142bad1b0

// @f4 0x142bad1e0
// `dynamic atexit destructor for 'sDeleteSaveGame''
namespace f4m_142bad1f0 {
// src: PC_PDB_2019 0x142a44250: sDeleteSaveGame. One definition, two functions: its dynamic initializer 0x142a44250 and its atexit
// destructor 0x142bad1f0.
SettingT<GameSettingCollection> sDeleteSaveGame("sDeleteSaveGame", "Are you sure you want to delete this save game?");
}   // namespace f4m_142bad1f0

// @f4 0x142bad220
// `dynamic atexit destructor for 'sDeleteSuccessful''
namespace f4m_142bad230 {
// src: PC_PDB_2019 0x142a442b0: sDeleteSuccessful. One definition, two functions: its dynamic initializer 0x142a442b0 and its atexit
// destructor 0x142bad230.
SettingT<GameSettingCollection> sDeleteSuccessful("sDeleteSuccessful", "Save game deleted.");
}   // namespace f4m_142bad230

// @f4 0x142bad260
// `dynamic atexit destructor for 'sDestruction''
namespace f4m_142bad270 {
// src: PC_PDB_2019 0x142a44310: sDestruction. One definition, two functions: its dynamic initializer 0x142a44310 and its atexit
// destructor 0x142bad270.
SettingT<GameSettingCollection> sDestruction("sDestruction", "DESTRUCTION");
}   // namespace f4m_142bad270

// @f4 0x142bad2a0
// `dynamic atexit destructor for 'sDeviceRemoved''
namespace f4m_142bad2b0 {
// src: PC_PDB_2019 0x142a44370: sDeviceRemoved. One definition, two functions: its dynamic initializer 0x142a44370 and its atexit
// destructor 0x142bad2b0.
SettingT<GameSettingCollection> sDeviceRemoved("sDeviceRemoved", "The save device you selected is no longer available.  You will need to select a new device the next time you save.  Until then, Autosave is disabled.");
}   // namespace f4m_142bad2b0

// @f4 0x142bad2e0
// `dynamic atexit destructor for 'sDialogResponseNegative''
namespace f4m_142bad2f0 {
// src: PC_PDB_2019 0x142a443d0: sDialogResponseNegative. One definition, two functions: its dynamic initializer 0x142a443d0 and its atexit
// destructor 0x142bad2f0.
SettingT<GameSettingCollection> sDialogResponseNegative("sDialogResponseNegative", "Negative");
}   // namespace f4m_142bad2f0

// @f4 0x142bad320
// `dynamic atexit destructor for 'sDialogResponseNeutral''
namespace f4m_142bad330 {
// src: PC_PDB_2019 0x142a44430: sDialogResponseNeutral. One definition, two functions: its dynamic initializer 0x142a44430 and its atexit
// destructor 0x142bad330.
SettingT<GameSettingCollection> sDialogResponseNeutral("sDialogResponseNeutral", "Neutral");
}   // namespace f4m_142bad330

// @f4 0x142bad360
// `dynamic atexit destructor for 'sDialogResponsePositive''
namespace f4m_142bad370 {
// src: PC_PDB_2019 0x142a44490: sDialogResponsePositive. One definition, two functions: its dynamic initializer 0x142a44490 and its atexit
// destructor 0x142bad370.
SettingT<GameSettingCollection> sDialogResponsePositive("sDialogResponsePositive", "Positive");
}   // namespace f4m_142bad370

// @f4 0x142bad3a0
// `dynamic atexit destructor for 'sDialogResponseQuestion''
namespace f4m_142bad3b0 {
// src: PC_PDB_2019 0x142a444f0: sDialogResponseQuestion. One definition, two functions: its dynamic initializer 0x142a444f0 and its atexit
// destructor 0x142bad3b0.
SettingT<GameSettingCollection> sDialogResponseQuestion("sDialogResponseQuestion", "Question");
}   // namespace f4m_142bad3b0

// @f4 0x142bad3e0
// `dynamic atexit destructor for 'sDisableHelp''
namespace f4m_142bad3f0 {
// src: PC_PDB_2019 0x142a44550: sDisableHelp. One definition, two functions: its dynamic initializer 0x142a44550 and its atexit
// destructor 0x142bad3f0.
SettingT<GameSettingCollection> sDisableHelp("sDisableHelp", "Disable Help");
}   // namespace f4m_142bad3f0

// @f4 0x142bad420
// `dynamic atexit destructor for 'sDisableXBoxController''
namespace f4m_142bad430 {
// src: PC_PDB_2019 0x142a445b0: sDisableXBoxController. One definition, two functions: its dynamic initializer 0x142a445b0 and its atexit
// destructor 0x142bad430.
SettingT<GameSettingCollection> sDisableXBoxController("sDisableXBoxController", "Please connect a controller to continue.");
}   // namespace f4m_142bad430

// @f4 0x142bad460
// `dynamic atexit destructor for 'sDisarm''
namespace f4m_142bad470 {
// src: PC_PDB_2019 0x142a44610: sDisarm. One definition, two functions: its dynamic initializer 0x142a44610 and its atexit
// destructor 0x142bad470.
SettingT<GameSettingCollection> sDisarm("sDisram", "Disarm");
}   // namespace f4m_142bad470

// @f4 0x142bad4a0
// `dynamic atexit destructor for 'sDiscoveredEffects''
namespace f4m_142bad4b0 {
// src: PC_PDB_2019 0x142a44670: sDiscoveredEffects. One definition, two functions: its dynamic initializer 0x142a44670 and its atexit
// destructor 0x142bad4b0.
SettingT<GameSettingCollection> sDiscoveredEffects("sDiscoveredEffects", "Discovered effects");
}   // namespace f4m_142bad4b0

// @f4 0x142bad4e0
// `dynamic atexit destructor for 'sDiscoveredIngredientEffectEating''
namespace f4m_142bad4f0 {
// src: PC_PDB_2019 0x142a446d0: sDiscoveredIngredientEffectEating. One definition, two functions: its dynamic initializer 0x142a446d0 and its atexit
// destructor 0x142bad4f0.
SettingT<GameSettingCollection> sDiscoveredIngredientEffectEating("sDiscoveredIngredientEffectEating", "%s discovered from %s");
}   // namespace f4m_142bad4f0

// @f4 0x142bad520
// `dynamic atexit destructor for 'sDiscoveredText''
namespace f4m_142bad530 {
// src: PC_PDB_2019 0x142a44730: sDiscoveredText. One definition, two functions: its dynamic initializer 0x142a44730 and its atexit
// destructor 0x142bad530.
SettingT<GameSettingCollection> sDiscoveredText("sDiscoveredText", "Discovered");
}   // namespace f4m_142bad530

// @f4 0x142bad560
// `dynamic atexit destructor for 'sDisenchant''
namespace f4m_142bad570 {
// src: PC_PDB_2019 0x142a44790: sDisenchant. One definition, two functions: its dynamic initializer 0x142a44790 and its atexit
// destructor 0x142bad570.
SettingT<GameSettingCollection> sDisenchant("sDisenchant", "Disenchant");
}   // namespace f4m_142bad570

// @f4 0x142bad5a0
// `dynamic atexit destructor for 'sDone''
namespace f4m_142bad5b0 {
// src: PC_PDB_2019 0x142a447f0: sDone. One definition, two functions: its dynamic initializer 0x142a447f0 and its atexit
// destructor 0x142bad5b0.
SettingT<GameSettingCollection> sDone("sDone", "Done");
}   // namespace f4m_142bad5b0

// @f4 0x142bad5e0
// `dynamic atexit destructor for 'sDragon''
namespace f4m_142bad5f0 {
// src: PC_PDB_2019 0x142a44850: sDragon. One definition, two functions: its dynamic initializer 0x142a44850 and its atexit
// destructor 0x142bad5f0.
SettingT<GameSettingCollection> sDragon("sDragon", "DRAGON");
}   // namespace f4m_142bad5f0

// @f4 0x142bad620
// `dynamic atexit destructor for 'sDraugr''
namespace f4m_142bad630 {
// src: PC_PDB_2019 0x142a448b0: sDraugr. One definition, two functions: its dynamic initializer 0x142a448b0 and its atexit
// destructor 0x142bad630.
SettingT<GameSettingCollection> sDraugr("sDraugr", "DRAUGR");
}   // namespace f4m_142bad630

// @f4 0x142bad660
// `dynamic atexit destructor for 'sDropQuestItemWarning''
namespace f4m_142bad670 {
// src: PC_PDB_2019 0x142a44910: sDropQuestItemWarning. One definition, two functions: its dynamic initializer 0x142a44910 and its atexit
// destructor 0x142bad670.
SettingT<GameSettingCollection> sDropQuestItemWarning("sDropQuestItemWarning", "You cannot remove Quest Items from your Inventory.");
}   // namespace f4m_142bad670

// @f4 0x142bad6a0
// `dynamic atexit destructor for 'sDungeonCleared''
namespace f4m_142bad6b0 {
// src: PC_PDB_2019 0x142a44970: sDungeonCleared. One definition, two functions: its dynamic initializer 0x142a44970 and its atexit
// destructor 0x142bad6b0.
SettingT<GameSettingCollection> sDungeonCleared("sDungeonCleared", "Dungeon Cleared!");
}   // namespace f4m_142bad6b0

// @f4 0x142bad6e0
// `dynamic atexit destructor for 'sDurationText''
namespace f4m_142bad6f0 {
// src: PC_PDB_2019 0x142a449d0: sDurationText. One definition, two functions: its dynamic initializer 0x142a449d0 and its atexit
// destructor 0x142bad6f0.
SettingT<GameSettingCollection> sDurationText("sDurationText", "Duration");
}   // namespace f4m_142bad6f0

// @f4 0x142bad720
// `dynamic atexit destructor for 'sDwarven''
namespace f4m_142bad730 {
// src: PC_PDB_2019 0x142a44a30: sDwarven. One definition, two functions: its dynamic initializer 0x142a44a30 and its atexit
// destructor 0x142bad730.
SettingT<GameSettingCollection> sDwarven("sDwarven", "DWARVEN");
}   // namespace f4m_142bad730

// @f4 0x142bad760
// `dynamic atexit destructor for 'sEbony''
namespace f4m_142bad770 {
// src: PC_PDB_2019 0x142a44a90: sEbony. One definition, two functions: its dynamic initializer 0x142a44a90 and its atexit
// destructor 0x142bad770.
SettingT<GameSettingCollection> sEbony("sEbony", "EBONY");
}   // namespace f4m_142bad770

// @f4 0x142bad7a0
// `dynamic atexit destructor for 'sEffectAlreadyAdded''
namespace f4m_142bad7b0 {
// src: PC_PDB_2019 0x142a44af0: sEffectAlreadyAdded. One definition, two functions: its dynamic initializer 0x142a44af0 and its atexit
// destructor 0x142bad7b0.
SettingT<GameSettingCollection> sEffectAlreadyAdded("sEffectAlreadyAdded", "Effect has already been added.  Edit the effect instead.");
}   // namespace f4m_142bad7b0

// @f4 0x142bad7e0
// `dynamic atexit destructor for 'sEffectsListDisplayHour''
namespace f4m_142bad7f0 {
// src: PC_PDB_2019 0x142a44b50: sEffectsListDisplayHour. One definition, two functions: its dynamic initializer 0x142a44b50 and its atexit
// destructor 0x142bad7f0.
SettingT<GameSettingCollection> sEffectsListDisplayHour("sEffectsListDisplayHour", "hour");
}   // namespace f4m_142bad7f0

// @f4 0x142bad820
// `dynamic atexit destructor for 'sEffectsListDisplayHours''
namespace f4m_142bad830 {
// src: PC_PDB_2019 0x142a44bb0: sEffectsListDisplayHours. One definition, two functions: its dynamic initializer 0x142a44bb0 and its atexit
// destructor 0x142bad830.
SettingT<GameSettingCollection> sEffectsListDisplayHours("sEffectsListDisplayHours", "hours");
}   // namespace f4m_142bad830

// @f4 0x142bad860
// `dynamic atexit destructor for 'sEffectsListDisplayMin''
namespace f4m_142bad870 {
// src: PC_PDB_2019 0x142a44c10: sEffectsListDisplayMin. One definition, two functions: its dynamic initializer 0x142a44c10 and its atexit
// destructor 0x142bad870.
SettingT<GameSettingCollection> sEffectsListDisplayMin("sEffectsListDisplayMin", "min");
}   // namespace f4m_142bad870

// @f4 0x142bad8a0
// `dynamic atexit destructor for 'sEffectsListDisplayMins''
namespace f4m_142bad8b0 {
// src: PC_PDB_2019 0x142a44c70: sEffectsListDisplayMins. One definition, two functions: its dynamic initializer 0x142a44c70 and its atexit
// destructor 0x142bad8b0.
SettingT<GameSettingCollection> sEffectsListDisplayMins("sEffectsListDisplayMins", "mins");
}   // namespace f4m_142bad8b0

// @f4 0x142bad8e0
// `dynamic atexit destructor for 'sEffectsListDisplaySec''
namespace f4m_142bad8f0 {
// src: PC_PDB_2019 0x142a44cd0: sEffectsListDisplaySec. One definition, two functions: its dynamic initializer 0x142a44cd0 and its atexit
// destructor 0x142bad8f0.
SettingT<GameSettingCollection> sEffectsListDisplaySec("sEffectsListDisplaySec", "sec");
}   // namespace f4m_142bad8f0

// @f4 0x142bad920
// `dynamic atexit destructor for 'sEffectsListDisplaySecs''
namespace f4m_142bad930 {
// src: PC_PDB_2019 0x142a44d30: sEffectsListDisplaySecs. One definition, two functions: its dynamic initializer 0x142a44d30 and its atexit
// destructor 0x142bad930.
SettingT<GameSettingCollection> sEffectsListDisplaySecs("sEffectsListDisplaySecs", "secs");
}   // namespace f4m_142bad930

// @f4 0x142bad960
// `dynamic atexit destructor for 'sEffectsListDisplaySecsShort''
namespace f4m_142bad970 {
// src: PC_PDB_2019 0x142a44d90: sEffectsListDisplaySecsShort. One definition, two functions: its dynamic initializer 0x142a44d90 and its atexit
// destructor 0x142bad970.
SettingT<GameSettingCollection> sEffectsListDisplaySecsShort("sEffectsListDisplaySecsShort", "s");
}   // namespace f4m_142bad970

// @f4 0x142bad9a0
// `dynamic atexit destructor for 'sEjectTape''
namespace f4m_142bad9b0 {
// src: PC_PDB_2019 0x142a44df0: sEjectTape. One definition, two functions: its dynamic initializer 0x142a44df0 and its atexit
// destructor 0x142bad9b0.
SettingT<GameSettingCollection> sEjectTape("sEjectTape", "Eject Holotape");
}   // namespace f4m_142bad9b0

// @f4 0x142bad9e0
// `dynamic atexit destructor for 'sElven''
namespace f4m_142bad9f0 {
// src: PC_PDB_2019 0x142a44e50: sElven. One definition, two functions: its dynamic initializer 0x142a44e50 and its atexit
// destructor 0x142bad9f0.
SettingT<GameSettingCollection> sElven("sElven", "ELVEN");
}   // namespace f4m_142bad9f0

// @f4 0x142bada20
// `dynamic atexit destructor for 'sEmpty''
namespace f4m_142bada30 {
// src: PC_PDB_2019 0x142a44eb0: sEmpty. One definition, two functions: its dynamic initializer 0x142a44eb0 and its atexit
// destructor 0x142bada30.
SettingT<GameSettingCollection> sEmpty("sEmpty", "Empty");
}   // namespace f4m_142bada30

// @f4 0x142bada60
// `dynamic atexit destructor for 'sEnableHelp''
namespace f4m_142bada70 {
// src: PC_PDB_2019 0x142a44f10: sEnableHelp. One definition, two functions: its dynamic initializer 0x142a44f10 and its atexit
// destructor 0x142bada70.
SettingT<GameSettingCollection> sEnableHelp("sEnableHelp", "Enable Help");
}   // namespace f4m_142bada70

// @f4 0x142badaa0
// `dynamic atexit destructor for 'sEnchantArmorIncompatible''
namespace f4m_142badab0 {
// src: PC_PDB_2019 0x142a44f70: sEnchantArmorIncompatible. One definition, two functions: its dynamic initializer 0x142a44f70 and its atexit
// destructor 0x142badab0.
SettingT<GameSettingCollection> sEnchantArmorIncompatible("sEnchantArmorIncompatible", "Chosen enchantment cannot be applied to this item");
}   // namespace f4m_142badab0

// @f4 0x142badae0
// `dynamic atexit destructor for 'sEnchantDeconstructMenuDescription''
namespace f4m_142badaf0 {
// src: PC_PDB_2019 0x142a44fd0: sEnchantDeconstructMenuDescription. One definition, two functions: its dynamic initializer 0x142a44fd0 and its atexit
// destructor 0x142badaf0.
SettingT<GameSettingCollection> sEnchantDeconstructMenuDescription("sEnchantDeconstructMenuDescription", "Choose an item to destroy and learn its effects");
}   // namespace f4m_142badaf0

// @f4 0x142badb20
// `dynamic atexit destructor for 'sEnchantInsufficientCharge''
namespace f4m_142badb30 {
// src: PC_PDB_2019 0x142a45030: sEnchantInsufficientCharge. One definition, two functions: its dynamic initializer 0x142a45030 and its atexit
// destructor 0x142badb30.
SettingT<GameSettingCollection> sEnchantInsufficientCharge("sEnchantInsufficientCharge", "Insufficient charge for enchantment");
}   // namespace f4m_142badb30

// @f4 0x142badb60
// `dynamic atexit destructor for 'sEnchantItem''
namespace f4m_142badb70 {
// src: PC_PDB_2019 0x142a45090: sEnchantItem. One definition, two functions: its dynamic initializer 0x142a45090 and its atexit
// destructor 0x142badb70.
SettingT<GameSettingCollection> sEnchantItem("sEnchantItem", "Enchant item?");
}   // namespace f4m_142badb70

// @f4 0x142badba0
// `dynamic atexit destructor for 'sEnchantMenuDescription''
namespace f4m_142badbb0 {
// src: PC_PDB_2019 0x142a450f0: sEnchantMenuDescription. One definition, two functions: its dynamic initializer 0x142a450f0 and its atexit
// destructor 0x142badbb0.
SettingT<GameSettingCollection> sEnchantMenuDescription("sEnchantMenuDescription", "Choose an item to destroy and learn its Enchantment, or combine an Item, Enchantment, and Soul Gem to create magic items");
}   // namespace f4m_142badbb0

// @f4 0x142badbe0
// `dynamic atexit destructor for 'sEnchantMustChooseItems''
namespace f4m_142badbf0 {
// src: PC_PDB_2019 0x142a45150: sEnchantMustChooseItems. One definition, two functions: its dynamic initializer 0x142a45150 and its atexit
// destructor 0x142badbf0.
SettingT<GameSettingCollection> sEnchantMustChooseItems("sEnchantMustChooseItems", "Choose an item, enchantment, and soul gem");
}   // namespace f4m_142badbf0

// @f4 0x142badc20
// `dynamic atexit destructor for 'sEnchanting''
namespace f4m_142badc30 {
// src: PC_PDB_2019 0x142a451b0: sEnchanting. One definition, two functions: its dynamic initializer 0x142a451b0 and its atexit
// destructor 0x142badc30.
SettingT<GameSettingCollection> sEnchanting("sEnchanting", "Enchanting");
}   // namespace f4m_142badc30

// @f4 0x142badc60
// `dynamic atexit destructor for 'sEnchantment''
namespace f4m_142badc70 {
// src: PC_PDB_2019 0x142a45210: sEnchantment. One definition, two functions: its dynamic initializer 0x142a45210 and its atexit
// destructor 0x142badc70.
SettingT<GameSettingCollection> sEnchantment("sEnchantment", "Enchantment");
}   // namespace f4m_142badc70

// @f4 0x142badca0
// `dynamic atexit destructor for 'sEnchantmentKnown''
namespace f4m_142badcb0 {
// src: PC_PDB_2019 0x142a45270: sEnchantmentKnown. One definition, two functions: its dynamic initializer 0x142a45270 and its atexit
// destructor 0x142badcb0.
SettingT<GameSettingCollection> sEnchantmentKnown("sEnchantmentKnown", "The enchantment on this item is already known");
}   // namespace f4m_142badcb0

// @f4 0x142badce0
// `dynamic atexit destructor for 'sEnchantmentsLearned''
namespace f4m_142badcf0 {
// src: PC_PDB_2019 0x142a452d0: sEnchantmentsLearned. One definition, two functions: its dynamic initializer 0x142a452d0 and its atexit
// destructor 0x142badcf0.
SettingT<GameSettingCollection> sEnchantmentsLearned("sEnchantmentsLearned", "You learned the %s enchantment from destroying this item.");
}   // namespace f4m_142badcf0

// @f4 0x142badd20
// `dynamic atexit destructor for 'sEnterItemName''
namespace f4m_142badd30 {
// src: PC_PDB_2019 0x142a45330: sEnterItemName. One definition, two functions: its dynamic initializer 0x142a45330 and its atexit
// destructor 0x142badd30.
SettingT<GameSettingCollection> sEnterItemName("sEnterItemName", "Enter Item Name");
}   // namespace f4m_142badd30

// @f4 0x142badd60
// `dynamic atexit destructor for 'sEnterName''
namespace f4m_142badd70 {
// src: PC_PDB_2019 0x142a45390: sEnterName. One definition, two functions: its dynamic initializer 0x142a45390 and its atexit
// destructor 0x142badd70.
SettingT<GameSettingCollection> sEnterName("sEnterName", "Enter character name.");
}   // namespace f4m_142badd70

// @f4 0x142badda0
// `dynamic atexit destructor for 'sEnterNameGeneric''
namespace f4m_142baddb0 {
// src: PC_PDB_2019 0x142a453f0: sEnterNameGeneric. One definition, two functions: its dynamic initializer 0x142a453f0 and its atexit
// destructor 0x142baddb0.
SettingT<GameSettingCollection> sEnterNameGeneric("sEnterNameGeneric", "Enter name.");
}   // namespace f4m_142baddb0

// @f4 0x142badde0
// `dynamic atexit destructor for 'sEquipItemOnPlayer''
namespace f4m_142baddf0 {
// src: PC_PDB_2019 0x142a45450: sEquipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a45450 and its atexit
// destructor 0x142baddf0.
SettingT<GameSettingCollection> sEquipItemOnPlayer("sEquipItemOnPlayer", "was equipped.");
}   // namespace f4m_142baddf0

// @f4 0x142bade20
// `dynamic atexit destructor for 'sEssentialCharacterDown''
namespace f4m_142bade30 {
// src: PC_PDB_2019 0x142a454b0: sEssentialCharacterDown. One definition, two functions: its dynamic initializer 0x142a454b0 and its atexit
// destructor 0x142bade30.
SettingT<GameSettingCollection> sEssentialCharacterDown("sEssentialCharacterDown", "is unconscious.");
}   // namespace f4m_142bade30

// @f4 0x142bade60
// `dynamic atexit destructor for 'sExit''
namespace f4m_142bade70 {
// src: PC_PDB_2019 0x142a45510: sExit. One definition, two functions: its dynamic initializer 0x142a45510 and its atexit
// destructor 0x142bade70.
SettingT<GameSettingCollection> sExit("sExit", "Exit");
}   // namespace f4m_142bade70

// @f4 0x142badea0
// `dynamic atexit destructor for 'sExitWorkbenchMenu''
namespace f4m_142badeb0 {
// src: PC_PDB_2019 0x142a45570: sExitWorkbenchMenu. One definition, two functions: its dynamic initializer 0x142a45570 and its atexit
// destructor 0x142badeb0.
SettingT<GameSettingCollection> sExitWorkbenchMenu("sExitWorkbenchMenu", "Exit Workbench?");
}   // namespace f4m_142badeb0

// @f4 0x142badee0
// `dynamic atexit destructor for 'sExitsaveAbbrev''
namespace f4m_142badef0 {
// src: PC_PDB_2019 0x142a455d0: sExitsaveAbbrev. One definition, two functions: its dynamic initializer 0x142a455d0 and its atexit
// destructor 0x142badef0.
SettingT<GameSettingCollection> sExitsaveAbbrev("sExitsaveAbbrev", "EXIT");
}   // namespace f4m_142badef0

// @f4 0x142badf20
// `dynamic atexit destructor for 'sExpert''
namespace f4m_142badf30 {
// src: PC_PDB_2019 0x142a45630: sExpert. One definition, two functions: its dynamic initializer 0x142a45630 and its atexit
// destructor 0x142badf30.
SettingT<GameSettingCollection> sExpert("sExpert", "Expert");
}   // namespace f4m_142badf30

// @f4 0x142badf60
// `dynamic atexit destructor for 'sExpertDisplayName''
namespace f4m_142badf70 {
// src: PC_PDB_2019 0x142a45690: sExpertDisplayName. One definition, two functions: its dynamic initializer 0x142a45690 and its atexit
// destructor 0x142badf70.
SettingT<GameSettingCollection> sExpertDisplayName("sExpertDisplayName", "Expert");
}   // namespace f4m_142badf70

// @f4 0x142badfa0
// `dynamic atexit destructor for 'sFailedActivation''
namespace f4m_142badfb0 {
// src: PC_PDB_2019 0x142a456f0: sFailedActivation. One definition, two functions: its dynamic initializer 0x142a456f0 and its atexit
// destructor 0x142badfb0.
SettingT<GameSettingCollection> sFailedActivation("sFailedActivation", "This object cannot be activated right now.");
}   // namespace f4m_142badfb0

// @f4 0x142badfe0
// `dynamic atexit destructor for 'sFalmer''
namespace f4m_142badff0 {
// src: PC_PDB_2019 0x142a45750: sFalmer. One definition, two functions: its dynamic initializer 0x142a45750 and its atexit
// destructor 0x142badff0.
SettingT<GameSettingCollection> sFalmer("sFalmer", "FALMER");
}   // namespace f4m_142badff0

// @f4 0x142bae020
// `dynamic atexit destructor for 'sFastTravelNoTravelHealthDamage''
namespace f4m_142bae030 {
// src: PC_PDB_2019 0x142a457b0: sFastTravelNoTravelHealthDamage. One definition, two functions: its dynamic initializer 0x142a457b0 and its atexit
// destructor 0x142bae030.
SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage("sFastTravelNoTravelHealthDamage", "You can't fast travel while taking health damage");
}   // namespace f4m_142bae030

// @f4 0x142bae060
// `dynamic atexit destructor for 'sFatigueWarningString''
namespace f4m_142bae070 {
// src: PC_PDB_2019 0x142a45810: sFatigueWarningString. One definition, two functions: its dynamic initializer 0x142a45810 and its atexit
// destructor 0x142bae070.
SettingT<GameSettingCollection> sFatigueWarningString("sFatigueWarningString", "+FATIGUE");
}   // namespace f4m_142bae070

// @f4 0x142bae0a0
// `dynamic atexit destructor for 'sFavoriteComponents''
namespace f4m_142bae0b0 {
// src: PC_PDB_2019 0x142a45870: sFavoriteComponents. One definition, two functions: its dynamic initializer 0x142a45870 and its atexit
// destructor 0x142bae0b0.
SettingT<GameSettingCollection> sFavoriteComponents("sFavoriteComponents", "TAG FOR SEARCH");
}   // namespace f4m_142bae0b0

// @f4 0x142bae0e0
// `dynamic atexit destructor for 'sFavorites''
namespace f4m_142bae0f0 {
// src: PC_PDB_2019 0x142a458d0: sFavorites. One definition, two functions: its dynamic initializer 0x142a458d0 and its atexit
// destructor 0x142bae0f0.
SettingT<GameSettingCollection> sFavorites("sFavorites", "FAVORITES");
}   // namespace f4m_142bae0f0

// @f4 0x142bae120
// `dynamic atexit destructor for 'sFileNotFound''
namespace f4m_142bae130 {
// src: PC_PDB_2019 0x142a45930: sFileNotFound. One definition, two functions: its dynamic initializer 0x142a45930 and its atexit
// destructor 0x142bae130.
SettingT<GameSettingCollection> sFileNotFound("sFileNotFound", "File does not exist");
}   // namespace f4m_142bae130

// @f4 0x142bae160
// `dynamic atexit destructor for 'sFindingContentMessage''
namespace f4m_142bae170 {
// src: PC_PDB_2019 0x142a45990: sFindingContentMessage. One definition, two functions: its dynamic initializer 0x142a45990 and its atexit
// destructor 0x142bae170.
SettingT<GameSettingCollection> sFindingContentMessage("sFindingContentMessage", "Looking for content.  Please wait.");
}   // namespace f4m_142bae170

// @f4 0x142bae1a0
// `dynamic atexit destructor for 'sFood''
namespace f4m_142bae1b0 {
// src: PC_PDB_2019 0x142a459f0: sFood. One definition, two functions: its dynamic initializer 0x142a459f0 and its atexit
// destructor 0x142bae1b0.
SettingT<GameSettingCollection> sFood("sFood", "FOOD");
}   // namespace f4m_142bae1b0

// @f4 0x142bae1e0
// `dynamic atexit destructor for 'sFor''
namespace f4m_142bae1f0 {
// src: PC_PDB_2019 0x142a45a50: sFor. One definition, two functions: its dynamic initializer 0x142a45a50 and its atexit
// destructor 0x142bae1f0.
SettingT<GameSettingCollection> sFor("sFor", "for");
}   // namespace f4m_142bae1f0

// @f4 0x142bae220
// `dynamic atexit destructor for 'sFullHealth''
namespace f4m_142bae230 {
// src: PC_PDB_2019 0x142a45ab0: sFullHealth. One definition, two functions: its dynamic initializer 0x142a45ab0 and its atexit
// destructor 0x142bae230.
SettingT<GameSettingCollection> sFullHealth("sFullHealth", "You are already at full health.");
}   // namespace f4m_142bae230

// @f4 0x142bae260
// `dynamic atexit destructor for 'sFurnitureSleep''
namespace f4m_142bae270 {
// src: PC_PDB_2019 0x142a45b10: sFurnitureSleep. One definition, two functions: its dynamic initializer 0x142a45b10 and its atexit
// destructor 0x142bae270.
SettingT<GameSettingCollection> sFurnitureSleep("sFurnitureSleep", "Sleep");
}   // namespace f4m_142bae270

// @f4 0x142bae2a0
// `dynamic atexit destructor for 'sGlass''
namespace f4m_142bae2b0 {
// src: PC_PDB_2019 0x142a45b70: sGlass. One definition, two functions: its dynamic initializer 0x142a45b70 and its atexit
// destructor 0x142bae2b0.
SettingT<GameSettingCollection> sGlass("sGlass", "GLASS");
}   // namespace f4m_142bae2b0

// @f4 0x142bae2e0
// `dynamic atexit destructor for 'sGold''
namespace f4m_142bae2f0 {
// src: PC_PDB_2019 0x142a45bd0: sGold. One definition, two functions: its dynamic initializer 0x142a45bd0 and its atexit
// destructor 0x142bae2f0.
SettingT<GameSettingCollection> sGold("sGold", "gold");
}   // namespace f4m_142bae2f0

// @f4 0x142bae320
// `dynamic atexit destructor for 'sGotAwayWithStealing''
namespace f4m_142bae330 {
// src: PC_PDB_2019 0x142a45c30: sGotAwayWithStealing. One definition, two functions: its dynamic initializer 0x142a45c30 and its atexit
// destructor 0x142bae330.
SettingT<GameSettingCollection> sGotAwayWithStealing("sGotAwayWithStealing", "got away with stealing");
}   // namespace f4m_142bae330

// @f4 0x142bae360
// `dynamic atexit destructor for 'sHUDArmorRating''
namespace f4m_142bae370 {
// src: PC_PDB_2019 0x142a45c90: sHUDArmorRating. One definition, two functions: its dynamic initializer 0x142a45c90 and its atexit
// destructor 0x142bae370.
SettingT<GameSettingCollection> sHUDArmorRating("sHUDArmorRating", "ARMOR RATING");
}   // namespace f4m_142bae370

// @f4 0x142bae3a0
// `dynamic atexit destructor for 'sHUDCommandAssign''
namespace f4m_142bae3b0 {
// src: PC_PDB_2019 0x142a45cf0: sHUDCommandAssign. One definition, two functions: its dynamic initializer 0x142a45cf0 and its atexit
// destructor 0x142bae3b0.
SettingT<GameSettingCollection> sHUDCommandAssign("sHUDCommandAssign", "Assign");
}   // namespace f4m_142bae3b0

// @f4 0x142bae3e0
// `dynamic atexit destructor for 'sHUDCommandAttack''
namespace f4m_142bae3f0 {
// src: PC_PDB_2019 0x142a45d50: sHUDCommandAttack. One definition, two functions: its dynamic initializer 0x142a45d50 and its atexit
// destructor 0x142bae3f0.
SettingT<GameSettingCollection> sHUDCommandAttack("sHUDCommandAttack", "Attack");
}   // namespace f4m_142bae3f0

// @f4 0x142bae420
// `dynamic atexit destructor for 'sHUDCommandCall''
namespace f4m_142bae430 {
// src: PC_PDB_2019 0x142a45db0: sHUDCommandCall. One definition, two functions: its dynamic initializer 0x142a45db0 and its atexit
// destructor 0x142bae430.
SettingT<GameSettingCollection> sHUDCommandCall("sHUDCommandCall", "Command");
}   // namespace f4m_142bae430

// @f4 0x142bae460
// `dynamic atexit destructor for 'sHUDCommandDrink''
namespace f4m_142bae470 {
// src: PC_PDB_2019 0x142a45e10: sHUDCommandDrink. One definition, two functions: its dynamic initializer 0x142a45e10 and its atexit
// destructor 0x142bae470.
SettingT<GameSettingCollection> sHUDCommandDrink("sHUDCommandDrink", "Drink Water");
}   // namespace f4m_142bae470

// @f4 0x142bae4a0
// `dynamic atexit destructor for 'sHUDCommandEnter''
namespace f4m_142bae4b0 {
// src: PC_PDB_2019 0x142a45e70: sHUDCommandEnter. One definition, two functions: its dynamic initializer 0x142a45e70 and its atexit
// destructor 0x142bae4b0.
SettingT<GameSettingCollection> sHUDCommandEnter("sHUDCommandEnter", "Enter");
}   // namespace f4m_142bae4b0

// @f4 0x142bae4e0
// `dynamic atexit destructor for 'sHUDCommandFollow''
namespace f4m_142bae4f0 {
// src: PC_PDB_2019 0x142a45ed0: sHUDCommandFollow. One definition, two functions: its dynamic initializer 0x142a45ed0 and its atexit
// destructor 0x142bae4f0.
SettingT<GameSettingCollection> sHUDCommandFollow("sHUDCommandFollow", "Follow");
}   // namespace f4m_142bae4f0

// @f4 0x142bae520
// `dynamic atexit destructor for 'sHUDCommandHeal''
namespace f4m_142bae530 {
// src: PC_PDB_2019 0x142a45f30: sHUDCommandHeal. One definition, two functions: its dynamic initializer 0x142a45f30 and its atexit
// destructor 0x142bae530.
SettingT<GameSettingCollection> sHUDCommandHeal("sHUDCommandHeal", "Stimpak");
}   // namespace f4m_142bae530

// @f4 0x142bae560
// `dynamic atexit destructor for 'sHUDCommandInspect''
namespace f4m_142bae570 {
// src: PC_PDB_2019 0x142a45f90: sHUDCommandInspect. One definition, two functions: its dynamic initializer 0x142a45f90 and its atexit
// destructor 0x142bae570.
SettingT<GameSettingCollection> sHUDCommandInspect("sHUDCommandInspect", "Inspect");
}   // namespace f4m_142bae570

// @f4 0x142bae5a0
// `dynamic atexit destructor for 'sHUDCommandInspectChair''
namespace f4m_142bae5b0 {
// src: PC_PDB_2019 0x142a45ff0: sHUDCommandInspectChair. One definition, two functions: its dynamic initializer 0x142a45ff0 and its atexit
// destructor 0x142bae5b0.
SettingT<GameSettingCollection> sHUDCommandInspectChair("sHUDCommandInspectChair", "Sit");
}   // namespace f4m_142bae5b0

// @f4 0x142bae5e0
// `dynamic atexit destructor for 'sHUDCommandMove''
namespace f4m_142bae5f0 {
// src: PC_PDB_2019 0x142a46050: sHUDCommandMove. One definition, two functions: its dynamic initializer 0x142a46050 and its atexit
// destructor 0x142bae5f0.
SettingT<GameSettingCollection> sHUDCommandMove("sHUDCommandMove", "Go");
}   // namespace f4m_142bae5f0

// @f4 0x142bae620
// `dynamic atexit destructor for 'sHUDCommandRetrieve''
namespace f4m_142bae630 {
// src: PC_PDB_2019 0x142a460b0: sHUDCommandRetrieve. One definition, two functions: its dynamic initializer 0x142a460b0 and its atexit
// destructor 0x142bae630.
SettingT<GameSettingCollection> sHUDCommandRetrieve("sHUDCommandRetrieve", "Get");
}   // namespace f4m_142bae630

// @f4 0x142bae660
// `dynamic atexit destructor for 'sHUDCommandRide''
namespace f4m_142bae670 {
// src: PC_PDB_2019 0x142a46110: sHUDCommandRide. One definition, two functions: its dynamic initializer 0x142a46110 and its atexit
// destructor 0x142bae670.
SettingT<GameSettingCollection> sHUDCommandRide("sHUDCommandRide", "Ride");
}   // namespace f4m_142bae670

// @f4 0x142bae6a0
// `dynamic atexit destructor for 'sHUDCommandStay''
namespace f4m_142bae6b0 {
// src: PC_PDB_2019 0x142a46170: sHUDCommandStay. One definition, two functions: its dynamic initializer 0x142a46170 and its atexit
// destructor 0x142bae6b0.
SettingT<GameSettingCollection> sHUDCommandStay("sHUDCommandStay", "Stay");
}   // namespace f4m_142bae6b0

// @f4 0x142bae6e0
// `dynamic atexit destructor for 'sHUDCompleted''
namespace f4m_142bae6f0 {
// src: PC_PDB_2019 0x142a461d0: sHUDCompleted. One definition, two functions: its dynamic initializer 0x142a461d0 and its atexit
// destructor 0x142bae6f0.
SettingT<GameSettingCollection> sHUDCompleted("sHUDCompleted", "Completed");
}   // namespace f4m_142bae6f0

// @f4 0x142bae720
// `dynamic atexit destructor for 'sHUDDamage''
namespace f4m_142bae730 {
// src: PC_PDB_2019 0x142a46230: sHUDDamage. One definition, two functions: its dynamic initializer 0x142a46230 and its atexit
// destructor 0x142bae730.
SettingT<GameSettingCollection> sHUDDamage("sHUDDamage", "DAMAGE");
}   // namespace f4m_142bae730

// @f4 0x142bae760
// `dynamic atexit destructor for 'sHUDDrink''
namespace f4m_142bae770 {
// src: PC_PDB_2019 0x142a46290: sHUDDrink. One definition, two functions: its dynamic initializer 0x142a46290 and its atexit
// destructor 0x142bae770.
SettingT<GameSettingCollection> sHUDDrink("sHUDDrink", "WATER\nDRINK");
}   // namespace f4m_142bae770

// @f4 0x142bae7a0
// `dynamic atexit destructor for 'sHUDFailed''
namespace f4m_142bae7b0 {
// src: PC_PDB_2019 0x142a462f0: sHUDFailed. One definition, two functions: its dynamic initializer 0x142a462f0 and its atexit
// destructor 0x142bae7b0.
SettingT<GameSettingCollection> sHUDFailed("sHUDFailed", "Failed");
}   // namespace f4m_142bae7b0

// @f4 0x142bae7e0
// `dynamic atexit destructor for 'sHUDFailed_UpperCase''
namespace f4m_142bae7f0 {
// src: PC_PDB_2019 0x142a46350: sHUDFailed_UpperCase. One definition, two functions: its dynamic initializer 0x142a46350 and its atexit
// destructor 0x142bae7f0.
SettingT<GameSettingCollection> sHUDFailed_UpperCase("sHUDFailed_UpperCase", "FAILED");
}   // namespace f4m_142bae7f0

// @f4 0x142bae820
// `dynamic atexit destructor for 'sHUDLevelUp''
namespace f4m_142bae830 {
// src: PC_PDB_2019 0x142a463b0: sHUDLevelUp. One definition, two functions: its dynamic initializer 0x142a463b0 and its atexit
// destructor 0x142bae830.
SettingT<GameSettingCollection> sHUDLevelUp("sHUDLevelUp", "LEVEL UP!");
}   // namespace f4m_142bae830

// @f4 0x142bae860
// `dynamic atexit destructor for 'sHUDRads''
namespace f4m_142bae870 {
// src: PC_PDB_2019 0x142a46410: sHUDRads. One definition, two functions: its dynamic initializer 0x142a46410 and its atexit
// destructor 0x142bae870.
SettingT<GameSettingCollection> sHUDRads("sHUDRads", "RADS");
}   // namespace f4m_142bae870

// @f4 0x142bae8a0
// `dynamic atexit destructor for 'sHUDStarted''
namespace f4m_142bae8b0 {
// src: PC_PDB_2019 0x142a46470: sHUDStarted. One definition, two functions: its dynamic initializer 0x142a46470 and its atexit
// destructor 0x142bae8b0.
SettingT<GameSettingCollection> sHUDStarted("sHUDStarted", "Started");
}   // namespace f4m_142bae8b0

// @f4 0x142bae8e0
// `dynamic atexit destructor for 'sHUDXP''
namespace f4m_142bae8f0 {
// src: PC_PDB_2019 0x142a464d0: sHUDXP. One definition, two functions: its dynamic initializer 0x142a464d0 and its atexit
// destructor 0x142bae8f0.
SettingT<GameSettingCollection> sHUDXP("sHUDXP", "XP");
}   // namespace f4m_142bae8f0

// @f4 0x142bae920
// `dynamic atexit destructor for 'sHackingAccepted''
namespace f4m_142bae930 {
// src: PC_PDB_2019 0x142a46530: sHackingAccepted. One definition, two functions: its dynamic initializer 0x142a46530 and its atexit
// destructor 0x142bae930.
SettingT<GameSettingCollection> sHackingAccepted("sHackingAccepted", "Password Accepted.");
}   // namespace f4m_142bae930

// @f4 0x142bae960
// `dynamic atexit destructor for 'sHackingDudRemoved''
namespace f4m_142bae970 {
// src: PC_PDB_2019 0x142a46590: sHackingDudRemoved. One definition, two functions: its dynamic initializer 0x142a46590 and its atexit
// destructor 0x142bae970.
SettingT<GameSettingCollection> sHackingDudRemoved("sHackingDudRemoved", "Dud Removed");
}   // namespace f4m_142bae970

// @f4 0x142bae9a0
// `dynamic atexit destructor for 'sHackingError''
namespace f4m_142bae9b0 {
// src: PC_PDB_2019 0x142a465f0: sHackingError. One definition, two functions: its dynamic initializer 0x142a465f0 and its atexit
// destructor 0x142bae9b0.
SettingT<GameSettingCollection> sHackingError("sHackingError", "Error");
}   // namespace f4m_142bae9b0

// @f4 0x142bae9e0
// `dynamic atexit destructor for 'sHackingGateFail''
namespace f4m_142bae9f0 {
// src: PC_PDB_2019 0x142a46650: sHackingGateFail. One definition, two functions: its dynamic initializer 0x142a46650 and its atexit
// destructor 0x142bae9f0.
SettingT<GameSettingCollection> sHackingGateFail("sHackingGateFail", "Your intelligence is too low.");
}   // namespace f4m_142bae9f0

// @f4 0x142baea20
// `dynamic atexit destructor for 'sHackingKeyOnly''
namespace f4m_142baea30 {
// src: PC_PDB_2019 0x142a466b0: sHackingKeyOnly. One definition, two functions: its dynamic initializer 0x142a466b0 and its atexit
// destructor 0x142baea30.
SettingT<GameSettingCollection> sHackingKeyOnly("sHackingKeyOnly", "%s needed for terminal.");
}   // namespace f4m_142baea30

// @f4 0x142baea60
// `dynamic atexit destructor for 'sHackingLikeness''
namespace f4m_142baea70 {
// src: PC_PDB_2019 0x142a46710: sHackingLikeness. One definition, two functions: its dynamic initializer 0x142a46710 and its atexit
// destructor 0x142baea70.
SettingT<GameSettingCollection> sHackingLikeness("sHackingLikeness", "Likeness=%d");
}   // namespace f4m_142baea70

// @f4 0x142baeaa0
// `dynamic atexit destructor for 'sHackingLockout''
namespace f4m_142baeab0 {
// src: PC_PDB_2019 0x142a46770: sHackingLockout. One definition, two functions: its dynamic initializer 0x142a46770 and its atexit
// destructor 0x142baeab0.
SettingT<GameSettingCollection> sHackingLockout("sHackingLockout", "Init Lockout");
}   // namespace f4m_142baeab0

// @f4 0x142baeae0
// `dynamic atexit destructor for 'sHackingRejected''
namespace f4m_142baeaf0 {
// src: PC_PDB_2019 0x142a467d0: sHackingRejected. One definition, two functions: its dynamic initializer 0x142a467d0 and its atexit
// destructor 0x142baeaf0.
SettingT<GameSettingCollection> sHackingRejected("sHackingRejected", "Entry denied");
}   // namespace f4m_142baeaf0

// @f4 0x142baeb20
// `dynamic atexit destructor for 'sHackingTriesReset''
namespace f4m_142baeb30 {
// src: PC_PDB_2019 0x142a46830: sHackingTriesReset. One definition, two functions: its dynamic initializer 0x142a46830 and its atexit
// destructor 0x142baeb30.
SettingT<GameSettingCollection> sHackingTriesReset("sHackingTriesReset", "Tries Reset");
}   // namespace f4m_142baeb30

// @f4 0x142baeb60
// `dynamic atexit destructor for 'sHairColor0''
namespace f4m_142baeb70 {
// src: PC_PDB_2019 0x142a46890: sHairColor0. One definition, two functions: its dynamic initializer 0x142a46890 and its atexit
// destructor 0x142baeb70.
SettingT<GameSettingCollection> sHairColor0("sHairColor0", "sHairColor0");
}   // namespace f4m_142baeb70

// @f4 0x142baeba0
// `dynamic atexit destructor for 'sHairColor10''
namespace f4m_142baebb0 {
// src: PC_PDB_2019 0x142a468f0: sHairColor10. One definition, two functions: its dynamic initializer 0x142a468f0 and its atexit
// destructor 0x142baebb0.
SettingT<GameSettingCollection> sHairColor10("sHairColor10", "sHairColor10");
}   // namespace f4m_142baebb0

// @f4 0x142baebe0
// `dynamic atexit destructor for 'sHairColor11''
namespace f4m_142baebf0 {
// src: PC_PDB_2019 0x142a46950: sHairColor11. One definition, two functions: its dynamic initializer 0x142a46950 and its atexit
// destructor 0x142baebf0.
SettingT<GameSettingCollection> sHairColor11("sHairColor11", "sHairColor11");
}   // namespace f4m_142baebf0

// @f4 0x142baec20
// `dynamic atexit destructor for 'sHairColor12''
namespace f4m_142baec30 {
// src: PC_PDB_2019 0x142a469b0: sHairColor12. One definition, two functions: its dynamic initializer 0x142a469b0 and its atexit
// destructor 0x142baec30.
SettingT<GameSettingCollection> sHairColor12("sHairColor12", "sHairColor12");
}   // namespace f4m_142baec30

// @f4 0x142baec60
// `dynamic atexit destructor for 'sHairColor13''
namespace f4m_142baec70 {
// src: PC_PDB_2019 0x142a46a10: sHairColor13. One definition, two functions: its dynamic initializer 0x142a46a10 and its atexit
// destructor 0x142baec70.
SettingT<GameSettingCollection> sHairColor13("sHairColor13", "sHairColor13");
}   // namespace f4m_142baec70

// @f4 0x142baeca0
// `dynamic atexit destructor for 'sHairColor14''
namespace f4m_142baecb0 {
// src: PC_PDB_2019 0x142a46a70: sHairColor14. One definition, two functions: its dynamic initializer 0x142a46a70 and its atexit
// destructor 0x142baecb0.
SettingT<GameSettingCollection> sHairColor14("sHairColor14", "sHairColor14");
}   // namespace f4m_142baecb0

// @f4 0x142baece0
// `dynamic atexit destructor for 'sHairColor15''
namespace f4m_142baecf0 {
// src: PC_PDB_2019 0x142a46ad0: sHairColor15. One definition, two functions: its dynamic initializer 0x142a46ad0 and its atexit
// destructor 0x142baecf0.
SettingT<GameSettingCollection> sHairColor15("sHairColor15", "sHairColor15");
}   // namespace f4m_142baecf0

// @f4 0x142baed20
// `dynamic atexit destructor for 'sHairColor1''
namespace f4m_142baed30 {
// src: PC_PDB_2019 0x142a46b30: sHairColor1. One definition, two functions: its dynamic initializer 0x142a46b30 and its atexit
// destructor 0x142baed30.
SettingT<GameSettingCollection> sHairColor1("sHairColor1", "sHairColor1");
}   // namespace f4m_142baed30

// @f4 0x142baed60
// `dynamic atexit destructor for 'sHairColor2''
namespace f4m_142baed70 {
// src: PC_PDB_2019 0x142a46b90: sHairColor2. One definition, two functions: its dynamic initializer 0x142a46b90 and its atexit
// destructor 0x142baed70.
SettingT<GameSettingCollection> sHairColor2("sHairColor2", "sHairColor2");
}   // namespace f4m_142baed70

// @f4 0x142baeda0
// `dynamic atexit destructor for 'sHairColor3''
namespace f4m_142baedb0 {
// src: PC_PDB_2019 0x142a46bf0: sHairColor3. One definition, two functions: its dynamic initializer 0x142a46bf0 and its atexit
// destructor 0x142baedb0.
SettingT<GameSettingCollection> sHairColor3("sHairColor3", "sHairColor3");
}   // namespace f4m_142baedb0

// @f4 0x142baede0
// `dynamic atexit destructor for 'sHairColor4''
namespace f4m_142baedf0 {
// src: PC_PDB_2019 0x142a46c50: sHairColor4. One definition, two functions: its dynamic initializer 0x142a46c50 and its atexit
// destructor 0x142baedf0.
SettingT<GameSettingCollection> sHairColor4("sHairColor4", "sHairColor4");
}   // namespace f4m_142baedf0

// @f4 0x142baee20
// `dynamic atexit destructor for 'sHairColor5''
namespace f4m_142baee30 {
// src: PC_PDB_2019 0x142a46cb0: sHairColor5. One definition, two functions: its dynamic initializer 0x142a46cb0 and its atexit
// destructor 0x142baee30.
SettingT<GameSettingCollection> sHairColor5("sHairColor5", "sHairColor5");
}   // namespace f4m_142baee30

// @f4 0x142baee60
// `dynamic atexit destructor for 'sHairColor6''
namespace f4m_142baee70 {
// src: PC_PDB_2019 0x142a46d10: sHairColor6. One definition, two functions: its dynamic initializer 0x142a46d10 and its atexit
// destructor 0x142baee70.
SettingT<GameSettingCollection> sHairColor6("sHairColor6", "sHairColor6");
}   // namespace f4m_142baee70

// @f4 0x142baeea0
// `dynamic atexit destructor for 'sHairColor7''
namespace f4m_142baeeb0 {
// src: PC_PDB_2019 0x142a46d70: sHairColor7. One definition, two functions: its dynamic initializer 0x142a46d70 and its atexit
// destructor 0x142baeeb0.
SettingT<GameSettingCollection> sHairColor7("sHairColor7", "sHairColor7");
}   // namespace f4m_142baeeb0

// @f4 0x142baeee0
// `dynamic atexit destructor for 'sHairColor8''
namespace f4m_142baeef0 {
// src: PC_PDB_2019 0x142a46dd0: sHairColor8. One definition, two functions: its dynamic initializer 0x142a46dd0 and its atexit
// destructor 0x142baeef0.
SettingT<GameSettingCollection> sHairColor8("sHairColor8", "sHairColor8");
}   // namespace f4m_142baeef0

// @f4 0x142baef20
// `dynamic atexit destructor for 'sHairColor9''
namespace f4m_142baef30 {
// src: PC_PDB_2019 0x142a46e30: sHairColor9. One definition, two functions: its dynamic initializer 0x142a46e30 and its atexit
// destructor 0x142baef30.
SettingT<GameSettingCollection> sHairColor9("sHairColor9", "sHairColor9");
}   // namespace f4m_142baef30

// @f4 0x142baef60
// `dynamic atexit destructor for 'sHarvest''
namespace f4m_142baef70 {
// src: PC_PDB_2019 0x142a46e90: sHarvest. One definition, two functions: its dynamic initializer 0x142a46e90 and its atexit
// destructor 0x142baef70.
SettingT<GameSettingCollection> sHarvest("sHarvest", "Harvest");
}   // namespace f4m_142baef70

// @f4 0x142baefa0
// `dynamic atexit destructor for 'sHealth''
namespace f4m_142baefb0 {
// src: PC_PDB_2019 0x142a46ef0: sHealth. One definition, two functions: its dynamic initializer 0x142a46ef0 and its atexit
// destructor 0x142baefb0.
SettingT<GameSettingCollection> sHealth("sHealth", "HP");
}   // namespace f4m_142baefb0

// @f4 0x142baefe0
// `dynamic atexit destructor for 'sHeavyArmorNoJump''
namespace f4m_142baeff0 {
// src: PC_PDB_2019 0x142a46f50: sHeavyArmorNoJump. One definition, two functions: its dynamic initializer 0x142a46f50 and its atexit
// destructor 0x142baeff0.
SettingT<GameSettingCollection> sHeavyArmorNoJump("sHeavyArmorNoJump", "Your heavy armor prevents you from jumping.");
}   // namespace f4m_142baeff0

// @f4 0x142baf020
// `dynamic atexit destructor for 'sHeavyArmorSink''
namespace f4m_142baf030 {
// src: PC_PDB_2019 0x142a46fb0: sHeavyArmorSink. One definition, two functions: its dynamic initializer 0x142a46fb0 and its atexit
// destructor 0x142baf030.
SettingT<GameSettingCollection> sHeavyArmorSink("sHeavyArmorSink", "Your heavy armor is causing you to sink.");
}   // namespace f4m_142baf030

// @f4 0x142baf060
// `dynamic atexit destructor for 'sHide''
namespace f4m_142baf070 {
// src: PC_PDB_2019 0x142a47010: sHide. One definition, two functions: its dynamic initializer 0x142a47010 and its atexit
// destructor 0x142baf070.
SettingT<GameSettingCollection> sHide("sHide", "HIDE");
}   // namespace f4m_142baf070

// @f4 0x142baf0a0
// `dynamic atexit destructor for 'sHigh''
namespace f4m_142baf0b0 {
// src: PC_PDB_2019 0x142a47070: sHigh. One definition, two functions: its dynamic initializer 0x142a47070 and its atexit
// destructor 0x142baf0b0.
SettingT<GameSettingCollection> sHigh("sHigh", "High");
}   // namespace f4m_142baf0b0

// @f4 0x142baf0e0
// `dynamic atexit destructor for 'sHolotape''
namespace f4m_142baf0f0 {
// src: PC_PDB_2019 0x142a470d0: sHolotape. One definition, two functions: its dynamic initializer 0x142a470d0 and its atexit
// destructor 0x142baf0f0.
SettingT<GameSettingCollection> sHolotape("sHolotape", "Holotape");
}   // namespace f4m_142baf0f0

// @f4 0x142baf120
// `dynamic atexit destructor for 'sIllusion''
namespace f4m_142baf130 {
// src: PC_PDB_2019 0x142a47130: sIllusion. One definition, two functions: its dynamic initializer 0x142a47130 and its atexit
// destructor 0x142baf130.
SettingT<GameSettingCollection> sIllusion("sIllusion", "ILLUSION");
}   // namespace f4m_142baf130

// @f4 0x142baf160
// `dynamic atexit destructor for 'sImmortalModeDeath''
namespace f4m_142baf170 {
// src: PC_PDB_2019 0x142a47190: sImmortalModeDeath. One definition, two functions: its dynamic initializer 0x142a47190 and its atexit
// destructor 0x142baf170.
SettingT<GameSettingCollection> sImmortalModeDeath("sImmortalModeDeath", "Player would have died.");
}   // namespace f4m_142baf170

// @f4 0x142baf1a0
// `dynamic atexit destructor for 'sImperial''
namespace f4m_142baf1b0 {
// src: PC_PDB_2019 0x142a471f0: sImperial. One definition, two functions: its dynamic initializer 0x142a471f0 and its atexit
// destructor 0x142baf1b0.
SettingT<GameSettingCollection> sImperial("sImperial", "IMPERIAL");
}   // namespace f4m_142baf1b0

// @f4 0x142baf1e0
// `dynamic atexit destructor for 'sImpossibleLock''
namespace f4m_142baf1f0 {
// src: PC_PDB_2019 0x142a47250: sImpossibleLock. One definition, two functions: its dynamic initializer 0x142a47250 and its atexit
// destructor 0x142baf1f0.
SettingT<GameSettingCollection> sImpossibleLock("sImpossibleLock", "This lock cannot be picked. It requires a key to open.");
}   // namespace f4m_142baf1f0

// @f4 0x142baf220
// `dynamic atexit destructor for 'sImprovement''
namespace f4m_142baf230 {
// src: PC_PDB_2019 0x142a472b0: sImprovement. One definition, two functions: its dynamic initializer 0x142a472b0 and its atexit
// destructor 0x142baf230.
SettingT<GameSettingCollection> sImprovement("sImprovement", "Improvement");
}   // namespace f4m_142baf230

// @f4 0x142baf260
// `dynamic atexit destructor for 'sInaccessible''
namespace f4m_142baf270 {
// src: PC_PDB_2019 0x142a47310: sInaccessible. One definition, two functions: its dynamic initializer 0x142a47310 and its atexit
// destructor 0x142baf270.
SettingT<GameSettingCollection> sInaccessible("sInaccessible", "[INACCESSIBLE]");
}   // namespace f4m_142baf270

// @f4 0x142baf2a0
// `dynamic atexit destructor for 'sIngredient''
namespace f4m_142baf2b0 {
// src: PC_PDB_2019 0x142a47370: sIngredient. One definition, two functions: its dynamic initializer 0x142a47370 and its atexit
// destructor 0x142baf2b0.
SettingT<GameSettingCollection> sIngredient("sIngredient", "Ingredient");
}   // namespace f4m_142baf2b0

// @f4 0x142baf2e0
// `dynamic atexit destructor for 'sIngredientFail''
namespace f4m_142baf2f0 {
// src: PC_PDB_2019 0x142a473d0: sIngredientFail. One definition, two functions: its dynamic initializer 0x142a473d0 and its atexit
// destructor 0x142baf2f0.
SettingT<GameSettingCollection> sIngredientFail("sIngredientFail", " Ingredient had no effect.");
}   // namespace f4m_142baf2f0

// @f4 0x142baf320
// `dynamic atexit destructor for 'sIngredients''
namespace f4m_142baf330 {
// src: PC_PDB_2019 0x142a47430: sIngredients. One definition, two functions: its dynamic initializer 0x142a47430 and its atexit
// destructor 0x142baf330.
SettingT<GameSettingCollection> sIngredients("sIngredients", "INGREDIENTS");
}   // namespace f4m_142baf330

// @f4 0x142baf360
// `dynamic atexit destructor for 'sInsufficientGoldToTrain''
namespace f4m_142baf370 {
// src: PC_PDB_2019 0x142a47490: sInsufficientGoldToTrain. One definition, two functions: its dynamic initializer 0x142a47490 and its atexit
// destructor 0x142baf370.
SettingT<GameSettingCollection> sInsufficientGoldToTrain("sInsufficientGoldToTrain", "You have insufficient gold to train.");
}   // namespace f4m_142baf370

// @f4 0x142baf3a0
// `dynamic atexit destructor for 'sInvalidPickpocket''
namespace f4m_142baf3b0 {
// src: PC_PDB_2019 0x142a474f0: sInvalidPickpocket. One definition, two functions: its dynamic initializer 0x142a474f0 and its atexit
// destructor 0x142baf3b0.
SettingT<GameSettingCollection> sInvalidPickpocket("sInvalidPickpocket", "You cannot place items in a container while pickpocketing.");
}   // namespace f4m_142baf3b0

// @f4 0x142baf3e0
// `dynamic atexit destructor for 'sInventoryPlayerArmor''
namespace f4m_142baf3f0 {
// src: PC_PDB_2019 0x142a47550: sInventoryPlayerArmor. One definition, two functions: its dynamic initializer 0x142a47550 and its atexit
// destructor 0x142baf3f0.
SettingT<GameSettingCollection> sInventoryPlayerArmor("sInventoryPlayerArmor", "DR");
}   // namespace f4m_142baf3f0

// @f4 0x142baf420
// `dynamic atexit destructor for 'sInventoryPlayerDamage''
namespace f4m_142baf430 {
// src: PC_PDB_2019 0x142a475b0: sInventoryPlayerDamage. One definition, two functions: its dynamic initializer 0x142a475b0 and its atexit
// destructor 0x142baf430.
SettingT<GameSettingCollection> sInventoryPlayerDamage("sInventoryPlayerDamage", "Damage");
}   // namespace f4m_142baf430

// @f4 0x142baf460
// `dynamic atexit destructor for 'sInventoryPlayerMoney''
namespace f4m_142baf470 {
// src: PC_PDB_2019 0x142a47610: sInventoryPlayerMoney. One definition, two functions: its dynamic initializer 0x142a47610 and its atexit
// destructor 0x142baf470.
SettingT<GameSettingCollection> sInventoryPlayerMoney("sInventoryPlayerMoney", "Caps");
}   // namespace f4m_142baf470

// @f4 0x142baf4a0
// `dynamic atexit destructor for 'sInventoryPlayerMoneySingularLabel''
namespace f4m_142baf4b0 {
// src: PC_PDB_2019 0x142a47670: sInventoryPlayerMoneySingularLabel. One definition, two functions: its dynamic initializer 0x142a47670 and its atexit
// destructor 0x142baf4b0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularLabel("sInventoryPlayerMoneySingularLabel", "cap");
}   // namespace f4m_142baf4b0

// @f4 0x142baf4e0
// `dynamic atexit destructor for 'sInventoryPlayerMoneySingularList''
namespace f4m_142baf4f0 {
// src: PC_PDB_2019 0x142a476d0: sInventoryPlayerMoneySingularList. One definition, two functions: its dynamic initializer 0x142a476d0 and its atexit
// destructor 0x142baf4f0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularList("sInventoryPlayerMoneySingularList", "Bottle Cap");
}   // namespace f4m_142baf4f0

// @f4 0x142baf520
// `dynamic atexit destructor for 'sInventoryPlayerWeight''
namespace f4m_142baf530 {
// src: PC_PDB_2019 0x142a47730: sInventoryPlayerWeight. One definition, two functions: its dynamic initializer 0x142a47730 and its atexit
// destructor 0x142baf530.
SettingT<GameSettingCollection> sInventoryPlayerWeight("sInventoryPlayerWeight", "Weight");
}   // namespace f4m_142baf530

// @f4 0x142baf560
// `dynamic atexit destructor for 'sInvestConfirm''
namespace f4m_142baf570 {
// src: PC_PDB_2019 0x142a47790: sInvestConfirm. One definition, two functions: its dynamic initializer 0x142a47790 and its atexit
// destructor 0x142baf570.
SettingT<GameSettingCollection> sInvestConfirm("sInvestConfirm", "Invest %u caps?");
}   // namespace f4m_142baf570

// @f4 0x142baf5a0
// `dynamic atexit destructor for 'sInvestedInStore''
namespace f4m_142baf5b0 {
// src: PC_PDB_2019 0x142a477f0: sInvestedInStore. One definition, two functions: its dynamic initializer 0x142a477f0 and its atexit
// destructor 0x142baf5b0.
SettingT<GameSettingCollection> sInvestedInStore("sInvestedInStore", "You've invested in this store.");
}   // namespace f4m_142baf5b0

// @f4 0x142baf5e0
// `dynamic atexit destructor for 'sIron''
namespace f4m_142baf5f0 {
// src: PC_PDB_2019 0x142a47850: sIron. One definition, two functions: its dynamic initializer 0x142a47850 and its atexit
// destructor 0x142baf5f0.
SettingT<GameSettingCollection> sIron("sIron", "IRON");
}   // namespace f4m_142baf5f0

// @f4 0x142baf620
// `dynamic atexit destructor for 'sItem''
namespace f4m_142baf630 {
// src: PC_PDB_2019 0x142a478b0: sItem. One definition, two functions: its dynamic initializer 0x142a478b0 and its atexit
// destructor 0x142baf630.
SettingT<GameSettingCollection> sItem("sItem", "Item");
}   // namespace f4m_142baf630

// @f4 0x142baf660
// `dynamic atexit destructor for 'sItemCardACC''
namespace f4m_142baf670 {
// src: PC_PDB_2019 0x142a47910: sItemCardACC. One definition, two functions: its dynamic initializer 0x142a47910 and its atexit
// destructor 0x142baf670.
SettingT<GameSettingCollection> sItemCardACC("sItemCardACC", "acc");
}   // namespace f4m_142baf670

// @f4 0x142baf6a0
// `dynamic atexit destructor for 'sItemCardAMMO''
namespace f4m_142baf6b0 {
// src: PC_PDB_2019 0x142a47970: sItemCardAMMO. One definition, two functions: its dynamic initializer 0x142a47970 and its atexit
// destructor 0x142baf6b0.
SettingT<GameSettingCollection> sItemCardAMMO("sItemCardAMMO", "ammo");
}   // namespace f4m_142baf6b0

// @f4 0x142baf6e0
// `dynamic atexit destructor for 'sItemCardAR''
namespace f4m_142baf6f0 {
// src: PC_PDB_2019 0x142a479d0: sItemCardAR. One definition, two functions: its dynamic initializer 0x142a479d0 and its atexit
// destructor 0x142baf6f0.
SettingT<GameSettingCollection> sItemCardAR("sItemCardAR", "dr");
}   // namespace f4m_142baf6f0

// @f4 0x142baf720
// `dynamic atexit destructor for 'sItemCardCND''
namespace f4m_142baf730 {
// src: PC_PDB_2019 0x142a47a30: sItemCardCND. One definition, two functions: its dynamic initializer 0x142a47a30 and its atexit
// destructor 0x142baf730.
SettingT<GameSettingCollection> sItemCardCND("sItemCardCND", "cnd");
}   // namespace f4m_142baf730

// @f4 0x142baf760
// `dynamic atexit destructor for 'sItemCardCarryWt''
namespace f4m_142baf770 {
// src: PC_PDB_2019 0x142a47a90: sItemCardCarryWt. One definition, two functions: its dynamic initializer 0x142a47a90 and its atexit
// destructor 0x142baf770.
SettingT<GameSettingCollection> sItemCardCarryWt("sItemCardCarryWt", "Carry Weight");
}   // namespace f4m_142baf770

// @f4 0x142baf7a0
// `dynamic atexit destructor for 'sItemCardCharge''
namespace f4m_142baf7b0 {
// src: PC_PDB_2019 0x142a47af0: sItemCardCharge. One definition, two functions: its dynamic initializer 0x142a47af0 and its atexit
// destructor 0x142baf7b0.
SettingT<GameSettingCollection> sItemCardCharge("sItemCardCharge", "charge");
}   // namespace f4m_142baf7b0

// @f4 0x142baf7e0
// `dynamic atexit destructor for 'sItemCardDMG''
namespace f4m_142baf7f0 {
// src: PC_PDB_2019 0x142a47b50: sItemCardDMG. One definition, two functions: its dynamic initializer 0x142a47b50 and its atexit
// destructor 0x142baf7f0.
SettingT<GameSettingCollection> sItemCardDMG("sItemCardDMG", "dmg");
}   // namespace f4m_142baf7f0

// @f4 0x142baf820
// `dynamic atexit destructor for 'sItemCardDR''
namespace f4m_142baf830 {
// src: PC_PDB_2019 0x142a47bb0: sItemCardDR. One definition, two functions: its dynamic initializer 0x142a47bb0 and its atexit
// destructor 0x142baf830.
SettingT<GameSettingCollection> sItemCardDR("sItemCardDR", "dr");
}   // namespace f4m_142baf830

// @f4 0x142baf860
// `dynamic atexit destructor for 'sItemCardMax''
namespace f4m_142baf870 {
// src: PC_PDB_2019 0x142a47c10: sItemCardMax. One definition, two functions: its dynamic initializer 0x142a47c10 and its atexit
// destructor 0x142baf870.
SettingT<GameSettingCollection> sItemCardMax("sItemCardMax", "Max %s");
}   // namespace f4m_142baf870

// @f4 0x142baf8a0
// `dynamic atexit destructor for 'sItemCardRNG''
namespace f4m_142baf8b0 {
// src: PC_PDB_2019 0x142a47c70: sItemCardRNG. One definition, two functions: its dynamic initializer 0x142a47c70 and its atexit
// destructor 0x142baf8b0.
SettingT<GameSettingCollection> sItemCardRNG("sItemCardRNG", "rng");
}   // namespace f4m_142baf8b0

// @f4 0x142baf8e0
// `dynamic atexit destructor for 'sItemCardROF''
namespace f4m_142baf8f0 {
// src: PC_PDB_2019 0x142a47cd0: sItemCardROF. One definition, two functions: its dynamic initializer 0x142a47cd0 and its atexit
// destructor 0x142baf8f0.
SettingT<GameSettingCollection> sItemCardROF("sItemCardROF", "ROF");
}   // namespace f4m_142baf8f0

// @f4 0x142baf920
// `dynamic atexit destructor for 'sItemCardStolen''
namespace f4m_142baf930 {
// src: PC_PDB_2019 0x142a47d30: sItemCardStolen. One definition, two functions: its dynamic initializer 0x142a47d30 and its atexit
// destructor 0x142baf930.
SettingT<GameSettingCollection> sItemCardStolen("sItemCardStolen", "stolen");
}   // namespace f4m_142baf930

// @f4 0x142baf960
// `dynamic atexit destructor for 'sItemCardVAL''
namespace f4m_142baf970 {
// src: PC_PDB_2019 0x142a47d90: sItemCardVAL. One definition, two functions: its dynamic initializer 0x142a47d90 and its atexit
// destructor 0x142baf970.
SettingT<GameSettingCollection> sItemCardVAL("sItemCardVAL", "val");
}   // namespace f4m_142baf970

// @f4 0x142baf9a0
// `dynamic atexit destructor for 'sItemCardWT''
namespace f4m_142baf9b0 {
// src: PC_PDB_2019 0x142a47df0: sItemCardWT. One definition, two functions: its dynamic initializer 0x142a47df0 and its atexit
// destructor 0x142baf9b0.
SettingT<GameSettingCollection> sItemCardWT("sItemCardWT", "wt");
}   // namespace f4m_142baf9b0

// @f4 0x142baf9e0
// `dynamic atexit destructor for 'sItemTooExpensive''
namespace f4m_142baf9f0 {
// src: PC_PDB_2019 0x142a47e50: sItemTooExpensive. One definition, two functions: its dynamic initializer 0x142a47e50 and its atexit
// destructor 0x142baf9f0.
SettingT<GameSettingCollection> sItemTooExpensive("sItemTooExpensive", "You don't have enough gold.");
}   // namespace f4m_142baf9f0

// @f4 0x142bafa20
// `dynamic atexit destructor for 'sItemTooHeavy''
namespace f4m_142bafa30 {
// src: PC_PDB_2019 0x142a47eb0: sItemTooHeavy. One definition, two functions: its dynamic initializer 0x142a47eb0 and its atexit
// destructor 0x142bafa30.
SettingT<GameSettingCollection> sItemTooHeavy("sItemTooHeavy", "The item is too heavy to carry.");
}   // namespace f4m_142bafa30

// @f4 0x142bafa60
// `dynamic atexit destructor for 'sJewelry''
namespace f4m_142bafa70 {
// src: PC_PDB_2019 0x142a47f10: sJewelry. One definition, two functions: its dynamic initializer 0x142a47f10 and its atexit
// destructor 0x142bafa70.
SettingT<GameSettingCollection> sJewelry("sJewelry", "JEWELRY");
}   // namespace f4m_142bafa70

// @f4 0x142bafaa0
// `dynamic atexit destructor for 'sJourneyman''
namespace f4m_142bafab0 {
// src: PC_PDB_2019 0x142a47f70: sJourneyman. One definition, two functions: its dynamic initializer 0x142a47f70 and its atexit
// destructor 0x142bafab0.
SettingT<GameSettingCollection> sJourneyman("sJourneyman", "Journeyman");
}   // namespace f4m_142bafab0

// @f4 0x142bafae0
// `dynamic atexit destructor for 'sJourneymanDisplayName''
namespace f4m_142bafaf0 {
// src: PC_PDB_2019 0x142a47fd0: sJourneymanDisplayName. One definition, two functions: its dynamic initializer 0x142a47fd0 and its atexit
// destructor 0x142bafaf0.
SettingT<GameSettingCollection> sJourneymanDisplayName("sJourneymanDisplayName", "Journeyman");
}   // namespace f4m_142bafaf0

// @f4 0x142bafb20
// `dynamic atexit destructor for 'sJunk''
namespace f4m_142bafb30 {
// src: PC_PDB_2019 0x142a48030: sJunk. One definition, two functions: its dynamic initializer 0x142a48030 and its atexit
// destructor 0x142bafb30.
SettingT<GameSettingCollection> sJunk("sJunk", "Junk");
}   // namespace f4m_142bafb30

// @f4 0x142bafb60
// `dynamic atexit destructor for 'sKeys''
namespace f4m_142bafb70 {
// src: PC_PDB_2019 0x142a48090: sKeys. One definition, two functions: its dynamic initializer 0x142a48090 and its atexit
// destructor 0x142bafb70.
SettingT<GameSettingCollection> sKeys("sKeys", "KEYS");
}   // namespace f4m_142bafb70

// @f4 0x142bafba0
// `dynamic atexit destructor for 'sKinectAllyTooFarToTrade''
namespace f4m_142bafbb0 {
// src: PC_PDB_2019 0x142a480f0: sKinectAllyTooFarToTrade. One definition, two functions: its dynamic initializer 0x142a480f0 and its atexit
// destructor 0x142bafbb0.
SettingT<GameSettingCollection> sKinectAllyTooFarToTrade("sKinectAllyTooFarToTrade", "Your follower is too far to trade with.");
}   // namespace f4m_142bafbb0

// @f4 0x142bafbe0
// `dynamic atexit destructor for 'sKinectCantInit''
namespace f4m_142bafbf0 {
// src: PC_PDB_2019 0x142a48150: sKinectCantInit. One definition, two functions: its dynamic initializer 0x142a48150 and its atexit
// destructor 0x142bafbf0.
SettingT<GameSettingCollection> sKinectCantInit("sKinectCantInit", "The Kinect Sensor has failed to initialize. Voice commands have been disabled. Ensure that your Kinect Sensor is connected and updated.");
}   // namespace f4m_142bafbf0

// @f4 0x142bafc20
// `dynamic atexit destructor for 'sKinectNotCalibrated''
namespace f4m_142bafc30 {
// src: PC_PDB_2019 0x142a481b0: sKinectNotCalibrated. One definition, two functions: its dynamic initializer 0x142a481b0 and its atexit
// destructor 0x142bafc30.
SettingT<GameSettingCollection> sKinectNotCalibrated("sKinectNotCalibrated", "Your Kinect Sensor has not been calibrated. Voice commands have been disabled. Please use the Kinect Tuner to calibrate your Kinect Sensor.");
}   // namespace f4m_142bafc30

// @f4 0x142bafc60
// `dynamic atexit destructor for 'sKnownEffects''
namespace f4m_142bafc70 {
// src: PC_PDB_2019 0x142a48210: sKnownEffects. One definition, two functions: its dynamic initializer 0x142a48210 and its atexit
// destructor 0x142bafc70.
SettingT<GameSettingCollection> sKnownEffects("sKnownEffects", "Known Effects");
}   // namespace f4m_142bafc70

// @f4 0x142bafca0
// `dynamic atexit destructor for 'sLackRequiredPerkToImproveMagical''
namespace f4m_142bafcb0 {
// src: PC_PDB_2019 0x142a48270: sLackRequiredPerkToImproveMagical. One definition, two functions: its dynamic initializer 0x142a48270 and its atexit
// destructor 0x142bafcb0.
SettingT<GameSettingCollection> sLackRequiredPerkToImproveMagical("sLackRequiredPerkToImproveMagical", "You lack the perk to improve magical items");
}   // namespace f4m_142bafcb0

// @f4 0x142bafce0
// `dynamic atexit destructor for 'sLackRequiredPerksToImprove''
namespace f4m_142bafcf0 {
// src: PC_PDB_2019 0x142a482d0: sLackRequiredPerksToImprove. One definition, two functions: its dynamic initializer 0x142a482d0 and its atexit
// destructor 0x142bafcf0.
SettingT<GameSettingCollection> sLackRequiredPerksToImprove("sLackRequiredPerksToImprove", "You lack the required perks to improve this item");
}   // namespace f4m_142bafcf0

// @f4 0x142bafd20
// `dynamic atexit destructor for 'sLackRequiredSkillToImprove''
namespace f4m_142bafd30 {
// src: PC_PDB_2019 0x142a48330: sLackRequiredSkillToImprove. One definition, two functions: its dynamic initializer 0x142a48330 and its atexit
// destructor 0x142bafd30.
SettingT<GameSettingCollection> sLackRequiredSkillToImprove("sLackRequiredSkillToImprove", "You lack the required skill to improve this item");
}   // namespace f4m_142bafd30

// @f4 0x142bafd60
// `dynamic atexit destructor for 'sLackRequiredToCreate''
namespace f4m_142bafd70 {
// src: PC_PDB_2019 0x142a48390: sLackRequiredToCreate. One definition, two functions: its dynamic initializer 0x142a48390 and its atexit
// destructor 0x142bafd70.
SettingT<GameSettingCollection> sLackRequiredToCreate("sLackRequiredToCreate", "You lack the required components to create this item");
}   // namespace f4m_142bafd70

// @f4 0x142bafda0
// `dynamic atexit destructor for 'sLackRequiredToImprove''
namespace f4m_142bafdb0 {
// src: PC_PDB_2019 0x142a483f0: sLackRequiredToImprove. One definition, two functions: its dynamic initializer 0x142a483f0 and its atexit
// destructor 0x142bafdb0.
SettingT<GameSettingCollection> sLackRequiredToImprove("sLackRequiredToImprove", "You lack the required components to improve this item");
}   // namespace f4m_142bafdb0

// @f4 0x142bafde0
// `dynamic atexit destructor for 'sLarge''
namespace f4m_142bafdf0 {
// src: PC_PDB_2019 0x142a48450: sLarge. One definition, two functions: its dynamic initializer 0x142a48450 and its atexit
// destructor 0x142bafdf0.
SettingT<GameSettingCollection> sLarge("sLarge", "Large");
}   // namespace f4m_142bafdf0

// @f4 0x142bafe20
// `dynamic atexit destructor for 'sLearn''
namespace f4m_142bafe30 {
// src: PC_PDB_2019 0x142a484b0: sLearn. One definition, two functions: its dynamic initializer 0x142a484b0 and its atexit
// destructor 0x142bafe30.
SettingT<GameSettingCollection> sLearn("sLearn", "Learn");
}   // namespace f4m_142bafe30

// @f4 0x142bafe60
// `dynamic atexit destructor for 'sLearningEnchantments''
namespace f4m_142bafe70 {
// src: PC_PDB_2019 0x142a48510: sLearningEnchantments. One definition, two functions: its dynamic initializer 0x142a48510 and its atexit
// destructor 0x142bafe70.
SettingT<GameSettingCollection> sLearningEnchantments("sLearningEnchantments", "Learning Enchantments");
}   // namespace f4m_142bafe70

// @f4 0x142bafea0
// `dynamic atexit destructor for 'sLeather''
namespace f4m_142bafeb0 {
// src: PC_PDB_2019 0x142a48570: sLeather. One definition, two functions: its dynamic initializer 0x142a48570 and its atexit
// destructor 0x142bafeb0.
SettingT<GameSettingCollection> sLeather("sLeather", "LEATHER");
}   // namespace f4m_142bafeb0

// @f4 0x142bafee0
// `dynamic atexit destructor for 'sLevelAbbrev''
namespace f4m_142bafef0 {
// src: PC_PDB_2019 0x142a485d0: sLevelAbbrev. One definition, two functions: its dynamic initializer 0x142a485d0 and its atexit
// destructor 0x142bafef0.
SettingT<GameSettingCollection> sLevelAbbrev("sLevelAbbrev", "Level");
}   // namespace f4m_142bafef0

// @f4 0x142baff20
// `dynamic atexit destructor for 'sLevelProgress''
namespace f4m_142baff30 {
// src: PC_PDB_2019 0x142a48630: sLevelProgress. One definition, two functions: its dynamic initializer 0x142a48630 and its atexit
// destructor 0x142baff30.
SettingT<GameSettingCollection> sLevelProgress("sLevelProgress", "Level Progress");
}   // namespace f4m_142baff30

// @f4 0x142baff60
// `dynamic atexit destructor for 'sLevelUpAvailable''
namespace f4m_142baff70 {
// src: PC_PDB_2019 0x142a48690: sLevelUpAvailable. One definition, two functions: its dynamic initializer 0x142a48690 and its atexit
// destructor 0x142baff70.
SettingT<GameSettingCollection> sLevelUpAvailable("sLevelUpAvailable", "Open the Perks menu to level up.");
}   // namespace f4m_142baff70

// @f4 0x142baffa0
// `dynamic atexit destructor for 'sLevelUpPromptText''
namespace f4m_142baffb0 {
// src: PC_PDB_2019 0x142a486f0: sLevelUpPromptText. One definition, two functions: its dynamic initializer 0x142a486f0 and its atexit
// destructor 0x142baffb0.
SettingT<GameSettingCollection> sLevelUpPromptText("sLevelUpPromptText", "Hold [Pipboy] to open Perks menu.");
}   // namespace f4m_142baffb0

// @f4 0x142baffe0
// `dynamic atexit destructor for 'sLoadFromMainMenu''
namespace f4m_142bafff0 {
// src: PC_PDB_2019 0x142a48750: sLoadFromMainMenu. One definition, two functions: its dynamic initializer 0x142a48750 and its atexit
// destructor 0x142bafff0.
SettingT<GameSettingCollection> sLoadFromMainMenu("sLoadFromMainMenu", "Are you sure you want to load this game?");
}   // namespace f4m_142bafff0

// @f4 0x142bb0020
// `dynamic atexit destructor for 'sLoadWhilePlaying''
namespace f4m_142bb0030 {
// src: PC_PDB_2019 0x142a487b0: sLoadWhilePlaying. One definition, two functions: its dynamic initializer 0x142a487b0 and its atexit
// destructor 0x142bb0030.
SettingT<GameSettingCollection> sLoadWhilePlaying("sLoadWhilePlaying", "Are you sure you want to load this game?  All unsaved progress will be lost.");
}   // namespace f4m_142bb0030

// @f4 0x142bb0060
// `dynamic atexit destructor for 'sLoading''
namespace f4m_142bb0070 {
// src: PC_PDB_2019 0x142a48810: sLoading. One definition, two functions: its dynamic initializer 0x142a48810 and its atexit
// destructor 0x142bb0070.
SettingT<GameSettingCollection> sLoading("sLoading", "Loading...");
}   // namespace f4m_142bb0070

// @f4 0x142bb00a0
// `dynamic atexit destructor for 'sLoadingArea''
namespace f4m_142bb00b0 {
// src: PC_PDB_2019 0x142a48870: sLoadingArea. One definition, two functions: its dynamic initializer 0x142a48870 and its atexit
// destructor 0x142bb00b0.
SettingT<GameSettingCollection> sLoadingArea("sLoadingArea", "Loading area...");
}   // namespace f4m_142bb00b0

// @f4 0x142bb00e0
// `dynamic atexit destructor for 'sLoadingContentMessage''
namespace f4m_142bb00f0 {
// src: PC_PDB_2019 0x142a488d0: sLoadingContentMessage. One definition, two functions: its dynamic initializer 0x142a488d0 and its atexit
// destructor 0x142bb00f0.
SettingT<GameSettingCollection> sLoadingContentMessage("sLoadingContentMessage", "Loading extra content. Please wait.");
}   // namespace f4m_142bb00f0

// @f4 0x142bb0120
// `dynamic atexit destructor for 'sLockBroken''
namespace f4m_142bb0130 {
// src: PC_PDB_2019 0x142a48930: sLockBroken. One definition, two functions: its dynamic initializer 0x142a48930 and its atexit
// destructor 0x142bb0130.
SettingT<GameSettingCollection> sLockBroken("sLockBroken", "The lock has been broken.");
}   // namespace f4m_142bb0130

// @f4 0x142bb0160
// `dynamic atexit destructor for 'sLocked''
namespace f4m_142bb0170 {
// src: PC_PDB_2019 0x142a48990: sLocked. One definition, two functions: its dynamic initializer 0x142a48990 and its atexit
// destructor 0x142bb0170.
SettingT<GameSettingCollection> sLocked("sLocked", "Locked");
}   // namespace f4m_142bb0170

// @f4 0x142bb01a0
// `dynamic atexit destructor for 'sLockpickInsufficientPerks''
namespace f4m_142bb01b0 {
// src: PC_PDB_2019 0x142a489f0: sLockpickInsufficientPerks. One definition, two functions: its dynamic initializer 0x142a489f0 and its atexit
// destructor 0x142bb01b0.
SettingT<GameSettingCollection> sLockpickInsufficientPerks("sLockpickInsufficientPerks", "You lack the required perk to pick this lock.");
}   // namespace f4m_142bb01b0

// @f4 0x142bb01e0
// `dynamic atexit destructor for 'sLockpickingCaught''
namespace f4m_142bb01f0 {
// src: PC_PDB_2019 0x142a48a50: sLockpickingCaught. One definition, two functions: its dynamic initializer 0x142a48a50 and its atexit
// destructor 0x142bb01f0.
SettingT<GameSettingCollection> sLockpickingCaught("sLockpickingCaught", "You've been caught lockpicking. The owner is now hostile.");
}   // namespace f4m_142bb01f0

// @f4 0x142bb0220
// `dynamic atexit destructor for 'sLostController''
namespace f4m_142bb0230 {
// src: PC_PDB_2019 0x142a48ab0: sLostController. One definition, two functions: its dynamic initializer 0x142a48ab0 and its atexit
// destructor 0x142bb0230.
SettingT<GameSettingCollection> sLostController("sLostController", "The controller has been disconnected. Click OK to use the Keyboard/Mouse, or reconnect the controller and press the A Button.");
}   // namespace f4m_142bb0230

// @f4 0x142bb0260
// `dynamic atexit destructor for 'sLow''
namespace f4m_142bb0270 {
// src: PC_PDB_2019 0x142a48b10: sLow. One definition, two functions: its dynamic initializer 0x142a48b10 and its atexit
// destructor 0x142bb0270.
SettingT<GameSettingCollection> sLow("sLow", "Low");
}   // namespace f4m_142bb0270

// @f4 0x142bb02a0
// `dynamic atexit destructor for 'sMagicEffectNotApplied''
namespace f4m_142bb02b0 {
// src: PC_PDB_2019 0x142a48b70: sMagicEffectNotApplied. One definition, two functions: its dynamic initializer 0x142a48b70 and its atexit
// destructor 0x142bb02b0.
SettingT<GameSettingCollection> sMagicEffectNotApplied("sMagicEffectNotApplied", "%s is immune to %s.");
}   // namespace f4m_142bb02b0

// @f4 0x142bb02e0
// `dynamic atexit destructor for 'sMagicEffectResisted''
namespace f4m_142bb02f0 {
// src: PC_PDB_2019 0x142a48bd0: sMagicEffectResisted. One definition, two functions: its dynamic initializer 0x142a48bd0 and its atexit
// destructor 0x142bb02f0.
SettingT<GameSettingCollection> sMagicEffectResisted("sMagicEffectResisted", "%s is too powerful for %s.");
}   // namespace f4m_142bb02f0

// @f4 0x142bb0320
// `dynamic atexit destructor for 'sMagicEnhanceWeaponNoWeapon''
namespace f4m_142bb0330 {
// src: PC_PDB_2019 0x142a48c30: sMagicEnhanceWeaponNoWeapon. One definition, two functions: its dynamic initializer 0x142a48c30 and its atexit
// destructor 0x142bb0330.
SettingT<GameSettingCollection> sMagicEnhanceWeaponNoWeapon("sMagicEnhanceWeaponNoWeapon", "You must have a weapon drawn.");
}   // namespace f4m_142bb0330

// @f4 0x142bb0360
// `dynamic atexit destructor for 'sMagicEnhanceWeaponWeaponEnchanted''
namespace f4m_142bb0370 {
// src: PC_PDB_2019 0x142a48c90: sMagicEnhanceWeaponWeaponEnchanted. One definition, two functions: its dynamic initializer 0x142a48c90 and its atexit
// destructor 0x142bb0370.
SettingT<GameSettingCollection> sMagicEnhanceWeaponWeaponEnchanted("sMagicEnhanceWeaponWeaponEnchanted", "Your current weapon is already enchanted.");
}   // namespace f4m_142bb0370

// @f4 0x142bb03a0
// `dynamic atexit destructor for 'sMagnitudeIsLevelText''
namespace f4m_142bb03b0 {
// src: PC_PDB_2019 0x142a48cf0: sMagnitudeIsLevelText. One definition, two functions: its dynamic initializer 0x142a48cf0 and its atexit
// destructor 0x142bb03b0.
SettingT<GameSettingCollection> sMagnitudeIsLevelText("sMagnitudeIsLevelText", "Target Level");
}   // namespace f4m_142bb03b0

// @f4 0x142bb03e0
// `dynamic atexit destructor for 'sMagnitudeText''
namespace f4m_142bb03f0 {
// src: PC_PDB_2019 0x142a48d50: sMagnitudeText. One definition, two functions: its dynamic initializer 0x142a48d50 and its atexit
// destructor 0x142bb03f0.
SettingT<GameSettingCollection> sMagnitudeText("sMagnitudeText", "Magnitude");
}   // namespace f4m_142bb03f0

// @f4 0x142bb0420
// `dynamic atexit destructor for 'sMapMarkerAdded''
namespace f4m_142bb0430 {
// src: PC_PDB_2019 0x142a48db0: sMapMarkerAdded. One definition, two functions: its dynamic initializer 0x142a48db0 and its atexit
// destructor 0x142bb0430.
SettingT<GameSettingCollection> sMapMarkerAdded("sMapMarkerAdded", "Map marker added.");
}   // namespace f4m_142bb0430

// @f4 0x142bb0460
// `dynamic atexit destructor for 'sMaster''
namespace f4m_142bb0470 {
// src: PC_PDB_2019 0x142a48e10: sMaster. One definition, two functions: its dynamic initializer 0x142a48e10 and its atexit
// destructor 0x142bb0470.
SettingT<GameSettingCollection> sMaster("sMaster", "Master");
}   // namespace f4m_142bb0470

// @f4 0x142bb04a0
// `dynamic atexit destructor for 'sMasterDisplayName''
namespace f4m_142bb04b0 {
// src: PC_PDB_2019 0x142a48e70: sMasterDisplayName. One definition, two functions: its dynamic initializer 0x142a48e70 and its atexit
// destructor 0x142bb04b0.
SettingT<GameSettingCollection> sMasterDisplayName("sMasterDisplayName", "Master");
}   // namespace f4m_142bb04b0

// @f4 0x142bb04e0
// `dynamic atexit destructor for 'sMedium''
namespace f4m_142bb04f0 {
// src: PC_PDB_2019 0x142a48ed0: sMedium. One definition, two functions: its dynamic initializer 0x142a48ed0 and its atexit
// destructor 0x142bb04f0.
SettingT<GameSettingCollection> sMedium("sMedium", "Medium");
}   // namespace f4m_142bb04f0

// @f4 0x142bb0520
// `dynamic atexit destructor for 'sMenuDispalyDayAbbreviation''
namespace f4m_142bb0530 {
// src: PC_PDB_2019 0x142a48f30: sMenuDispalyDayAbbreviation. One definition, two functions: its dynamic initializer 0x142a48f30 and its atexit
// destructor 0x142bb0530.
SettingT<GameSettingCollection> sMenuDispalyDayAbbreviation("sMenuDispalyDayAbbreviation", "d");
}   // namespace f4m_142bb0530

// @f4 0x142bb0560
// `dynamic atexit destructor for 'sMenuDispalyDays''
namespace f4m_142bb0570 {
// src: PC_PDB_2019 0x142a48f90: sMenuDispalyDays. One definition, two functions: its dynamic initializer 0x142a48f90 and its atexit
// destructor 0x142bb0570.
SettingT<GameSettingCollection> sMenuDispalyDays("sMenuDispalyDays", " days");
}   // namespace f4m_142bb0570

// @f4 0x142bb05a0
// `dynamic atexit destructor for 'sMenuDispalyHourAbbreviation''
namespace f4m_142bb05b0 {
// src: PC_PDB_2019 0x142a48ff0: sMenuDispalyHourAbbreviation. One definition, two functions: its dynamic initializer 0x142a48ff0 and its atexit
// destructor 0x142bb05b0.
SettingT<GameSettingCollection> sMenuDispalyHourAbbreviation("sMenuDispalyHourAbbreviation", "h");
}   // namespace f4m_142bb05b0

// @f4 0x142bb05e0
// `dynamic atexit destructor for 'sMenuDispalyHours''
namespace f4m_142bb05f0 {
// src: PC_PDB_2019 0x142a49050: sMenuDispalyHours. One definition, two functions: its dynamic initializer 0x142a49050 and its atexit
// destructor 0x142bb05f0.
SettingT<GameSettingCollection> sMenuDispalyHours("sMenuDispalyHours", " hours");
}   // namespace f4m_142bb05f0

// @f4 0x142bb0620
// `dynamic atexit destructor for 'sMenuDispalyMinuteAbbreviation''
namespace f4m_142bb0630 {
// src: PC_PDB_2019 0x142a490b0: sMenuDispalyMinuteAbbreviation. One definition, two functions: its dynamic initializer 0x142a490b0 and its atexit
// destructor 0x142bb0630.
SettingT<GameSettingCollection> sMenuDispalyMinuteAbbreviation("sMenuDispalyMinuteAbbreviation", "m");
}   // namespace f4m_142bb0630

// @f4 0x142bb0660
// `dynamic atexit destructor for 'sMenuDispalyMinutes''
namespace f4m_142bb0670 {
// src: PC_PDB_2019 0x142a49110: sMenuDispalyMinutes. One definition, two functions: its dynamic initializer 0x142a49110 and its atexit
// destructor 0x142bb0670.
SettingT<GameSettingCollection> sMenuDispalyMinutes("sMenuDispalyMinutes", " minutes");
}   // namespace f4m_142bb0670

// @f4 0x142bb06a0
// `dynamic atexit destructor for 'sMenuDisplayAutosaveName''
namespace f4m_142bb06b0 {
// src: PC_PDB_2019 0x142a49170: sMenuDisplayAutosaveName. One definition, two functions: its dynamic initializer 0x142a49170 and its atexit
// destructor 0x142bb06b0.
SettingT<GameSettingCollection> sMenuDisplayAutosaveName("sMenuDisplayAutosaveName", "Autosave");
}   // namespace f4m_142bb06b0

// @f4 0x142bb06e0
// `dynamic atexit destructor for 'sMenuDisplayDayString''
namespace f4m_142bb06f0 {
// src: PC_PDB_2019 0x142a491d0: sMenuDisplayDayString. One definition, two functions: its dynamic initializer 0x142a491d0 and its atexit
// destructor 0x142bb06f0.
SettingT<GameSettingCollection> sMenuDisplayDayString("sMenuDisplayDayString", "Day");
}   // namespace f4m_142bb06f0

// @f4 0x142bb0720
// `dynamic atexit destructor for 'sMenuDisplayExitsaveName''
namespace f4m_142bb0730 {
// src: PC_PDB_2019 0x142a49230: sMenuDisplayExitsaveName. One definition, two functions: its dynamic initializer 0x142a49230 and its atexit
// destructor 0x142bb0730.
SettingT<GameSettingCollection> sMenuDisplayExitsaveName("sMenuDisplayExitsaveName", "Exitsave");
}   // namespace f4m_142bb0730

// @f4 0x142bb0760
// `dynamic atexit destructor for 'sMenuDisplayLevelString''
namespace f4m_142bb0770 {
// src: PC_PDB_2019 0x142a49290: sMenuDisplayLevelString. One definition, two functions: its dynamic initializer 0x142a49290 and its atexit
// destructor 0x142bb0770.
SettingT<GameSettingCollection> sMenuDisplayLevelString("sMenuDisplayLevelString", "Level");
}   // namespace f4m_142bb0770

// @f4 0x142bb07a0
// `dynamic atexit destructor for 'sMenuDisplayNewSave''
namespace f4m_142bb07b0 {
// src: PC_PDB_2019 0x142a492f0: sMenuDisplayNewSave. One definition, two functions: its dynamic initializer 0x142a492f0 and its atexit
// destructor 0x142bb07b0.
SettingT<GameSettingCollection> sMenuDisplayNewSave("sMenuDisplayNewSave", "New Save");
}   // namespace f4m_142bb07b0

// @f4 0x142bb07e0
// `dynamic atexit destructor for 'sMenuDisplayNoSaves''
namespace f4m_142bb07f0 {
// src: PC_PDB_2019 0x142a49350: sMenuDisplayNoSaves. One definition, two functions: its dynamic initializer 0x142a49350 and its atexit
// destructor 0x142bb07f0.
SettingT<GameSettingCollection> sMenuDisplayNoSaves("sMenuDisplayNoSaves", "No saved games.");
}   // namespace f4m_142bb07f0

// @f4 0x142bb0820
// `dynamic atexit destructor for 'sMenuDisplayPlayTime''
namespace f4m_142bb0830 {
// src: PC_PDB_2019 0x142a493b0: sMenuDisplayPlayTime. One definition, two functions: its dynamic initializer 0x142a493b0 and its atexit
// destructor 0x142bb0830.
SettingT<GameSettingCollection> sMenuDisplayPlayTime("sMenuDisplayPlayTime", "Play Time");
}   // namespace f4m_142bb0830

// @f4 0x142bb0860
// `dynamic atexit destructor for 'sMenuDisplayQuicksaveName''
namespace f4m_142bb0870 {
// src: PC_PDB_2019 0x142a49410: sMenuDisplayQuicksaveName. One definition, two functions: its dynamic initializer 0x142a49410 and its atexit
// destructor 0x142bb0870.
SettingT<GameSettingCollection> sMenuDisplayQuicksaveName("sMenuDisplayQuicksaveName", "Quicksave");
}   // namespace f4m_142bb0870

// @f4 0x142bb08a0
// `dynamic atexit destructor for 'sMenuDisplaySave''
namespace f4m_142bb08b0 {
// src: PC_PDB_2019 0x142a49470: sMenuDisplaySave. One definition, two functions: its dynamic initializer 0x142a49470 and its atexit
// destructor 0x142bb08b0.
SettingT<GameSettingCollection> sMenuDisplaySave("sMenuDisplaySave", "Save");
}   // namespace f4m_142bb08b0

// @f4 0x142bb08e0
// `dynamic atexit destructor for 'sMenuDisplayShortXBoxSaveMessage''
namespace f4m_142bb08f0 {
// src: PC_PDB_2019 0x142a494d0: sMenuDisplayShortXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a494d0 and its atexit
// destructor 0x142bb08f0.
SettingT<GameSettingCollection> sMenuDisplayShortXBoxSaveMessage("sMenuDisplayShortXBoxSaveMessage", "Saving...");
}   // namespace f4m_142bb08f0

// @f4 0x142bb0920
// `dynamic atexit destructor for 'sMenuDisplayUnknownLocationString''
namespace f4m_142bb0930 {
// src: PC_PDB_2019 0x142a49530: sMenuDisplayUnknownLocationString. One definition, two functions: its dynamic initializer 0x142a49530 and its atexit
// destructor 0x142bb0930.
SettingT<GameSettingCollection> sMenuDisplayUnknownLocationString("sMenuDisplayUnknownLocationString", "Unknown Location");
}   // namespace f4m_142bb0930

// @f4 0x142bb0960
// `dynamic atexit destructor for 'sMenuDisplayXBoxSaveMessage''
namespace f4m_142bb0970 {
// src: PC_PDB_2019 0x142a49590: sMenuDisplayXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a49590 and its atexit
// destructor 0x142bb0970.
SettingT<GameSettingCollection> sMenuDisplayXBoxSaveMessage("sMenuDisplayXBoxSaveMessage", "Saving content. Please don't turn off your console.");
}   // namespace f4m_142bb0970

// @f4 0x142bb09a0
// `dynamic atexit destructor for 'sMisc''
namespace f4m_142bb09b0 {
// src: PC_PDB_2019 0x142a495f0: sMisc. One definition, two functions: its dynamic initializer 0x142a495f0 and its atexit
// destructor 0x142bb09b0.
SettingT<GameSettingCollection> sMisc("sMisc", "MISC");
}   // namespace f4m_142bb09b0

// @f4 0x142bb09e0
// `dynamic atexit destructor for 'sMiscConstantEffect''
namespace f4m_142bb09f0 {
// src: PC_PDB_2019 0x142a49650: sMiscConstantEffect. One definition, two functions: its dynamic initializer 0x142a49650 and its atexit
// destructor 0x142bb09f0.
SettingT<GameSettingCollection> sMiscConstantEffect("sMiscConstantEffect", "Constant Effect");
}   // namespace f4m_142bb09f0

// @f4 0x142bb0a20
// `dynamic atexit destructor for 'sMiscPlayerDeadLoadOption''
namespace f4m_142bb0a30 {
// src: PC_PDB_2019 0x142a496b0: sMiscPlayerDeadLoadOption. One definition, two functions: its dynamic initializer 0x142a496b0 and its atexit
// destructor 0x142bb0a30.
SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption("sMiscPlayerDeadLoadOption", "Reload");
}   // namespace f4m_142bb0a30

// @f4 0x142bb0a60
// `dynamic atexit destructor for 'sMiscPlayerDeadMenuOption''
namespace f4m_142bb0a70 {
// src: PC_PDB_2019 0x142a49710: sMiscPlayerDeadMenuOption. One definition, two functions: its dynamic initializer 0x142a49710 and its atexit
// destructor 0x142bb0a70.
SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption("sMiscPlayerDeadMenuOption", "Main Menu");
}   // namespace f4m_142bb0a70

// @f4 0x142bb0aa0
// `dynamic atexit destructor for 'sMiscPlayerDeadMessage''
namespace f4m_142bb0ab0 {
// src: PC_PDB_2019 0x142a49770: sMiscPlayerDeadMessage. One definition, two functions: its dynamic initializer 0x142a49770 and its atexit
// destructor 0x142bb0ab0.
SettingT<GameSettingCollection> sMiscPlayerDeadMessage("sMiscPlayerDeadMessage", "Reloading the most recent save game");
}   // namespace f4m_142bb0ab0

// @f4 0x142bb0ae0
// `dynamic atexit destructor for 'sMiscQuestDescription''
namespace f4m_142bb0af0 {
// src: PC_PDB_2019 0x142a497d0: sMiscQuestDescription. One definition, two functions: its dynamic initializer 0x142a497d0 and its atexit
// destructor 0x142bb0af0.
SettingT<GameSettingCollection> sMiscQuestDescription("sMiscQuestDescription", "Miscellaneous quests!");
}   // namespace f4m_142bb0af0

// @f4 0x142bb0b20
// `dynamic atexit destructor for 'sMiscQuestName''
namespace f4m_142bb0b30 {
// src: PC_PDB_2019 0x142a49830: sMiscQuestName. One definition, two functions: its dynamic initializer 0x142a49830 and its atexit
// destructor 0x142bb0b30.
SettingT<GameSettingCollection> sMiscQuestName("sMiscQuestName", "Miscellaneous");
}   // namespace f4m_142bb0b30

// @f4 0x142bb0b60
// `dynamic atexit destructor for 'sMiscUnknownEffect''
namespace f4m_142bb0b70 {
// src: PC_PDB_2019 0x142a49890: sMiscUnknownEffect. One definition, two functions: its dynamic initializer 0x142a49890 and its atexit
// destructor 0x142bb0b70.
SettingT<GameSettingCollection> sMiscUnknownEffect("sMiscUnknownEffect", "(Unknown Effect)");
}   // namespace f4m_142bb0b70

// @f4 0x142bb0ba0
// `dynamic atexit destructor for 'sMissingImage''
namespace f4m_142bb0bb0 {
// src: PC_PDB_2019 0x142a498f0: sMissingImage. One definition, two functions: its dynamic initializer 0x142a498f0 and its atexit
// destructor 0x142bb0bb0.
SettingT<GameSettingCollection> sMissingImage("sMissingImage", "Data\\Textures\\Interface\\Shared\\missing_image.dds");
}   // namespace f4m_142bb0bb0

// @f4 0x142bb0be0
// `dynamic atexit destructor for 'sMissingName''
namespace f4m_142bb0bf0 {
// src: PC_PDB_2019 0x142a49950: sMissingName. One definition, two functions: its dynamic initializer 0x142a49950 and its atexit
// destructor 0x142bb0bf0.
SettingT<GameSettingCollection> sMissingName("sMissingName", "[Missing Name]");
}   // namespace f4m_142bb0bf0

// @f4 0x142bb0c20
// `dynamic atexit destructor for 'sModMenuCannotBuild''
namespace f4m_142bb0c30 {
// src: PC_PDB_2019 0x142a499b0: sModMenuCannotBuild. One definition, two functions: its dynamic initializer 0x142a499b0 and its atexit
// destructor 0x142bb0c30.
SettingT<GameSettingCollection> sModMenuCannotBuild("sModMenuCannotBuild", "Requirements not met.");
}   // namespace f4m_142bb0c30

// @f4 0x142bb0c60
// `dynamic atexit destructor for 'sModMenuCannotDetach''
namespace f4m_142bb0c70 {
// src: PC_PDB_2019 0x142a49a10: sModMenuCannotDetach. One definition, two functions: its dynamic initializer 0x142a49a10 and its atexit
// destructor 0x142bb0c70.
SettingT<GameSettingCollection> sModMenuCannotDetach("sModMenuCannotDetach", "Mod cannot be detached.");
}   // namespace f4m_142bb0c70

// @f4 0x142bb0ca0
// `dynamic atexit destructor for 'sModMenuNoArmorToMod''
namespace f4m_142bb0cb0 {
// src: PC_PDB_2019 0x142a49a70: sModMenuNoArmorToMod. One definition, two functions: its dynamic initializer 0x142a49a70 and its atexit
// destructor 0x142bb0cb0.
SettingT<GameSettingCollection> sModMenuNoArmorToMod("sModMenuNoArmorToMod", "You have no armor to modify.");
}   // namespace f4m_142bb0cb0

// @f4 0x142bb0ce0
// `dynamic atexit destructor for 'sModMenuNoPowerArmorToMod''
namespace f4m_142bb0cf0 {
// src: PC_PDB_2019 0x142a49ad0: sModMenuNoPowerArmorToMod. One definition, two functions: its dynamic initializer 0x142a49ad0 and its atexit
// destructor 0x142bb0cf0.
SettingT<GameSettingCollection> sModMenuNoPowerArmorToMod("sModMenuNoPowerArmorToMod", "No pieces equipped on Power Armor to modify.");
}   // namespace f4m_142bb0cf0

// @f4 0x142bb0d20
// `dynamic atexit destructor for 'sModMenuNoWeaponsToMod''
namespace f4m_142bb0d30 {
// src: PC_PDB_2019 0x142a49b30: sModMenuNoWeaponsToMod. One definition, two functions: its dynamic initializer 0x142a49b30 and its atexit
// destructor 0x142bb0d30.
SettingT<GameSettingCollection> sModMenuNoWeaponsToMod("sModMenuNoWeaponsToMod", "You have no weapons to modify.");
}   // namespace f4m_142bb0d30

// @f4 0x142bb0d60
// `dynamic atexit destructor for 'sModMenuNone''
namespace f4m_142bb0d70 {
// src: PC_PDB_2019 0x142a49b90: sModMenuNone. One definition, two functions: its dynamic initializer 0x142a49b90 and its atexit
// destructor 0x142bb0d70.
SettingT<GameSettingCollection> sModMenuNone("sModMenuNone", "None");
}   // namespace f4m_142bb0d70

// @f4 0x142bb0da0
// `dynamic atexit destructor for 'sModdedString''
namespace f4m_142bb0db0 {
// src: PC_PDB_2019 0x142a49bf0: sModdedString. One definition, two functions: its dynamic initializer 0x142a49bf0 and its atexit
// destructor 0x142bb0db0.
SettingT<GameSettingCollection> sModdedString("sModdedString", "Modded");
}   // namespace f4m_142bb0db0

// @f4 0x142bb0de0
// `dynamic atexit destructor for 'sMustBuildBaseBot''
namespace f4m_142bb0df0 {
// src: PC_PDB_2019 0x142a49c50: sMustBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a49c50 and its atexit
// destructor 0x142bb0df0.
SettingT<GameSettingCollection> sMustBuildBaseBot("sMustBuildBaseBot", "You must build the base bot first");
}   // namespace f4m_142bb0df0

// @f4 0x142bb0e20
// `dynamic atexit destructor for 'sName''
namespace f4m_142bb0e30 {
// src: PC_PDB_2019 0x142a49cb0: sName. One definition, two functions: its dynamic initializer 0x142a49cb0 and its atexit
// destructor 0x142bb0e30.
SettingT<GameSettingCollection> sName("sName", "Name");
}   // namespace f4m_142bb0e30

// @f4 0x142bb0e60
// `dynamic atexit destructor for 'sNext''
namespace f4m_142bb0e70 {
// src: PC_PDB_2019 0x142a49d10: sNext. One definition, two functions: its dynamic initializer 0x142a49d10 and its atexit
// destructor 0x142bb0e70.
SettingT<GameSettingCollection> sNext("sNext", "Next");
}   // namespace f4m_142bb0e70

// @f4 0x142bb0ea0
// `dynamic atexit destructor for 'sNextRankAvailableText''
namespace f4m_142bb0eb0 {
// src: PC_PDB_2019 0x142a49d70: sNextRankAvailableText. One definition, two functions: its dynamic initializer 0x142a49d70 and its atexit
// destructor 0x142bb0eb0.
SettingT<GameSettingCollection> sNextRankAvailableText("sNextRankAvailableText", "NEXT RANK AVAILABLE!");
}   // namespace f4m_142bb0eb0

// @f4 0x142bb0ee0
// `dynamic atexit destructor for 'sNo''
namespace f4m_142bb0ef0 {
// src: PC_PDB_2019 0x142a49dd0: sNo. One definition, two functions: its dynamic initializer 0x142a49dd0 and its atexit
// destructor 0x142bb0ef0.
SettingT<GameSettingCollection> sNo("sNo", "No");
}   // namespace f4m_142bb0ef0

// @f4 0x142bb0f20
// `dynamic atexit destructor for 'sNoAmmo''
namespace f4m_142bb0f30 {
// src: PC_PDB_2019 0x142a49e30: sNoAmmo. One definition, two functions: its dynamic initializer 0x142a49e30 and its atexit
// destructor 0x142bb0f30.
SettingT<GameSettingCollection> sNoAmmo("sNoAmmo", "Missing required ammo.");
}   // namespace f4m_142bb0f30

// @f4 0x142bb0f60
// `dynamic atexit destructor for 'sNoChildUse''
namespace f4m_142bb0f70 {
// src: PC_PDB_2019 0x142a49e90: sNoChildUse. One definition, two functions: its dynamic initializer 0x142a49e90 and its atexit
// destructor 0x142bb0f70.
SettingT<GameSettingCollection> sNoChildUse("sNoChildUse", "Children cannot use that.");
}   // namespace f4m_142bb0f70

// @f4 0x142bb0fa0
// `dynamic atexit destructor for 'sNoEatItem''
namespace f4m_142bb0fb0 {
// src: PC_PDB_2019 0x142a49ef0: sNoEatItem. One definition, two functions: its dynamic initializer 0x142a49ef0 and its atexit
// destructor 0x142bb0fb0.
SettingT<GameSettingCollection> sNoEatItem("sNoEatItem", "You shouldn't eat that.");
}   // namespace f4m_142bb0fb0

// @f4 0x142bb0fe0
// `dynamic atexit destructor for 'sNoEatQuestItem''
namespace f4m_142bb0ff0 {
// src: PC_PDB_2019 0x142a49f50: sNoEatQuestItem. One definition, two functions: its dynamic initializer 0x142a49f50 and its atexit
// destructor 0x142bb0ff0.
SettingT<GameSettingCollection> sNoEatQuestItem("sNoEatQuestItem", "You can not eat quest items.");
}   // namespace f4m_142bb0ff0

// @f4 0x142bb1020
// `dynamic atexit destructor for 'sNoFastTravelAlarm''
namespace f4m_142bb1030 {
// src: PC_PDB_2019 0x142a49fb0: sNoFastTravelAlarm. One definition, two functions: its dynamic initializer 0x142a49fb0 and its atexit
// destructor 0x142bb1030.
SettingT<GameSettingCollection> sNoFastTravelAlarm("sNoFastTravelAlarm", "You cannot fast travel while guards are pursuing you.");
}   // namespace f4m_142bb1030

// @f4 0x142bb1060
// `dynamic atexit destructor for 'sNoFastTravelCell''
namespace f4m_142bb1070 {
// src: PC_PDB_2019 0x142a4a010: sNoFastTravelCell. One definition, two functions: its dynamic initializer 0x142a4a010 and its atexit
// destructor 0x142bb1070.
SettingT<GameSettingCollection> sNoFastTravelCell("sNoFastTravelCell", "You cannot fast travel from this location.");
}   // namespace f4m_142bb1070

// @f4 0x142bb10a0
// `dynamic atexit destructor for 'sNoFastTravelCombat''
namespace f4m_142bb10b0 {
// src: PC_PDB_2019 0x142a4a070: sNoFastTravelCombat. One definition, two functions: its dynamic initializer 0x142a4a070 and its atexit
// destructor 0x142bb10b0.
SettingT<GameSettingCollection> sNoFastTravelCombat("sNoFastTravelCombat", "You cannot fast travel during combat!");
}   // namespace f4m_142bb10b0

// @f4 0x142bb10e0
// `dynamic atexit destructor for 'sNoFastTravelDefault''
namespace f4m_142bb10f0 {
// src: PC_PDB_2019 0x142a4a0d0: sNoFastTravelDefault. One definition, two functions: its dynamic initializer 0x142a4a0d0 and its atexit
// destructor 0x142bb10f0.
SettingT<GameSettingCollection> sNoFastTravelDefault("sNoFastTravelDefault", "You cannot fast travel at this time.");
}   // namespace f4m_142bb10f0

// @f4 0x142bb1120
// `dynamic atexit destructor for 'sNoFastTravelHostileActorsNear''
namespace f4m_142bb1130 {
// src: PC_PDB_2019 0x142a4a130: sNoFastTravelHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a130 and its atexit
// destructor 0x142bb1130.
SettingT<GameSettingCollection> sNoFastTravelHostileActorsNear("sNoFastTravelHostileActorsNear", "You cannot fast travel when enemies are nearby.");
}   // namespace f4m_142bb1130

// @f4 0x142bb1160
// `dynamic atexit destructor for 'sNoFastTravelInAir''
namespace f4m_142bb1170 {
// src: PC_PDB_2019 0x142a4a190: sNoFastTravelInAir. One definition, two functions: its dynamic initializer 0x142a4a190 and its atexit
// destructor 0x142bb1170.
SettingT<GameSettingCollection> sNoFastTravelInAir("sNoFastTravelInAir", "You can't fast travel while jumping or falling.");
}   // namespace f4m_142bb1170

// @f4 0x142bb11a0
// `dynamic atexit destructor for 'sNoFastTravelOverencumbered''
namespace f4m_142bb11b0 {
// src: PC_PDB_2019 0x142a4a1f0: sNoFastTravelOverencumbered. One definition, two functions: its dynamic initializer 0x142a4a1f0 and its atexit
// destructor 0x142bb11b0.
SettingT<GameSettingCollection> sNoFastTravelOverencumbered("sNoFastTravelOverencumbered", "You cannot fast travel while overencumbered.");
}   // namespace f4m_142bb11b0

// @f4 0x142bb11e0
// `dynamic atexit destructor for 'sNoFastTravelScriptBlock''
namespace f4m_142bb11f0 {
// src: PC_PDB_2019 0x142a4a250: sNoFastTravelScriptBlock. One definition, two functions: its dynamic initializer 0x142a4a250 and its atexit
// destructor 0x142bb11f0.
SettingT<GameSettingCollection> sNoFastTravelScriptBlock("sNoFastTravelScriptBlock", "Fast travel is currently unavailable from this location.");
}   // namespace f4m_142bb11f0

// @f4 0x142bb1220
// `dynamic atexit destructor for 'sNoFastTravelSurvivalMode''
namespace f4m_142bb1230 {
// src: PC_PDB_2019 0x142a4a2b0: sNoFastTravelSurvivalMode. One definition, two functions: its dynamic initializer 0x142a4a2b0 and its atexit
// destructor 0x142bb1230.
SettingT<GameSettingCollection> sNoFastTravelSurvivalMode("sNoFastTravelSurvivalMode", "You cannot fast travel to this location.");
}   // namespace f4m_142bb1230

// @f4 0x142bb1260
// `dynamic atexit destructor for 'sNoFastTravelSurvivalModeOfferToPlaceMarker''
namespace f4m_142bb1270 {
// src: PC_PDB_2019 0x142a4a310: sNoFastTravelSurvivalModeOfferToPlaceMarker. One definition, two functions: its dynamic initializer 0x142a4a310 and its atexit
// destructor 0x142bb1270.
SettingT<GameSettingCollection> sNoFastTravelSurvivalModeOfferToPlaceMarker("sNoFastTravelSurvivalModeOfferToPlaceMarker", "You cannot fast travel to this location. Place marker?");
}   // namespace f4m_142bb1270

// @f4 0x142bb12a0
// `dynamic atexit destructor for 'sNoFastTravelUndiscovered''
namespace f4m_142bb12b0 {
// src: PC_PDB_2019 0x142a4a370: sNoFastTravelUndiscovered. One definition, two functions: its dynamic initializer 0x142a4a370 and its atexit
// destructor 0x142bb12b0.
SettingT<GameSettingCollection> sNoFastTravelUndiscovered("sNoFastTravelUndiscovered", "You have not discovered this location yet.");
}   // namespace f4m_142bb12b0

// @f4 0x142bb12e0
// `dynamic atexit destructor for 'sNoFastTravelVertibirdExterior''
namespace f4m_142bb12f0 {
// src: PC_PDB_2019 0x142a4a3d0: sNoFastTravelVertibirdExterior. One definition, two functions: its dynamic initializer 0x142a4a3d0 and its atexit
// destructor 0x142bb12f0.
SettingT<GameSettingCollection> sNoFastTravelVertibirdExterior("sNoFastTravelVertibirdExterior", "You can only travel to an exterior location on a Vertibird.");
}   // namespace f4m_142bb12f0

// @f4 0x142bb1320
// `dynamic atexit destructor for 'sNoItemsToRepair''
namespace f4m_142bb1330 {
// src: PC_PDB_2019 0x142a4a430: sNoItemsToRepair. One definition, two functions: its dynamic initializer 0x142a4a430 and its atexit
// destructor 0x142bb1330.
SettingT<GameSettingCollection> sNoItemsToRepair("sNoItemsToRepair", "No items to repair");
}   // namespace f4m_142bb1330

// @f4 0x142bb1360
// `dynamic atexit destructor for 'sNoJumpWarning''
namespace f4m_142bb1370 {
// src: PC_PDB_2019 0x142a4a490: sNoJumpWarning. One definition, two functions: its dynamic initializer 0x142a4a490 and its atexit
// destructor 0x142bb1370.
SettingT<GameSettingCollection> sNoJumpWarning("sNoJumpWarning", "You can not drop objects while in the air.");
}   // namespace f4m_142bb1370

// @f4 0x142bb13a0
// `dynamic atexit destructor for 'sNoKeyDropWarning''
namespace f4m_142bb13b0 {
// src: PC_PDB_2019 0x142a4a4f0: sNoKeyDropWarning. One definition, two functions: its dynamic initializer 0x142a4a4f0 and its atexit
// destructor 0x142bb13b0.
SettingT<GameSettingCollection> sNoKeyDropWarning("sNoKeyDropWarning", "You cannot drop keys.");
}   // namespace f4m_142bb13b0

// @f4 0x142bb13e0
// `dynamic atexit destructor for 'sNoLockPickIfCrimeAlert''
namespace f4m_142bb13f0 {
// src: PC_PDB_2019 0x142a4a550: sNoLockPickIfCrimeAlert. One definition, two functions: its dynamic initializer 0x142a4a550 and its atexit
// destructor 0x142bb13f0.
SettingT<GameSettingCollection> sNoLockPickIfCrimeAlert("sNoLockPickIfCrimeAlert", "You can't pick a lock while being pursued by guards.");
}   // namespace f4m_142bb13f0

// @f4 0x142bb1420
// `dynamic atexit destructor for 'sNoMoreFollowers''
namespace f4m_142bb1430 {
// src: PC_PDB_2019 0x142a4a5b0: sNoMoreFollowers. One definition, two functions: its dynamic initializer 0x142a4a5b0 and its atexit
// destructor 0x142bb1430.
SettingT<GameSettingCollection> sNoMoreFollowers("sNoMoreFollowers", "You have too many followers.");
}   // namespace f4m_142bb1430

// @f4 0x142bb1460
// `dynamic atexit destructor for 'sNoNeedToRepairMessage''
namespace f4m_142bb1470 {
// src: PC_PDB_2019 0x142a4a610: sNoNeedToRepairMessage. One definition, two functions: its dynamic initializer 0x142a4a610 and its atexit
// destructor 0x142bb1470.
SettingT<GameSettingCollection> sNoNeedToRepairMessage("sNoNeedToRepairMessage", "This item does not need to be repaired.");
}   // namespace f4m_142bb1470

// @f4 0x142bb14a0
// `dynamic atexit destructor for 'sNoPickpocketAgain''
namespace f4m_142bb14b0 {
// src: PC_PDB_2019 0x142a4a670: sNoPickpocketAgain. One definition, two functions: its dynamic initializer 0x142a4a670 and its atexit
// destructor 0x142bb14b0.
SettingT<GameSettingCollection> sNoPickpocketAgain("sNoPickPocketAgain", " has already caught you.");
}   // namespace f4m_142bb14b0

// @f4 0x142bb14e0
// `dynamic atexit destructor for 'sNoRepairHostileActorsNear''
namespace f4m_142bb14f0 {
// src: PC_PDB_2019 0x142a4a6d0: sNoRepairHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a6d0 and its atexit
// destructor 0x142bb14f0.
SettingT<GameSettingCollection> sNoRepairHostileActorsNear("sNoRepairHostileActorsNear", "You cannot repair items when enemies are nearby.");
}   // namespace f4m_142bb14f0

// @f4 0x142bb1520
// `dynamic atexit destructor for 'sNoRepairInCombat''
namespace f4m_142bb1530 {
// src: PC_PDB_2019 0x142a4a730: sNoRepairInCombat. One definition, two functions: its dynamic initializer 0x142a4a730 and its atexit
// destructor 0x142bb1530.
SettingT<GameSettingCollection> sNoRepairInCombat("sNoRepairInCombat", "You cannot repair items while in combat.");
}   // namespace f4m_142bb1530

// @f4 0x142bb1560
// `dynamic atexit destructor for 'sNoRestart''
namespace f4m_142bb1570 {
// src: PC_PDB_2019 0x142a4a790: sNoRestart. One definition, two functions: its dynamic initializer 0x142a4a790 and its atexit
// destructor 0x142bb1570.
SettingT<GameSettingCollection> sNoRestart("sNoRestart", "No, keep playing.");
}   // namespace f4m_142bb1570

// @f4 0x142bb15a0
// `dynamic atexit destructor for 'sNoSitOnOwnedFurniture''
namespace f4m_142bb15b0 {
// src: PC_PDB_2019 0x142a4a7f0: sNoSitOnOwnedFurniture. One definition, two functions: its dynamic initializer 0x142a4a7f0 and its atexit
// destructor 0x142bb15b0.
SettingT<GameSettingCollection> sNoSitOnOwnedFurniture("sNoSitOnOwnedFurniture", "You cannot sit on owned furniture.");
}   // namespace f4m_142bb15b0

// @f4 0x142bb15e0
// `dynamic atexit destructor for 'sNoSleepDefault''
namespace f4m_142bb15f0 {
// src: PC_PDB_2019 0x142a4a850: sNoSleepDefault. One definition, two functions: its dynamic initializer 0x142a4a850 and its atexit
// destructor 0x142bb15f0.
SettingT<GameSettingCollection> sNoSleepDefault("sNoSleepDefault", "You cannot sleep at this time.");
}   // namespace f4m_142bb15f0

// @f4 0x142bb1620
// `dynamic atexit destructor for 'sNoSleepHostileActorsNear''
namespace f4m_142bb1630 {
// src: PC_PDB_2019 0x142a4a8b0: sNoSleepHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a8b0 and its atexit
// destructor 0x142bb1630.
SettingT<GameSettingCollection> sNoSleepHostileActorsNear("sNoSleepHostileActorsNear", "You cannot sleep when enemies are nearby.");
}   // namespace f4m_142bb1630

// @f4 0x142bb1660
// `dynamic atexit destructor for 'sNoSleepInAir''
namespace f4m_142bb1670 {
// src: PC_PDB_2019 0x142a4a910: sNoSleepInAir. One definition, two functions: its dynamic initializer 0x142a4a910 and its atexit
// destructor 0x142bb1670.
SettingT<GameSettingCollection> sNoSleepInAir("sNoSleepInAir", "You cannot sleep in the air.");
}   // namespace f4m_142bb1670

// @f4 0x142bb16a0
// `dynamic atexit destructor for 'sNoSleepInCell''
namespace f4m_142bb16b0 {
// src: PC_PDB_2019 0x142a4a970: sNoSleepInCell. One definition, two functions: its dynamic initializer 0x142a4a970 and its atexit
// destructor 0x142bb16b0.
SettingT<GameSettingCollection> sNoSleepInCell("sNoSleepInCell", "You cannot sleep in this location.");
}   // namespace f4m_142bb16b0

// @f4 0x142bb16e0
// `dynamic atexit destructor for 'sNoSleepInOwnedBed''
namespace f4m_142bb16f0 {
// src: PC_PDB_2019 0x142a4a9d0: sNoSleepInOwnedBed. One definition, two functions: its dynamic initializer 0x142a4a9d0 and its atexit
// destructor 0x142bb16f0.
SettingT<GameSettingCollection> sNoSleepInOwnedBed("sNoSleepInOwnedBed", "You cannot sleep in an owned bed.");
}   // namespace f4m_142bb16f0

// @f4 0x142bb1720
// `dynamic atexit destructor for 'sNoSleepTakingHealthDamage''
namespace f4m_142bb1730 {
// src: PC_PDB_2019 0x142a4aa30: sNoSleepTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aa30 and its atexit
// destructor 0x142bb1730.
SettingT<GameSettingCollection> sNoSleepTakingHealthDamage("sNoSleepTakingHealthDamage", "You cannot sleep while taking health damage.");
}   // namespace f4m_142bb1730

// @f4 0x142bb1760
// `dynamic atexit destructor for 'sNoSleepTakingRadDamage''
namespace f4m_142bb1770 {
// src: PC_PDB_2019 0x142a4aa90: sNoSleepTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4aa90 and its atexit
// destructor 0x142bb1770.
SettingT<GameSettingCollection> sNoSleepTakingRadDamage("sNoSleepTakingRadDamage", "You cannot sleep while taking radiation damage.");
}   // namespace f4m_142bb1770

// @f4 0x142bb17a0
// `dynamic atexit destructor for 'sNoSleepTrespass''
namespace f4m_142bb17b0 {
// src: PC_PDB_2019 0x142a4aaf0: sNoSleepTrespass. One definition, two functions: its dynamic initializer 0x142a4aaf0 and its atexit
// destructor 0x142bb17b0.
SettingT<GameSettingCollection> sNoSleepTrespass("sNoSleepTrespass", "You cannot sleep while trespassing.");
}   // namespace f4m_142bb17b0

// @f4 0x142bb17e0
// `dynamic atexit destructor for 'sNoSleepWarnToLeave''
namespace f4m_142bb17f0 {
// src: PC_PDB_2019 0x142a4ab50: sNoSleepWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4ab50 and its atexit
// destructor 0x142bb17f0.
SettingT<GameSettingCollection> sNoSleepWarnToLeave("sNoSleepWarnToLeave", "You cannot sleep while being asked to leave.");
}   // namespace f4m_142bb17f0

// @f4 0x142bb1820
// `dynamic atexit destructor for 'sNoSleepWhileAlarm''
namespace f4m_142bb1830 {
// src: PC_PDB_2019 0x142a4abb0: sNoSleepWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4abb0 and its atexit
// destructor 0x142bb1830.
SettingT<GameSettingCollection> sNoSleepWhileAlarm("sNoSleepWhileAlarm", "You cannot sleep while guards are pursuing you.");
}   // namespace f4m_142bb1830

// @f4 0x142bb1860
// `dynamic atexit destructor for 'sNoSpareParts''
namespace f4m_142bb1870 {
// src: PC_PDB_2019 0x142a4ac10: sNoSpareParts. One definition, two functions: its dynamic initializer 0x142a4ac10 and its atexit
// destructor 0x142bb1870.
SettingT<GameSettingCollection> sNoSpareParts("sNoSpareParts", "NO USABLE SPARE PARTS");
}   // namespace f4m_142bb1870

// @f4 0x142bb18a0
// `dynamic atexit destructor for 'sNoTalkFleeing''
namespace f4m_142bb18b0 {
// src: PC_PDB_2019 0x142a4ac70: sNoTalkFleeing. One definition, two functions: its dynamic initializer 0x142a4ac70 and its atexit
// destructor 0x142bb18b0.
SettingT<GameSettingCollection> sNoTalkFleeing("sNoTalkFleeing", " is fleeing for their life.");
}   // namespace f4m_142bb18b0

// @f4 0x142bb18e0
// `dynamic atexit destructor for 'sNoTalkUnConscious''
namespace f4m_142bb18f0 {
// src: PC_PDB_2019 0x142a4acd0: sNoTalkUnConscious. One definition, two functions: its dynamic initializer 0x142a4acd0 and its atexit
// destructor 0x142bb18f0.
SettingT<GameSettingCollection> sNoTalkUnConscious("sNoTalkUnConscious", " is unconscious.");
}   // namespace f4m_142bb18f0

// @f4 0x142bb1920
// `dynamic atexit destructor for 'sNoWaitDefault''
namespace f4m_142bb1930 {
// src: PC_PDB_2019 0x142a4ad30: sNoWaitDefault. One definition, two functions: its dynamic initializer 0x142a4ad30 and its atexit
// destructor 0x142bb1930.
SettingT<GameSettingCollection> sNoWaitDefault("sNoWaitDefault", "You cannot wait at this time.");
}   // namespace f4m_142bb1930

// @f4 0x142bb1960
// `dynamic atexit destructor for 'sNoWaitHostileActorsNear''
namespace f4m_142bb1970 {
// src: PC_PDB_2019 0x142a4ad90: sNoWaitHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4ad90 and its atexit
// destructor 0x142bb1970.
SettingT<GameSettingCollection> sNoWaitHostileActorsNear("sNoWaitHostileActorsNear", "You cannot wait when enemies are nearby.");
}   // namespace f4m_142bb1970

// @f4 0x142bb19a0
// `dynamic atexit destructor for 'sNoWaitInAir''
namespace f4m_142bb19b0 {
// src: PC_PDB_2019 0x142a4adf0: sNoWaitInAir. One definition, two functions: its dynamic initializer 0x142a4adf0 and its atexit
// destructor 0x142bb19b0.
SettingT<GameSettingCollection> sNoWaitInAir("sNoWaitInAir", "You cannot wait in the air.");
}   // namespace f4m_142bb19b0

// @f4 0x142bb19e0
// `dynamic atexit destructor for 'sNoWaitInCell''
namespace f4m_142bb19f0 {
// src: PC_PDB_2019 0x142a4ae50: sNoWaitInCell. One definition, two functions: its dynamic initializer 0x142a4ae50 and its atexit
// destructor 0x142bb19f0.
SettingT<GameSettingCollection> sNoWaitInCell("sNoWaitInCell", "You cannot wait in this location.");
}   // namespace f4m_142bb19f0

// @f4 0x142bb1a20
// `dynamic atexit destructor for 'sNoWaitTakingHealthDamage''
namespace f4m_142bb1a30 {
// src: PC_PDB_2019 0x142a4aeb0: sNoWaitTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aeb0 and its atexit
// destructor 0x142bb1a30.
SettingT<GameSettingCollection> sNoWaitTakingHealthDamage("sNoWaitTakingHealthDamage", "You cannot wait while taking health damage.");
}   // namespace f4m_142bb1a30

// @f4 0x142bb1a60
// `dynamic atexit destructor for 'sNoWaitTakingRadDamage''
namespace f4m_142bb1a70 {
// src: PC_PDB_2019 0x142a4af10: sNoWaitTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4af10 and its atexit
// destructor 0x142bb1a70.
SettingT<GameSettingCollection> sNoWaitTakingRadDamage("sNoWaitTakingRadDamage", "You cannot wait while taking radiation damage.");
}   // namespace f4m_142bb1a70

// @f4 0x142bb1aa0
// `dynamic atexit destructor for 'sNoWaitTrespass''
namespace f4m_142bb1ab0 {
// src: PC_PDB_2019 0x142a4af70: sNoWaitTrespass. One definition, two functions: its dynamic initializer 0x142a4af70 and its atexit
// destructor 0x142bb1ab0.
SettingT<GameSettingCollection> sNoWaitTrespass("sNoWaitTrespass", "You cannot wait while trespassing.");
}   // namespace f4m_142bb1ab0

// @f4 0x142bb1ae0
// `dynamic atexit destructor for 'sNoWaitWarnToLeave''
namespace f4m_142bb1af0 {
// src: PC_PDB_2019 0x142a4afd0: sNoWaitWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4afd0 and its atexit
// destructor 0x142bb1af0.
SettingT<GameSettingCollection> sNoWaitWarnToLeave("sNoWaitWarnToLeave", "You cannot wait while being asked to leave.");
}   // namespace f4m_142bb1af0

// @f4 0x142bb1b20
// `dynamic atexit destructor for 'sNoWaitWhileAlarm''
namespace f4m_142bb1b30 {
// src: PC_PDB_2019 0x142a4b030: sNoWaitWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4b030 and its atexit
// destructor 0x142bb1b30.
SettingT<GameSettingCollection> sNoWaitWhileAlarm("sNoWaitWhileAlarm", "You cannot wait while guards are pursuing you.");
}   // namespace f4m_142bb1b30

// @f4 0x142bb1b60
// `dynamic atexit destructor for 'sNone''
namespace f4m_142bb1b70 {
// src: PC_PDB_2019 0x142a4b090: sNone. One definition, two functions: its dynamic initializer 0x142a4b090 and its atexit
// destructor 0x142bb1b70.
SettingT<GameSettingCollection> sNone("sNone", "None");
}   // namespace f4m_142bb1b70

// @f4 0x142bb1ba0
// `dynamic atexit destructor for 'sNotAllowedToUseAutoDoorsWhileonHorse''
namespace f4m_142bb1bb0 {
// src: PC_PDB_2019 0x142a4b0f0: sNotAllowedToUseAutoDoorsWhileonHorse. One definition, two functions: its dynamic initializer 0x142a4b0f0 and its atexit
// destructor 0x142bb1bb0.
SettingT<GameSettingCollection> sNotAllowedToUseAutoDoorsWhileonHorse("sNotAllowedToUseAutoDoorsWhileonHorse", "Dismount Horse before going through door.");
}   // namespace f4m_142bb1bb0

// @f4 0x142bb1be0
// `dynamic atexit destructor for 'sNotEnoughRoomWarning''
namespace f4m_142bb1bf0 {
// src: PC_PDB_2019 0x142a4b150: sNotEnoughRoomWarning. One definition, two functions: its dynamic initializer 0x142a4b150 and its atexit
// destructor 0x142bb1bf0.
SettingT<GameSettingCollection> sNotEnoughRoomWarning("sNotEnoughRoomWarning", "You do not have enough room to drop this object.");
}   // namespace f4m_142bb1bf0

// @f4 0x142bb1c20
// `dynamic atexit destructor for 'sNotEnoughVendorGold''
namespace f4m_142bb1c30 {
// src: PC_PDB_2019 0x142a4b1b0: sNotEnoughVendorGold. One definition, two functions: its dynamic initializer 0x142a4b1b0 and its atexit
// destructor 0x142bb1c30.
SettingT<GameSettingCollection> sNotEnoughVendorGold("sNotEnoughVendorGold", "Transaction value: %d gold.\nVendor only has %d gold.");
}   // namespace f4m_142bb1c30

// @f4 0x142bb1c60
// `dynamic atexit destructor for 'sNoviceDisplayName''
namespace f4m_142bb1c70 {
// src: PC_PDB_2019 0x142a4b210: sNoviceDisplayName. One definition, two functions: its dynamic initializer 0x142a4b210 and its atexit
// destructor 0x142bb1c70.
SettingT<GameSettingCollection> sNoviceDisplayName("sNoviceDisplayName", "Novice");
}   // namespace f4m_142bb1c70

// @f4 0x142bb1ca0
// `dynamic atexit destructor for 'sNumberAbbrev''
namespace f4m_142bb1cb0 {
// src: PC_PDB_2019 0x142a4b270: sNumberAbbrev. One definition, two functions: its dynamic initializer 0x142a4b270 and its atexit
// destructor 0x142bb1cb0.
SettingT<GameSettingCollection> sNumberAbbrev("sNumberAbbrev", "No.");
}   // namespace f4m_142bb1cb0

// @f4 0x142bb1ce0
// `dynamic atexit destructor for 'sObjectInUse''
namespace f4m_142bb1cf0 {
// src: PC_PDB_2019 0x142a4b2d0: sObjectInUse. One definition, two functions: its dynamic initializer 0x142a4b2d0 and its atexit
// destructor 0x142bb1cf0.
SettingT<GameSettingCollection> sObjectInUse("sObjectInUse", "This object is already in use by someone else.");
}   // namespace f4m_142bb1cf0

// @f4 0x142bb1d20
// `dynamic atexit destructor for 'sOf''
namespace f4m_142bb1d30 {
// src: PC_PDB_2019 0x142a4b330: sOf. One definition, two functions: its dynamic initializer 0x142a4b330 and its atexit
// destructor 0x142bb1d30.
SettingT<GameSettingCollection> sOf("sOf", " of ");
}   // namespace f4m_142bb1d30

// @f4 0x142bb1d60
// `dynamic atexit destructor for 'sOff''
namespace f4m_142bb1d70 {
// src: PC_PDB_2019 0x142a4b390: sOff. One definition, two functions: its dynamic initializer 0x142a4b390 and its atexit
// destructor 0x142bb1d70.
SettingT<GameSettingCollection> sOff("sOff", "OFF");
}   // namespace f4m_142bb1d70

// @f4 0x142bb1da0
// `dynamic atexit destructor for 'sOk''
namespace f4m_142bb1db0 {
// src: PC_PDB_2019 0x142a4b3f0: sOk. One definition, two functions: its dynamic initializer 0x142a4b3f0 and its atexit
// destructor 0x142bb1db0.
SettingT<GameSettingCollection> sOk("sOk", "OK");
}   // namespace f4m_142bb1db0

// @f4 0x142bb1de0
// `dynamic atexit destructor for 'sOn''
namespace f4m_142bb1df0 {
// src: PC_PDB_2019 0x142a4b450: sOn. One definition, two functions: its dynamic initializer 0x142a4b450 and its atexit
// destructor 0x142bb1df0.
SettingT<GameSettingCollection> sOn("sOn", "ON");
}   // namespace f4m_142bb1df0

// @f4 0x142bb1e20
// `dynamic atexit destructor for 'sOpen''
namespace f4m_142bb1e30 {
// src: PC_PDB_2019 0x142a4b4b0: sOpen. One definition, two functions: its dynamic initializer 0x142a4b4b0 and its atexit
// destructor 0x142bb1e30.
SettingT<GameSettingCollection> sOpen("sOpen", "Open");
}   // namespace f4m_142bb1e30

// @f4 0x142bb1e60
// `dynamic atexit destructor for 'sOpenWithKey''
namespace f4m_142bb1e70 {
// src: PC_PDB_2019 0x142a4b510: sOpenWithKey. One definition, two functions: its dynamic initializer 0x142a4b510 and its atexit
// destructor 0x142bb1e70.
SettingT<GameSettingCollection> sOpenWithKey("sOpenWithKey", "Unlocked with %s.");
}   // namespace f4m_142bb1e70

// @f4 0x142bb1ea0
// `dynamic atexit destructor for 'sOpenedContainer''
namespace f4m_142bb1eb0 {
// src: PC_PDB_2019 0x142a4b570: sOpenedContainer. One definition, two functions: its dynamic initializer 0x142a4b570 and its atexit
// destructor 0x142bb1eb0.
SettingT<GameSettingCollection> sOpenedContainer("sOpenedContainer", "Opened the container with a key.");
}   // namespace f4m_142bb1eb0

// @f4 0x142bb1ee0
// `dynamic atexit destructor for 'sOptional''
namespace f4m_142bb1ef0 {
// src: PC_PDB_2019 0x142a4b5d0: sOptional. One definition, two functions: its dynamic initializer 0x142a4b5d0 and its atexit
// destructor 0x142bb1ef0.
SettingT<GameSettingCollection> sOptional("sOptional", "Optional");
}   // namespace f4m_142bb1ef0

// @f4 0x142bb1f20
// `dynamic atexit destructor for 'sOr''
namespace f4m_142bb1f30 {
// src: PC_PDB_2019 0x142a4b630: sOr. One definition, two functions: its dynamic initializer 0x142a4b630 and its atexit
// destructor 0x142bb1f30.
SettingT<GameSettingCollection> sOr("sOr", "OR");
}   // namespace f4m_142bb1f30

// @f4 0x142bb1f60
// `dynamic atexit destructor for 'sOrcish''
namespace f4m_142bb1f70 {
// src: PC_PDB_2019 0x142a4b690: sOrcish. One definition, two functions: its dynamic initializer 0x142a4b690 and its atexit
// destructor 0x142bb1f70.
SettingT<GameSettingCollection> sOrcish("sOrcish", "ORCISH");
}   // namespace f4m_142bb1f70

// @f4 0x142bb1fa0
// `dynamic atexit destructor for 'sOutOfLockpicks''
namespace f4m_142bb1fb0 {
// src: PC_PDB_2019 0x142a4b6f0: sOutOfLockpicks. One definition, two functions: its dynamic initializer 0x142a4b6f0 and its atexit
// destructor 0x142bb1fb0.
SettingT<GameSettingCollection> sOutOfLockpicks("sOutOfLockpicks", "You are out of lockpicks.");
}   // namespace f4m_142bb1fb0

// @f4 0x142bb1fe0
// `dynamic atexit destructor for 'sOutOfUserDiskSpace''
namespace f4m_142bb1ff0 {
// src: PC_PDB_2019 0x142a4b750: sOutOfUserDiskSpace. One definition, two functions: its dynamic initializer 0x142a4b750 and its atexit
// destructor 0x142bb1ff0.
SettingT<GameSettingCollection> sOutOfUserDiskSpace("sOutOfUserDiskSpace", "The maximum number of saves has been reached. Please delete older saves in order to be able to create a new one.");
}   // namespace f4m_142bb1ff0

// @f4 0x142bb2020
// `dynamic atexit destructor for 'sOverEncumbered''
namespace f4m_142bb2030 {
// src: PC_PDB_2019 0x142a4b7b0: sOverEncumbered. One definition, two functions: its dynamic initializer 0x142a4b7b0 and its atexit
// destructor 0x142bb2030.
SettingT<GameSettingCollection> sOverEncumbered("sOverEncumbered", "You are carrying too much to be able to run.");
}   // namespace f4m_142bb2030

// @f4 0x142bb2060
// `dynamic atexit destructor for 'sOwned''
namespace f4m_142bb2070 {
// src: PC_PDB_2019 0x142a4b810: sOwned. One definition, two functions: its dynamic initializer 0x142a4b810 and its atexit
// destructor 0x142bb2070.
SettingT<GameSettingCollection> sOwned("sOwned", "Owned");
}   // namespace f4m_142bb2070

// @f4 0x142bb20a0
// `dynamic atexit destructor for 'sPADisallowed''
namespace f4m_142bb20b0 {
// src: PC_PDB_2019 0x142a4b870: sPADisallowed. One definition, two functions: its dynamic initializer 0x142a4b870 and its atexit
// destructor 0x142bb20b0.
SettingT<GameSettingCollection> sPADisallowed("sPADisallowed", "You can't do that while in Power Armor.");
}   // namespace f4m_142bb20b0

// @f4 0x142bb20e0
// `dynamic atexit destructor for 'sPANoPowerExitPrompt''
namespace f4m_142bb20f0 {
// src: PC_PDB_2019 0x142a4b8d0: sPANoPowerExitPrompt. One definition, two functions: its dynamic initializer 0x142a4b8d0 and its atexit
// destructor 0x142bb20f0.
SettingT<GameSettingCollection> sPANoPowerExitPrompt("sPANoPowerExitPrompt", "No Power. Hold [Activate] to Exit.");
}   // namespace f4m_142bb20f0

// @f4 0x142bb2120
// `dynamic atexit destructor for 'sPARequired''
namespace f4m_142bb2130 {
// src: PC_PDB_2019 0x142a4b930: sPARequired. One definition, two functions: its dynamic initializer 0x142a4b930 and its atexit
// destructor 0x142bb2130.
SettingT<GameSettingCollection> sPARequired("sPARequred", "You must be in Power Armor to use this.");
}   // namespace f4m_142bb2130

// @f4 0x142bb2160
// `dynamic atexit destructor for 'sPCRelationshipNegativeChangeText''
namespace f4m_142bb2170 {
// src: PC_PDB_2019 0x142a4b990: sPCRelationshipNegativeChangeText. One definition, two functions: its dynamic initializer 0x142a4b990 and its atexit
// destructor 0x142bb2170.
SettingT<GameSettingCollection> sPCRelationshipNegativeChangeText("sPCRelationshipNegativeChangeText", " is no longer your ");
}   // namespace f4m_142bb2170

// @f4 0x142bb21a0
// `dynamic atexit destructor for 'sPCRelationshipPositiveChangeText''
namespace f4m_142bb21b0 {
// src: PC_PDB_2019 0x142a4b9f0: sPCRelationshipPositiveChangeText. One definition, two functions: its dynamic initializer 0x142a4b9f0 and its atexit
// destructor 0x142bb21b0.
SettingT<GameSettingCollection> sPCRelationshipPositiveChangeText("sPCRelationshipPositiveChangeText", " is now your ");
}   // namespace f4m_142bb21b0

// @f4 0x142bb21e0
// `dynamic atexit destructor for 'sPerkAdded''
namespace f4m_142bb21f0 {
// src: PC_PDB_2019 0x142a4ba50: sPerkAdded. One definition, two functions: its dynamic initializer 0x142a4ba50 and its atexit
// destructor 0x142bb21f0.
SettingT<GameSettingCollection> sPerkAdded("sPerkAdded", "%s Added");
}   // namespace f4m_142bb21f0

// @f4 0x142bb2220
// `dynamic atexit destructor for 'sPickpocket''
namespace f4m_142bb2230 {
// src: PC_PDB_2019 0x142a4bab0: sPickpocket. One definition, two functions: its dynamic initializer 0x142a4bab0 and its atexit
// destructor 0x142bb2230.
SettingT<GameSettingCollection> sPickpocket("sPickpocket", "Pickpocket");
}   // namespace f4m_142bb2230

// @f4 0x142bb2260
// `dynamic atexit destructor for 'sPickpocketFail''
namespace f4m_142bb2270 {
// src: PC_PDB_2019 0x142a4bb10: sPickpocketFail. One definition, two functions: its dynamic initializer 0x142a4bb10 and its atexit
// destructor 0x142bb2270.
SettingT<GameSettingCollection> sPickpocketFail("sPickpocketFail", "You've been caught pickpocketing.");
}   // namespace f4m_142bb2270

// @f4 0x142bb22a0
// `dynamic atexit destructor for 'sPipboyUnavailable''
namespace f4m_142bb22b0 {
// src: PC_PDB_2019 0x142a4bb70: sPipboyUnavailable. One definition, two functions: its dynamic initializer 0x142a4bb70 and its atexit
// destructor 0x142bb22b0.
SettingT<GameSettingCollection> sPipboyUnavailable("sPipboyUnavailable", "The Pip-Boy is unavailable.");
}   // namespace f4m_142bb22b0

// @f4 0x142bb22e0
// `dynamic atexit destructor for 'sPlayTape''
namespace f4m_142bb22f0 {
// src: PC_PDB_2019 0x142a4bbd0: sPlayTape. One definition, two functions: its dynamic initializer 0x142a4bbd0 and its atexit
// destructor 0x142bb22f0.
SettingT<GameSettingCollection> sPlayTape("sPlayTape", "Play Tape");
}   // namespace f4m_142bb22f0

// @f4 0x142bb2320
// `dynamic atexit destructor for 'sPlayTime''
namespace f4m_142bb2330 {
// src: PC_PDB_2019 0x142a4bc30: sPlayTime. One definition, two functions: its dynamic initializer 0x142a4bc30 and its atexit
// destructor 0x142bb2330.
SettingT<GameSettingCollection> sPlayTime("sPlayTime", "Play Time");
}   // namespace f4m_142bb2330

// @f4 0x142bb2360
// `dynamic atexit destructor for 'sPlayerDisarmedMessage''
namespace f4m_142bb2370 {
// src: PC_PDB_2019 0x142a4bc90: sPlayerDisarmedMessage. One definition, two functions: its dynamic initializer 0x142a4bc90 and its atexit
// destructor 0x142bb2370.
SettingT<GameSettingCollection> sPlayerDisarmedMessage("sPlayerDisarmedMessage", "You have been disarmed!");
}   // namespace f4m_142bb2370

// @f4 0x142bb23a0
// `dynamic atexit destructor for 'sPlayerLeavingBorderRegion''
namespace f4m_142bb23b0 {
// src: PC_PDB_2019 0x142a4bcf0: sPlayerLeavingBorderRegion. One definition, two functions: its dynamic initializer 0x142a4bcf0 and its atexit
// destructor 0x142bb23b0.
SettingT<GameSettingCollection> sPlayerLeavingBorderRegion("sPlayerLeavingBorderRegion", "You cannot go that way.");
}   // namespace f4m_142bb23b0

// @f4 0x142bb23e0
// `dynamic atexit destructor for 'sPlayerSetMarkerName''
namespace f4m_142bb23f0 {
// src: PC_PDB_2019 0x142a4bd50: sPlayerSetMarkerName. One definition, two functions: its dynamic initializer 0x142a4bd50 and its atexit
// destructor 0x142bb23f0.
SettingT<GameSettingCollection> sPlayerSetMarkerName("sPlayerSetMarkerName", "Custom Destination");
}   // namespace f4m_142bb23f0

// @f4 0x142bb2420
// `dynamic atexit destructor for 'sPleaseWaitHolotape''
namespace f4m_142bb2430 {
// src: PC_PDB_2019 0x142a4bdb0: sPleaseWaitHolotape. One definition, two functions: its dynamic initializer 0x142a4bdb0 and its atexit
// destructor 0x142bb2430.
SettingT<GameSettingCollection> sPleaseWaitHolotape("sPleaseWaitHolotape", "Loading holotape.  Please wait...");
}   // namespace f4m_142bb2430

// @f4 0x142bb2460
// `dynamic atexit destructor for 'sPleaseWaitLogin''
namespace f4m_142bb2470 {
// src: PC_PDB_2019 0x142a4be10: sPleaseWaitLogin. One definition, two functions: its dynamic initializer 0x142a4be10 and its atexit
// destructor 0x142bb2470.
SettingT<GameSettingCollection> sPleaseWaitLogin("sPleaseWaitLogin", "Accessing system.  Please wait...");
}   // namespace f4m_142bb2470

// @f4 0x142bb24a0
// `dynamic atexit destructor for 'sPoisonAlreadyPoisonedMessage''
namespace f4m_142bb24b0 {
// src: PC_PDB_2019 0x142a4be70: sPoisonAlreadyPoisonedMessage. One definition, two functions: its dynamic initializer 0x142a4be70 and its atexit
// destructor 0x142bb24b0.
SettingT<GameSettingCollection> sPoisonAlreadyPoisonedMessage("sPoisonAlreadyPoisonedMessage", "The current weapon is already poisoned.");
}   // namespace f4m_142bb24b0

// @f4 0x142bb24e0
// `dynamic atexit destructor for 'sPoisonBowConfirmMessage''
namespace f4m_142bb24f0 {
// src: PC_PDB_2019 0x142a4bed0: sPoisonBowConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bed0 and its atexit
// destructor 0x142bb24f0.
SettingT<GameSettingCollection> sPoisonBowConfirmMessage("sPoisonBowConfirmMessage", "Do you want to poison your next shot with the ");
}   // namespace f4m_142bb24f0

// @f4 0x142bb2520
// `dynamic atexit destructor for 'sPoisonConfirmMessage''
namespace f4m_142bb2530 {
// src: PC_PDB_2019 0x142a4bf30: sPoisonConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bf30 and its atexit
// destructor 0x142bb2530.
SettingT<GameSettingCollection> sPoisonConfirmMessage("sPoisonConfirmMessage", "Do you want to poison the ");
}   // namespace f4m_142bb2530

// @f4 0x142bb2560
// `dynamic atexit destructor for 'sPoisonNoWeaponMessage''
namespace f4m_142bb2570 {
// src: PC_PDB_2019 0x142a4bf90: sPoisonNoWeaponMessage. One definition, two functions: its dynamic initializer 0x142a4bf90 and its atexit
// destructor 0x142bb2570.
SettingT<GameSettingCollection> sPoisonNoWeaponMessage("sPoisonNoWeaponMessage", "You must first equip a weapon to poison it.");
}   // namespace f4m_142bb2570

// @f4 0x142bb25a0
// `dynamic atexit destructor for 'sPoisonUnableToPoison''
namespace f4m_142bb25b0 {
// src: PC_PDB_2019 0x142a4bff0: sPoisonUnableToPoison. One definition, two functions: its dynamic initializer 0x142a4bff0 and its atexit
// destructor 0x142bb25b0.
SettingT<GameSettingCollection> sPoisonUnableToPoison("sPoisonUnableToPoison", "Current weapon cannot be poisoned.");
}   // namespace f4m_142bb25b0

// @f4 0x142bb25e0
// `dynamic atexit destructor for 'sPoisoned''
namespace f4m_142bb25f0 {
// src: PC_PDB_2019 0x142a4c050: sPoisoned. One definition, two functions: its dynamic initializer 0x142a4c050 and its atexit
// destructor 0x142bb25f0.
SettingT<GameSettingCollection> sPoisoned("sPoisoned", "You have been poisoned.");
}   // namespace f4m_142bb25f0

// @f4 0x142bb2620
// `dynamic atexit destructor for 'sPotionCreationFailed''
namespace f4m_142bb2630 {
// src: PC_PDB_2019 0x142a4c0b0: sPotionCreationFailed. One definition, two functions: its dynamic initializer 0x142a4c0b0 and its atexit
// destructor 0x142bb2630.
SettingT<GameSettingCollection> sPotionCreationFailed("sPotionCreationFailed", "Potion creation failed");
}   // namespace f4m_142bb2630

// @f4 0x142bb2660
// `dynamic atexit destructor for 'sPotions''
namespace f4m_142bb2670 {
// src: PC_PDB_2019 0x142a4c110: sPotions. One definition, two functions: its dynamic initializer 0x142a4c110 and its atexit
// destructor 0x142bb2670.
SettingT<GameSettingCollection> sPotions("sPotions", "POTIONS");
}   // namespace f4m_142bb2670

// @f4 0x142bb26a0
// `dynamic atexit destructor for 'sPowerArmorNoBatteryMessage''
namespace f4m_142bb26b0 {
// src: PC_PDB_2019 0x142a4c170: sPowerArmorNoBatteryMessage. One definition, two functions: its dynamic initializer 0x142a4c170 and its atexit
// destructor 0x142bb26b0.
SettingT<GameSettingCollection> sPowerArmorNoBatteryMessage("sNoBatteryMessage", "Power armor requires a fusion cell to use.");
}   // namespace f4m_142bb26b0

// @f4 0x142bb26e0
// `dynamic atexit destructor for 'sPowers''
namespace f4m_142bb26f0 {
// src: PC_PDB_2019 0x142a4c1d0: sPowers. One definition, two functions: its dynamic initializer 0x142a4c1d0 and its atexit
// destructor 0x142bb26f0.
SettingT<GameSettingCollection> sPowers("sPowers", "POWERS");
}   // namespace f4m_142bb26f0

// @f4 0x142bb2720
// `dynamic atexit destructor for 'sPresenceInMenu''
namespace f4m_142bb2730 {
// src: PC_PDB_2019 0x142a4c230: sPresenceInMenu. One definition, two functions: its dynamic initializer 0x142a4c230 and its atexit
// destructor 0x142bb2730.
SettingT<GameSettingCollection> sPresenceInMenu("sPresenceInMenu", "In Menu");
}   // namespace f4m_142bb2730

// @f4 0x142bb2760
// `dynamic atexit destructor for 'sPresencePlayingLevel''
namespace f4m_142bb2770 {
// src: PC_PDB_2019 0x142a4c290: sPresencePlayingLevel. One definition, two functions: its dynamic initializer 0x142a4c290 and its atexit
// destructor 0x142bb2770.
SettingT<GameSettingCollection> sPresencePlayingLevel("sPresencePlayingLevel", "Level: %d");
}   // namespace f4m_142bb2770

// @f4 0x142bb27a0
// `dynamic atexit destructor for 'sPrevious''
namespace f4m_142bb27b0 {
// src: PC_PDB_2019 0x142a4c2f0: sPrevious. One definition, two functions: its dynamic initializer 0x142a4c2f0 and its atexit
// destructor 0x142bb27b0.
SettingT<GameSettingCollection> sPrevious("sPrevious", "Previous");
}   // namespace f4m_142bb27b0

// @f4 0x142bb27e0
// `dynamic atexit destructor for 'sPreviousSelection''
namespace f4m_142bb27f0 {
// src: PC_PDB_2019 0x142a4c350: sPreviousSelection. One definition, two functions: its dynamic initializer 0x142a4c350 and its atexit
// destructor 0x142bb27f0.
SettingT<GameSettingCollection> sPreviousSelection("sPreviousSelection", "Previous Selection");
}   // namespace f4m_142bb27f0

// @f4 0x142bb2820
// `dynamic atexit destructor for 'sPrisoner''
namespace f4m_142bb2830 {
// src: PC_PDB_2019 0x142a4c3b0: sPrisoner. One definition, two functions: its dynamic initializer 0x142a4c3b0 and its atexit
// destructor 0x142bb2830.
SettingT<GameSettingCollection> sPrisoner("sPrisoner", "Prisoner");
}   // namespace f4m_142bb2830

// @f4 0x142bb2860
// `dynamic atexit destructor for 'sQuantity''
namespace f4m_142bb2870 {
// src: PC_PDB_2019 0x142a4c410: sQuantity. One definition, two functions: its dynamic initializer 0x142a4c410 and its atexit
// destructor 0x142bb2870.
SettingT<GameSettingCollection> sQuantity("sQuantity", "Quantity");
}   // namespace f4m_142bb2870

// @f4 0x142bb28a0
// `dynamic atexit destructor for 'sQuestAdded''
namespace f4m_142bb28b0 {
// src: PC_PDB_2019 0x142a4c470: sQuestAdded. One definition, two functions: its dynamic initializer 0x142a4c470 and its atexit
// destructor 0x142bb28b0.
SettingT<GameSettingCollection> sQuestAdded("sQuestAddedText", "Quest added");
}   // namespace f4m_142bb28b0

// @f4 0x142bb28e0
// `dynamic atexit destructor for 'sQuestCompleted''
namespace f4m_142bb28f0 {
// src: PC_PDB_2019 0x142a4c4d0: sQuestCompleted. One definition, two functions: its dynamic initializer 0x142a4c4d0 and its atexit
// destructor 0x142bb28f0.
SettingT<GameSettingCollection> sQuestCompleted("sQuestCompletedText", "Quest completed");
}   // namespace f4m_142bb28f0

// @f4 0x142bb2920
// `dynamic atexit destructor for 'sQuestFailed''
namespace f4m_142bb2930 {
// src: PC_PDB_2019 0x142a4c530: sQuestFailed. One definition, two functions: its dynamic initializer 0x142a4c530 and its atexit
// destructor 0x142bb2930.
SettingT<GameSettingCollection> sQuestFailed("sQuestFailed", "Quest FAILED");
}   // namespace f4m_142bb2930

// @f4 0x142bb2960
// `dynamic atexit destructor for 'sQuestTitle''
namespace f4m_142bb2970 {
// src: PC_PDB_2019 0x142a4c590: sQuestTitle. One definition, two functions: its dynamic initializer 0x142a4c590 and its atexit
// destructor 0x142bb2970.
SettingT<GameSettingCollection> sQuestTitle("sQuestTitle", "QUESTS");
}   // namespace f4m_142bb2970

// @f4 0x142bb29a0
// `dynamic atexit destructor for 'sQuestUpdated''
namespace f4m_142bb29b0 {
// src: PC_PDB_2019 0x142a4c5f0: sQuestUpdated. One definition, two functions: its dynamic initializer 0x142a4c5f0 and its atexit
// destructor 0x142bb29b0.
SettingT<GameSettingCollection> sQuestUpdated("sQuestUpdatedText", "Quest updated");
}   // namespace f4m_142bb29b0

// @f4 0x142bb29e0
// `dynamic atexit destructor for 'sQuickLoading''
namespace f4m_142bb29f0 {
// src: PC_PDB_2019 0x142a4c650: sQuickLoading. One definition, two functions: its dynamic initializer 0x142a4c650 and its atexit
// destructor 0x142bb29f0.
SettingT<GameSettingCollection> sQuickLoading("sQuickLoading", "Quickloading...");
}   // namespace f4m_142bb29f0

// @f4 0x142bb2a20
// `dynamic atexit destructor for 'sQuickSaving''
namespace f4m_142bb2a30 {
// src: PC_PDB_2019 0x142a4c6b0: sQuickSaving. One definition, two functions: its dynamic initializer 0x142a4c6b0 and its atexit
// destructor 0x142bb2a30.
SettingT<GameSettingCollection> sQuickSaving("sQuickSaving", "Quicksaving...");
}   // namespace f4m_142bb2a30

// @f4 0x142bb2a60
// `dynamic atexit destructor for 'sQuicksaveAbbrev''
namespace f4m_142bb2a70 {
// src: PC_PDB_2019 0x142a4c710: sQuicksaveAbbrev. One definition, two functions: its dynamic initializer 0x142a4c710 and its atexit
// destructor 0x142bb2a70.
SettingT<GameSettingCollection> sQuicksaveAbbrev("sQuicksaveAbbrev", "QUICK");
}   // namespace f4m_142bb2a70

// @f4 0x142bb2aa0
// `dynamic atexit destructor for 'sQuitAlchemy''
namespace f4m_142bb2ab0 {
// src: PC_PDB_2019 0x142a4c770: sQuitAlchemy. One definition, two functions: its dynamic initializer 0x142a4c770 and its atexit
// destructor 0x142bb2ab0.
SettingT<GameSettingCollection> sQuitAlchemy("sQuitAlchemy", "Quit alchemy?");
}   // namespace f4m_142bb2ab0

// @f4 0x142bb2ae0
// `dynamic atexit destructor for 'sQuitEnchanting''
namespace f4m_142bb2af0 {
// src: PC_PDB_2019 0x142a4c7d0: sQuitEnchanting. One definition, two functions: its dynamic initializer 0x142a4c7d0 and its atexit
// destructor 0x142bb2af0.
SettingT<GameSettingCollection> sQuitEnchanting("sQuitEnchanting", "Quit enchanting?");
}   // namespace f4m_142bb2af0

// @f4 0x142bb2b20
// `dynamic atexit destructor for 'sRSMAge''
namespace f4m_142bb2b30 {
// src: PC_PDB_2019 0x142a4c830: sRSMAge. One definition, two functions: its dynamic initializer 0x142a4c830 and its atexit
// destructor 0x142bb2b30.
SettingT<GameSettingCollection> sRSMAge("sRSMAge", "Age");
}   // namespace f4m_142bb2b30

// @f4 0x142bb2b60
// `dynamic atexit destructor for 'sRSMBody''
namespace f4m_142bb2b70 {
// src: PC_PDB_2019 0x142a4c890: sRSMBody. One definition, two functions: its dynamic initializer 0x142a4c890 and its atexit
// destructor 0x142bb2b70.
SettingT<GameSettingCollection> sRSMBody("sRSMBody", "Body");
}   // namespace f4m_142bb2b70

// @f4 0x142bb2ba0
// `dynamic atexit destructor for 'sRSMBrow''
namespace f4m_142bb2bb0 {
// src: PC_PDB_2019 0x142a4c8f0: sRSMBrow. One definition, two functions: its dynamic initializer 0x142a4c8f0 and its atexit
// destructor 0x142bb2bb0.
SettingT<GameSettingCollection> sRSMBrow("sRSMBrow", "Brow");
}   // namespace f4m_142bb2bb0

// @f4 0x142bb2be0
// `dynamic atexit destructor for 'sRSMBrowForward''
namespace f4m_142bb2bf0 {
// src: PC_PDB_2019 0x142a4c950: sRSMBrowForward. One definition, two functions: its dynamic initializer 0x142a4c950 and its atexit
// destructor 0x142bb2bf0.
SettingT<GameSettingCollection> sRSMBrowForward("sRSMBrowForward", "Brow Forward");
}   // namespace f4m_142bb2bf0

// @f4 0x142bb2c20
// `dynamic atexit destructor for 'sRSMBrowHeight''
namespace f4m_142bb2c30 {
// src: PC_PDB_2019 0x142a4c9b0: sRSMBrowHeight. One definition, two functions: its dynamic initializer 0x142a4c9b0 and its atexit
// destructor 0x142bb2c30.
SettingT<GameSettingCollection> sRSMBrowHeight("sRSMBrowHeight", "Brow Height");
}   // namespace f4m_142bb2c30

// @f4 0x142bb2c60
// `dynamic atexit destructor for 'sRSMBrowTypes''
namespace f4m_142bb2c70 {
// src: PC_PDB_2019 0x142a4ca10: sRSMBrowTypes. One definition, two functions: its dynamic initializer 0x142a4ca10 and its atexit
// destructor 0x142bb2c70.
SettingT<GameSettingCollection> sRSMBrowTypes("sRSMBrowTypes", "Brow Type");
}   // namespace f4m_142bb2c70

// @f4 0x142bb2ca0
// `dynamic atexit destructor for 'sRSMBrowWidth''
namespace f4m_142bb2cb0 {
// src: PC_PDB_2019 0x142a4ca70: sRSMBrowWidth. One definition, two functions: its dynamic initializer 0x142a4ca70 and its atexit
// destructor 0x142bb2cb0.
SettingT<GameSettingCollection> sRSMBrowWidth("sRSMBrowWidth", "Brow Width");
}   // namespace f4m_142bb2cb0

// @f4 0x142bb2ce0
// `dynamic atexit destructor for 'sRSMCheekColor''
namespace f4m_142bb2cf0 {
// src: PC_PDB_2019 0x142a4cad0: sRSMCheekColor. One definition, two functions: its dynamic initializer 0x142a4cad0 and its atexit
// destructor 0x142bb2cf0.
SettingT<GameSettingCollection> sRSMCheekColor("sRSMCheekColor", "Cheek Color");
}   // namespace f4m_142bb2cf0

// @f4 0x142bb2d20
// `dynamic atexit destructor for 'sRSMCheekColorLower''
namespace f4m_142bb2d30 {
// src: PC_PDB_2019 0x142a4cb30: sRSMCheekColorLower. One definition, two functions: its dynamic initializer 0x142a4cb30 and its atexit
// destructor 0x142bb2d30.
SettingT<GameSettingCollection> sRSMCheekColorLower("sRSMCheekColorLower", "Cheek Color Lower");
}   // namespace f4m_142bb2d30

// @f4 0x142bb2d60
// `dynamic atexit destructor for 'sRSMCheekboneHeight''
namespace f4m_142bb2d70 {
// src: PC_PDB_2019 0x142a4cb90: sRSMCheekboneHeight. One definition, two functions: its dynamic initializer 0x142a4cb90 and its atexit
// destructor 0x142bb2d70.
SettingT<GameSettingCollection> sRSMCheekboneHeight("sRSMCheekboneHeight", "Cheekbone Height");
}   // namespace f4m_142bb2d70

// @f4 0x142bb2da0
// `dynamic atexit destructor for 'sRSMCheekboneWidth''
namespace f4m_142bb2db0 {
// src: PC_PDB_2019 0x142a4cbf0: sRSMCheekboneWidth. One definition, two functions: its dynamic initializer 0x142a4cbf0 and its atexit
// destructor 0x142bb2db0.
SettingT<GameSettingCollection> sRSMCheekboneWidth("sRSMCheekboneWidth", "Cheekbone Width");
}   // namespace f4m_142bb2db0

// @f4 0x142bb2de0
// `dynamic atexit destructor for 'sRSMChinColor''
namespace f4m_142bb2df0 {
// src: PC_PDB_2019 0x142a4cc50: sRSMChinColor. One definition, two functions: its dynamic initializer 0x142a4cc50 and its atexit
// destructor 0x142bb2df0.
SettingT<GameSettingCollection> sRSMChinColor("sRSMChinColor", "Chin Color");
}   // namespace f4m_142bb2df0

// @f4 0x142bb2e20
// `dynamic atexit destructor for 'sRSMChinForward''
namespace f4m_142bb2e30 {
// src: PC_PDB_2019 0x142a4ccb0: sRSMChinForward. One definition, two functions: its dynamic initializer 0x142a4ccb0 and its atexit
// destructor 0x142bb2e30.
SettingT<GameSettingCollection> sRSMChinForward("sRSMChinForward", "Chin Forward");
}   // namespace f4m_142bb2e30

// @f4 0x142bb2e60
// `dynamic atexit destructor for 'sRSMChinLength''
namespace f4m_142bb2e70 {
// src: PC_PDB_2019 0x142a4cd10: sRSMChinLength. One definition, two functions: its dynamic initializer 0x142a4cd10 and its atexit
// destructor 0x142bb2e70.
SettingT<GameSettingCollection> sRSMChinLength("sRSMChinLength", "Chin Length");
}   // namespace f4m_142bb2e70

// @f4 0x142bb2ea0
// `dynamic atexit destructor for 'sRSMChinWidth''
namespace f4m_142bb2eb0 {
// src: PC_PDB_2019 0x142a4cd70: sRSMChinWidth. One definition, two functions: its dynamic initializer 0x142a4cd70 and its atexit
// destructor 0x142bb2eb0.
SettingT<GameSettingCollection> sRSMChinWidth("sRSMChinWidth", "Chin Width");
}   // namespace f4m_142bb2eb0

// @f4 0x142bb2ee0
// `dynamic atexit destructor for 'sRSMComplexion''
namespace f4m_142bb2ef0 {
// src: PC_PDB_2019 0x142a4cdd0: sRSMComplexion. One definition, two functions: its dynamic initializer 0x142a4cdd0 and its atexit
// destructor 0x142bb2ef0.
SettingT<GameSettingCollection> sRSMComplexion("sRSMComplexion", "Complexion");
}   // namespace f4m_142bb2ef0

// @f4 0x142bb2f20
// `dynamic atexit destructor for 'sRSMComplexionColor''
namespace f4m_142bb2f30 {
// src: PC_PDB_2019 0x142a4ce30: sRSMComplexionColor. One definition, two functions: its dynamic initializer 0x142a4ce30 and its atexit
// destructor 0x142bb2f30.
SettingT<GameSettingCollection> sRSMComplexionColor("sRSMComplexionColor", "Complexion Color");
}   // namespace f4m_142bb2f30

// @f4 0x142bb2f60
// `dynamic atexit destructor for 'sRSMConfirm''
namespace f4m_142bb2f70 {
// src: PC_PDB_2019 0x142a4ce90: sRSMConfirm. One definition, two functions: its dynamic initializer 0x142a4ce90 and its atexit
// destructor 0x142bb2f70.
SettingT<GameSettingCollection> sRSMConfirm("sRSMConfirm", "Are you sure you want to be this character?");
}   // namespace f4m_142bb2f70

// @f4 0x142bb2fa0
// `dynamic atexit destructor for 'sRSMConfirmDestruction''
namespace f4m_142bb2fb0 {
// src: PC_PDB_2019 0x142a4cef0: sRSMConfirmDestruction. One definition, two functions: its dynamic initializer 0x142a4cef0 and its atexit
// destructor 0x142bb2fb0.
SettingT<GameSettingCollection> sRSMConfirmDestruction("sRSMConfirmDestruction", "Change preset and lose your changes?");
}   // namespace f4m_142bb2fb0

// @f4 0x142bb2fe0
// `dynamic atexit destructor for 'sRSMDirt''
namespace f4m_142bb2ff0 {
// src: PC_PDB_2019 0x142a4cf50: sRSMDirt. One definition, two functions: its dynamic initializer 0x142a4cf50 and its atexit
// destructor 0x142bb2ff0.
SettingT<GameSettingCollection> sRSMDirt("sRSMDirt", "Dirt");
}   // namespace f4m_142bb2ff0

// @f4 0x142bb3020
// `dynamic atexit destructor for 'sRSMDirtColor''
namespace f4m_142bb3030 {
// src: PC_PDB_2019 0x142a4cfb0: sRSMDirtColor. One definition, two functions: its dynamic initializer 0x142a4cfb0 and its atexit
// destructor 0x142bb3030.
SettingT<GameSettingCollection> sRSMDirtColor("sRSMDirtColor", "Dirt Color");
}   // namespace f4m_142bb3030

// @f4 0x142bb3060
// `dynamic atexit destructor for 'sRSMEyeColor''
namespace f4m_142bb3070 {
// src: PC_PDB_2019 0x142a4d010: sRSMEyeColor. One definition, two functions: its dynamic initializer 0x142a4d010 and its atexit
// destructor 0x142bb3070.
SettingT<GameSettingCollection> sRSMEyeColor("sRSMEyeColor", "Eye Color");
}   // namespace f4m_142bb3070

// @f4 0x142bb30a0
// `dynamic atexit destructor for 'sRSMEyeDepth''
namespace f4m_142bb30b0 {
// src: PC_PDB_2019 0x142a4d070: sRSMEyeDepth. One definition, two functions: its dynamic initializer 0x142a4d070 and its atexit
// destructor 0x142bb30b0.
SettingT<GameSettingCollection> sRSMEyeDepth("sRSMEyeDepth", "Eye Depth");
}   // namespace f4m_142bb30b0

// @f4 0x142bb30e0
// `dynamic atexit destructor for 'sRSMEyeHeight''
namespace f4m_142bb30f0 {
// src: PC_PDB_2019 0x142a4d0d0: sRSMEyeHeight. One definition, two functions: its dynamic initializer 0x142a4d0d0 and its atexit
// destructor 0x142bb30f0.
SettingT<GameSettingCollection> sRSMEyeHeight("sRSMEyeHeight", "Eye Height");
}   // namespace f4m_142bb30f0

// @f4 0x142bb3120
// `dynamic atexit destructor for 'sRSMEyeSocketLowerColor''
namespace f4m_142bb3130 {
// src: PC_PDB_2019 0x142a4d130: sRSMEyeSocketLowerColor. One definition, two functions: its dynamic initializer 0x142a4d130 and its atexit
// destructor 0x142bb3130.
SettingT<GameSettingCollection> sRSMEyeSocketLowerColor("sRSMEyeSocketLowerColor", "Eye Tint");
}   // namespace f4m_142bb3130

// @f4 0x142bb3160
// `dynamic atexit destructor for 'sRSMEyeSocketUpperColor''
namespace f4m_142bb3170 {
// src: PC_PDB_2019 0x142a4d190: sRSMEyeSocketUpperColor. One definition, two functions: its dynamic initializer 0x142a4d190 and its atexit
// destructor 0x142bb3170.
SettingT<GameSettingCollection> sRSMEyeSocketUpperColor("sRSMEyeSocketUpperColor", "Eye Shadow");
}   // namespace f4m_142bb3170

// @f4 0x142bb31a0
// `dynamic atexit destructor for 'sRSMEyeTypes''
namespace f4m_142bb31b0 {
// src: PC_PDB_2019 0x142a4d1f0: sRSMEyeTypes. One definition, two functions: its dynamic initializer 0x142a4d1f0 and its atexit
// destructor 0x142bb31b0.
SettingT<GameSettingCollection> sRSMEyeTypes("sRSMEyeTypes", "Eye Shape");
}   // namespace f4m_142bb31b0

// @f4 0x142bb31e0
// `dynamic atexit destructor for 'sRSMEyeWidth''
namespace f4m_142bb31f0 {
// src: PC_PDB_2019 0x142a4d250: sRSMEyeWidth. One definition, two functions: its dynamic initializer 0x142a4d250 and its atexit
// destructor 0x142bb31f0.
SettingT<GameSettingCollection> sRSMEyeWidth("sRSMEyeWidth", "Eye Width");
}   // namespace f4m_142bb31f0

// @f4 0x142bb3220
// `dynamic atexit destructor for 'sRSMEyelinerColor''
namespace f4m_142bb3230 {
// src: PC_PDB_2019 0x142a4d2b0: sRSMEyelinerColor. One definition, two functions: its dynamic initializer 0x142a4d2b0 and its atexit
// destructor 0x142bb3230.
SettingT<GameSettingCollection> sRSMEyelinerColor("sRSMEyelinerColor", "Eyeliner Color");
}   // namespace f4m_142bb3230

// @f4 0x142bb3260
// `dynamic atexit destructor for 'sRSMEyes''
namespace f4m_142bb3270 {
// src: PC_PDB_2019 0x142a4d310: sRSMEyes. One definition, two functions: its dynamic initializer 0x142a4d310 and its atexit
// destructor 0x142bb3270.
SettingT<GameSettingCollection> sRSMEyes("sRSMEyes", "Eyes");
}   // namespace f4m_142bb3270

// @f4 0x142bb32a0
// `dynamic atexit destructor for 'sRSMFace''
namespace f4m_142bb32b0 {
// src: PC_PDB_2019 0x142a4d370: sRSMFace. One definition, two functions: its dynamic initializer 0x142a4d370 and its atexit
// destructor 0x142bb32b0.
SettingT<GameSettingCollection> sRSMFace("sRSMFace", "Face");
}   // namespace f4m_142bb32b0

// @f4 0x142bb32e0
// `dynamic atexit destructor for 'sRSMFacialHairColorPresets''
namespace f4m_142bb32f0 {
// src: PC_PDB_2019 0x142a4d3d0: sRSMFacialHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d3d0 and its atexit
// destructor 0x142bb32f0.
SettingT<GameSettingCollection> sRSMFacialHairColorPresets("sRSMFacialHairColorPresets", "Facial Hair Color");
}   // namespace f4m_142bb32f0

// @f4 0x142bb3320
// `dynamic atexit destructor for 'sRSMFacialHairPresets''
namespace f4m_142bb3330 {
// src: PC_PDB_2019 0x142a4d430: sRSMFacialHairPresets. One definition, two functions: its dynamic initializer 0x142a4d430 and its atexit
// destructor 0x142bb3330.
SettingT<GameSettingCollection> sRSMFacialHairPresets("sRSMFacialHairPresets", "Facial Hair");
}   // namespace f4m_142bb3330

// @f4 0x142bb3360
// `dynamic atexit destructor for 'sRSMForeheadColor''
namespace f4m_142bb3370 {
// src: PC_PDB_2019 0x142a4d490: sRSMForeheadColor. One definition, two functions: its dynamic initializer 0x142a4d490 and its atexit
// destructor 0x142bb3370.
SettingT<GameSettingCollection> sRSMForeheadColor("sRSMForeheadColor", "Forehead Color");
}   // namespace f4m_142bb3370

// @f4 0x142bb33a0
// `dynamic atexit destructor for 'sRSMHair''
namespace f4m_142bb33b0 {
// src: PC_PDB_2019 0x142a4d4f0: sRSMHair. One definition, two functions: its dynamic initializer 0x142a4d4f0 and its atexit
// destructor 0x142bb33b0.
SettingT<GameSettingCollection> sRSMHair("sRSMHair", "Hair");
}   // namespace f4m_142bb33b0

// @f4 0x142bb33e0
// `dynamic atexit destructor for 'sRSMHairColorPresets''
namespace f4m_142bb33f0 {
// src: PC_PDB_2019 0x142a4d550: sRSMHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d550 and its atexit
// destructor 0x142bb33f0.
SettingT<GameSettingCollection> sRSMHairColorPresets("sRSMHairColorPresets", "Hair Color");
}   // namespace f4m_142bb33f0

// @f4 0x142bb3420
// `dynamic atexit destructor for 'sRSMHairPresets''
namespace f4m_142bb3430 {
// src: PC_PDB_2019 0x142a4d5b0: sRSMHairPresets. One definition, two functions: its dynamic initializer 0x142a4d5b0 and its atexit
// destructor 0x142bb3430.
SettingT<GameSettingCollection> sRSMHairPresets("sRSMHairPresets", "Hair");
}   // namespace f4m_142bb3430

// @f4 0x142bb3460
// `dynamic atexit destructor for 'sRSMHead''
namespace f4m_142bb3470 {
// src: PC_PDB_2019 0x142a4d610: sRSMHead. One definition, two functions: its dynamic initializer 0x142a4d610 and its atexit
// destructor 0x142bb3470.
SettingT<GameSettingCollection> sRSMHead("sRSMHead", "Head");
}   // namespace f4m_142bb3470

// @f4 0x142bb34a0
// `dynamic atexit destructor for 'sRSMHeadPresets''
namespace f4m_142bb34b0 {
// src: PC_PDB_2019 0x142a4d670: sRSMHeadPresets. One definition, two functions: its dynamic initializer 0x142a4d670 and its atexit
// destructor 0x142bb34b0.
SettingT<GameSettingCollection> sRSMHeadPresets("sRSMHeadPresets", "Presets");
}   // namespace f4m_142bb34b0

// @f4 0x142bb34e0
// `dynamic atexit destructor for 'sRSMJawForward''
namespace f4m_142bb34f0 {
// src: PC_PDB_2019 0x142a4d6d0: sRSMJawForward. One definition, two functions: its dynamic initializer 0x142a4d6d0 and its atexit
// destructor 0x142bb34f0.
SettingT<GameSettingCollection> sRSMJawForward("sRSMJawForward", "Jaw Forward");
}   // namespace f4m_142bb34f0

// @f4 0x142bb3520
// `dynamic atexit destructor for 'sRSMJawHeight''
namespace f4m_142bb3530 {
// src: PC_PDB_2019 0x142a4d730: sRSMJawHeight. One definition, two functions: its dynamic initializer 0x142a4d730 and its atexit
// destructor 0x142bb3530.
SettingT<GameSettingCollection> sRSMJawHeight("sRSMJawHeight", "Jaw Height");
}   // namespace f4m_142bb3530

// @f4 0x142bb3560
// `dynamic atexit destructor for 'sRSMJawWidth''
namespace f4m_142bb3570 {
// src: PC_PDB_2019 0x142a4d790: sRSMJawWidth. One definition, two functions: its dynamic initializer 0x142a4d790 and its atexit
// destructor 0x142bb3570.
SettingT<GameSettingCollection> sRSMJawWidth("sRSMJawWidth", "Jaw Width");
}   // namespace f4m_142bb3570

// @f4 0x142bb35a0
// `dynamic atexit destructor for 'sRSMLaughLines''
namespace f4m_142bb35b0 {
// src: PC_PDB_2019 0x142a4d7f0: sRSMLaughLines. One definition, two functions: its dynamic initializer 0x142a4d7f0 and its atexit
// destructor 0x142bb35b0.
SettingT<GameSettingCollection> sRSMLaughLines("sRSMLaughLines", "Laugh Lines");
}   // namespace f4m_142bb35b0

// @f4 0x142bb35e0
// `dynamic atexit destructor for 'sRSMLipColor''
namespace f4m_142bb35f0 {
// src: PC_PDB_2019 0x142a4d850: sRSMLipColor. One definition, two functions: its dynamic initializer 0x142a4d850 and its atexit
// destructor 0x142bb35f0.
SettingT<GameSettingCollection> sRSMLipColor("sRSMLipColor", "Lip Color");
}   // namespace f4m_142bb35f0

// @f4 0x142bb3620
// `dynamic atexit destructor for 'sRSMMouth''
namespace f4m_142bb3630 {
// src: PC_PDB_2019 0x142a4d8b0: sRSMMouth. One definition, two functions: its dynamic initializer 0x142a4d8b0 and its atexit
// destructor 0x142bb3630.
SettingT<GameSettingCollection> sRSMMouth("sRSMMouth", "Mouth");
}   // namespace f4m_142bb3630

// @f4 0x142bb3660
// `dynamic atexit destructor for 'sRSMMouthForward''
namespace f4m_142bb3670 {
// src: PC_PDB_2019 0x142a4d910: sRSMMouthForward. One definition, two functions: its dynamic initializer 0x142a4d910 and its atexit
// destructor 0x142bb3670.
SettingT<GameSettingCollection> sRSMMouthForward("sRSMMouthForward", "Mouth Forward");
}   // namespace f4m_142bb3670

// @f4 0x142bb36a0
// `dynamic atexit destructor for 'sRSMMouthHeight''
namespace f4m_142bb36b0 {
// src: PC_PDB_2019 0x142a4d970: sRSMMouthHeight. One definition, two functions: its dynamic initializer 0x142a4d970 and its atexit
// destructor 0x142bb36b0.
SettingT<GameSettingCollection> sRSMMouthHeight("sRSMMouthHeight", "Mouth Height");
}   // namespace f4m_142bb36b0

// @f4 0x142bb36e0
// `dynamic atexit destructor for 'sRSMMouthTypes''
namespace f4m_142bb36f0 {
// src: PC_PDB_2019 0x142a4d9d0: sRSMMouthTypes. One definition, two functions: its dynamic initializer 0x142a4d9d0 and its atexit
// destructor 0x142bb36f0.
SettingT<GameSettingCollection> sRSMMouthTypes("sRSMMouthTypes", "Mouth Shape");
}   // namespace f4m_142bb36f0

// @f4 0x142bb3720
// `dynamic atexit destructor for 'sRSMName''
namespace f4m_142bb3730 {
// src: PC_PDB_2019 0x142a4da30: sRSMName. One definition, two functions: its dynamic initializer 0x142a4da30 and its atexit
// destructor 0x142bb3730.
SettingT<GameSettingCollection> sRSMName("sRSMName", "Name");
}   // namespace f4m_142bb3730

// @f4 0x142bb3760
// `dynamic atexit destructor for 'sRSMNameWarning''
namespace f4m_142bb3770 {
// src: PC_PDB_2019 0x142a4da90: sRSMNameWarning. One definition, two functions: its dynamic initializer 0x142a4da90 and its atexit
// destructor 0x142bb3770.
SettingT<GameSettingCollection> sRSMNameWarning("sRSMNameWarning", "Rename character.");
}   // namespace f4m_142bb3770

// @f4 0x142bb37a0
// `dynamic atexit destructor for 'sRSMNeckColor''
namespace f4m_142bb37b0 {
// src: PC_PDB_2019 0x142a4daf0: sRSMNeckColor. One definition, two functions: its dynamic initializer 0x142a4daf0 and its atexit
// destructor 0x142bb37b0.
SettingT<GameSettingCollection> sRSMNeckColor("sRSMNeckColor", "Neck Color");
}   // namespace f4m_142bb37b0

// @f4 0x142bb37e0
// `dynamic atexit destructor for 'sRSMNoseColor''
namespace f4m_142bb37f0 {
// src: PC_PDB_2019 0x142a4db50: sRSMNoseColor. One definition, two functions: its dynamic initializer 0x142a4db50 and its atexit
// destructor 0x142bb37f0.
SettingT<GameSettingCollection> sRSMNoseColor("sRSMNoseColor", "Nose Color");
}   // namespace f4m_142bb37f0

// @f4 0x142bb3820
// `dynamic atexit destructor for 'sRSMNoseHeight''
namespace f4m_142bb3830 {
// src: PC_PDB_2019 0x142a4dbb0: sRSMNoseHeight. One definition, two functions: its dynamic initializer 0x142a4dbb0 and its atexit
// destructor 0x142bb3830.
SettingT<GameSettingCollection> sRSMNoseHeight("sRSMNoseHeight", "Nose Height");
}   // namespace f4m_142bb3830

// @f4 0x142bb3860
// `dynamic atexit destructor for 'sRSMNoseLength''
namespace f4m_142bb3870 {
// src: PC_PDB_2019 0x142a4dc10: sRSMNoseLength. One definition, two functions: its dynamic initializer 0x142a4dc10 and its atexit
// destructor 0x142bb3870.
SettingT<GameSettingCollection> sRSMNoseLength("sRSMNoseLength", "Nose Length");
}   // namespace f4m_142bb3870

// @f4 0x142bb38a0
// `dynamic atexit destructor for 'sRSMNoseTypes''
namespace f4m_142bb38b0 {
// src: PC_PDB_2019 0x142a4dc70: sRSMNoseTypes. One definition, two functions: its dynamic initializer 0x142a4dc70 and its atexit
// destructor 0x142bb38b0.
SettingT<GameSettingCollection> sRSMNoseTypes("sRSMNoseTypes", "Nose Type");
}   // namespace f4m_142bb38b0

// @f4 0x142bb38e0
// `dynamic atexit destructor for 'sRSMPaint''
namespace f4m_142bb38f0 {
// src: PC_PDB_2019 0x142a4dcd0: sRSMPaint. One definition, two functions: its dynamic initializer 0x142a4dcd0 and its atexit
// destructor 0x142bb38f0.
SettingT<GameSettingCollection> sRSMPaint("sRSMPaint", "War Paint");
}   // namespace f4m_142bb38f0

// @f4 0x142bb3920
// `dynamic atexit destructor for 'sRSMPaintColor''
namespace f4m_142bb3930 {
// src: PC_PDB_2019 0x142a4dd30: sRSMPaintColor. One definition, two functions: its dynamic initializer 0x142a4dd30 and its atexit
// destructor 0x142bb3930.
SettingT<GameSettingCollection> sRSMPaintColor("sRSMPaintColor", "War Paint Color");
}   // namespace f4m_142bb3930

// @f4 0x142bb3960
// `dynamic atexit destructor for 'sRSMRace''
namespace f4m_142bb3970 {
// src: PC_PDB_2019 0x142a4dd90: sRSMRace. One definition, two functions: its dynamic initializer 0x142a4dd90 and its atexit
// destructor 0x142bb3970.
SettingT<GameSettingCollection> sRSMRace("sRSMRace", "Race");
}   // namespace f4m_142bb3970

// @f4 0x142bb39a0
// `dynamic atexit destructor for 'sRSMScars''
namespace f4m_142bb39b0 {
// src: PC_PDB_2019 0x142a4ddf0: sRSMScars. One definition, two functions: its dynamic initializer 0x142a4ddf0 and its atexit
// destructor 0x142bb39b0.
SettingT<GameSettingCollection> sRSMScars("sRSMScars", "Scars");
}   // namespace f4m_142bb39b0

// @f4 0x142bb39e0
// `dynamic atexit destructor for 'sRSMSex''
namespace f4m_142bb39f0 {
// src: PC_PDB_2019 0x142a4de50: sRSMSex. One definition, two functions: its dynamic initializer 0x142a4de50 and its atexit
// destructor 0x142bb39f0.
SettingT<GameSettingCollection> sRSMSex("sRSMSex", "Sex");
}   // namespace f4m_142bb39f0

// @f4 0x142bb3a20
// `dynamic atexit destructor for 'sRSMSkinColor''
namespace f4m_142bb3a30 {
// src: PC_PDB_2019 0x142a4deb0: sRSMSkinColor. One definition, two functions: its dynamic initializer 0x142a4deb0 and its atexit
// destructor 0x142bb3a30.
SettingT<GameSettingCollection> sRSMSkinColor("sRSMSkinColor", "Skin Tone");
}   // namespace f4m_142bb3a30

// @f4 0x142bb3a60
// `dynamic atexit destructor for 'sRSMTone''
namespace f4m_142bb3a70 {
// src: PC_PDB_2019 0x142a4df10: sRSMTone. One definition, two functions: its dynamic initializer 0x142a4df10 and its atexit
// destructor 0x142bb3a70.
SettingT<GameSettingCollection> sRSMTone("sRSMTone", "Skin Tone");
}   // namespace f4m_142bb3a70

// @f4 0x142bb3aa0
// `dynamic atexit destructor for 'sRSMWeight''
namespace f4m_142bb3ab0 {
// src: PC_PDB_2019 0x142a4df70: sRSMWeight. One definition, two functions: its dynamic initializer 0x142a4df70 and its atexit
// destructor 0x142bb3ab0.
SettingT<GameSettingCollection> sRSMWeight("sRSMWeight", "Weight");
}   // namespace f4m_142bb3ab0

// @f4 0x142bb3ae0
// `dynamic atexit destructor for 'sRadSoundTierThresholds''
namespace f4m_142bb3af0 {
// src: PC_PDB_2019 0x142a4dfd0: sRadSoundTierThresholds. One definition, two functions: its dynamic initializer 0x142a4dfd0 and its atexit
// destructor 0x142bb3af0.
SettingT<GameSettingCollection> sRadSoundTierThresholds("sRadSoundTierThresholds", "1,5,10,17,25,35");
}   // namespace f4m_142bb3af0

// @f4 0x142bb3b20
// `dynamic atexit destructor for 'sRadioSignalLost''
namespace f4m_142bb3b30 {
// src: PC_PDB_2019 0x142a4e030: sRadioSignalLost. One definition, two functions: its dynamic initializer 0x142a4e030 and its atexit
// destructor 0x142bb3b30.
SettingT<GameSettingCollection> sRadioSignalLost("sRadioSignalLost", "%s signal lost.");
}   // namespace f4m_142bb3b30

// @f4 0x142bb3b60
// `dynamic atexit destructor for 'sRadioStationDefaultName''
namespace f4m_142bb3b70 {
// src: PC_PDB_2019 0x142a4e090: sRadioStationDefaultName. One definition, two functions: its dynamic initializer 0x142a4e090 and its atexit
// destructor 0x142bb3b70.
SettingT<GameSettingCollection> sRadioStationDefaultName("sRadioStationDefaultName", "Radio");
}   // namespace f4m_142bb3b70

// @f4 0x142bb3ba0
// `dynamic atexit destructor for 'sRadioStationDiscovered''
namespace f4m_142bb3bb0 {
// src: PC_PDB_2019 0x142a4e0f0: sRadioStationDiscovered. One definition, two functions: its dynamic initializer 0x142a4e0f0 and its atexit
// destructor 0x142bb3bb0.
SettingT<GameSettingCollection> sRadioStationDiscovered("sRadioStationDiscovered", "%s signal found.");
}   // namespace f4m_142bb3bb0

// @f4 0x142bb3be0
// `dynamic atexit destructor for 'sRangeText''
namespace f4m_142bb3bf0 {
// src: PC_PDB_2019 0x142a4e150: sRangeText. One definition, two functions: its dynamic initializer 0x142a4e150 and its atexit
// destructor 0x142bb3bf0.
SettingT<GameSettingCollection> sRangeText("sRangeText", "Range");
}   // namespace f4m_142bb3bf0

// @f4 0x142bb3c20
// `dynamic atexit destructor for 'sRanksText''
namespace f4m_142bb3c30 {
// src: PC_PDB_2019 0x142a4e1b0: sRanksText. One definition, two functions: its dynamic initializer 0x142a4e1b0 and its atexit
// destructor 0x142bb3c30.
SettingT<GameSettingCollection> sRanksText("sRanksText", "Ranks");
}   // namespace f4m_142bb3c30

// @f4 0x142bb3c60
// `dynamic atexit destructor for 'sRead''
namespace f4m_142bb3c70 {
// src: PC_PDB_2019 0x142a4e210: sRead. One definition, two functions: its dynamic initializer 0x142a4e210 and its atexit
// destructor 0x142bb3c70.
SettingT<GameSettingCollection> sRead("sRead", "Read");
}   // namespace f4m_142bb3c70

// @f4 0x142bb3ca0
// `dynamic atexit destructor for 'sRemoteActivation''
namespace f4m_142bb3cb0 {
// src: PC_PDB_2019 0x142a4e270: sRemoteActivation. One definition, two functions: its dynamic initializer 0x142a4e270 and its atexit
// destructor 0x142bb3cb0.
SettingT<GameSettingCollection> sRemoteActivation("sRemoteActivation", "This object is activated from somewhere else.");
}   // namespace f4m_142bb3cb0

// @f4 0x142bb3ce0
// `dynamic atexit destructor for 'sRemove''
namespace f4m_142bb3cf0 {
// src: PC_PDB_2019 0x142a4e2d0: sRemove. One definition, two functions: its dynamic initializer 0x142a4e2d0 and its atexit
// destructor 0x142bb3cf0.
SettingT<GameSettingCollection> sRemove("sRemove", "Remove");
}   // namespace f4m_142bb3cf0

// @f4 0x142bb3d20
// `dynamic atexit destructor for 'sRemoveCrimeGold''
namespace f4m_142bb3d30 {
// src: PC_PDB_2019 0x142a4e330: sRemoveCrimeGold. One definition, two functions: its dynamic initializer 0x142a4e330 and its atexit
// destructor 0x142bb3d30.
SettingT<GameSettingCollection> sRemoveCrimeGold("sRemoveCrimeGold", "crimegold removed from");
}   // namespace f4m_142bb3d30

// @f4 0x142bb3d60
// `dynamic atexit destructor for 'sRemoveItemfromInventory''
namespace f4m_142bb3d70 {
// src: PC_PDB_2019 0x142a4e390: sRemoveItemfromInventory. One definition, two functions: its dynamic initializer 0x142a4e390 and its atexit
// destructor 0x142bb3d70.
SettingT<GameSettingCollection> sRemoveItemfromInventory("sRemoveItemfromInventory", "Removed");
}   // namespace f4m_142bb3d70

// @f4 0x142bb3da0
// `dynamic atexit destructor for 'sRenameItem''
namespace f4m_142bb3db0 {
// src: PC_PDB_2019 0x142a4e3f0: sRenameItem. One definition, two functions: its dynamic initializer 0x142a4e3f0 and its atexit
// destructor 0x142bb3db0.
SettingT<GameSettingCollection> sRenameItem("sRenameItem", "Rename Item");
}   // namespace f4m_142bb3db0

// @f4 0x142bb3de0
// `dynamic atexit destructor for 'sRepair''
namespace f4m_142bb3df0 {
// src: PC_PDB_2019 0x142a4e450: sRepair. One definition, two functions: its dynamic initializer 0x142a4e450 and its atexit
// destructor 0x142bb3df0.
SettingT<GameSettingCollection> sRepair("sRepair", "REPAIR");
}   // namespace f4m_142bb3df0

// @f4 0x142bb3e20
// `dynamic atexit destructor for 'sRepairAllItems''
namespace f4m_142bb3e30 {
// src: PC_PDB_2019 0x142a4e4b0: sRepairAllItems. One definition, two functions: its dynamic initializer 0x142a4e4b0 and its atexit
// destructor 0x142bb3e30.
SettingT<GameSettingCollection> sRepairAllItems("sRepairAllItems", "Repair All (%d)");
}   // namespace f4m_142bb3e30

// @f4 0x142bb3e60
// `dynamic atexit destructor for 'sRepairCost''
namespace f4m_142bb3e70 {
// src: PC_PDB_2019 0x142a4e510: sRepairCost. One definition, two functions: its dynamic initializer 0x142a4e510 and its atexit
// destructor 0x142bb3e70.
SettingT<GameSettingCollection> sRepairCost("sRepairCost", "Cost: %d caps");
}   // namespace f4m_142bb3e70

// @f4 0x142bb3ea0
// `dynamic atexit destructor for 'sRepairItem''
namespace f4m_142bb3eb0 {
// src: PC_PDB_2019 0x142a4e570: sRepairItem. One definition, two functions: its dynamic initializer 0x142a4e570 and its atexit
// destructor 0x142bb3eb0.
SettingT<GameSettingCollection> sRepairItem("sRepairItem", "Repair");
}   // namespace f4m_142bb3eb0

// @f4 0x142bb3ee0
// `dynamic atexit destructor for 'sRepairServicesTitle''
namespace f4m_142bb3ef0 {
// src: PC_PDB_2019 0x142a4e5d0: sRepairServicesTitle. One definition, two functions: its dynamic initializer 0x142a4e5d0 and its atexit
// destructor 0x142bb3ef0.
SettingT<GameSettingCollection> sRepairServicesTitle("sRepairServicesTitle", "Repair Services");
}   // namespace f4m_142bb3ef0

// @f4 0x142bb3f20
// `dynamic atexit destructor for 'sRepairSkill''
namespace f4m_142bb3f30 {
// src: PC_PDB_2019 0x142a4e630: sRepairSkill. One definition, two functions: its dynamic initializer 0x142a4e630 and its atexit
// destructor 0x142bb3f30.
SettingT<GameSettingCollection> sRepairSkill("sRepairSkill", "Repair Skill");
}   // namespace f4m_142bb3f30

// @f4 0x142bb3f60
// `dynamic atexit destructor for 'sRepairSkillTooLow''
namespace f4m_142bb3f70 {
// src: PC_PDB_2019 0x142a4e690: sRepairSkillTooLow. One definition, two functions: its dynamic initializer 0x142a4e690 and its atexit
// destructor 0x142bb3f70.
SettingT<GameSettingCollection> sRepairSkillTooLow("sRepairSkillTooLow", "%d%s REPAIR SKILL NEEDED");
}   // namespace f4m_142bb3f70

// @f4 0x142bb3fa0
// `dynamic atexit destructor for 'sRequiredComponents''
namespace f4m_142bb3fb0 {
// src: PC_PDB_2019 0x142a4e6f0: sRequiredComponents. One definition, two functions: its dynamic initializer 0x142a4e6f0 and its atexit
// destructor 0x142bb3fb0.
SettingT<GameSettingCollection> sRequiredComponents("sRequiredComponents", "Required Components");
}   // namespace f4m_142bb3fb0

// @f4 0x142bb3fe0
// `dynamic atexit destructor for 'sRequirements''
namespace f4m_142bb3ff0 {
// src: PC_PDB_2019 0x142a4e750: sRequirements. One definition, two functions: its dynamic initializer 0x142a4e750 and its atexit
// destructor 0x142bb3ff0.
SettingT<GameSettingCollection> sRequirements("sRequirements", "Requirements");
}   // namespace f4m_142bb3ff0

// @f4 0x142bb4020
// `dynamic atexit destructor for 'sRequirementsNone''
namespace f4m_142bb4030 {
// src: PC_PDB_2019 0x142a4e7b0: sRequirementsNone. One definition, two functions: its dynamic initializer 0x142a4e7b0 and its atexit
// destructor 0x142bb4030.
SettingT<GameSettingCollection> sRequirementsNone("sRequirementsNone", "none");
}   // namespace f4m_142bb4030

// @f4 0x142bb4060
// `dynamic atexit destructor for 'sRequirementsText''
namespace f4m_142bb4070 {
// src: PC_PDB_2019 0x142a4e810: sRequirementsText. One definition, two functions: its dynamic initializer 0x142a4e810 and its atexit
// destructor 0x142bb4070.
SettingT<GameSettingCollection> sRequirementsText("sRequirementsText", "Requires: ");
}   // namespace f4m_142bb4070

// @f4 0x142bb40a0
// `dynamic atexit destructor for 'sRestartBecauseContentRemoved''
namespace f4m_142bb40b0 {
// src: PC_PDB_2019 0x142a4e870: sRestartBecauseContentRemoved. One definition, two functions: its dynamic initializer 0x142a4e870 and its atexit
// destructor 0x142bb40b0.
SettingT<GameSettingCollection> sRestartBecauseContentRemoved("sRestartBecauseContentRemoved", "The game must restart now because downloaded content has been removed.");
}   // namespace f4m_142bb40b0

// @f4 0x142bb40e0
// `dynamic atexit destructor for 'sRestartSignedOut''
namespace f4m_142bb40f0 {
// src: PC_PDB_2019 0x142a4e8d0: sRestartSignedOut. One definition, two functions: its dynamic initializer 0x142a4e8d0 and its atexit
// destructor 0x142bb40f0.
SettingT<GameSettingCollection> sRestartSignedOut("sRestartSignedOut", "You have signed out of your profile and will now be returned to the main menu.");
}   // namespace f4m_142bb40f0

// @f4 0x142bb4120
// `dynamic atexit destructor for 'sRestartToUseNewContent''
namespace f4m_142bb4130 {
// src: PC_PDB_2019 0x142a4e930: sRestartToUseNewContent. One definition, two functions: its dynamic initializer 0x142a4e930 and its atexit
// destructor 0x142bb4130.
SettingT<GameSettingCollection> sRestartToUseNewContent("sRestartToUseNewContent", "New content has been added.  You will need to restart to use this content.  All unsaved progress will be lost.");
}   // namespace f4m_142bb4130

// @f4 0x142bb4160
// `dynamic atexit destructor for 'sRestartToUseProfileContent''
namespace f4m_142bb4170 {
// src: PC_PDB_2019 0x142a4e990: sRestartToUseProfileContent. One definition, two functions: its dynamic initializer 0x142a4e990 and its atexit
// destructor 0x142bb4170.
SettingT<GameSettingCollection> sRestartToUseProfileContent("sRestartToUseProfileContent", "In order to use the downloaded content associated with this profile, you will need to restart.");
}   // namespace f4m_142bb4170

// @f4 0x142bb41a0
// `dynamic atexit destructor for 'sRestoration''
namespace f4m_142bb41b0 {
// src: PC_PDB_2019 0x142a4e9f0: sRestoration. One definition, two functions: its dynamic initializer 0x142a4e9f0 and its atexit
// destructor 0x142bb41b0.
SettingT<GameSettingCollection> sRestoration("sRestoration", "RESTORATION");
}   // namespace f4m_142bb41b0

// @f4 0x142bb41e0
// `dynamic atexit destructor for 'sReturn''
namespace f4m_142bb41f0 {
// src: PC_PDB_2019 0x142a4ea50: sReturn. One definition, two functions: its dynamic initializer 0x142a4ea50 and its atexit
// destructor 0x142bb41f0.
SettingT<GameSettingCollection> sReturn("sReturn", "Return");
}   // namespace f4m_142bb41f0

// @f4 0x142bb4220
// `dynamic atexit destructor for 'sRewardXP''
namespace f4m_142bb4230 {
// src: PC_PDB_2019 0x142a4eab0: sRewardXP. One definition, two functions: its dynamic initializer 0x142a4eab0 and its atexit
// destructor 0x142bb4230.
SettingT<GameSettingCollection> sRewardXP("sRewardXP", "Experience Points Earned");
}   // namespace f4m_142bb4230

// @f4 0x142bb4260
// `dynamic atexit destructor for 'sRewardXPIcon''
namespace f4m_142bb4270 {
// src: PC_PDB_2019 0x142a4eb10: sRewardXPIcon. One definition, two functions: its dynamic initializer 0x142a4eb10 and its atexit
// destructor 0x142bb4270.
SettingT<GameSettingCollection> sRewardXPIcon("sRewardXPIcon", "Interface\\Shared\\Messages\\glow_XP_Gain.dds");
}   // namespace f4m_142bb4270

// @f4 0x142bb42a0
// `dynamic atexit destructor for 'sRide''
namespace f4m_142bb42b0 {
// src: PC_PDB_2019 0x142a4eb70: sRide. One definition, two functions: its dynamic initializer 0x142a4eb70 and its atexit
// destructor 0x142bb42b0.
SettingT<GameSettingCollection> sRide("sRide", "Ride");
}   // namespace f4m_142bb42b0

// @f4 0x142bb42e0
// `dynamic atexit destructor for 'sSaveFailed''
namespace f4m_142bb42f0 {
// src: PC_PDB_2019 0x142a4ebd0: sSaveFailed. One definition, two functions: its dynamic initializer 0x142a4ebd0 and its atexit
// destructor 0x142bb42f0.
SettingT<GameSettingCollection> sSaveFailed("sSaveFailed", "Save failed.");
}   // namespace f4m_142bb42f0

// @f4 0x142bb4320
// `dynamic atexit destructor for 'sSaveGameContentIsMissing''
namespace f4m_142bb4330 {
// src: PC_PDB_2019 0x142a4ec30: sSaveGameContentIsMissing. One definition, two functions: its dynamic initializer 0x142a4ec30 and its atexit
// destructor 0x142bb4330.
SettingT<GameSettingCollection> sSaveGameContentIsMissing("sSaveGameContentIsMissing", "This save relies on content that is no longer present. Some objects may no longer be available. Continue Loading?");
}   // namespace f4m_142bb4330

// @f4 0x142bb4360
// `dynamic atexit destructor for 'sSaveGameCorrupt''
namespace f4m_142bb4370 {
// src: PC_PDB_2019 0x142a4ec90: sSaveGameCorrupt. One definition, two functions: its dynamic initializer 0x142a4ec90 and its atexit
// destructor 0x142bb4370.
SettingT<GameSettingCollection> sSaveGameCorrupt("sSaveGameCorrupt", "SAVE CORRUPT");
}   // namespace f4m_142bb4370

// @f4 0x142bb43a0
// `dynamic atexit destructor for 'sSaveGameCorruptMenuMessage''
namespace f4m_142bb43b0 {
// src: PC_PDB_2019 0x142a4ecf0: sSaveGameCorruptMenuMessage. One definition, two functions: its dynamic initializer 0x142a4ecf0 and its atexit
// destructor 0x142bb43b0.
SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage("sSaveGameCorruptMenuMessage", "The save game is corrupt and cannot be loaded.");
}   // namespace f4m_142bb43b0

// @f4 0x142bb43e0
// `dynamic atexit destructor for 'sSaveGameIsCorrupt''
namespace f4m_142bb43f0 {
// src: PC_PDB_2019 0x142a4ed50: sSaveGameIsCorrupt. One definition, two functions: its dynamic initializer 0x142a4ed50 and its atexit
// destructor 0x142bb43f0.
SettingT<GameSettingCollection> sSaveGameIsCorrupt("sSaveGameIsCorrupt", "The save game is corrupt.  Returning to game.");
}   // namespace f4m_142bb43f0

// @f4 0x142bb4420
// `dynamic atexit destructor for 'sSaveGameNoLongerAvailable''
namespace f4m_142bb4430 {
// src: PC_PDB_2019 0x142a4edb0: sSaveGameNoLongerAvailable. One definition, two functions: its dynamic initializer 0x142a4edb0 and its atexit
// destructor 0x142bb4430.
SettingT<GameSettingCollection> sSaveGameNoLongerAvailable("sSaveGameNoLongerAvailable", "The save game is no longer available.  Returning to game.");
}   // namespace f4m_142bb4430

// @f4 0x142bb4460
// `dynamic atexit destructor for 'sSaveGameNoMasterFilesFound''
namespace f4m_142bb4470 {
// src: PC_PDB_2019 0x142a4ee10: sSaveGameNoMasterFilesFound. One definition, two functions: its dynamic initializer 0x142a4ee10 and its atexit
// destructor 0x142bb4470.
SettingT<GameSettingCollection> sSaveGameNoMasterFilesFound("sSaveGameNoMasterFilesFound", "None of the master files used in this save game are loaded.  Returning to game.");
}   // namespace f4m_142bb4470

// @f4 0x142bb44a0
// `dynamic atexit destructor for 'sSaveGameOldVersion''
namespace f4m_142bb44b0 {
// src: PC_PDB_2019 0x142a4ee70: sSaveGameOldVersion. One definition, two functions: its dynamic initializer 0x142a4ee70 and its atexit
// destructor 0x142bb44b0.
SettingT<GameSettingCollection> sSaveGameOldVersion("sSaveGameOldVersion", "SAVE OBSOLETE");
}   // namespace f4m_142bb44b0

// @f4 0x142bb44e0
// `dynamic atexit destructor for 'sSaveNotAvailable''
namespace f4m_142bb44f0 {
// src: PC_PDB_2019 0x142a4eed0: sSaveNotAvailable. One definition, two functions: its dynamic initializer 0x142a4eed0 and its atexit
// destructor 0x142bb44f0.
SettingT<GameSettingCollection> sSaveNotAvailable("sSaveNotAvailable", "No valid save game found.");
}   // namespace f4m_142bb44f0

// @f4 0x142bb4520
// `dynamic atexit destructor for 'sSaveOverSaveGame''
namespace f4m_142bb4530 {
// src: PC_PDB_2019 0x142a4ef30: sSaveOverSaveGame. One definition, two functions: its dynamic initializer 0x142a4ef30 and its atexit
// destructor 0x142bb4530.
SettingT<GameSettingCollection> sSaveOverSaveGame("sSaveOverSaveGame", "Are you sure you want to overwrite this save game?");
}   // namespace f4m_142bb4530

// @f4 0x142bb4560
// `dynamic atexit destructor for 'sSaveSuccessful''
namespace f4m_142bb4570 {
// src: PC_PDB_2019 0x142a4ef90: sSaveSuccessful. One definition, two functions: its dynamic initializer 0x142a4ef90 and its atexit
// destructor 0x142bb4570.
SettingT<GameSettingCollection> sSaveSuccessful("sSaveSuccessful", "Save successful.");
}   // namespace f4m_142bb4570

// @f4 0x142bb45a0
// `dynamic atexit destructor for 'sSceneBlockingActorActivation''
namespace f4m_142bb45b0 {
// src: PC_PDB_2019 0x142a4eff0: sSceneBlockingActorActivation. One definition, two functions: its dynamic initializer 0x142a4eff0 and its atexit
// destructor 0x142bb45b0.
SettingT<GameSettingCollection> sSceneBlockingActorActivation("sSceneBlockingActorActivation", "This person is in a conversation.");
}   // namespace f4m_142bb45b0

// @f4 0x142bb45e0
// `dynamic atexit destructor for 'sScrapItem''
namespace f4m_142bb45f0 {
// src: PC_PDB_2019 0x142a4f050: sScrapItem. One definition, two functions: its dynamic initializer 0x142a4f050 and its atexit
// destructor 0x142bb45f0.
SettingT<GameSettingCollection> sScrapItem("sScrapItem", "Scrap item?");
}   // namespace f4m_142bb45f0

// @f4 0x142bb4620
// `dynamic atexit destructor for 'sScrollEquipped''
namespace f4m_142bb4630 {
// src: PC_PDB_2019 0x142a4f0b0: sScrollEquipped. One definition, two functions: its dynamic initializer 0x142a4f0b0 and its atexit
// destructor 0x142bb4630.
SettingT<GameSettingCollection> sScrollEquipped("sScrollEquipped", " equipped.");
}   // namespace f4m_142bb4630

// @f4 0x142bb4660
// `dynamic atexit destructor for 'sScrolls''
namespace f4m_142bb4670 {
// src: PC_PDB_2019 0x142a4f110: sScrolls. One definition, two functions: its dynamic initializer 0x142a4f110 and its atexit
// destructor 0x142bb4670.
SettingT<GameSettingCollection> sScrolls("sScrolls", "SCROLLS");
}   // namespace f4m_142bb4670

// @f4 0x142bb46a0
// `dynamic atexit destructor for 'sSearch''
namespace f4m_142bb46b0 {
// src: PC_PDB_2019 0x142a4f170: sSearch. One definition, two functions: its dynamic initializer 0x142a4f170 and its atexit
// destructor 0x142bb46b0.
SettingT<GameSettingCollection> sSearch("sSearch", "Search");
}   // namespace f4m_142bb46b0

// @f4 0x142bb46e0
// `dynamic atexit destructor for 'sSelect''
namespace f4m_142bb46f0 {
// src: PC_PDB_2019 0x142a4f1d0: sSelect. One definition, two functions: its dynamic initializer 0x142a4f1d0 and its atexit
// destructor 0x142bb46f0.
SettingT<GameSettingCollection> sSelect("sSelect", "Select");
}   // namespace f4m_142bb46f0

// @f4 0x142bb4720
// `dynamic atexit destructor for 'sSelectBotToMod''
namespace f4m_142bb4730 {
// src: PC_PDB_2019 0x142a4f230: sSelectBotToMod. One definition, two functions: its dynamic initializer 0x142a4f230 and its atexit
// destructor 0x142bb4730.
SettingT<GameSettingCollection> sSelectBotToMod("sSelectBotToMod", "Select Bot:");
}   // namespace f4m_142bb4730

// @f4 0x142bb4760
// `dynamic atexit destructor for 'sSelectItemToRepair''
namespace f4m_142bb4770 {
// src: PC_PDB_2019 0x142a4f290: sSelectItemToRepair. One definition, two functions: its dynamic initializer 0x142a4f290 and its atexit
// destructor 0x142bb4770.
SettingT<GameSettingCollection> sSelectItemToRepair("sSelectItemToRepair", "CHOOSE ITEM TO REPAIR WITH");
}   // namespace f4m_142bb4770

// @f4 0x142bb47a0
// `dynamic atexit destructor for 'sSelfRange''
namespace f4m_142bb47b0 {
// src: PC_PDB_2019 0x142a4f2f0: sSelfRange. One definition, two functions: its dynamic initializer 0x142a4f2f0 and its atexit
// destructor 0x142bb47b0.
SettingT<GameSettingCollection> sSelfRange("sSelfRange", "Self");
}   // namespace f4m_142bb47b0

// @f4 0x142bb47e0
// `dynamic atexit destructor for 'sServeSentenceQuestion''
namespace f4m_142bb47f0 {
// src: PC_PDB_2019 0x142a4f350: sServeSentenceQuestion. One definition, two functions: its dynamic initializer 0x142a4f350 and its atexit
// destructor 0x142bb47f0.
SettingT<GameSettingCollection> sServeSentenceQuestion("sServeSentenceQuestion", "Do you want to serve your time in jail?");
}   // namespace f4m_142bb47f0

// @f4 0x142bb4820
// `dynamic atexit destructor for 'sServeTimeQuestion''
namespace f4m_142bb4830 {
// src: PC_PDB_2019 0x142a4f3b0: sServeTimeQuestion. One definition, two functions: its dynamic initializer 0x142a4f3b0 and its atexit
// destructor 0x142bb4830.
SettingT<GameSettingCollection> sServeTimeQuestion("sServeTimeQuestion", "Do you just want to serve your time?");
}   // namespace f4m_142bb4830

// @f4 0x142bb4860
// `dynamic atexit destructor for 'sSexFemale''
namespace f4m_142bb4870 {
// src: PC_PDB_2019 0x142a4f410: sSexFemale. One definition, two functions: its dynamic initializer 0x142a4f410 and its atexit
// destructor 0x142bb4870.
SettingT<GameSettingCollection> sSexFemale("sSexFemale", "female");
}   // namespace f4m_142bb4870

// @f4 0x142bb48a0
// `dynamic atexit destructor for 'sSexFemalePossessive''
namespace f4m_142bb48b0 {
// src: PC_PDB_2019 0x142a4f470: sSexFemalePossessive. One definition, two functions: its dynamic initializer 0x142a4f470 and its atexit
// destructor 0x142bb48b0.
SettingT<GameSettingCollection> sSexFemalePossessive("sSexFemalePossessive", "her");
}   // namespace f4m_142bb48b0

// @f4 0x142bb48e0
// `dynamic atexit destructor for 'sSexFemalePronoun''
namespace f4m_142bb48f0 {
// src: PC_PDB_2019 0x142a4f4d0: sSexFemalePronoun. One definition, two functions: its dynamic initializer 0x142a4f4d0 and its atexit
// destructor 0x142bb48f0.
SettingT<GameSettingCollection> sSexFemalePronoun("sSexFemalePronoun", "she");
}   // namespace f4m_142bb48f0

// @f4 0x142bb4920
// `dynamic atexit destructor for 'sSexMale''
namespace f4m_142bb4930 {
// src: PC_PDB_2019 0x142a4f530: sSexMale. One definition, two functions: its dynamic initializer 0x142a4f530 and its atexit
// destructor 0x142bb4930.
SettingT<GameSettingCollection> sSexMale("sSexMale", "male");
}   // namespace f4m_142bb4930

// @f4 0x142bb4960
// `dynamic atexit destructor for 'sSexMalePossessive''
namespace f4m_142bb4970 {
// src: PC_PDB_2019 0x142a4f590: sSexMalePossessive. One definition, two functions: its dynamic initializer 0x142a4f590 and its atexit
// destructor 0x142bb4970.
SettingT<GameSettingCollection> sSexMalePossessive("sSexMalePossessive", "his");
}   // namespace f4m_142bb4970

// @f4 0x142bb49a0
// `dynamic atexit destructor for 'sSexMalePronoun''
namespace f4m_142bb49b0 {
// src: PC_PDB_2019 0x142a4f5f0: sSexMalePronoun. One definition, two functions: its dynamic initializer 0x142a4f5f0 and its atexit
// destructor 0x142bb49b0.
SettingT<GameSettingCollection> sSexMalePronoun("sSexMalePronoun", "he");
}   // namespace f4m_142bb49b0

// @f4 0x142bb49e0
// `dynamic atexit destructor for 'sShoutAdded''
namespace f4m_142bb49f0 {
// src: PC_PDB_2019 0x142a4f650: sShoutAdded. One definition, two functions: its dynamic initializer 0x142a4f650 and its atexit
// destructor 0x142bb49f0.
SettingT<GameSettingCollection> sShoutAdded("sShoutAdded", "Word of Power Learned");
}   // namespace f4m_142bb49f0

// @f4 0x142bb4a20
// `dynamic atexit destructor for 'sShouts''
namespace f4m_142bb4a30 {
// src: PC_PDB_2019 0x142a4f6b0: sShouts. One definition, two functions: its dynamic initializer 0x142a4f6b0 and its atexit
// destructor 0x142bb4a30.
SettingT<GameSettingCollection> sShouts("sShouts", "SHOUTS");
}   // namespace f4m_142bb4a30

// @f4 0x142bb4a60
// `dynamic atexit destructor for 'sSit''
namespace f4m_142bb4a70 {
// src: PC_PDB_2019 0x142a4f710: sSit. One definition, two functions: its dynamic initializer 0x142a4f710 and its atexit
// destructor 0x142bb4a70.
SettingT<GameSettingCollection> sSit("sSit", "Sit");
}   // namespace f4m_142bb4a70

// @f4 0x142bb4aa0
// `dynamic atexit destructor for 'sSkillIncreased''
namespace f4m_142bb4ab0 {
// src: PC_PDB_2019 0x142a4f770: sSkillIncreased. One definition, two functions: its dynamic initializer 0x142a4f770 and its atexit
// destructor 0x142bb4ab0.
SettingT<GameSettingCollection> sSkillIncreased("sSkillIncreased", "%s Increased to %i");
}   // namespace f4m_142bb4ab0

// @f4 0x142bb4ae0
// `dynamic atexit destructor for 'sSmall''
namespace f4m_142bb4af0 {
// src: PC_PDB_2019 0x142a4f7d0: sSmall. One definition, two functions: its dynamic initializer 0x142a4f7d0 and its atexit
// destructor 0x142bb4af0.
SettingT<GameSettingCollection> sSmall("sSmall", "Small");
}   // namespace f4m_142bb4af0

// @f4 0x142bb4b20
// `dynamic atexit destructor for 'sSmithingConfirm''
namespace f4m_142bb4b30 {
// src: PC_PDB_2019 0x142a4f830: sSmithingConfirm. One definition, two functions: its dynamic initializer 0x142a4f830 and its atexit
// destructor 0x142bb4b30.
SettingT<GameSettingCollection> sSmithingConfirm("sSmithingConfirm", "Do you want to improve this item?");
}   // namespace f4m_142bb4b30

// @f4 0x142bb4b60
// `dynamic atexit destructor for 'sSmithingMenuDescription''
namespace f4m_142bb4b70 {
// src: PC_PDB_2019 0x142a4f890: sSmithingMenuDescription. One definition, two functions: its dynamic initializer 0x142a4f890 and its atexit
// destructor 0x142bb4b70.
SettingT<GameSettingCollection> sSmithingMenuDescription("sSmithingMenuDescription", "Choose an item to improve");
}   // namespace f4m_142bb4b70

// @f4 0x142bb4ba0
// `dynamic atexit destructor for 'sSneakAttack''
namespace f4m_142bb4bb0 {
// src: PC_PDB_2019 0x142a4f8f0: sSneakAttack. One definition, two functions: its dynamic initializer 0x142a4f8f0 and its atexit
// destructor 0x142bb4bb0.
SettingT<GameSettingCollection> sSneakAttack("sSneakAttack", "Sneak Attack on");
}   // namespace f4m_142bb4bb0

// @f4 0x142bb4be0
// `dynamic atexit destructor for 'sSneakCaution''
namespace f4m_142bb4bf0 {
// src: PC_PDB_2019 0x142a4f950: sSneakCaution. One definition, two functions: its dynamic initializer 0x142a4f950 and its atexit
// destructor 0x142bb4bf0.
SettingT<GameSettingCollection> sSneakCaution("sSneakCaution", "CAUTION");
}   // namespace f4m_142bb4bf0

// @f4 0x142bb4c20
// `dynamic atexit destructor for 'sSneakDanger''
namespace f4m_142bb4c30 {
// src: PC_PDB_2019 0x142a4f9b0: sSneakDanger. One definition, two functions: its dynamic initializer 0x142a4f9b0 and its atexit
// destructor 0x142bb4c30.
SettingT<GameSettingCollection> sSneakDanger("sSneakDanger", "DANGER");
}   // namespace f4m_142bb4c30

// @f4 0x142bb4c60
// `dynamic atexit destructor for 'sSneakDetected''
namespace f4m_142bb4c70 {
// src: PC_PDB_2019 0x142a4fa10: sSneakDetected. One definition, two functions: its dynamic initializer 0x142a4fa10 and its atexit
// destructor 0x142bb4c70.
SettingT<GameSettingCollection> sSneakDetected("sSneakDetected", "DETECTED");
}   // namespace f4m_142bb4c70

// @f4 0x142bb4ca0
// `dynamic atexit destructor for 'sSneakHidden''
namespace f4m_142bb4cb0 {
// src: PC_PDB_2019 0x142a4fa70: sSneakHidden. One definition, two functions: its dynamic initializer 0x142a4fa70 and its atexit
// destructor 0x142bb4cb0.
SettingT<GameSettingCollection> sSneakHidden("sSneakHidden", "HIDDEN");
}   // namespace f4m_142bb4cb0

// @f4 0x142bb4ce0
// `dynamic atexit destructor for 'sSortMethod''
namespace f4m_142bb4cf0 {
// src: PC_PDB_2019 0x142a4fad0: sSortMethod. One definition, two functions: its dynamic initializer 0x142a4fad0 and its atexit
// destructor 0x142bb4cf0.
SettingT<GameSettingCollection> sSortMethod("sSortMethod", "Sort");
}   // namespace f4m_142bb4cf0

// @f4 0x142bb4d20
// `dynamic atexit destructor for 'sSoulCaptured''
namespace f4m_142bb4d30 {
// src: PC_PDB_2019 0x142a4fb30: sSoulCaptured. One definition, two functions: its dynamic initializer 0x142a4fb30 and its atexit
// destructor 0x142bb4d30.
SettingT<GameSettingCollection> sSoulCaptured("sSoulCaptured", "You have captured a soul!");
}   // namespace f4m_142bb4d30

// @f4 0x142bb4d60
// `dynamic atexit destructor for 'sSoulGem''
namespace f4m_142bb4d70 {
// src: PC_PDB_2019 0x142a4fb90: sSoulGem. One definition, two functions: its dynamic initializer 0x142a4fb90 and its atexit
// destructor 0x142bb4d70.
SettingT<GameSettingCollection> sSoulGem("sSoulGem", "Soul Gem");
}   // namespace f4m_142bb4d70

// @f4 0x142bb4da0
// `dynamic atexit destructor for 'sSoulGemTooSmall''
namespace f4m_142bb4db0 {
// src: PC_PDB_2019 0x142a4fbf0: sSoulGemTooSmall. One definition, two functions: its dynamic initializer 0x142a4fbf0 and its atexit
// destructor 0x142bb4db0.
SettingT<GameSettingCollection> sSoulGemTooSmall("sSoulGemTooSmall", "There is no Soul Gem large enough to capture the soul.");
}   // namespace f4m_142bb4db0

// @f4 0x142bb4de0
// `dynamic atexit destructor for 'sSoulGems''
namespace f4m_142bb4df0 {
// src: PC_PDB_2019 0x142a4fc50: sSoulGems. One definition, two functions: its dynamic initializer 0x142a4fc50 and its atexit
// destructor 0x142bb4df0.
SettingT<GameSettingCollection> sSoulGems("sSoulGems", "SOUL GEMS");
}   // namespace f4m_142bb4df0

// @f4 0x142bb4e20
// `dynamic atexit destructor for 'sSpace''
namespace f4m_142bb4e30 {
// src: PC_PDB_2019 0x142a4fcb0: sSpace. One definition, two functions: its dynamic initializer 0x142a4fcb0 and its atexit
// destructor 0x142bb4e30.
SettingT<GameSettingCollection> sSpace("sSpace", " ");
}   // namespace f4m_142bb4e30

// @f4 0x142bb4e60
// `dynamic atexit destructor for 'sSpeechChallengeFailed''
namespace f4m_142bb4e70 {
// src: PC_PDB_2019 0x142a4fd10: sSpeechChallengeFailed. One definition, two functions: its dynamic initializer 0x142a4fd10 and its atexit
// destructor 0x142bb4e70.
SettingT<GameSettingCollection> sSpeechChallengeFailed("sSpeechChallengeFailed", "Persuasion Attempt Failed");
}   // namespace f4m_142bb4e70

// @f4 0x142bb4ea0
// `dynamic atexit destructor for 'sSpellAdded''
namespace f4m_142bb4eb0 {
// src: PC_PDB_2019 0x142a4fd70: sSpellAdded. One definition, two functions: its dynamic initializer 0x142a4fd70 and its atexit
// destructor 0x142bb4eb0.
SettingT<GameSettingCollection> sSpellAdded("sSpellAdded", "New Spell Learned");
}   // namespace f4m_142bb4eb0

// @f4 0x142bb4ee0
// `dynamic atexit destructor for 'sStatsPlayerAP''
namespace f4m_142bb4ef0 {
// src: PC_PDB_2019 0x142a4fdd0: sStatsPlayerAP. One definition, two functions: its dynamic initializer 0x142a4fdd0 and its atexit
// destructor 0x142bb4ef0.
SettingT<GameSettingCollection> sStatsPlayerAP("sStatsPlayerAP", "AP");
}   // namespace f4m_142bb4ef0

// @f4 0x142bb4f20
// `dynamic atexit destructor for 'sStatsPlayerHealth''
namespace f4m_142bb4f30 {
// src: PC_PDB_2019 0x142a4fe30: sStatsPlayerHealth. One definition, two functions: its dynamic initializer 0x142a4fe30 and its atexit
// destructor 0x142bb4f30.
SettingT<GameSettingCollection> sStatsPlayerHealth("sStatsPlayerHealth", "HP");
}   // namespace f4m_142bb4f30

// @f4 0x142bb4f60
// `dynamic atexit destructor for 'sStatsPlayerLevel''
namespace f4m_142bb4f70 {
// src: PC_PDB_2019 0x142a4fe90: sStatsPlayerLevel. One definition, two functions: its dynamic initializer 0x142a4fe90 and its atexit
// destructor 0x142bb4f70.
SettingT<GameSettingCollection> sStatsPlayerLevel("sStatsPlayerLevel", "Level");
}   // namespace f4m_142bb4f70

// @f4 0x142bb4fa0
// `dynamic atexit destructor for 'sStatsPlayerXP''
namespace f4m_142bb4fb0 {
// src: PC_PDB_2019 0x142a4fef0: sStatsPlayerXP. One definition, two functions: its dynamic initializer 0x142a4fef0 and its atexit
// destructor 0x142bb4fb0.
SettingT<GameSettingCollection> sStatsPlayerXP("sStatsPlayerXP", "XP");
}   // namespace f4m_142bb4fb0

// @f4 0x142bb4fe0
// `dynamic atexit destructor for 'sSteal''
namespace f4m_142bb4ff0 {
// src: PC_PDB_2019 0x142a4ff50: sSteal. One definition, two functions: its dynamic initializer 0x142a4ff50 and its atexit
// destructor 0x142bb4ff0.
SettingT<GameSettingCollection> sSteal("sSteal", "Steal");
}   // namespace f4m_142bb4ff0

// @f4 0x142bb5020
// `dynamic atexit destructor for 'sStealAttack''
namespace f4m_142bb5030 {
// src: PC_PDB_2019 0x142a4ffb0: sStealAttack. One definition, two functions: its dynamic initializer 0x142a4ffb0 and its atexit
// destructor 0x142bb5030.
SettingT<GameSettingCollection> sStealAttack("sStealAttack", "You've been caught stealing. The owner is now hostile.");
}   // namespace f4m_142bb5030

// @f4 0x142bb5060
// `dynamic atexit destructor for 'sStealFrom''
namespace f4m_142bb5070 {
// src: PC_PDB_2019 0x142a50010: sStealFrom. One definition, two functions: its dynamic initializer 0x142a50010 and its atexit
// destructor 0x142bb5070.
SettingT<GameSettingCollection> sStealFrom("sStealFrom", "Steal from");
}   // namespace f4m_142bb5070

// @f4 0x142bb50a0
// `dynamic atexit destructor for 'sStealHorse''
namespace f4m_142bb50b0 {
// src: PC_PDB_2019 0x142a50070: sStealHorse. One definition, two functions: its dynamic initializer 0x142a50070 and its atexit
// destructor 0x142bb50b0.
SettingT<GameSettingCollection> sStealHorse("sStealHorse", "Do you want to steal this horse?");
}   // namespace f4m_142bb50b0

// @f4 0x142bb50e0
// `dynamic atexit destructor for 'sStealTakeBack''
namespace f4m_142bb50f0 {
// src: PC_PDB_2019 0x142a500d0: sStealTakeBack. One definition, two functions: its dynamic initializer 0x142a500d0 and its atexit
// destructor 0x142bb50f0.
SettingT<GameSettingCollection> sStealTakeBack("sStealTakeBack", "You've been caught stealing. The owner will try to take the item back.");
}   // namespace f4m_142bb50f0

// @f4 0x142bb5120
// `dynamic atexit destructor for 'sSteel''
namespace f4m_142bb5130 {
// src: PC_PDB_2019 0x142a50130: sSteel. One definition, two functions: its dynamic initializer 0x142a50130 and its atexit
// destructor 0x142bb5130.
SettingT<GameSettingCollection> sSteel("sSteel", "STEEL");
}   // namespace f4m_142bb5130

// @f4 0x142bb5160
// `dynamic atexit destructor for 'sStopTape''
namespace f4m_142bb5170 {
// src: PC_PDB_2019 0x142a50190: sStopTape. One definition, two functions: its dynamic initializer 0x142a50190 and its atexit
// destructor 0x142bb5170.
SettingT<GameSettingCollection> sStopTape("sStopTape", "Stop Tape");
}   // namespace f4m_142bb5170

// @f4 0x142bb51a0
// `dynamic atexit destructor for 'sStudded''
namespace f4m_142bb51b0 {
// src: PC_PDB_2019 0x142a501f0: sStudded. One definition, two functions: its dynamic initializer 0x142a501f0 and its atexit
// destructor 0x142bb51b0.
SettingT<GameSettingCollection> sStudded("sStudded", "STUDDED");
}   // namespace f4m_142bb51b0

// @f4 0x142bb51e0
// `dynamic atexit destructor for 'sSuccessfulSneakAttackEnd''
namespace f4m_142bb51f0 {
// src: PC_PDB_2019 0x142a50250: sSuccessfulSneakAttackEnd. One definition, two functions: its dynamic initializer 0x142a50250 and its atexit
// destructor 0x142bb51f0.
SettingT<GameSettingCollection> sSuccessfulSneakAttackEnd("sSuccessfulSneakAttackEnd", "X damage!");
}   // namespace f4m_142bb51f0

// @f4 0x142bb5220
// `dynamic atexit destructor for 'sSuccessfulSneakAttackMain''
namespace f4m_142bb5230 {
// src: PC_PDB_2019 0x142a502b0: sSuccessfulSneakAttackMain. One definition, two functions: its dynamic initializer 0x142a502b0 and its atexit
// destructor 0x142bb5230.
SettingT<GameSettingCollection> sSuccessfulSneakAttackMain("sSuccessfulSneakAttackMain", "Sneak attack for ");
}   // namespace f4m_142bb5230

// @f4 0x142bb5260
// `dynamic atexit destructor for 'sSurvivalString''
namespace f4m_142bb5270 {
// src: PC_PDB_2019 0x142a50310: sSurvivalString. One definition, two functions: its dynamic initializer 0x142a50310 and its atexit
// destructor 0x142bb5270.
SettingT<GameSettingCollection> sSurvivalString("sSurvivalString", "Survival");
}   // namespace f4m_142bb5270

// @f4 0x142bb52a0
// `dynamic atexit destructor for 'sTake''
namespace f4m_142bb52b0 {
// src: PC_PDB_2019 0x142a50370: sTake. One definition, two functions: its dynamic initializer 0x142a50370 and its atexit
// destructor 0x142bb52b0.
SettingT<GameSettingCollection> sTake("sTake", "Take");
}   // namespace f4m_142bb52b0

// @f4 0x142bb52e0
// `dynamic atexit destructor for 'sTakeAll''
namespace f4m_142bb52f0 {
// src: PC_PDB_2019 0x142a503d0: sTakeAll. One definition, two functions: its dynamic initializer 0x142a503d0 and its atexit
// destructor 0x142bb52f0.
SettingT<GameSettingCollection> sTakeAll("sTakeAll", "Take All");
}   // namespace f4m_142bb52f0

// @f4 0x142bb5320
// `dynamic atexit destructor for 'sTalk''
namespace f4m_142bb5330 {
// src: PC_PDB_2019 0x142a50430: sTalk. One definition, two functions: its dynamic initializer 0x142a50430 and its atexit
// destructor 0x142bb5330.
SettingT<GameSettingCollection> sTalk("sTalk", "Talk");
}   // namespace f4m_142bb5330

// @f4 0x142bb5360
// `dynamic atexit destructor for 'sTargetRange''
namespace f4m_142bb5370 {
// src: PC_PDB_2019 0x142a50490: sTargetRange. One definition, two functions: its dynamic initializer 0x142a50490 and its atexit
// destructor 0x142bb5370.
SettingT<GameSettingCollection> sTargetRange("sTargetRange", "Target");
}   // namespace f4m_142bb5370

// @f4 0x142bb53a0
// `dynamic atexit destructor for 'sTeammateCantGiveOutfit''
namespace f4m_142bb53b0 {
// src: PC_PDB_2019 0x142a504f0: sTeammateCantGiveOutfit. One definition, two functions: its dynamic initializer 0x142a504f0 and its atexit
// destructor 0x142bb53b0.
SettingT<GameSettingCollection> sTeammateCantGiveOutfit("sTeammateCantGiveOutfit", "Your teammate already owns that armor.");
}   // namespace f4m_142bb53b0

// @f4 0x142bb53e0
// `dynamic atexit destructor for 'sTeammateCantTakeOutfit''
namespace f4m_142bb53f0 {
// src: PC_PDB_2019 0x142a50550: sTeammateCantTakeOutfit. One definition, two functions: its dynamic initializer 0x142a50550 and its atexit
// destructor 0x142bb53f0.
SettingT<GameSettingCollection> sTeammateCantTakeOutfit("sTeammateCantTakeOutfit", "You can't take your teammate's starting armor.");
}   // namespace f4m_142bb53f0

// @f4 0x142bb5420
// `dynamic atexit destructor for 'sTeammateOverencumbered''
namespace f4m_142bb5430 {
// src: PC_PDB_2019 0x142a505b0: sTeammateOverencumbered. One definition, two functions: its dynamic initializer 0x142a505b0 and its atexit
// destructor 0x142bb5430.
SettingT<GameSettingCollection> sTeammateOverencumbered("sTeammateOverencumbered", "can't carry any more.");
}   // namespace f4m_142bb5430

// @f4 0x142bb5460
// `dynamic atexit destructor for 'sTerminalChooseHolotape''
namespace f4m_142bb5470 {
// src: PC_PDB_2019 0x142a50610: sTerminalChooseHolotape. One definition, two functions: its dynamic initializer 0x142a50610 and its atexit
// destructor 0x142bb5470.
SettingT<GameSettingCollection> sTerminalChooseHolotape("sTerminalChooseHolotape", "Choose Holotape To Load");
}   // namespace f4m_142bb5470

// @f4 0x142bb54a0
// `dynamic atexit destructor for 'sTerminalLoadHolotape''
namespace f4m_142bb54b0 {
// src: PC_PDB_2019 0x142a50670: sTerminalLoadHolotape. One definition, two functions: its dynamic initializer 0x142a50670 and its atexit
// destructor 0x142bb54b0.
SettingT<GameSettingCollection> sTerminalLoadHolotape("sTerminalLoadHolotape", "Load Holotape");
}   // namespace f4m_142bb54b0

// @f4 0x142bb54e0
// `dynamic atexit destructor for 'sTerminalLockout''
namespace f4m_142bb54f0 {
// src: PC_PDB_2019 0x142a506d0: sTerminalLockout. One definition, two functions: its dynamic initializer 0x142a506d0 and its atexit
// destructor 0x142bb54f0.
SettingT<GameSettingCollection> sTerminalLockout("sTerminalLockout", "This terminal has locked you out.");
}   // namespace f4m_142bb54f0

// @f4 0x142bb5520
// `dynamic atexit destructor for 'sTerminalLogin''
namespace f4m_142bb5530 {
// src: PC_PDB_2019 0x142a50730: sTerminalLogin. One definition, two functions: its dynamic initializer 0x142a50730 and its atexit
// destructor 0x142bb5530.
SettingT<GameSettingCollection> sTerminalLogin("sTerminalLogin", "LOGIN ADMIN");
}   // namespace f4m_142bb5530

// @f4 0x142bb5560
// `dynamic atexit destructor for 'sTerminalNoHolotapes''
namespace f4m_142bb5570 {
// src: PC_PDB_2019 0x142a50790: sTerminalNoHolotapes. One definition, two functions: its dynamic initializer 0x142a50790 and its atexit
// destructor 0x142bb5570.
SettingT<GameSettingCollection> sTerminalNoHolotapes("sTerminalNoHolotapes", "You have no holotapes in your inventory.");
}   // namespace f4m_142bb5570

// @f4 0x142bb55a0
// `dynamic atexit destructor for 'sTerminalPasswordRequired''
namespace f4m_142bb55b0 {
// src: PC_PDB_2019 0x142a507f0: sTerminalPasswordRequired. One definition, two functions: its dynamic initializer 0x142a507f0 and its atexit
// destructor 0x142bb55b0.
SettingT<GameSettingCollection> sTerminalPasswordRequired("sTerminalPasswordRequired", "Password Required");
}   // namespace f4m_142bb55b0

// @f4 0x142bb55e0
// `dynamic atexit destructor for 'sTo''
namespace f4m_142bb55f0 {
// src: PC_PDB_2019 0x142a50850: sTo. One definition, two functions: its dynamic initializer 0x142a50850 and its atexit
// destructor 0x142bb55f0.
SettingT<GameSettingCollection> sTo("sTo", "To");
}   // namespace f4m_142bb55f0

// @f4 0x142bb5620
// `dynamic atexit destructor for 'sTouchRange''
namespace f4m_142bb5630 {
// src: PC_PDB_2019 0x142a508b0: sTouchRange. One definition, two functions: its dynamic initializer 0x142a508b0 and its atexit
// destructor 0x142bb5630.
SettingT<GameSettingCollection> sTouchRange("sTouchRange", "Strike");
}   // namespace f4m_142bb5630

// @f4 0x142bb5660
// `dynamic atexit destructor for 'sTrespassing''
namespace f4m_142bb5670 {
// src: PC_PDB_2019 0x142a50910: sTrespassing. One definition, two functions: its dynamic initializer 0x142a50910 and its atexit
// destructor 0x142bb5670.
SettingT<GameSettingCollection> sTrespassing("sTrespassing", "You're currently trespassing. Owner will become hostile if you stay.");
}   // namespace f4m_142bb5670

// @f4 0x142bb56a0
// `dynamic atexit destructor for 'sUnequipItemOnPlayer''
namespace f4m_142bb56b0 {
// src: PC_PDB_2019 0x142a50970: sUnequipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a50970 and its atexit
// destructor 0x142bb56b0.
SettingT<GameSettingCollection> sUnequipItemOnPlayer("sUnequipItemOnPlayer", "was unequipped");
}   // namespace f4m_142bb56b0

// @f4 0x142bb56e0
// `dynamic atexit destructor for 'sUnlock''
namespace f4m_142bb56f0 {
// src: PC_PDB_2019 0x142a509d0: sUnlock. One definition, two functions: its dynamic initializer 0x142a509d0 and its atexit
// destructor 0x142bb56f0.
SettingT<GameSettingCollection> sUnlock("sUnlock", "Unlock");
}   // namespace f4m_142bb56f0

// @f4 0x142bb5720
// `dynamic atexit destructor for 'sUse''
namespace f4m_142bb5730 {
// src: PC_PDB_2019 0x142a50a30: sUse. One definition, two functions: its dynamic initializer 0x142a50a30 and its atexit
// destructor 0x142bb5730.
SettingT<GameSettingCollection> sUse("sUse", "Use");
}   // namespace f4m_142bb5730

// @f4 0x142bb5760
// `dynamic atexit destructor for 'sVATSMessageLowAP''
namespace f4m_142bb5770 {
// src: PC_PDB_2019 0x142a50a90: sVATSMessageLowAP. One definition, two functions: its dynamic initializer 0x142a50a90 and its atexit
// destructor 0x142bb5770.
SettingT<GameSettingCollection> sVATSMessageLowAP("sVATSMessageLowAP", "Not enough AP.");
}   // namespace f4m_142bb5770

// @f4 0x142bb57a0
// `dynamic atexit destructor for 'sVATSMessageNoAmmo''
namespace f4m_142bb57b0 {
// src: PC_PDB_2019 0x142a50af0: sVATSMessageNoAmmo. One definition, two functions: its dynamic initializer 0x142a50af0 and its atexit
// destructor 0x142bb57b0.
SettingT<GameSettingCollection> sVATSMessageNoAmmo("sVATSMessageNoAmmo", "You don't have enough ammo.");
}   // namespace f4m_142bb57b0

// @f4 0x142bb57e0
// `dynamic atexit destructor for 'sVATSMessageZeroChance''
namespace f4m_142bb57f0 {
// src: PC_PDB_2019 0x142a50b50: sVATSMessageZeroChance. One definition, two functions: its dynamic initializer 0x142a50b50 and its atexit
// destructor 0x142bb57f0.
SettingT<GameSettingCollection> sVATSMessageZeroChance("sVATSMessageZeroChance", "You have zero chance to hit.");
}   // namespace f4m_142bb57f0

// @f4 0x142bb5820
// `dynamic atexit destructor for 'sVATSMsgRemoveMeleeCommand''
namespace f4m_142bb5830 {
// src: PC_PDB_2019 0x142a50bb0: sVATSMsgRemoveMeleeCommand. One definition, two functions: its dynamic initializer 0x142a50bb0 and its atexit
// destructor 0x142bb5830.
SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand("sVATSMsgRemoveMeleeCommand", "Melee target out of range. Removing attack commands.");
}   // namespace f4m_142bb5830

// @f4 0x142bb5860
// `dynamic atexit destructor for 'sVATSRestrictedTarget''
namespace f4m_142bb5870 {
// src: PC_PDB_2019 0x142a50c10: sVATSRestrictedTarget. One definition, two functions: its dynamic initializer 0x142a50c10 and its atexit
// destructor 0x142bb5870.
SettingT<GameSettingCollection> sVATSRestrictedTarget("sVATSFollowerTarget", "Invalid Target.");
}   // namespace f4m_142bb5870

// @f4 0x142bb58a0
// `dynamic atexit destructor for 'sVDSGManual''
namespace f4m_142bb58b0 {
// src: PC_PDB_2019 0x142a50c70: sVDSGManual. One definition, two functions: its dynamic initializer 0x142a50c70 and its atexit
// destructor 0x142bb58b0.
SettingT<GameSettingCollection> sVDSGManual("sVDSGManual", "VDSG MANUAL");
}   // namespace f4m_142bb58b0

// @f4 0x142bb58e0
// `dynamic atexit destructor for 'sVDSGPlate''
namespace f4m_142bb58f0 {
// src: PC_PDB_2019 0x142a50cd0: sVDSGPlate. One definition, two functions: its dynamic initializer 0x142a50cd0 and its atexit
// destructor 0x142bb58f0.
SettingT<GameSettingCollection> sVDSGPlate("sVDSGPlate", "VDSG Plate");
}   // namespace f4m_142bb58f0

// @f4 0x142bb5920
// `dynamic atexit destructor for 'sValue''
namespace f4m_142bb5930 {
// src: PC_PDB_2019 0x142a50d30: sValue. One definition, two functions: its dynamic initializer 0x142a50d30 and its atexit
// destructor 0x142bb5930.
SettingT<GameSettingCollection> sValue("sValue", "Value");
}   // namespace f4m_142bb5930

// @f4 0x142bb5960
// `dynamic atexit destructor for 'sVatsAimed''
namespace f4m_142bb5970 {
// src: PC_PDB_2019 0x142a50d90: sVatsAimed. One definition, two functions: its dynamic initializer 0x142a50d90 and its atexit
// destructor 0x142bb5970.
SettingT<GameSettingCollection> sVatsAimed("sVatsAimed", "Aimed");
}   // namespace f4m_142bb5970

// @f4 0x142bb59a0
// `dynamic atexit destructor for 'sVatsAiming''
namespace f4m_142bb59b0 {
// src: PC_PDB_2019 0x142a50df0: sVatsAiming. One definition, two functions: its dynamic initializer 0x142a50df0 and its atexit
// destructor 0x142bb59b0.
SettingT<GameSettingCollection> sVatsAiming("sVatsAiming", "Aiming");
}   // namespace f4m_142bb59b0

// @f4 0x142bb59e0
// `dynamic atexit destructor for 'sVatsBodyPart''
namespace f4m_142bb59f0 {
// src: PC_PDB_2019 0x142a50e50: sVatsBodyPart. One definition, two functions: its dynamic initializer 0x142a50e50 and its atexit
// destructor 0x142bb59f0.
SettingT<GameSettingCollection> sVatsBodyPart("sVatsBodyPart", "Body Part");
}   // namespace f4m_142bb59f0

// @f4 0x142bb5a20
// `dynamic atexit destructor for 'sVatsSelect''
namespace f4m_142bb5a30 {
// src: PC_PDB_2019 0x142a50eb0: sVatsSelect. One definition, two functions: its dynamic initializer 0x142a50eb0 and its atexit
// destructor 0x142bb5a30.
SettingT<GameSettingCollection> sVatsSelect("sVatsSelect", "Select");
}   // namespace f4m_142bb5a30

// @f4 0x142bb5a60
// `dynamic atexit destructor for 'sVatsTarget''
namespace f4m_142bb5a70 {
// src: PC_PDB_2019 0x142a50f10: sVatsTarget. One definition, two functions: its dynamic initializer 0x142a50f10 and its atexit
// destructor 0x142bb5a70.
SettingT<GameSettingCollection> sVatsTarget("sVatsTarget", "Target");
}   // namespace f4m_142bb5a70

// @f4 0x142bb5aa0
// `dynamic atexit destructor for 'sWNPCConfirmCaravan''
namespace f4m_142bb5ab0 {
// src: PC_PDB_2019 0x142a50f70: sWNPCConfirmCaravan. One definition, two functions: its dynamic initializer 0x142a50f70 and its atexit
// destructor 0x142bb5ab0.
SettingT<GameSettingCollection> sWNPCConfirmCaravan("sWorkshopNPCConfirmCaravan", "Assign caravan to %s?");
}   // namespace f4m_142bb5ab0

// @f4 0x142bb5ae0
// `dynamic atexit destructor for 'sWNPCConfirmDefault''
namespace f4m_142bb5af0 {
// src: PC_PDB_2019 0x142a50fd0: sWNPCConfirmDefault. One definition, two functions: its dynamic initializer 0x142a50fd0 and its atexit
// destructor 0x142bb5af0.
SettingT<GameSettingCollection> sWNPCConfirmDefault("sWorkshopNPCConfirmDefault", "Confirm travel?");
}   // namespace f4m_142bb5af0

// @f4 0x142bb5b20
// `dynamic atexit destructor for 'sWNPCConfirmNewHome''
namespace f4m_142bb5b30 {
// src: PC_PDB_2019 0x142a51030: sWNPCConfirmNewHome. One definition, two functions: its dynamic initializer 0x142a51030 and its atexit
// destructor 0x142bb5b30.
SettingT<GameSettingCollection> sWNPCConfirmNewHome("sWorkshopNPCConfirmNewHome", "Set %s as new home?");
}   // namespace f4m_142bb5b30

// @f4 0x142bb5b60
// `dynamic atexit destructor for 'sWNPCSendTo''
namespace f4m_142bb5b70 {
// src: PC_PDB_2019 0x142a51090: sWNPCSendTo. One definition, two functions: its dynamic initializer 0x142a51090 and its atexit
// destructor 0x142bb5b70.
SettingT<GameSettingCollection> sWNPCSendTo("sWNPCSendTo", "SEND %s TO");
}   // namespace f4m_142bb5b70

// @f4 0x142bb5ba0
// `dynamic atexit destructor for 'sWaitHere''
namespace f4m_142bb5bb0 {
// src: PC_PDB_2019 0x142a510f0: sWaitHere. One definition, two functions: its dynamic initializer 0x142a510f0 and its atexit
// destructor 0x142bb5bb0.
SettingT<GameSettingCollection> sWaitHere("sWaitHere", "Wait Here");
}   // namespace f4m_142bb5bb0

// @f4 0x142bb5be0
// `dynamic atexit destructor for 'sWeaponBreak''
namespace f4m_142bb5bf0 {
// src: PC_PDB_2019 0x142a51150: sWeaponBreak. One definition, two functions: its dynamic initializer 0x142a51150 and its atexit
// destructor 0x142bb5bf0.
SettingT<GameSettingCollection> sWeaponBreak("sWeaponBreak", "Your weapon has broken.");
}   // namespace f4m_142bb5bf0

// @f4 0x142bb5c20
// `dynamic atexit destructor for 'sWeaponEnchantments''
namespace f4m_142bb5c30 {
// src: PC_PDB_2019 0x142a511b0: sWeaponEnchantments. One definition, two functions: its dynamic initializer 0x142a511b0 and its atexit
// destructor 0x142bb5c30.
SettingT<GameSettingCollection> sWeaponEnchantments("sWeaponEnchantments", "WEAPON ENCHANTMENTS");
}   // namespace f4m_142bb5c30

// @f4 0x142bb5c60
// `dynamic atexit destructor for 'sWeaponSmithing''
namespace f4m_142bb5c70 {
// src: PC_PDB_2019 0x142a51210: sWeaponSmithing. One definition, two functions: its dynamic initializer 0x142a51210 and its atexit
// destructor 0x142bb5c70.
SettingT<GameSettingCollection> sWeaponSmithing("sWeaponSmithing", "Weapon Smithing");
}   // namespace f4m_142bb5c70

// @f4 0x142bb5ca0
// `dynamic atexit destructor for 'sWeapons''
namespace f4m_142bb5cb0 {
// src: PC_PDB_2019 0x142a51270: sWeapons. One definition, two functions: its dynamic initializer 0x142a51270 and its atexit
// destructor 0x142bb5cb0.
SettingT<GameSettingCollection> sWeapons("sWeapons", "WEAPONS");
}   // namespace f4m_142bb5cb0

// @f4 0x142bb5ce0
// `dynamic atexit destructor for 'sWeight''
namespace f4m_142bb5cf0 {
// src: PC_PDB_2019 0x142a512d0: sWeight. One definition, two functions: its dynamic initializer 0x142a512d0 and its atexit
// destructor 0x142bb5cf0.
SettingT<GameSettingCollection> sWeight("sWeight", "Weight");
}   // namespace f4m_142bb5cf0

// @f4 0x142bb5d20
// `dynamic atexit destructor for 'sWitnessKilled''
namespace f4m_142bb5d30 {
// src: PC_PDB_2019 0x142a51330: sWitnessKilled. One definition, two functions: its dynamic initializer 0x142a51330 and its atexit
// destructor 0x142bb5d30.
SettingT<GameSettingCollection> sWitnessKilled("sWitnessKilled", "Last witness killed.");
}   // namespace f4m_142bb5d30

// @f4 0x142bb5d60
// `dynamic atexit destructor for 'sWood''
namespace f4m_142bb5d70 {
// src: PC_PDB_2019 0x142a51390: sWood. One definition, two functions: its dynamic initializer 0x142a51390 and its atexit
// destructor 0x142bb5d70.
SettingT<GameSettingCollection> sWood("sWood", "WOOD");
}   // namespace f4m_142bb5d70

// @f4 0x142bb5da0
// `dynamic atexit destructor for 'sWorkshopAutExitCanceledMessage''
namespace f4m_142bb5db0 {
// src: PC_PDB_2019 0x142a513f0: sWorkshopAutExitCanceledMessage. One definition, two functions: its dynamic initializer 0x142a513f0 and its atexit
// destructor 0x142bb5db0.
SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage("sWorkshopAutExitCanceledMessage", "Workshop auto exit canceled.");
}   // namespace f4m_142bb5db0

// @f4 0x142bb5de0
// `dynamic atexit destructor for 'sWorkshopCanBuildNoMore''
namespace f4m_142bb5df0 {
// src: PC_PDB_2019 0x142a51450: sWorkshopCanBuildNoMore. One definition, two functions: its dynamic initializer 0x142a51450 and its atexit
// destructor 0x142bb5df0.
SettingT<GameSettingCollection> sWorkshopCanBuildNoMore("sWorkshopCanBuildNoMore", "Nothing more can be built.");
}   // namespace f4m_142bb5df0

// @f4 0x142bb5e20
// `dynamic atexit destructor for 'sWorkshopLeaveWorkshopModeMessage''
namespace f4m_142bb5e30 {
// src: PC_PDB_2019 0x142a514b0: sWorkshopLeaveWorkshopModeMessage. One definition, two functions: its dynamic initializer 0x142a514b0 and its atexit
// destructor 0x142bb5e30.
SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage("sWorkshopLeaveWorkshopModeMessage", "Leaving Workshop mode.");
}   // namespace f4m_142bb5e30

// @f4 0x142bb5e60
// `dynamic atexit destructor for 'sWorkshopMenuPromptText''
namespace f4m_142bb5e70 {
// src: PC_PDB_2019 0x142a51510: sWorkshopMenuPromptText. One definition, two functions: its dynamic initializer 0x142a51510 and its atexit
// destructor 0x142bb5e70.
SettingT<GameSettingCollection> sWorkshopMenuPromptText("sWorkshopMenuPromptText", "Hold [TogglePOV] to open Workshop menu.");
}   // namespace f4m_142bb5e70

// @f4 0x142bb5ea0
// `dynamic atexit destructor for 'sWorkshopNPCCaravanFail''
namespace f4m_142bb5eb0 {
// src: PC_PDB_2019 0x142a51570: sWorkshopNPCCaravanFail. One definition, two functions: its dynamic initializer 0x142a51570 and its atexit
// destructor 0x142bb5eb0.
SettingT<GameSettingCollection> sWorkshopNPCCaravanFail("sWorkshopNPCCaravanFail", "This person cannot be assigned to a caravan.");
}   // namespace f4m_142bb5eb0

// @f4 0x142bb5ee0
// `dynamic atexit destructor for 'sWorkshopNPCCommandFail''
namespace f4m_142bb5ef0 {
// src: PC_PDB_2019 0x142a515d0: sWorkshopNPCCommandFail. One definition, two functions: its dynamic initializer 0x142a515d0 and its atexit
// destructor 0x142bb5ef0.
SettingT<GameSettingCollection> sWorkshopNPCCommandFail("sWorkshopNPCCommandFail", "This person cannot be commanded by you.");
}   // namespace f4m_142bb5ef0

// @f4 0x142bb5f20
// `dynamic atexit destructor for 'sWorkshopNPCMoveFail''
namespace f4m_142bb5f30 {
// src: PC_PDB_2019 0x142a51630: sWorkshopNPCMoveFail. One definition, two functions: its dynamic initializer 0x142a51630 and its atexit
// destructor 0x142bb5f30.
SettingT<GameSettingCollection> sWorkshopNPCMoveFail("sWorkshopNPCMoveFail", "This person cannot be moved from this settlement.");
}   // namespace f4m_142bb5f30

// @f4 0x142bb5f60
// `dynamic atexit destructor for 'sWorkshopNotEnoughCopper''
namespace f4m_142bb5f70 {
// src: PC_PDB_2019 0x142a51690: sWorkshopNotEnoughCopper. One definition, two functions: its dynamic initializer 0x142a51690 and its atexit
// destructor 0x142bb5f70.
SettingT<GameSettingCollection> sWorkshopNotEnoughCopper("sWorkshopNotEnoughCopper", "You lack the required copper to string wire.");
}   // namespace f4m_142bb5f70

// @f4 0x142bb5fa0
// `dynamic atexit destructor for 'sWorkshopOutsideBuildableAreaMessage''
namespace f4m_142bb5fb0 {
// src: PC_PDB_2019 0x142a516f0: sWorkshopOutsideBuildableAreaMessage. One definition, two functions: its dynamic initializer 0x142a516f0 and its atexit
// destructor 0x142bb5fb0.
SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage("sWorkshopOutsideBuildableAreaMessage", "Outside buildable area. Workshop Auto exit in %.0fs.");
}   // namespace f4m_142bb5fb0

// @f4 0x142bb5fe0
// `dynamic atexit destructor for 'sWorkshopThousandsAbbreviation''
namespace f4m_142bb5ff0 {
// src: PC_PDB_2019 0x142a51750: sWorkshopThousandsAbbreviation. One definition, two functions: its dynamic initializer 0x142a51750 and its atexit
// destructor 0x142bb5ff0.
SettingT<GameSettingCollection> sWorkshopThousandsAbbreviation("sWorkshopThousandsAbbreviation", "K");
}   // namespace f4m_142bb5ff0

// @f4 0x142bb6020
// `dynamic atexit destructor for 'sYes''
namespace f4m_142bb6030 {
// src: PC_PDB_2019 0x142a517b0: sYes. One definition, two functions: its dynamic initializer 0x142a517b0 and its atexit
// destructor 0x142bb6030.
SettingT<GameSettingCollection> sYes("sYes", "Yes");
}   // namespace f4m_142bb6030

// @f4 0x142bb6060
// `dynamic atexit destructor for 'sYesRestart''
namespace f4m_142bb6070 {
// src: PC_PDB_2019 0x142a51810: sYesRestart. One definition, two functions: its dynamic initializer 0x142a51810 and its atexit
// destructor 0x142bb6070.
SettingT<GameSettingCollection> sYesRestart("sYesRestart", "Yes, restart the game.");
}   // namespace f4m_142bb6070

// @f4 0x142bb60a0
// `dynamic atexit destructor for 'sYour''
namespace f4m_142bb60b0 {
// src: PC_PDB_2019 0x142a51870: sYour. One definition, two functions: its dynamic initializer 0x142a51870 and its atexit
// destructor 0x142bb60b0.
SettingT<GameSettingCollection> sYour("sYour", "Your");
}   // namespace f4m_142bb60b0

// @f4 0x142bb60e0
// `dynamic atexit destructor for 'uPerkVaultBoyCooldownTimeMS''
namespace f4m_142bb60f0 {
// src: PC_PDB_2019 0x142a518d0: uPerkVaultBoyCooldownTimeMS. One definition, two functions: its dynamic initializer 0x142a518d0 and its atexit
// destructor 0x142bb60f0.
SettingT<GameSettingCollection> uPerkVaultBoyCooldownTimeMS("uPerkVaultBoyCooldownTimeMS:Interface", 1000u);
}   // namespace f4m_142bb60f0

// @f4 0x142bb6120
// `dynamic atexit destructor for 'uSPECIALPoints''
namespace f4m_142bb6130 {
// src: PC_PDB_2019 0x142a51930: uSPECIALPoints. One definition, two functions: its dynamic initializer 0x142a51930 and its atexit
// destructor 0x142bb6130.
SettingT<GameSettingCollection> uSPECIALPoints("uSPECIALPoints", 35u);
}   // namespace f4m_142bb6130
