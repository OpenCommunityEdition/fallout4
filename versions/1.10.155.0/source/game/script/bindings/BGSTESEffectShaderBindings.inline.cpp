// The inline functions and templates of headers that the original's compiler wrote out for BGSTESEffectShaderBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/tesforms/objects/teseffectshader.h"

template bool BSScript::SelfTraits<TESEffectShader>::IsValid(TESEffectShader *&);
template TESEffectShader * BSScript::SelfTraits<TESEffectShader>::TypeToPointer(TESEffectShader *&);
