// The inline functions and templates of headers that the original's compiler wrote out for TESShout.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESWordOfPower;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESShout;

#include <new>
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/gameplay/teswordofpower.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "shared/fileio/tesfile.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template ConcreteFormFactory<TESShout, 123>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESShout, 123, 79, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESShout, 123>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESShout, 123, 79, 9>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<TESShout, 123>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESShout, 123>::GetFormID() const;
template char const * ConcreteFormFactory<TESShout, 123>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESShout, 123, 79, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESShout, 123, 79, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESShout, 123, 79, 9>::GetObjectType() const;
template struct Emit<bool (TESShout::Variation::*)() const, &TESShout::Variation::IsValid>;

#ifdef BETAVERSION
template bool TESFile::GetChunkDataStructStream<TESShout::Variation>(TESShout::Variation &);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) TESShout::Variation(); }
#pragma inline_depth()
