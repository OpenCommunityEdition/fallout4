// The inline functions and templates of headers that the original's compiler wrote out for ReferenceEffectControllers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EffectSetting;

#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/magic/effectsetting.h"
#include "shared/tesforms/objects/teseffectshader.h"

template bool BGSLoadGameBuffer::LoadFormID<TESEffectShader>(TESEffectShader *&);
