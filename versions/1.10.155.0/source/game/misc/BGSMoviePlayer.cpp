#include "bsmain/xinisetting.h"
#include "game/misc/bgsmovieplayer.h"

SettingT<INISettingCollection> BGSMoviePlayer::sIntroSequence("sIntroSequence:General", "GameIntro_V3_B.bk2");
SettingT<INISettingCollection> BGSMoviePlayer::sIntroMovie("sIntroMovie:General", "");
SettingT<INISettingCollection> BGSMoviePlayer::fChancesToPlayAlternateIntro("fChancesToPlayAlternateIntro:General", 0.2f);
SettingT<INISettingCollection> uMovieFadeGameAudioMS("uMovieFadeGameAudioMS:General", 4000u);
