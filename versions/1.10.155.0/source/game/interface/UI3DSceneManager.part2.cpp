#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acf4f0
// `dynamic initializer for 'UI3DSceneManager::fBookLight2DiffuseColorB''   ui3dscenemanager.cpp:47
namespace f4m_142acf500 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2DiffuseColorB;

void SettingT_InitCollection();
void DestroyINISetting_fBookLight2DiffuseColorB_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLight2DiffuseColorB()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLight2DiffuseColorB);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLight2DiffuseColorB_Interface);
}
}   // namespace f4m_142acf500

// @f4 0x142acf560
// `dynamic initializer for 'UI3DSceneManager::fBookLight2DiffuseColorG''   ui3dscenemanager.cpp:46
namespace f4m_142acf570 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLight2DiffuseColorG();
extern "C" uint8_t UI3DSceneManager_fBookLight2DiffuseColorG[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf570() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLight2DiffuseColorG);
    etMemContextS = prev;
    atexit_f(destroy_fBookLight2DiffuseColorG);
}
}   // namespace f4m_142acf570

// @f4 0x142acf5d0
// `dynamic initializer for 'UI3DSceneManager::fBookLight2DiffuseColorR''   ui3dscenemanager.cpp:45
namespace f4m_142acf5e0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLight2DiffuseColorR();
extern "C" uint8_t UI3DSceneManager_fBookLight2DiffuseColorR[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf5e0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLight2DiffuseColorR);
    etMemContextS = prev;
    atexit_f(destroy_fBookLight2DiffuseColorR);
}
}   // namespace f4m_142acf5e0

// @f4 0x142acf640
// `dynamic initializer for 'UI3DSceneManager::fBookLight2DimmerValue''   ui3dscenemanager.cpp:49
namespace f4m_142acf650 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2DimmerValue;

void SettingT_InitCollection();
void DestroyINISetting_fBookLight2DimmerValue_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLight2DimmerValue()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLight2DimmerValue);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLight2DimmerValue_Interface);
}
}   // namespace f4m_142acf650

// @f4 0x142acf6b0
// `dynamic initializer for 'UI3DSceneManager::fBookLight2Radius''   ui3dscenemanager.cpp:48
namespace f4m_142acf6c0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLight2Radius();
extern "C" uint8_t UI3DSceneManager_fBookLight2Radius[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf6c0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLight2Radius);
    etMemContextS = prev;
    atexit_f(destroy_fBookLight2Radius);
}
}   // namespace f4m_142acf6c0

// @f4 0x142acf720
// `dynamic initializer for 'UI3DSceneManager::fBookLight2X''   ui3dscenemanager.cpp:42
namespace f4m_142acf730 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2X;

void SettingT_InitCollection();
void DestroyINISetting_fBookLight2X_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLight2X()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLight2X);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLight2X_Interface);
}
}   // namespace f4m_142acf730

// @f4 0x142acf790
// `dynamic initializer for 'UI3DSceneManager::fBookLight2Y''   ui3dscenemanager.cpp:43
namespace f4m_142acf7a0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLight2Y();
extern "C" uint8_t UI3DSceneManager_fBookLight2Y[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf7a0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLight2Y);
    etMemContextS = prev;
    atexit_f(destroy_fBookLight2Y);
}
}   // namespace f4m_142acf7a0

// @f4 0x142acf800
// `dynamic initializer for 'UI3DSceneManager::fBookLight2Z''   ui3dscenemanager.cpp:44
namespace f4m_142acf810 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2Z;

void SettingT_InitCollection();
void DestroyINISetting_fBookLight2Z_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLight2Z()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLight2Z);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLight2Z_Interface);
}
}   // namespace f4m_142acf810

// @f4 0x142acf8e0
// `dynamic initializer for 'UI3DSceneManager::fBookLightDiffuseColorG''   ui3dscenemanager.cpp:37
namespace f4m_142acf8f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLightDiffuseColorG();
extern "C" uint8_t UI3DSceneManager_fBookLightDiffuseColorG[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf8f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLightDiffuseColorG);
    etMemContextS = prev;
    atexit_f(destroy_fBookLightDiffuseColorG);
}
}   // namespace f4m_142acf8f0

// @f4 0x142acf950
// `dynamic initializer for 'UI3DSceneManager::fBookLightDiffuseColorR''   ui3dscenemanager.cpp:36
namespace f4m_142acf960 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBookLightDiffuseColorR();
extern "C" uint8_t UI3DSceneManager_fBookLightDiffuseColorR[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf960() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &UI3DSceneManager_fBookLightDiffuseColorR);
    etMemContextS = prev;
    atexit_f(destroy_fBookLightDiffuseColorR);
}
}   // namespace f4m_142acf960

// @f4 0x142acfbf0
// `dynamic initializer for 'fBackgroundScreenLight2DiffuseColorB''   ui3dscenemanager.cpp:65
namespace f4m_142acfc00 {
// src: PC_PDB_2019 0x142acfc00: fBackgroundScreenLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acfc00 and its atexit
// destructor 0x142bf5bc0.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorB("fBackgroundScreenLight2DiffuseColorB:Interface", 0.8f);
}   // namespace f4m_142acfc00

// @f4 0x142acfc60
// `dynamic initializer for 'fBackgroundScreenLight2DiffuseColorG''   ui3dscenemanager.cpp:64
namespace f4m_142acfc70 {
// src: PC_PDB_2019 0x142acfc70: fBackgroundScreenLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfc70 and its atexit
// destructor 0x142bf5c00.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorG("fBackgroundScreenLight2DiffuseColorG:Interface", 0.81f);
}   // namespace f4m_142acfc70

// @f4 0x142acfcd0
// `dynamic initializer for 'fBackgroundScreenLight2DiffuseColorR''   ui3dscenemanager.cpp:63
namespace f4m_142acfce0 {
// src: PC_PDB_2019 0x142acfce0: fBackgroundScreenLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acfce0 and its atexit
// destructor 0x142bf5c40.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorR("fBackgroundScreenLight2DiffuseColorR:Interface", 0.7f);
}   // namespace f4m_142acfce0

// @f4 0x142acfd40
// `dynamic initializer for 'fBackgroundScreenLight2DimmerValue''   ui3dscenemanager.cpp:67
namespace f4m_142acfd50 {
// src: PC_PDB_2019 0x142acfd50: fBackgroundScreenLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acfd50 and its atexit
// destructor 0x142bf5c80.
SettingT<INISettingCollection> fBackgroundScreenLight2DimmerValue("fBackgroundScreenLight2DimmerValue:Interface", 3.0f);
}   // namespace f4m_142acfd50

// @f4 0x142acfdb0
// `dynamic initializer for 'fBackgroundScreenLight2Radius''   ui3dscenemanager.cpp:66
namespace f4m_142acfdc0 {
// src: PC_PDB_2019 0x142acfdc0: fBackgroundScreenLight2Radius. One definition, two functions: its dynamic initializer 0x142acfdc0 and its atexit
// destructor 0x142bf5cc0.
SettingT<INISettingCollection> fBackgroundScreenLight2Radius("fBackgroundScreenLight2Radius:Interface", 1024.0f);
}   // namespace f4m_142acfdc0

// @f4 0x142acfe20
// `dynamic initializer for 'fBackgroundScreenLight2X''   ui3dscenemanager.cpp:60
namespace f4m_142acfe30 {
// src: PC_PDB_2019 0x142acfe30: fBackgroundScreenLight2X. One definition, two functions: its dynamic initializer 0x142acfe30 and its atexit
// destructor 0x142bf5d00.
SettingT<INISettingCollection> fBackgroundScreenLight2X("fBackgroundScreenLight2X:Interface", 160.0f);
}   // namespace f4m_142acfe30

// @f4 0x142acfe90
// `dynamic initializer for 'fBackgroundScreenLight2Y''   ui3dscenemanager.cpp:61
namespace f4m_142acfea0 {
// src: PC_PDB_2019 0x142acfea0: fBackgroundScreenLight2Y. One definition, two functions: its dynamic initializer 0x142acfea0 and its atexit
// destructor 0x142bf5d40.
SettingT<INISettingCollection> fBackgroundScreenLight2Y("fBackgroundScreenLight2Y:Interface", 96.0f);
}   // namespace f4m_142acfea0

// @f4 0x142acff00
// `dynamic initializer for 'fBackgroundScreenLight2Z''   ui3dscenemanager.cpp:62
namespace f4m_142acff10 {
// src: PC_PDB_2019 0x142acff10: fBackgroundScreenLight2Z. One definition, two functions: its dynamic initializer 0x142acff10 and its atexit
// destructor 0x142bf5d80.
SettingT<INISettingCollection> fBackgroundScreenLight2Z("fBackgroundScreenLight2Z:Interface", 160.0f);
}   // namespace f4m_142acff10

// @f4 0x142acff70
// `dynamic initializer for 'fBackgroundScreenLight3DiffuseColorB''   ui3dscenemanager.cpp:74
namespace f4m_142acff80 {
// src: PC_PDB_2019 0x142acff80: fBackgroundScreenLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acff80 and its atexit
// destructor 0x142bf5dc0.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorB("fBackgroundScreenLight3DiffuseColorB:Interface", 1.0f);
}   // namespace f4m_142acff80

// @f4 0x142acffe0
// `dynamic initializer for 'fBackgroundScreenLight3DiffuseColorG''   ui3dscenemanager.cpp:73
namespace f4m_142acfff0 {
// src: PC_PDB_2019 0x142acfff0: fBackgroundScreenLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfff0 and its atexit
// destructor 0x142bf5e00.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorG("fBackgroundScreenLight3DiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142acfff0

// @f4 0x142ad0050
// `dynamic initializer for 'fBackgroundScreenLight3DiffuseColorR''   ui3dscenemanager.cpp:72
namespace f4m_142ad0060 {
// src: PC_PDB_2019 0x142ad0060: fBackgroundScreenLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0060 and its atexit
// destructor 0x142bf5e40.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorR("fBackgroundScreenLight3DiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142ad0060

// @f4 0x142ad00c0
// `dynamic initializer for 'fBackgroundScreenLight3DimmerValue''   ui3dscenemanager.cpp:76
namespace f4m_142ad00d0 {
// src: PC_PDB_2019 0x142ad00d0: fBackgroundScreenLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142ad00d0 and its atexit
// destructor 0x142bf5e80.
SettingT<INISettingCollection> fBackgroundScreenLight3DimmerValue("fBackgroundScreenLight3DimmerValue:Interface", 0.1f);
}   // namespace f4m_142ad00d0

// @f4 0x142ad0130
// `dynamic initializer for 'fBackgroundScreenLight3Radius''   ui3dscenemanager.cpp:75
namespace f4m_142ad0140 {
// src: PC_PDB_2019 0x142ad0140: fBackgroundScreenLight3Radius. One definition, two functions: its dynamic initializer 0x142ad0140 and its atexit
// destructor 0x142bf5ec0.
SettingT<INISettingCollection> fBackgroundScreenLight3Radius("fBackgroundScreenLight3Radius:Interface", 1024.0f);
}   // namespace f4m_142ad0140

// @f4 0x142ad01a0
// `dynamic initializer for 'fBackgroundScreenLight3X''   ui3dscenemanager.cpp:69
namespace f4m_142ad01b0 {
// src: PC_PDB_2019 0x142ad01b0: fBackgroundScreenLight3X. One definition, two functions: its dynamic initializer 0x142ad01b0 and its atexit
// destructor 0x142bf5f00.
SettingT<INISettingCollection> fBackgroundScreenLight3X("fBackgroundScreenLight3X:Interface", 128.0f);
}   // namespace f4m_142ad01b0

// @f4 0x142ad0210
// `dynamic initializer for 'fBackgroundScreenLight3Y''   ui3dscenemanager.cpp:70
namespace f4m_142ad0220 {
// src: PC_PDB_2019 0x142ad0220: fBackgroundScreenLight3Y. One definition, two functions: its dynamic initializer 0x142ad0220 and its atexit
// destructor 0x142bf5f40.
SettingT<INISettingCollection> fBackgroundScreenLight3Y("fBackgroundScreenLight3Y:Interface", -160.0f);
}   // namespace f4m_142ad0220

// @f4 0x142ad02f0
// `dynamic initializer for 'fBackgroundScreenLightDiffuseColorB''   ui3dscenemanager.cpp:56
namespace f4m_142ad0300 {
// src: PC_PDB_2019 0x142ad0300: fBackgroundScreenLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0300 and its atexit
// destructor 0x142bf5fc0.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorB("fBackgroundScreenLightDiffuseColorB:Interface", 0.82f);
}   // namespace f4m_142ad0300

// @f4 0x142ad0360
// `dynamic initializer for 'fBackgroundScreenLightDiffuseColorG''   ui3dscenemanager.cpp:55
namespace f4m_142ad0370 {
// src: PC_PDB_2019 0x142ad0370: fBackgroundScreenLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0370 and its atexit
// destructor 0x142bf6000.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorG("fBackgroundScreenLightDiffuseColorG:Interface", 0.96f);
}   // namespace f4m_142ad0370

// @f4 0x142ad03d0
// `dynamic initializer for 'fBackgroundScreenLightDiffuseColorR''   ui3dscenemanager.cpp:54
namespace f4m_142ad03e0 {
// src: PC_PDB_2019 0x142ad03e0: fBackgroundScreenLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad03e0 and its atexit
// destructor 0x142bf6040.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorR("fBackgroundScreenLightDiffuseColorR:Interface", 0.96f);
}   // namespace f4m_142ad03e0

// @f4 0x142ad0440
// `dynamic initializer for 'fBackgroundScreenLightDimmerValue''   ui3dscenemanager.cpp:58
namespace f4m_142ad0450 {
// src: PC_PDB_2019 0x142ad0450: fBackgroundScreenLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0450 and its atexit
// destructor 0x142bf6080.
SettingT<INISettingCollection> fBackgroundScreenLightDimmerValue("fBackgroundScreenLightDimmerValue:Interface", 1.6f);
}   // namespace f4m_142ad0450

// @f4 0x142ad04b0
// `dynamic initializer for 'fBackgroundScreenLightRadius''   ui3dscenemanager.cpp:57
namespace f4m_142ad04c0 {
// src: PC_PDB_2019 0x142ad04c0: fBackgroundScreenLightRadius. One definition, two functions: its dynamic initializer 0x142ad04c0 and its atexit
// destructor 0x142bf60c0.
SettingT<INISettingCollection> fBackgroundScreenLightRadius("fBackgroundScreenLightRadius:Interface", 1500.0f);
}   // namespace f4m_142ad04c0

// @f4 0x142ad0520
// `dynamic initializer for 'fBackgroundScreenLightX''   ui3dscenemanager.cpp:51
namespace f4m_142ad0530 {
// src: PC_PDB_2019 0x142ad0530: fBackgroundScreenLightX. One definition, two functions: its dynamic initializer 0x142ad0530 and its atexit
// destructor 0x142bf6100.
SettingT<INISettingCollection> fBackgroundScreenLightX("fBackgroundScreenLightX:Interface", -160.0f);
}   // namespace f4m_142ad0530

// @f4 0x142ad0590
// `dynamic initializer for 'fBackgroundScreenLightY''   ui3dscenemanager.cpp:52
namespace f4m_142ad05a0 {
// src: PC_PDB_2019 0x142ad05a0: fBackgroundScreenLightY. One definition, two functions: its dynamic initializer 0x142ad05a0 and its atexit
// destructor 0x142bf6140.
SettingT<INISettingCollection> fBackgroundScreenLightY("fBackgroundScreenLightY:Interface", -160.0f);
}   // namespace f4m_142ad05a0

// @f4 0x142ad0600
// `dynamic initializer for 'fBackgroundScreenLightZ''   ui3dscenemanager.cpp:53
namespace f4m_142ad0610 {
// src: PC_PDB_2019 0x142ad0610: fBackgroundScreenLightZ. One definition, two functions: its dynamic initializer 0x142ad0610 and its atexit
// destructor 0x142bf6180.
SettingT<INISettingCollection> fBackgroundScreenLightZ("fBackgroundScreenLightZ:Interface", 128.0f);
}   // namespace f4m_142ad0610

// @f4 0x142ad0670
// `dynamic initializer for 'fLockpickLightDiffuseColorB''   ui3dscenemanager.cpp:101
namespace f4m_142ad0680 {
// src: PC_PDB_2019 0x142ad0680: fLockpickLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0680 and its atexit
// destructor 0x142bf61c0.
SettingT<INISettingCollection> fLockpickLightDiffuseColorB("fLockpickLightDiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142ad0680

// @f4 0x142ad06e0
// `dynamic initializer for 'fLockpickLightDiffuseColorG''   ui3dscenemanager.cpp:100
namespace f4m_142ad06f0 {
// src: PC_PDB_2019 0x142ad06f0: fLockpickLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad06f0 and its atexit
// destructor 0x142bf6200.
SettingT<INISettingCollection> fLockpickLightDiffuseColorG("fLockpickLightDiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142ad06f0

// @f4 0x142ad0750
// `dynamic initializer for 'fLockpickLightDiffuseColorR''   ui3dscenemanager.cpp:99
namespace f4m_142ad0760 {
// src: PC_PDB_2019 0x142ad0760: fLockpickLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0760 and its atexit
// destructor 0x142bf6240.
SettingT<INISettingCollection> fLockpickLightDiffuseColorR("fLockpickLightDiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142ad0760

// @f4 0x142ad07c0
// `dynamic initializer for 'fLockpickLightDimmerValue''   ui3dscenemanager.cpp:103
namespace f4m_142ad07d0 {
// src: PC_PDB_2019 0x142ad07d0: fLockpickLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad07d0 and its atexit
// destructor 0x142bf6280.
SettingT<INISettingCollection> fLockpickLightDimmerValue("fLockpickLightDimmerValue:Interface", 1.75f);
}   // namespace f4m_142ad07d0

// @f4 0x142ad0830
// `dynamic initializer for 'fLockpickLightRadius''   ui3dscenemanager.cpp:102
namespace f4m_142ad0840 {
// src: PC_PDB_2019 0x142ad0840: fLockpickLightRadius. One definition, two functions: its dynamic initializer 0x142ad0840 and its atexit
// destructor 0x142bf62c0.
SettingT<INISettingCollection> fLockpickLightRadius("fLockpickLightRadius:Interface", 400.0f);
}   // namespace f4m_142ad0840

// @f4 0x142ad08a0
// `dynamic initializer for 'fLockpickLightX''   ui3dscenemanager.cpp:96
namespace f4m_142ad08b0 {
// src: PC_PDB_2019 0x142ad08b0: fLockpickLightX. One definition, two functions: its dynamic initializer 0x142ad08b0 and its atexit
// destructor 0x142bf6300.
SettingT<INISettingCollection> fLockpickLightX("fLockpickLightX:Interface", 100.0f);
}   // namespace f4m_142ad08b0

// @f4 0x142ad0910
// `dynamic initializer for 'fLockpickLightY''   ui3dscenemanager.cpp:97
namespace f4m_142ad0920 {
// src: PC_PDB_2019 0x142ad0920: fLockpickLightY. One definition, two functions: its dynamic initializer 0x142ad0920 and its atexit
// destructor 0x142bf6340.
SettingT<INISettingCollection> fLockpickLightY("fLockpickLightY:Interface", 1000.0f);
}   // namespace f4m_142ad0920

// @f4 0x142ad0980
// `dynamic initializer for 'fLockpickLightZ''   ui3dscenemanager.cpp:98
namespace f4m_142ad0990 {
// src: PC_PDB_2019 0x142ad0990: fLockpickLightZ. One definition, two functions: its dynamic initializer 0x142ad0990 and its atexit
// destructor 0x142bf6380.
SettingT<INISettingCollection> fLockpickLightZ("fLockpickLightZ:Interface", 100.0f);
}   // namespace f4m_142ad0990

// @f4 0x142ad09f0
// `dynamic initializer for 'fUIRaceSexLight2DiffuseColorB''   ui3dscenemanager.cpp:92
namespace f4m_142ad0a00 {
// src: PC_PDB_2019 0x142ad0a00: fUIRaceSexLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0a00 and its atexit
// destructor 0x142bf63c0.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorB("fUIRaceSexLight2DiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142ad0a00

// @f4 0x142ad0a60
// `dynamic initializer for 'fUIRaceSexLight2DiffuseColorG''   ui3dscenemanager.cpp:91
namespace f4m_142ad0a70 {
// src: PC_PDB_2019 0x142ad0a70: fUIRaceSexLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0a70 and its atexit
// destructor 0x142bf6400.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorG("fUIRaceSexLight2DiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142ad0a70

// @f4 0x142ad0ad0
// `dynamic initializer for 'fUIRaceSexLight2DiffuseColorR''   ui3dscenemanager.cpp:90
namespace f4m_142ad0ae0 {
// src: PC_PDB_2019 0x142ad0ae0: fUIRaceSexLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0ae0 and its atexit
// destructor 0x142bf6440.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorR("fUIRaceSexLight2DiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142ad0ae0

// @f4 0x142ad0b40
// `dynamic initializer for 'fUIRaceSexLight2DimmerValue''   ui3dscenemanager.cpp:94
namespace f4m_142ad0b50 {
// src: PC_PDB_2019 0x142ad0b50: fUIRaceSexLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142ad0b50 and its atexit
// destructor 0x142bf6480.
SettingT<INISettingCollection> fUIRaceSexLight2DimmerValue("fUIRaceSexLight2DimmerValue:Interface", 1.75f);
}   // namespace f4m_142ad0b50

// @f4 0x142ad0bb0
// `dynamic initializer for 'fUIRaceSexLight2Radius''   ui3dscenemanager.cpp:93
namespace f4m_142ad0bc0 {
// src: PC_PDB_2019 0x142ad0bc0: fUIRaceSexLight2Radius. One definition, two functions: its dynamic initializer 0x142ad0bc0 and its atexit
// destructor 0x142bf64c0.
SettingT<INISettingCollection> fUIRaceSexLight2Radius("fUIRaceSexLight2Radius:Interface", 1400.0f);
}   // namespace f4m_142ad0bc0

// @f4 0x142ad0c20
// `dynamic initializer for 'fUIRaceSexLight2X''   ui3dscenemanager.cpp:87
namespace f4m_142ad0c30 {
// src: PC_PDB_2019 0x142ad0c30: fUIRaceSexLight2X. One definition, two functions: its dynamic initializer 0x142ad0c30 and its atexit
// destructor 0x142bf6500.
SettingT<INISettingCollection> fUIRaceSexLight2X("fUIRaceSexLight2X:Interface", 0.5f);
}   // namespace f4m_142ad0c30

// @f4 0x142ad0c90
// `dynamic initializer for 'fUIRaceSexLight2Y''   ui3dscenemanager.cpp:88
namespace f4m_142ad0ca0 {
// src: PC_PDB_2019 0x142ad0ca0: fUIRaceSexLight2Y. One definition, two functions: its dynamic initializer 0x142ad0ca0 and its atexit
// destructor 0x142bf6540.
SettingT<INISettingCollection> fUIRaceSexLight2Y("fUIRaceSexLight2Y:Interface", 150.0f);
}   // namespace f4m_142ad0ca0

// @f4 0x142ad0d00
// `dynamic initializer for 'fUIRaceSexLight2Z''   ui3dscenemanager.cpp:89
namespace f4m_142ad0d10 {
// src: PC_PDB_2019 0x142ad0d10: fUIRaceSexLight2Z. One definition, two functions: its dynamic initializer 0x142ad0d10 and its atexit
// destructor 0x142bf6580.
SettingT<INISettingCollection> fUIRaceSexLight2Z("fUIRaceSexLight2Z:Interface", 60.5f);
}   // namespace f4m_142ad0d10

// @f4 0x142ad0d70
// `dynamic initializer for 'fUIRaceSexLightDiffuseColorB''   ui3dscenemanager.cpp:83
namespace f4m_142ad0d80 {
// src: PC_PDB_2019 0x142ad0d80: fUIRaceSexLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0d80 and its atexit
// destructor 0x142bf65c0.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorB("fUIRaceSexLightDiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142ad0d80

// @f4 0x142ad0de0
// `dynamic initializer for 'fUIRaceSexLightDiffuseColorG''   ui3dscenemanager.cpp:82
namespace f4m_142ad0df0 {
// src: PC_PDB_2019 0x142ad0df0: fUIRaceSexLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0df0 and its atexit
// destructor 0x142bf6600.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorG("fUIRaceSexLightDiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142ad0df0

// @f4 0x142ad0e50
// `dynamic initializer for 'fUIRaceSexLightDiffuseColorR''   ui3dscenemanager.cpp:81
namespace f4m_142ad0e60 {
// src: PC_PDB_2019 0x142ad0e60: fUIRaceSexLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0e60 and its atexit
// destructor 0x142bf6640.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorR("fUIRaceSexLightDiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142ad0e60

// @f4 0x142ad0ec0
// `dynamic initializer for 'fUIRaceSexLightDimmerValue''   ui3dscenemanager.cpp:85
namespace f4m_142ad0ed0 {
// src: PC_PDB_2019 0x142ad0ed0: fUIRaceSexLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0ed0 and its atexit
// destructor 0x142bf6680.
SettingT<INISettingCollection> fUIRaceSexLightDimmerValue("fUIRaceSexLightDimmerValue:Interface", 0.65f);
}   // namespace f4m_142ad0ed0

// @f4 0x142ad0f30
// `dynamic initializer for 'fUIRaceSexLightRadius''   ui3dscenemanager.cpp:84
namespace f4m_142ad0f40 {
// src: PC_PDB_2019 0x142ad0f40: fUIRaceSexLightRadius. One definition, two functions: its dynamic initializer 0x142ad0f40 and its atexit
// destructor 0x142bf66c0.
SettingT<INISettingCollection> fUIRaceSexLightRadius("fUIRaceSexLightRadius:Interface", 1400.0f);
}   // namespace f4m_142ad0f40

// @f4 0x142ad0fa0
// `dynamic initializer for 'fUIRaceSexLightX''   ui3dscenemanager.cpp:78
namespace f4m_142ad0fb0 {
// src: PC_PDB_2019 0x142ad0fb0: fUIRaceSexLightX. One definition, two functions: its dynamic initializer 0x142ad0fb0 and its atexit
// destructor 0x142bf6700.
SettingT<INISettingCollection> fUIRaceSexLightX("fUIRaceSexLightX:Interface", 0.5f);
}   // namespace f4m_142ad0fb0

// @f4 0x142ad1010
// `dynamic initializer for 'fUIRaceSexLightY''   ui3dscenemanager.cpp:79
namespace f4m_142ad1020 {
// src: PC_PDB_2019 0x142ad1020: fUIRaceSexLightY. One definition, two functions: its dynamic initializer 0x142ad1020 and its atexit
// destructor 0x142bf6740.
SettingT<INISettingCollection> fUIRaceSexLightY("fUIRaceSexLightY:Interface", 600.0f);
}   // namespace f4m_142ad1020

// @f4 0x142ad1080
// `dynamic initializer for 'fUIRaceSexLightZ''   ui3dscenemanager.cpp:80
namespace f4m_142ad1090 {
// src: PC_PDB_2019 0x142ad1090: fUIRaceSexLightZ. One definition, two functions: its dynamic initializer 0x142ad1090 and its atexit
// destructor 0x142bf6780.
SettingT<INISettingCollection> fUIRaceSexLightZ("fUIRaceSexLightZ:Interface", 60.5f);
}   // namespace f4m_142ad1090
