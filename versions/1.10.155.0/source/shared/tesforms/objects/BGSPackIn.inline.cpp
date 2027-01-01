// The inline functions and templates of headers that the original's compiler wrote out for BGSPackIn.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgspackin.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSPackIn, 139>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>::~ConcreteObjectFormFactory();
template ENUM_FORM_ID ConcreteFormFactory<BGSPackIn, 139>::GetFormID() const;
template char const * ConcreteFormFactory<BGSPackIn, 139>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>::GetObjectType() const;
