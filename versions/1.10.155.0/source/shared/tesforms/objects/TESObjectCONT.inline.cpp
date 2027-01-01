// The inline functions and templates of headers that the original's compiler wrote out for TESObjectCONT.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectCONT;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobjectcont.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkFormID<BGSListForm>(BGSListForm *&);
template ConcreteFormFactory<TESObjectCONT, 31>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<TESObjectCONT, 31>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESObjectCONT, 31>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectCONT, 31>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>::GetObjectType() const;
