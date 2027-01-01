// The inline functions and templates of headers that the original's compiler wrote out for GuideEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/combat/hazard.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquesttarget.h"

template bool BGSLoadGameBuffer::LoadFormID<Hazard>(Hazard *&);
template void BGSSaveGameBuffer::SaveFormID<Hazard, BSUntypedPointerHandle<21, 5>>(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, unsigned int);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> && std::move<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &>(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSUntypedPointerHandle<21, 5> const &);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Hazard, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &);
template BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::BSTArray();
template NiPointer<Hazard>::NiPointer();
template BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<Hazard>::~NiPointer();
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::operator=(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template NiPointer<Hazard> & NiPointer<Hazard>::operator=(Hazard *);
template bool NiPointer<Hazard>::operator!=(Hazard *) const;
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> & BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<Hazard>::operator Hazard *() const;
template Hazard * NiPointer<Hazard>::operator->() const;
template Hazard * NiPointer<Hazard>::Acquire(Hazard *);
template unsigned int BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &&);
template unsigned int BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(Hazard *);
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Hazard, HandleManager>::GetCurrentHandle(Hazard const *);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Hazard, HandleManager>::GetHandle(Hazard *);
template bool BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &, NiPointer<Hazard> &);
template void NiPointer<Hazard>::Release(Hazard *);
template bool BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
