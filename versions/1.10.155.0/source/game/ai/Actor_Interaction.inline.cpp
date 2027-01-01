// The inline functions and templates of headers that the original's compiler wrote out for Actor_Interaction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/passengerinteraction.h"
#include "game/ai/refrinteraction.h"
#include "shared/extradata/extradataobjects.h"

template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator=(RefrInteraction *);
