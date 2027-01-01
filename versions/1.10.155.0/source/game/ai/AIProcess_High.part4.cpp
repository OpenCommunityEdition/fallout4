#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa8370
// `dynamic initializer for 'fDeathForceCleared''   aiprocess_high.cpp:338
namespace f4m_142aa8380 {
// src: PC_PDB_2019 0x142aa8380: fDeathForceCleared. One definition, two functions: its dynamic initializer 0x142aa8380 and its atexit
// destructor 0x142bdf6b0.
SettingT<INISettingCollection> fDeathForceCleared("fDeathForceCleared:Combat", 1.0f);
}   // namespace f4m_142aa8380

// @f4 0x142aa8460
// `dynamic initializer for 'fINIDetectDoorsForPathingTime''   aiprocess_high.cpp:337
namespace f4m_142aa8470 {
// src: PC_PDB_2019 0x142aa8470: fINIDetectDoorsForPathingTime. One definition, two functions: its dynamic initializer 0x142aa8470 and its atexit
// destructor 0x142bdf730.
SettingT<INISettingCollection> fINIDetectDoorsForPathingTime("fINIDetectDoorsForPathingTime:Pathing", 0.5f);
}   // namespace f4m_142aa8470

// @f4 0x142aa8510
// `dynamic initializer for 'fMotionFeedbackMinAngleDelta''   aiprocess_high.cpp:332
namespace f4m_142aa8520 {
// src: PC_PDB_2019 0x142aa8520: fMotionFeedbackMinAngleDelta. One definition, two functions: its dynamic initializer 0x142aa8520 and its atexit
// destructor 0x142bdf770.
SettingT<INISettingCollection> fMotionFeedbackMinAngleDelta("fMotionFeedbackMinAngleDelta:Animation", 20.0f);
}   // namespace f4m_142aa8520

// @f4 0x142aa8580
// `dynamic initializer for 'fMotionFeedbackMinSpeed''   aiprocess_high.cpp:333
namespace f4m_142aa8590 {
// src: PC_PDB_2019 0x142aa8590: fMotionFeedbackMinSpeed. One definition, two functions: its dynamic initializer 0x142aa8590 and its atexit
// destructor 0x142bdf7b0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeed("fMotionFeedbackMinSpeed:Animation", 5.0f);
}   // namespace f4m_142aa8590

// @f4 0x142aa85f0
// `dynamic initializer for 'fMotionFeedbackMinSpeedDelta''   aiprocess_high.cpp:331
namespace f4m_142aa8600 {
// src: PC_PDB_2019 0x142aa8600: fMotionFeedbackMinSpeedDelta. One definition, two functions: its dynamic initializer 0x142aa8600 and its atexit
// destructor 0x142bdf7f0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeedDelta("fMotionFeedbackMinSpeedDelta:Animation", 25.0f);
}   // namespace f4m_142aa8600

// @f4 0x142aa8660
// `dynamic initializer for 'fMotionFeedbackMinTime''   aiprocess_high.cpp:334
namespace f4m_142aa8670 {
// src: PC_PDB_2019 0x142aa8670: fMotionFeedbackMinTime. One definition, two functions: its dynamic initializer 0x142aa8670 and its atexit
// destructor 0x142bdf830.
SettingT<INISettingCollection> fMotionFeedbackMinTime("fMotionFeedbackMinTime:Animation", 0.5f);
}   // namespace f4m_142aa8670

// @f4 0x142aa8710
// `anonymous namespace'::`dynamic initializer for 'fSpecialIdlePickTime''   aiprocess_high.cpp:386
namespace f4m_142aa8720 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143794dd8;

void SettingT_InitCollection();
void DestroyINISetting_fSpecialIdlePickTime_Animation();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSpecialIdlePickTime()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143794dd8);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fSpecialIdlePickTime_Animation);
}
}   // namespace f4m_142aa8720
