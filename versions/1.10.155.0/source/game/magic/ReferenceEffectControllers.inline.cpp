// The inline functions and templates of headers that the original's compiler wrote out for ReferenceEffectControllers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) ActiveEffect;
class __declspec(dllexport) OwnedController;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/magic/activeeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/magic/effectsetting.h"
#include "shared/tesforms/objects/teseffectshader.h"

template bool BGSLoadGameBuffer::LoadFormID<TESEffectShader>(TESEffectShader *&);
