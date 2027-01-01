#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8c890
// `dynamic initializer for 'fVATSAPCostStimpak''   vatsmenu.cpp:193
namespace f4m_142a8c8a0 {
// src: PC_PDB_2019 0x142a8c8a0: fVATSAPCostStimpak. One definition, two functions: its dynamic initializer 0x142a8c8a0 and its atexit
// destructor 0x142bd1440.
SettingT<GameSettingCollection> fVATSAPCostStimpak("fVATSAPCostStimpak", 20.0f);
}   // namespace f4m_142a8c8a0

// @f4 0x142a8c900
// `dynamic initializer for 'fVATSAPCostWeaponThrown''   vatsmenu.cpp:194
namespace f4m_142a8c910 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* SettingT_pCollection;   // the singleton
extern unsigned char fVATSAPCostWeaponThrown_f[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void DestroyGameSetting_fVATSAPCostWeaponThrown();
int atexit_f(void (*function)());         // atexit

// src: STRING "fVATSAPCostWeaponThrown" (the key of the setting at fVATSAPCostWeaponThrown_f)
void InitGameSetting_fVATSAPCostWeaponThrown()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(fVATSAPCostWeaponThrown_f);
	}
	atexit_f(DestroyGameSetting_fVATSAPCostWeaponThrown);
}
}   // namespace f4m_142a8c910

// @f4 0x142a8c970
// `dynamic initializer for 'fVATSBackgroundRectScale''   vatsmenu.cpp:196
namespace f4m_142a8c980 {
// src: PC_PDB_2019 0x142a8c980: fVATSBackgroundRectScale. One definition, two functions: its dynamic initializer 0x142a8c980 and its atexit
// destructor 0x142bd14c0.
SettingT<INISettingCollection> fVATSBackgroundRectScale("fVATSBackgroundRectScale:Interface", 1.0f);
}   // namespace f4m_142a8c980

// @f4 0x142a8c9e0
// `dynamic initializer for 'fVATSEnterSec''   vatsmenu.cpp:100
namespace f4m_142a8c9f0 {
// src: PC_PDB_2019 0x142a8c9f0: fVATSEnterSec. One definition, two functions: its dynamic initializer 0x142a8c9f0 and its atexit
// destructor 0x142bd1500.
SettingT<INISettingCollection> fVATSEnterSec("fVATSEnterSec:VATS", 0.0f);
}   // namespace f4m_142a8c9f0

// @f4 0x142a8ca50
// `dynamic initializer for 'fVATSExitSec''   vatsmenu.cpp:101
namespace f4m_142a8ca60 {
// src: PC_PDB_2019 0x142a8ca60: fVATSExitSec. One definition, two functions: its dynamic initializer 0x142a8ca60 and its atexit
// destructor 0x142bd1540.
SettingT<INISettingCollection> fVATSExitSec("fVATSExitSec:VATS", 0.0f);
}   // namespace f4m_142a8ca60

// @f4 0x142a8cac0
// `dynamic initializer for 'fVATSFreeLookFOVPercent''   vatsmenu.cpp:130
namespace f4m_142a8cad0 {
// src: PC_PDB_2019 0x142a8cad0: fVATSFreeLookFOVPercent. One definition, two functions: its dynamic initializer 0x142a8cad0 and its atexit
// destructor 0x142bd1580.
SettingT<INISettingCollection> fVATSFreeLookFOVPercent("fVATSFreeLookFOVPercent:VATS", 0.6f);
}   // namespace f4m_142a8cad0

// @f4 0x142a8cb30
// `dynamic initializer for 'fVATSInitialTargetAngleWeight''   vatsmenu.cpp:145
namespace f4m_142a8cb40 {
// src: PC_PDB_2019 0x142a8cb40: fVATSInitialTargetAngleWeight. One definition, two functions: its dynamic initializer 0x142a8cb40 and its atexit
// destructor 0x142bd15c0.
SettingT<INISettingCollection> fVATSInitialTargetAngleWeight("fVATSInitialTargetAngleWeight:VATS", 10.0f);
}   // namespace f4m_142a8cb40

// @f4 0x142a8cba0
// `dynamic initializer for 'fVATSInputFreeLookDelay''   vatsmenu.cpp:133
namespace f4m_142a8cbb0 {
// src: PC_PDB_2019 0x142a8cbb0: fVATSInputFreeLookDelay. One definition, two functions: its dynamic initializer 0x142a8cbb0 and its atexit
// destructor 0x142bd1600.
SettingT<INISettingCollection> fVATSInputFreeLookDelay("fVATSInputFreeLookDelay:VATS", 0.5f);
}   // namespace f4m_142a8cbb0

// @f4 0x142a8cc10
// `dynamic initializer for 'fVATSLongBurstFakeShotFreq''   vatsmenu.cpp:112
namespace f4m_142a8cc20 {
// src: PC_PDB_2019 0x142a8cc20: fVATSLongBurstFakeShotFreq. One definition, two functions: its dynamic initializer 0x142a8cc20 and its atexit
// destructor 0x142bd1640.
SettingT<INISettingCollection> fVATSLongBurstFakeShotFreq("fVATSLongBurstFakeShotFreq:VATS", 0.5f);
}   // namespace f4m_142a8cc20

// @f4 0x142a8cc80
// `dynamic initializer for 'fVATSMouseLimbPickMinimumPrecision''   vatsmenu.cpp:201
namespace f4m_142a8cc90 {
// src: PC_PDB_2019 0x142a8cc90: fVATSMouseLimbPickMinimumPrecision. One definition, two functions: its dynamic initializer 0x142a8cc90 and its atexit
// destructor 0x142bd1680.
SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision("fVATSMouseLimbPickMinimumPrecision:Interface", 0.9985f);
}   // namespace f4m_142a8cc90

// @f4 0x142a8ccf0
// `dynamic initializer for 'fVATSOcclusionQueryIssueSec''   vatsmenu.cpp:118
namespace f4m_142a8cd00 {
// src: PC_PDB_2019 0x142a8cd00: fVATSOcclusionQueryIssueSec. One definition, two functions: its dynamic initializer 0x142a8cd00 and its atexit
// destructor 0x142bd16c0.
SettingT<INISettingCollection> fVATSOcclusionQueryIssueSec("fVATSOcclusionQueryIssueSec:VATS", 0.5f);
}   // namespace f4m_142a8cd00

// @f4 0x142a8cd60
// `dynamic initializer for 'fVATSOffscreenPartFocusDelay''   vatsmenu.cpp:124
namespace f4m_142a8cd70 {
// src: PC_PDB_2019 0x142a8cd70: fVATSOffscreenPartFocusDelay. One definition, two functions: its dynamic initializer 0x142a8cd70 and its atexit
// destructor 0x142bd1700.
SettingT<INISettingCollection> fVATSOffscreenPartFocusDelay("fVATSOffscreenPartFocusDelay:VATS", 1.5f);
}   // namespace f4m_142a8cd70

// @f4 0x142a8cdd0
// `dynamic initializer for 'fVATSPartChanceUpdateSec''   vatsmenu.cpp:115
namespace f4m_142a8cde0 {
// src: PC_PDB_2019 0x142a8cde0: fVATSPartChanceUpdateSec. One definition, two functions: its dynamic initializer 0x142a8cde0 and its atexit
// destructor 0x142bd1740.
SettingT<INISettingCollection> fVATSPartChanceUpdateSec("fVATSPartChanceUpdateSec:VATS", 2.0f);
}   // namespace f4m_142a8cde0

// @f4 0x142a8ce40
// `dynamic initializer for 'fVATSPartSelectDistanceWeight''   vatsmenu.cpp:142
namespace f4m_142a8ce50 {
// src: PC_PDB_2019 0x142a8ce50: fVATSPartSelectDistanceWeight. One definition, two functions: its dynamic initializer 0x142a8ce50 and its atexit
// destructor 0x142bd1780.
SettingT<INISettingCollection> fVATSPartSelectDistanceWeight("fVATSPartSelectDistanceWeight:VATS", 0.3f);
}   // namespace f4m_142a8ce50

// @f4 0x142a8ceb0
// `dynamic initializer for 'fVATSPlayerCachedNavmeshLocationMaxDistance''   vatsmenu.cpp:148
namespace f4m_142a8cec0 {
// src: PC_PDB_2019 0x142a8cec0: fVATSPlayerCachedNavmeshLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a8cec0 and its atexit
// destructor 0x142bd17c0.
SettingT<INISettingCollection> fVATSPlayerCachedNavmeshLocationMaxDistance("fVATSPlayerCachedNavmeshLocationMaxDistance:VATS", 100.0f);
}   // namespace f4m_142a8cec0

// @f4 0x142a8cf20
// `dynamic initializer for 'fVATSPotentialTargetRaycastDist''   vatsmenu.cpp:151
namespace f4m_142a8cf30 {
// src: PC_PDB_2019 0x142a8cf30: fVATSPotentialTargetRaycastDist. One definition, two functions: its dynamic initializer 0x142a8cf30 and its atexit
// destructor 0x142bd1800.
SettingT<INISettingCollection> fVATSPotentialTargetRaycastDist("fVATSPotentialTargetRaycastDist:VATS", 3500.0f);
}   // namespace f4m_142a8cf30

// @f4 0x142a8cf90
// `dynamic initializer for 'fVATSTargetSelectSec''   vatsmenu.cpp:104
namespace f4m_142a8cfa0 {
// src: PC_PDB_2019 0x142a8cfa0: fVATSTargetSelectSec. One definition, two functions: its dynamic initializer 0x142a8cfa0 and its atexit
// destructor 0x142bd1840.
SettingT<INISettingCollection> fVATSTargetSelectSec("fVATSTargetSelectSec:VATS", 0.5f);
}   // namespace f4m_142a8cfa0

// @f4 0x142a8d000
// `dynamic initializer for 'fVATSTargetUpdateSec''   vatsmenu.cpp:127
namespace f4m_142a8d010 {
// src: PC_PDB_2019 0x142a8d010: fVATSTargetUpdateSec. One definition, two functions: its dynamic initializer 0x142a8d010 and its atexit
// destructor 0x142bd1880.
SettingT<INISettingCollection> fVATSTargetUpdateSec("fVATSTargetUpdateSec:VATS", 1.0f);
}   // namespace f4m_142a8d010

// @f4 0x142a8d070
// `dynamic initializer for 'fVATSThumbstickSelectionAngle''   vatsmenu.cpp:136
namespace f4m_142a8d080 {
// src: PC_PDB_2019 0x142a8d080: fVATSThumbstickSelectionAngle. One definition, two functions: its dynamic initializer 0x142a8d080 and its atexit
// destructor 0x142bd18c0.
SettingT<INISettingCollection> fVATSThumbstickSelectionAngle("fVATSThumbstickSelectionAngle:VATS", 80.0f);
}   // namespace f4m_142a8d080

// @f4 0x142a8d0e0
// `dynamic initializer for 'fVATSThumbstickSelectionAnglePower''   vatsmenu.cpp:139
namespace f4m_142a8d0f0 {
// src: PC_PDB_2019 0x142a8d0f0: fVATSThumbstickSelectionAnglePower. One definition, two functions: its dynamic initializer 0x142a8d0f0 and its atexit
// destructor 0x142bd1900.
SettingT<INISettingCollection> fVATSThumbstickSelectionAnglePower("fVATSThumbstickSelectionAnglePower:VATS", 1.8f);
}   // namespace f4m_142a8d0f0

// @f4 0x142a8d150
// `dynamic initializer for 'fVATSWaitIntroDelay''   vatsmenu.cpp:97
namespace f4m_142a8d160 {
// src: PC_PDB_2019 0x142a8d160: fVATSWaitIntroDelay. One definition, two functions: its dynamic initializer 0x142a8d160 and its atexit
// destructor 0x142bd1940.
SettingT<INISettingCollection> fVATSWaitIntroDelay("fVATSWaitIntroDelay:VATS", 0.1f);
}   // namespace f4m_142a8d160

// @f4 0x142a8d1c0
// `dynamic initializer for 'fVATSWaitWeaponSightedRelease''   vatsmenu.cpp:92
namespace f4m_142a8d1d0 {
// src: PC_PDB_2019 0x142a8d1d0: fVATSWaitWeaponSightedRelease. One definition, two functions: its dynamic initializer 0x142a8d1d0 and its atexit
// destructor 0x142bd1980.
SettingT<INISettingCollection> fVATSWaitWeaponSightedRelease("fVATSWaitWeaponSightedRelease:VATS", 0.5f);
}   // namespace f4m_142a8d1d0
