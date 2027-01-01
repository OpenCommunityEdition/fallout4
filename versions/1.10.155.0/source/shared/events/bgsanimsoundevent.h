#pragma once
#include "bsanimation/bsanimationgraphevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"

class TESObjectREFR;
struct BGSAnimSoundEvent;
template <int T, int U> class BSUntypedPointerHandle;

struct BGSAnimSoundEvent : public BSAnimationGraphEvent {
private:
    BGSAnimSoundEvent(const BGSAnimSoundEvent &);
public:
    BGSAnimSoundEvent(const BSFixedString & arAction, const BSFixedString & arSoundName, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);
private:
    BGSAnimSoundEvent & operator=(const BGSAnimSoundEvent &);
public:
    BSFixedString SoundName;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x20
};
