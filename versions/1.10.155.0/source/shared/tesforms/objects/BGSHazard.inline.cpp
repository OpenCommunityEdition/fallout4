// The inline functions and templates of headers that the original's compiler wrote out for BGSHazard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSHazardData;
class __declspec(dllexport) BGSHazard;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgshazard.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStructStream<BGSHazardData>(BGSHazardData &);
template ConcreteFormFactory<BGSHazard, 52>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<BGSHazard, 52>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSHazard, 52>::GetFormID() const;
template char const * ConcreteFormFactory<BGSHazard, 52>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>::GetObjectType() const;
