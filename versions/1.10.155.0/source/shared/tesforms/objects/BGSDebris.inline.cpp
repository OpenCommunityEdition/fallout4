// The inline functions and templates of headers that the original's compiler wrote out for BGSDebris.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSDebrisData;
class __declspec(dllexport) BGSPreloadable;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsdebris.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSSimpleList<BGSDebrisData *>::BSSimpleList(BGSDebrisData *const &);
template BSSimpleList<BGSDebrisData *>::BSSimpleList();
template BSTArray<BSResource::ID, BSTArrayHeapAllocator>::BSTArray();
template ConcreteFormFactory<BGSDebris, 91>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<BGSDebrisData *>::~BSSimpleList();
template BSTArray<BSResource::ID, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>::~ConcreteObjectFormFactory();
template void BSSimpleList<BGSDebrisData *>::AddHead(BGSDebrisData *const &, BSSimpleList<BGSDebrisData *> * (*)(BGSDebrisData *, void *), void *);
template void BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSResource::ID, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<BSSimpleList<BGSDebrisData *> * (BGSDebris::*)(), &BGSDebris::GetData>;
template ENUM_FORM_ID ConcreteFormFactory<BGSDebris, 91>::GetFormID() const;
template char const * ConcreteFormFactory<BGSDebris, 91>::GetFormName() const;
template BGSDebrisData *const & BSSimpleList<BGSDebrisData *>::GetItem() const;
template BSSimpleList<BGSDebrisData *> * BSSimpleList<BGSDebrisData *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>::GetObjectType() const;
template void BSSimpleList<BGSDebrisData *>::Insert(BGSDebrisData *, int (*)(BGSDebrisData *, BGSDebrisData *), BSSimpleList<BGSDebrisData *> * (*)(BGSDebrisData *, void *), void *);
template bool BSSimpleList<BGSDebrisData *>::IsEmpty() const;
