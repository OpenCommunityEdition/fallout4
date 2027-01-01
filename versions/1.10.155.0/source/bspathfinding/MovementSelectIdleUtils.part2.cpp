#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b39b90
// `anonymous namespace'::`dynamic initializer for 'fMaxAcceptablePercentDesiredSpeedS''   movementselectidleutils.cpp:40
namespace f4m_142b39ba0 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_pCollection;   // the singleton
extern unsigned char DAT_1438a4940[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding();
int atexit_f(void (*function)());         // atexit

// src: STRING "fMaxAcceptablePercentDesiredSpeed:Pathfinding" (the key of the setting at DAT_1438a4940)
void InitINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(DAT_1438a4940);
	}
	atexit_f(DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding);
}
}   // namespace f4m_142b39ba0

// @f4 0x142b39c00
// `anonymous namespace'::`dynamic initializer for 'fMaxAcceptablePercentStartSpeedS''   movementselectidleutils.cpp:41
namespace f4m_142b39c10 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a4958;

void SettingT_InitCollection();
void DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxAcceptablePercentStartSpeedS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a4958);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding);
}
}   // namespace f4m_142b39c10

// @f4 0x142b39c90
// `anonymous namespace'::`dynamic initializer for 'fMaxOffsetFromPathToIgnoreSqrSC''   movementselectidleutils.cpp:37
namespace f4m_142b39ca0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxOffsetFromPathToIgnoreSqrSC();
extern "C" uint8_t DAT_1438a4910[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39ca0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438a4910);
    etMemContextS = prev;
    atexit_f(destroy_fMaxOffsetFromPathToIgnoreSqrSC);
}
}   // namespace f4m_142b39ca0

// @f4 0x142b39d00
// `anonymous namespace'::`dynamic initializer for 'fMaxPercentDesiredOrientationAngleToTweenS''   movementselectidleutils.cpp:39
namespace f4m_142b39d10 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxPercentDesiredOrientationAngleToTweenS();
extern "C" uint8_t DAT_1438a4928[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39d10() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438a4928);
    etMemContextS = prev;
    atexit_f(destroy_fMaxPercentDesiredOrientationAngleToTweenS);
}
}   // namespace f4m_142b39d10

// @f4 0x142b39d90
// `anonymous namespace'::`dynamic initializer for 'fPathToAnimLengthMaxMultiplierSC''   movementselectidleutils.cpp:32
namespace f4m_142b39da0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPathToAnimLengthMaxMultiplierSC();
extern "C" uint8_t DAT_1438a48f8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39da0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438a48f8);
    etMemContextS = prev;
    atexit_f(destroy_fPathToAnimLengthMaxMultiplierSC);
}
}   // namespace f4m_142b39da0

// @f4 0x142b39e40
// `anonymous namespace'::`dynamic initializer for 'fWeightOfMovementAnglePercentageToTiesS''   movementselectidleutils.cpp:44
namespace f4m_142b39e50 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fWeightOfMovementAnglePercentageToTiesS();
extern "C" uint8_t DAT_1438a4988[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39e50() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438a4988);
    etMemContextS = prev;
    atexit_f(destroy_fWeightOfMovementAnglePercentageToTiesS);
}
}   // namespace f4m_142b39e50

// @f4 0x142b39eb0
// `anonymous namespace'::`dynamic initializer for 'fWeightOfOrientationPercentageToTiesS''   movementselectidleutils.cpp:43
namespace f4m_142b39ec0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fWeightOfOrientationPercentageToTiesS();
extern "C" uint8_t DAT_1438a4970[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39ec0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438a4970);
    etMemContextS = prev;
    atexit_f(destroy_fWeightOfOrientationPercentageToTiesS);
}
}   // namespace f4m_142b39ec0

// @f4 0x142b39f20
// `anonymous namespace'::`dynamic initializer for 'fWeightOfSpeedPercentageToTiesS''   movementselectidleutils.cpp:45
namespace f4m_142b39f30 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a49a0;

void SettingT_InitCollection();
void DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fWeightOfSpeedPercentageToTiesS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a49a0);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding);
}
}   // namespace f4m_142b39f30

// @f4 0x142b39f90
// `anonymous namespace'::`dynamic initializer for 'fWrongRotationalDirectionAdditiveToTiesS''   movementselectidleutils.cpp:46
namespace f4m_142b39fa0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a49b8;

void SettingT_InitCollection();
void DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fWrongRotationalDirectionAdditiveToTiesS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a49b8);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding);
}
}   // namespace f4m_142b39fa0
