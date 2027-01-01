// The inline functions and templates of headers that the original's compiler wrote out for DebugTextMods.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/objects/tesobject.h"
#endif

#ifdef BETAVERSION
template TBO_InstanceData & BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>::operator*() const;
#endif
