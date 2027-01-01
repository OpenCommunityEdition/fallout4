// The inline functions and templates of headers that the original's compiler wrote out for TESObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/tesforms/objects/tesobject.h"

template BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>();
template TBO_InstanceData * BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>::operator->() const;
