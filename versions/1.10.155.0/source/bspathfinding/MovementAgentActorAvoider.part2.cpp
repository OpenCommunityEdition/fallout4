#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3da00
// `dynamic initializer for 'fAvoidNodeCostSC''   movementagentactoravoider.cpp:68
namespace f4m_142b3da10 {
// src: PC_PDB_2019 0x142b3da10: fAvoidNodeCostSC. One definition, two functions: its dynamic initializer 0x142b3da10 and its atexit
// destructor 0x142c036c0.
SettingT<INISettingCollection> fAvoidNodeCostSC("fAvoidNodeCost:Pathfinding", 24.0f);
}   // namespace f4m_142b3da10

// @f4 0x142b3dae0
// `anonymous namespace'::`dynamic initializer for 'fAvoidanceTimeDeltaSC''   movementagentactoravoider.cpp:52
namespace f4m_142b3daf0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438aa3b8;

void SettingT_InitCollection();
void DestroyINISetting_fAvoidanceTimeDelta_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAvoidanceTimeDeltaSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438aa3b8);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fAvoidanceTimeDelta_Pathfinding);
}
}   // namespace f4m_142b3daf0

// @f4 0x142b3db70
// `anonymous namespace'::`dynamic initializer for 'fMaxAvoidanceRadiusSC''   movementagentactoravoider.cpp:51
namespace f4m_142b3db80 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438aa3a0;

void SettingT_InitCollection();
void DestroyINISetting_fMaxAvoidanceRadius_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxAvoidanceRadiusSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438aa3a0);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fMaxAvoidanceRadius_Pathfinding);
}
}   // namespace f4m_142b3db80

// @f4 0x142b3dbe0
// `anonymous namespace'::`dynamic initializer for 'fMaxDistanceMovedSC''   movementagentactoravoider.cpp:47
namespace f4m_142b3dbf0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438aa358;

void SettingT_InitCollection();
void destroy_fMaxDistanceMovedSC();
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxDistanceMovedSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438aa358);
	etMemContextS = saved;
	return atexit_f(destroy_fMaxDistanceMovedSC);
}
}   // namespace f4m_142b3dbf0

// @f4 0x142b3dc50
// `anonymous namespace'::`dynamic initializer for 'fMaxTimeBlockedByActorsSC''   movementagentactoravoider.cpp:55
namespace f4m_142b3dc60 {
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
extern unsigned char DAT_1438aa3e8[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding();
int atexit_f(void (*function)());         // atexit

// src: STRING "fMaxTimeBlockedByActors:Pathfinding" (the key of the setting at DAT_1438aa3e8)
void InitINISetting_fMaxTimeBlockedByActors_Pathfinding()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(DAT_1438aa3e8);
	}
	atexit_f(DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding);
}
}   // namespace f4m_142b3dc60

// @f4 0x142b3dcc0
// `anonymous namespace'::`dynamic initializer for 'fMaxTimeSizeAvoidNodeSC''   movementagentactoravoider.cpp:48
namespace f4m_142b3dcd0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxTimeSizeAvoidNodeSC();
extern "C" uint8_t DAT_1438aa370[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b3dcd0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438aa370);
    etMemContextS = prev;
    atexit_f(destroy_fMaxTimeSizeAvoidNodeSC);
}
}   // namespace f4m_142b3dcd0

// @f4 0x142b3dd30
// `anonymous namespace'::`dynamic initializer for 'fMinAvoidanceRadiusSC''   movementagentactoravoider.cpp:50
namespace f4m_142b3dd40 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMinAvoidanceRadiusSC();
extern "C" uint8_t DAT_1438aa388[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b3dd40() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438aa388);
    etMemContextS = prev;
    atexit_f(destroy_fMinAvoidanceRadiusSC);
}
}   // namespace f4m_142b3dd40

// @f4 0x142b3dda0
// `anonymous namespace'::`dynamic initializer for 'fMinDistanceMovedSC''   movementagentactoravoider.cpp:46
namespace f4m_142b3ddb0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438aa340;

void SettingT_InitCollection();
void destroy_fMinDistanceMovedSC();
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMinDistanceMovedSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438aa340);
	etMemContextS = saved;
	return atexit_f(destroy_fMinDistanceMovedSC);
}
}   // namespace f4m_142b3ddb0
