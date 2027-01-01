// The inline functions and templates of headers that the original's compiler wrote out for GamePlayFormulas.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) ActorValue;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/interface/menus/bartermenu.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template BGSComponent const * GetFormAsTypeChecked<BGSComponent const>(TESForm const *);
