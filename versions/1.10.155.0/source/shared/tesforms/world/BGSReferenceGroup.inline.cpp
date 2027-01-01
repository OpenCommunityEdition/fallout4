// The inline functions and templates of headers that the original's compiler wrote out for BGSReferenceGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsreferencegroup.h"

template ConcreteFormFactory<BGSReferenceGroup, 140>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSReferenceGroup, 140, 104, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSReferenceGroup, 140, 104, 9>::~ConcreteObjectFormFactory();
template ENUM_FORM_ID ConcreteFormFactory<BGSReferenceGroup, 140>::GetFormID() const;
template char const * ConcreteFormFactory<BGSReferenceGroup, 140>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSReferenceGroup, 140, 104, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSReferenceGroup, 140, 104, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSReferenceGroup, 140, 104, 9>::GetObjectType() const;
