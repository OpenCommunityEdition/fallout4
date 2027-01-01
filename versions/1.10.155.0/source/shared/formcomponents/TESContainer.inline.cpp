// The inline functions and templates of headers that the original's compiler wrote out for TESContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ContainerObject;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) TESContainer;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/tesforms/objects/bgsprojectile.h"

template void BSTArray<ContainerObject *, BSScrapArrayAllocator>::ConstructItems<ContainerObject *const &>(unsigned int, unsigned int, ContainerObject *const &);
template ContainerObject *& BSTArray<ContainerObject *, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<ContainerObject *, BSScrapArrayAllocator>::Add(ContainerObject *const &);
template unsigned int BSTArray<ContainerObject *, BSScrapArrayAllocator>::AddUninitialized();
