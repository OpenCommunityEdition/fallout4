// The inline functions and templates of headers that the original's compiler wrote out for DispelEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/activeeffect.h"

template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(ActiveEffect *);
