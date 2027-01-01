// The inline functions and templates of headers that the original's compiler wrote out for PowerArmor_Shared.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template ActorValueInfo * GetFormAsTypeChecked<ActorValueInfo>(TESForm *);
template BGSPerk * GetFormAsTypeChecked<BGSPerk>(TESForm *);
template BGSSoundCategorySnapshot * GetFormAsTypeChecked<BGSSoundCategorySnapshot>(TESForm *);
template BGSSoundDescriptorForm * GetFormAsTypeChecked<BGSSoundDescriptorForm>(TESForm *);
template TESAmmo * GetFormAsTypeChecked<TESAmmo>(TESForm *);
template TESCombatStyle * GetFormAsTypeChecked<TESCombatStyle>(TESForm *);
template TESObjectARMO * GetFormAsTypeChecked<TESObjectARMO>(TESForm *);
template TESObjectLIGH * GetFormAsTypeChecked<TESObjectLIGH>(TESForm *);
template TESObjectWEAP * GetFormAsTypeChecked<TESObjectWEAP>(TESForm *);
