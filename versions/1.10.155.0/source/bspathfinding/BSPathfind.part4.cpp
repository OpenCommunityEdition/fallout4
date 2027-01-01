#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b388e0
// `dynamic initializer for 'fFindClosestEdgesRadius''   bspathfind.cpp:52
namespace f4m_142b388f0 {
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
extern unsigned char fFindClosestEdgesRadius_f[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void DestroyINISetting_fFindClosestEdgesRadius_BSPathing();
int atexit_f(void (*function)());         // atexit

// src: STRING "fFindClosestEdgesRadius:BSPathing" (the key of the setting at fFindClosestEdgesRadius_f)
void InitINISetting_fFindClosestEdgesRadius_BSPathing()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(fFindClosestEdgesRadius_f);
	}
	atexit_f(DestroyINISetting_fFindClosestEdgesRadius_BSPathing);
}
}   // namespace f4m_142b388f0

// @f4 0x142b38950
// `anonymous namespace'::`dynamic initializer for 'fLedgeJumpHeightBufferSC''   bspathfind.cpp:60
namespace f4m_142b38960 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a3358;

void SettingT_InitCollection();
void DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fLedgeJumpHeightBufferSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a3358);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding);
}
}   // namespace f4m_142b38960

// @f4 0x142b389e0
// `dynamic initializer for 'fPseudoSweptSegmentMinObstacleWidth''   bspathfind.cpp:53
namespace f4m_142b389f0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t fPseudoSweptSegmentMinObstacleWidth_f;

void SettingT_InitCollection();
void DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPseudoSweptSegmentMinObstacleWidth()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&fPseudoSweptSegmentMinObstacleWidth_f);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing);
}
}   // namespace f4m_142b389f0

// @f4 0x142b38a90
// `anonymous namespace'::`dynamic initializer for 'fStaticPathTangentSmoothingFactorC''   bspathfind.cpp:59
namespace f4m_142b38aa0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fStaticPathTangentSmoothingFactorC();
extern "C" uint8_t DAT_1438a3340[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b38aa0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438a3340);
    etMemContextS = prev;
    atexit_f(destroy_fStaticPathTangentSmoothingFactorC);
}
}   // namespace f4m_142b38aa0

// @f4 0x142b38b00
// `dynamic initializer for 'fTangentMagnitudeForPathEndpoints''   bspathfind.cpp:70
namespace f4m_142b38b10 {
// src: PC_PDB_2019 0x142b38b10: fTangentMagnitudeForPathEndpoints. One definition, two functions: its dynamic initializer 0x142b38b10 and its atexit
// destructor 0x142c01fd0.
SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);
}   // namespace f4m_142b38b10
