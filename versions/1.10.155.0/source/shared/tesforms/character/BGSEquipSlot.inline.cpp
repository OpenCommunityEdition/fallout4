// The inline functions and templates of headers that the original's compiler wrote out for BGSEquipSlot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEquipSlot;

#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::BSTArray();
template ConcreteFormFactory<BGSEquipSlot, 124>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSEquipSlot, 124, 81, 5>::ConcreteObjectFormFactory(char const *);
template BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteFormFactory<BGSEquipSlot, 124>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSEquipSlot, 124, 81, 5>::~ConcreteObjectFormFactory();
template BGSEquipSlot *& BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSEquipSlot *const & BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSEquipSlot, 124>::GetFormID() const;
template char const * ConcreteFormFactory<BGSEquipSlot, 124>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSEquipSlot, 124, 81, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSEquipSlot, 124, 81, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSEquipSlot, 124, 81, 5>::GetObjectType() const;
template void BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator>::SetSize(unsigned int);

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<BGSEquipSlot, 124>::Create();
#endif
