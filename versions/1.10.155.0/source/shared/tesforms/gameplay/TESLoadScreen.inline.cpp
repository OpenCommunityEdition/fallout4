// The inline functions and templates of headers that the original's compiler wrote out for TESLoadScreen.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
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
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgstransform.h"
#include "shared/tesforms/gameplay/tesloadscreen.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataArray<short>(short *, unsigned int);
template bool TESForm::InitItemT<BGSTransform>(BGSTransform *&, unsigned int &);
template ConcreteFormFactory<TESLoadScreen, 84>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::~ConcreteObjectFormFactory();
template ENUM_FORM_ID ConcreteFormFactory<TESLoadScreen, 84>::GetFormID() const;
template char const * ConcreteFormFactory<TESLoadScreen, 84>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::GetObjectType() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) TESLoadScreen::LoadNIFData(); }
#pragma inline_depth()
