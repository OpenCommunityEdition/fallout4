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
