// The inline functions and templates of headers that the original's compiler wrote out for TESObjectTREE.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectTREE;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjecttree.h"
#include "shared/tesforms/objects/tesobjecttree_defs.h"

template ConcreteFormFactory<TESObjectTREE, 40>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectTREE, 40, 10, 3>::ConcreteObjectFormFactory(char const *);
template BSTArray<BoneData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiMatrix3, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESObjectTREE, 40, 10, 3>::~ConcreteObjectFormFactory();
template void BSTArray<BoneData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiMatrix3, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<TESObjectTREE, 40>::Create();
template void BSTArray<BoneData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiMatrix3, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<TESObjectTREE, 40>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectTREE, 40>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectTREE, 40, 10, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectTREE, 40, 10, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectTREE, 40, 10, 3>::GetObjectType() const;
