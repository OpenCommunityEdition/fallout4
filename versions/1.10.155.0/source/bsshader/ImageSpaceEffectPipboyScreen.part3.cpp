#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4eb70
// `dynamic initializer for 'fPAEffectColorG''   imagespaceeffectpipboyscreen.cpp:22
namespace f4m_142b4eb80 {
// src: PC_PDB_2019 0x142b4eb80: fPAEffectColorG. One definition, two functions: its dynamic initializer 0x142b4eb80 and its atexit
// destructor 0x142c0b360.
SettingT<INISettingCollection> fPAEffectColorG("fPAEffectColorG:Pipboy", 0.82f);
}   // namespace f4m_142b4eb80

// @f4 0x142b4ebe0
// `dynamic initializer for 'fPAEffectColorR''   imagespaceeffectpipboyscreen.cpp:21
namespace f4m_142b4ebf0 {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* SettingT_pCollection;
extern char fPAEffectColorR_f[];

void SettingT_InitCollection();
void DestroyINISetting_fPAEffectColorR_Pipboy();
int atexit_f(void (*function)());

// Static initializer: registers this INI setting under memory context 0x63, then schedules its exit-time cleanup.
// src: STRING "fPAEffectColorR:Pipboy" (the setting's key, at setting+0x10); collection INISettingCollection
void InitINISetting_fPAEffectColorR_Pipboy()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(fPAEffectColorR_f);
    etMemContextS = savedContext;
    atexit_f(DestroyINISetting_fPAEffectColorR_Pipboy);
}
}   // namespace f4m_142b4ebf0

// @f4 0x142b4ec50
// `dynamic initializer for 'fPipboyEffectColorB''   imagespaceeffectpipboyscreen.cpp:20
namespace f4m_142b4ec60 {
// src: PC_PDB_2019 0x142b4ec60: fPipboyEffectColorB. One definition, two functions: its dynamic initializer 0x142b4ec60 and its atexit
// destructor 0x142c0b3e0.
SettingT<INIPrefSettingCollection> fPipboyEffectColorB("fPipboyEffectColorB:Pipboy", 0.09f);
}   // namespace f4m_142b4ec60

// @f4 0x142b4ecc0
// `dynamic initializer for 'fPipboyEffectColorG''   imagespaceeffectpipboyscreen.cpp:19
namespace f4m_142b4ecd0 {
// src: PC_PDB_2019 0x142b4ecd0: fPipboyEffectColorG. One definition, two functions: its dynamic initializer 0x142b4ecd0 and its atexit
// destructor 0x142c0b420.
SettingT<INIPrefSettingCollection> fPipboyEffectColorG("fPipboyEffectColorG:Pipboy", 1.0f);
}   // namespace f4m_142b4ecd0

// @f4 0x142b4ed30
// `dynamic initializer for 'fPipboyEffectColorR''   imagespaceeffectpipboyscreen.cpp:18
namespace f4m_142b4ed40 {
// src: PC_PDB_2019 0x142b4ed40: fPipboyEffectColorR. One definition, two functions: its dynamic initializer 0x142b4ed40 and its atexit
// destructor 0x142c0b460.
SettingT<INIPrefSettingCollection> fPipboyEffectColorR("fPipboyEffectColorR:Pipboy", 0.08f);
}   // namespace f4m_142b4ed40
