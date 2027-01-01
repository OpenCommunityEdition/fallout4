// The inline functions and templates of headers that the original's compiler wrote out for TESLevCharacter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESLeveledList;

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
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/teslevcharacter.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESLevCharacter, 46>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<TESLevCharacter, 46>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESLevCharacter, 46>::GetFormID() const;
template char const * ConcreteFormFactory<TESLevCharacter, 46>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESLevCharacter, 46, 14, 0>::GetObjectType() const;
