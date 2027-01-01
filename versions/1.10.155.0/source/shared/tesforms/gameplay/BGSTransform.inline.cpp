// The inline functions and templates of headers that the original's compiler wrote out for BGSTransform.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgstransform.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<BGSTransform::TransformData>(BGSTransform::TransformData &);
template ConcreteFormFactory<BGSTransform, 7>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSTransform, 7, 112, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSTransform, 7, 112, 4>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<BGSTransform, 7>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSTransform, 7>::GetFormID() const;
template char const * ConcreteFormFactory<BGSTransform, 7>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSTransform, 7, 112, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSTransform, 7, 112, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSTransform, 7, 112, 4>::GetObjectType() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSTransform::TransformData(); }
#pragma inline_depth()
