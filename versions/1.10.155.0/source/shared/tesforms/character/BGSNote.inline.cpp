// The inline functions and templates of headers that the original's compiler wrote out for BGSNote.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSNote, 50>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSNote, 50, 54, 1>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSNote, 50>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSNote, 50, 54, 1>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<BGSNote, 50>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSNote, 50>::GetFormID() const;
template char const * ConcreteFormFactory<BGSNote, 50>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSNote, 50, 54, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSNote, 50, 54, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSNote, 50, 54, 1>::GetObjectType() const;
