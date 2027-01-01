#include "f4_common.h"
#include "Setting.h"

// @f4 0x1401d50c0
// SettingT<GameSettingCollection>::SettingT<GameSettingCollection>   setting.h:1016
namespace f4m_1401d50d0 {
extern __declspec(thread) uint32_t etMemContextS;

class Setting;

void SettingT_InitCollection();

class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void AddSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

class Setting {
public:
    virtual ~Setting();

    union {
        bool b;
        uint32_t u;
        float f;
    } value;
    const char* name;
};

struct ContextScope_1401d50d0 {
    ContextScope_1401d50d0(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ContextScope_1401d50d0() { etMemContextS = saved; }
    uint32_t saved;
};

template <class T>
class SettingT : public Setting {
public:
    SettingT(const char* settingName, bool initial);
    virtual ~SettingT();
};

// src: RTTI vtable SettingT<GameSettingCollection>; bool setting constructor that registers itself
template <>
SettingT<GameSettingCollection>::SettingT(const char* settingName, bool initial)
{
    name = settingName;
    value.u = 0;
    value.b = initial;
    ContextScope_1401d50d0 context(0x63);
    SettingT_InitCollection();
    SettingT_pCollection->AddSetting(this);
}
}   // namespace f4m_1401d50d0

// @f4 0x1429b24b0
// `dynamic initializer for 'bJetpackInitialThrustOnlyOnTakeoff''   jetpackutils.cpp:22
namespace f4m_1429b24c0 {
// src: PC_PDB_2019 0x1429b24c0: bJetpackInitialThrustOnlyOnTakeoff. One definition, two functions: its dynamic initializer 0x1429b24c0 and its atexit
// destructor 0x142b5aae0.
SettingT<GameSettingCollection> bJetpackInitialThrustOnlyOnTakeoff("bJetpackInitialThrustOnlyOnTakeoff", true);
}   // namespace f4m_1429b24c0

// @f4 0x142b5aad0
// `dynamic atexit destructor for 'bJetpackInitialThrustOnlyOnTakeoff''
namespace f4m_142b5aae0 {
// src: PC_PDB_2019 0x1429b24c0: bJetpackInitialThrustOnlyOnTakeoff. One definition, two functions: its dynamic initializer 0x1429b24c0 and its atexit
// destructor 0x142b5aae0.
SettingT<GameSettingCollection> bJetpackInitialThrustOnlyOnTakeoff("bJetpackInitialThrustOnlyOnTakeoff", true);
}   // namespace f4m_142b5aae0

// @f4 0x142b5ab10
// `dynamic atexit destructor for 'fJetpackDrainIntial''
namespace f4m_142b5ab20 {
// src: PC_PDB_2019 0x1429b2520: fJetpackDrainIntial. One definition, two functions: its dynamic initializer 0x1429b2520 and its atexit
// destructor 0x142b5ab20.
SettingT<GameSettingCollection> fJetpackDrainIntial("fJetpackDrainInital", 45.0f);
}   // namespace f4m_142b5ab20

// @f4 0x142b5ab50
// `dynamic atexit destructor for 'fJetpackDrainSustained''
namespace f4m_142b5ab60 {
// src: PC_PDB_2019 0x1429b2590: fJetpackDrainSustained. One definition, two functions: its dynamic initializer 0x1429b2590 and its atexit
// destructor 0x142b5ab60.
SettingT<GameSettingCollection> fJetpackDrainSustained("fJetpackDrainSustained", 16.0f);
}   // namespace f4m_142b5ab60

// @f4 0x142b5ab90
// `dynamic atexit destructor for 'fJetpackMinFuelRequired''
namespace f4m_142b5aba0 {
// src: PC_PDB_2019 0x1429b2600: fJetpackMinFuelRequired. One definition, two functions: its dynamic initializer 0x1429b2600 and its atexit
// destructor 0x142b5aba0.
SettingT<GameSettingCollection> fJetpackMinFuelRequired("fJetpackMinFuelRequired", 3.0f);
}   // namespace f4m_142b5aba0

// @f4 0x142b5abd0
// `dynamic atexit destructor for 'fJetpackThrustInital''
namespace f4m_142b5abe0 {
// src: PC_PDB_2019 0x1429b2670: fJetpackThrustInital. One definition, two functions: its dynamic initializer 0x1429b2670 and its atexit
// destructor 0x142b5abe0.
SettingT<GameSettingCollection> fJetpackThrustInital("fJetpackThrustInitial", 350.0f);
}   // namespace f4m_142b5abe0

// @f4 0x142b5ac10
// `dynamic atexit destructor for 'fJetpackThrustSustained''
namespace f4m_142b5ac20 {
// src: PC_PDB_2019 0x1429b26e0: fJetpackThrustSustained. One definition, two functions: its dynamic initializer 0x1429b26e0 and its atexit
// destructor 0x142b5ac20.
SettingT<GameSettingCollection> fJetpackThrustSustained("fJetpackThrustSustained", 85.0f);
}   // namespace f4m_142b5ac20

// @f4 0x142b5ac50
// `dynamic atexit destructor for 'fJetpackTimeToSustained''
namespace f4m_142b5ac60 {
// src: PC_PDB_2019 0x1429b2750: fJetpackTimeToSustained. One definition, two functions: its dynamic initializer 0x1429b2750 and its atexit
// destructor 0x142b5ac60.
SettingT<GameSettingCollection> fJetpackTimeToSustained("fJetpackTimeToSustained", 0.6f);
}   // namespace f4m_142b5ac60
