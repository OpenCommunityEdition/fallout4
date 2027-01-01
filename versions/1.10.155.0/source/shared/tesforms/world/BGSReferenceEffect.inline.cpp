// The inline functions and templates of headers that the original's compiler wrote out for BGSReferenceEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSReferenceEffect;

#include <new>
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#ifdef BETAVERSION
#include "shared/fileio/tesfile.h"
#endif

template ConcreteFormFactory<BGSReferenceEffect, 60>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSReferenceEffect, 60, 89, 7>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSReferenceEffect, 60, 89, 7>::~ConcreteObjectFormFactory();
template ENUM_FORM_ID ConcreteFormFactory<BGSReferenceEffect, 60>::GetFormID() const;
template char const * ConcreteFormFactory<BGSReferenceEffect, 60>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSReferenceEffect, 60, 89, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSReferenceEffect, 60, 89, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSReferenceEffect, 60, 89, 7>::GetObjectType() const;

#ifdef BETAVERSION
template bool TESFile::GetChunkDataStructStream<BGSReferenceEffect::Data>(BGSReferenceEffect::Data &);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSReferenceEffect::Data(); }
#pragma inline_depth()
