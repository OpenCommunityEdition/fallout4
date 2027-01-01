// The inline functions and templates of headers that the original's compiler wrote out for TESObjectSTAT.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) TESObjectSTATData;
class __declspec(dllexport) TESObjectSTAT;
class __declspec(dllexport) BSLeafAnimNode;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsleafanimnode.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectstat.h"

template bool TESFile::GetChunkDataStructStream<TESObjectSTATData>(TESObjectSTATData &);
template ConcreteFormFactory<TESObjectSTAT, 36>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectSTAT, 36, 8, 3>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESObjectSTAT, 36>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESObjectSTAT, 36, 8, 3>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<TESObjectSTAT, 36>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESObjectSTAT, 36>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectSTAT, 36>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectSTAT, 36, 8, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectSTAT, 36, 8, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectSTAT, 36, 8, 3>::GetObjectType() const;
