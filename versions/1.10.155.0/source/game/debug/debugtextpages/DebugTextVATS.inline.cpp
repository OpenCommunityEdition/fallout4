// The inline functions and templates of headers that the original's compiler wrote out for DebugTextVATS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSTimer;
class __declspec(dllexport) VATS;
class __declspec(dllexport) PlayerCharacter;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/vats.h"
#include "game/ai/playercharacter.h"
#include "game/debug/debugtextpages/debugtextvats.local.h"
#endif

#ifdef BETAVERSION
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<DebugCommands>(DebugCommands const &) const;
template void VATS::ForEachCommand<DebugCommands>(DebugCommands const &) const;
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
#endif
