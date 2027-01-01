#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bbda0
// `anonymous namespace'::`dynamic initializer for 'fWorkshopShaderSolidBurstAmount''   workshop.cpp:556
namespace f4m_1429bbdb0 {
class Setting;

class INISettingCollectionView {
public:
    virtual ~INISettingCollectionView();
    virtual void InsertSetting(Setting* setting);  // slot 1
};

extern __declspec(thread) uint32_t etMemContextS;  // this thread's current allocation context
extern INISettingCollectionView* SettingT_pCollection;  // the INI setting collection
void SettingT_InitCollection();  // creates the INI setting collection once
int atexit_f(void (*function)());  // the CRT's atexit

extern Setting DAT_1436dbcd0;  // fWorkshopShaderSolidBurstAmount:Workshop
void destroy_fWorkshopShaderSolidBurstAmount();  // its destructor, run at exit

// src: STRING "fWorkshopShaderSolidBurstAmount:Workshop" (the setting's name) and a reasoned name: the dynamic initializer of that
// setting. It adds the setting to the INI setting collection under allocation context 99 and registers its destructor to run
// at exit.
void InitINISetting_fWorkshopShaderSolidBurstAmount_Workshop()
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->InsertSetting(&DAT_1436dbcd0);
    etMemContextS = savedContext;
    atexit_f(destroy_fWorkshopShaderSolidBurstAmount);
}
}   // namespace f4m_1429bbdb0

// @f4 0x1429bc2e0
// `dynamic initializer for 'fWorkshopWireMaxLength''   workshop.cpp:1402
namespace f4m_1429bc2f0 {
// src: PC_PDB_2019 0x1429bc2f0: fWorkshopWireMaxLength. One definition, two functions: its dynamic initializer 0x1429bc2f0 and its atexit
// destructor 0x142b60130.
SettingT<GameSettingCollection> fWorkshopWireMaxLength("fWorkshopWireMaxLength", 1100.0f);
}   // namespace f4m_1429bc2f0
