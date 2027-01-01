#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9e7f0
// `dynamic initializer for 'BGSMoviePlayer::fChancesToPlayAlternateIntro''   bgsmovieplayer.cpp:26
namespace f4m_142a9e800 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t BGSMoviePlayer_fChancesToPlayAlternateIntro;

void SettingT_InitCollection();
void SettingDestructor_fChancesToPlayAlternateIntro_General();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fChancesToPlayAlternateIntro()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&BGSMoviePlayer_fChancesToPlayAlternateIntro);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fChancesToPlayAlternateIntro_General);
}
}   // namespace f4m_142a9e800
