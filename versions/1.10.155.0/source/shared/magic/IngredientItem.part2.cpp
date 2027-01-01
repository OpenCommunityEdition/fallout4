#include "f4_common.h"
#include "Setting.h"

// @f4 0x1400751e0
// IngredientItem::~IngredientItem   ingredientitem.cpp:70
namespace f4m_1400751e0 {
// src: original RTTI IngredientItem; FNV form-constructor lifecycle reference.
extern const unsigned char DAT_142c4ed08[];
extern const unsigned char DAT_142c4f138[];
extern const unsigned char DAT_142c4f188[];
extern const unsigned char DAT_142c4f1d0[];
extern const unsigned char DAT_142c4f1f8[];
extern const unsigned char DAT_142c4f258[];
extern const unsigned char DAT_142c4f2b8[];
extern const unsigned char DAT_142c4f2f8[];
extern const unsigned char DAT_142c4f348[];
extern const unsigned char DAT_142c4f388[];
extern const unsigned char DAT_142c4f3c8[];
struct Base_FUN_140077740 {
const void* vptr0;
void* field8;
void* field10;
unsigned short field18;unsigned char formType;unsigned char field1b;unsigned field1c;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
const void* vptr68;
void* field70;
const void* vptr78;
const void* vptr80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
~Base_FUN_140077740();};
struct Base_FUN_140052c90 {
const void* vptrd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
~Base_FUN_140052c90();};
struct Base_FUN_1401690c0 {
const void* vptr110;
void* field118;
~Base_FUN_1401690c0();};
struct Base_FUN_14016a200 {
const void* vptr120;
void* field128;
~Base_FUN_14016a200();};
struct Base_FUN_14013f3b0 {
const void* vptr130;
void* field138;
~Base_FUN_14013f3b0();};
struct Base_FUN_140139580 {
const void* vptr140;
void* field148;
~Base_FUN_140139580();};
struct Base_FUN_140146e10 {
const void* vptr150;
void* field158;
void* field160;
~Base_FUN_140146e10();};
struct Base_FUN_140169a50 {
const void* vptr168;
void* field170;
~Base_FUN_140169a50();};
extern const unsigned char DAT_142c4bf38[];
Base_FUN_14013f3b0::~Base_FUN_14013f3b0(){vptr130=DAT_142c4bf38;}
struct IngredientItem:Base_FUN_140077740,Base_FUN_140052c90,Base_FUN_1401690c0,Base_FUN_14016a200,Base_FUN_14013f3b0,Base_FUN_140139580,Base_FUN_140146e10,Base_FUN_140169a50 {void* field178;void* field180;~IngredientItem();void MagicItem_RemoveAllEffects();void TESForm_ClearData();};
IngredientItem::~IngredientItem(){
vptr0=DAT_142c4ed08;
vptr68=DAT_142c4f138;
vptr78=DAT_142c4f188;
vptr80=DAT_142c4f1d0;
vptrd0=DAT_142c4f1f8;
vptr110=DAT_142c4f258;
vptr120=DAT_142c4f2b8;
vptr130=DAT_142c4f2f8;
vptr140=DAT_142c4f348;
vptr150=DAT_142c4f388;
vptr168=DAT_142c4f3c8;
MagicItem_RemoveAllEffects();TESForm_ClearData();}
}   // namespace f4m_1400751e0

// @f4 0x1429a4310
// `dynamic initializer for 'fDefaultIngredientSkillUseModifier''   ingredientitem.cpp:50
namespace f4m_1429a4320 {
// src: PC_PDB_2019 0x1429a4320: fDefaultIngredientSkillUseModifier. One definition, two functions: its dynamic initializer 0x1429a4320 and its atexit
// destructor 0x142b53250.
SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier("fDefaultIngredientSkillUseModifier", 1.0f);
}   // namespace f4m_1429a4320

// @f4 0x142b53240
// `dynamic atexit destructor for 'fDefaultIngredientSkillUseModifier''
namespace f4m_142b53250 {
// src: PC_PDB_2019 0x1429a4320: fDefaultIngredientSkillUseModifier. One definition, two functions: its dynamic initializer 0x1429a4320 and its atexit
// destructor 0x142b53250.
SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier("fDefaultIngredientSkillUseModifier", 1.0f);
}   // namespace f4m_142b53250
