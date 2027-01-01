#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4fcb0
// `dynamic initializer for 'fDirShadowDistance''   bsshadowdirectionallight.cpp:32
namespace f4m_142b4fcc0 {
// src: PC_PDB_2019 0x142b4fcc0: fDirShadowDistance. One definition, two functions: its dynamic initializer 0x142b4fcc0 and its atexit
// destructor 0x142c0b8b0.
SettingT<INIPrefSettingCollection> fDirShadowDistance("fDirShadowDistance:Display", 3000.0f);
}   // namespace f4m_142b4fcc0

// @f4 0x142b4fd20
// `dynamic initializer for 'fShadowBiasScale''   bsshadowdirectionallight.cpp:38
namespace f4m_142b4fd30 {
// src: PC_PDB_2019 0x142b4fd30: fShadowBiasScale. One definition, two functions: its dynamic initializer 0x142b4fd30 and its atexit
// destructor 0x142c0b8f0.
SettingT<INIPrefSettingCollection> fShadowBiasScale("fShadowBiasScale:Display", 1.0f);
}   // namespace f4m_142b4fd30

// @f4 0x142b4fd90
// `dynamic initializer for 'fShadowDistance''   bsshadowdirectionallight.cpp:27
namespace f4m_142b4fda0 {
// src: f4decomp symbol map: DestroyINIPrefSetting_fShadowDistance_Display

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
};

void SettingT_InitCollection();
int atexit_f(void (*destructor)());
void DestroyINIPrefSetting_fShadowDistance_Display();

extern __declspec(thread) unsigned int etMemContextS;
extern SettingCollection* SettingT_pCollection;
extern Setting fShadowDistance_f;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : saved(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS = saved;
    }

private:
    unsigned int saved;
};

void init_fShadowDistance()
{
    {
        MemoryContextScope scope(0x63);
        SettingT_InitCollection();
        SettingT_pCollection->Add(&fShadowDistance_f);
    }
    atexit_f(DestroyINIPrefSetting_fShadowDistance_Display);
}
}   // namespace f4m_142b4fda0

// @f4 0x142b4fe00
// `dynamic initializer for 'fSunShadowUpdateTime''   bsshadowdirectionallight.cpp:37
namespace f4m_142b4fe10 {
// src: PC_PDB_2019 0x142b4fe10: fSunShadowUpdateTime. One definition, two functions: its dynamic initializer 0x142b4fe10 and its atexit
// destructor 0x142c0b970.
SettingT<INISettingCollection> fSunShadowUpdateTime("fSunShadowUpdateTime:Display", 1.0f);
}   // namespace f4m_142b4fe10

// @f4 0x142b4fe70
// `dynamic initializer for 'fSunUpdateThreshold''   bsshadowdirectionallight.cpp:36
namespace f4m_142b4fe80 {
// src: f4decomp symbol map: DestroyINISetting_fSunUpdateThreshold_Display

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
};

void SettingT_InitCollection_2();
int atexit_f(void (*destructor)());
void DestroyINISetting_fSunUpdateThreshold_Display();

extern __declspec(thread) unsigned int etMemContextS;
extern SettingCollection* SettingT_pCollection_2;
extern Setting fSunUpdateThreshold_f;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : saved(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS = saved;
    }

private:
    unsigned int saved;
};

void init_fSunUpdateThreshold()
{
    {
        MemoryContextScope scope(0x63);
        SettingT_InitCollection_2();
        SettingT_pCollection_2->Add(&fSunUpdateThreshold_f);
    }
    atexit_f(DestroyINISetting_fSunUpdateThreshold_Display);
}
}   // namespace f4m_142b4fe80
