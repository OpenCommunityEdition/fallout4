#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a744e0
// `anonymous namespace'::`dynamic initializer for 'fPowerArmorLimbArmorBase''   powerarmor.cpp:204
namespace f4m_142a744f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPowerArmorLimbArmorBase();
extern "C" uint8_t DAT_143758990[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a744f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143758990);
    etMemContextS = prev;
    atexit_f(destroy_fPowerArmorLimbArmorBase);
}
}   // namespace f4m_142a744f0

// @f4 0x142a74550
// `anonymous namespace'::`dynamic initializer for 'fPowerArmorLimbArmorDmgReductionExp''   powerarmor.cpp:205
namespace f4m_142a74560 {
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
extern unsigned char DAT_1437589a8[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp();
int atexit_f(void (*function)());         // atexit

// src: STRING "fPowerArmorLimbArmorDmgReductionExp" (the key of the setting at DAT_1437589a8)
void InitGameSetting_fPowerArmorLimbArmorDmgReductionExp()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(DAT_1437589a8);
	}
	atexit_f(DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp);
}
}   // namespace f4m_142a74560

// @f4 0x142a745c0
// `anonymous namespace'::`dynamic initializer for 'fPowerArmorLimbArmorFactor''   powerarmor.cpp:203
namespace f4m_142a745d0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPowerArmorLimbArmorFactor();
extern "C" uint8_t DAT_143758978[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a745d0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143758978);
    etMemContextS = prev;
    atexit_f(destroy_fPowerArmorLimbArmorFactor);
}
}   // namespace f4m_142a745d0

// @f4 0x142a74630
// `anonymous namespace'::`dynamic initializer for 'fPowerArmorLimbDamageBase''   powerarmor.cpp:202
namespace f4m_142a74640 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPowerArmorLimbDamageBase();
extern "C" uint8_t DAT_143758960[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a74640() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143758960);
    etMemContextS = prev;
    atexit_f(destroy_fPowerArmorLimbDamageBase);
}
}   // namespace f4m_142a74640

// @f4 0x142a746a0
// `anonymous namespace'::`dynamic initializer for 'fPowerArmorLimbDamageFactor''   powerarmor.cpp:201
namespace f4m_142a746b0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143758948;

void SettingT_InitCollection();
void DestroyGameSetting_fPowerArmorLimbDamageFactor();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPowerArmorLimbDamageFactor()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143758948);
	etMemContextS = saved;
	return atexit_f(DestroyGameSetting_fPowerArmorLimbDamageFactor);
}
}   // namespace f4m_142a746b0

// @f4 0x142a74710
// `anonymous namespace'::`dynamic initializer for 'fPowerArmorLimbMaxDamageReduction''   powerarmor.cpp:207
namespace f4m_142a74720 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPowerArmorLimbMaxDamageReduction();
extern "C" uint8_t DAT_1437589d8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a74720() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1437589d8);
    etMemContextS = prev;
    atexit_f(destroy_fPowerArmorLimbMaxDamageReduction);
}
}   // namespace f4m_142a74720

// @f4 0x142a74780
// `anonymous namespace'::`dynamic initializer for 'fPowerArmorLimbMinDamageReduction''   powerarmor.cpp:206
namespace f4m_142a74790 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPowerArmorLimbMinDamageReduction();
extern "C" uint8_t DAT_1437589c0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a74790() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1437589c0);
    etMemContextS = prev;
    atexit_f(destroy_fPowerArmorLimbMinDamageReduction);
}
}   // namespace f4m_142a74790
