// The inline functions and templates of headers that the original's compiler wrote out for NVFlex.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSemaphore;
class __declspec(dllexport) BSSemaphoreBase;
class __declspec(dllexport) Setting;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) BSTimer;

#include "bscore/bssemaphore.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/nvflex/debrisinstancemanager.h"
#include "shared/nvflex/nvflex.local.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

template void BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnCreatureEvent const &>(unsigned int, unsigned int, NVFlex::SpawnCreatureEvent const &);
template void BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnDebrisEvent const &>(unsigned int, unsigned int, NVFlex::SpawnDebrisEvent const &);
template void BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnExplosionEvent const &>(unsigned int, unsigned int, NVFlex::SpawnExplosionEvent const &);
template BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>();
template BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>();
template BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NVFlex::SpawnCreatureEvent>::BSTArrayConstIterator(NVFlex::SpawnCreatureEvent const *);
template BSTArrayConstIterator<NVFlex::SpawnDebrisEvent>::BSTArrayConstIterator(NVFlex::SpawnDebrisEvent const *);
template BSTArrayConstIterator<NVFlex::SpawnExplosionEvent>::BSTArrayConstIterator(NVFlex::SpawnExplosionEvent const *);
template BSTArrayIterator<NVFlex::SpawnCreatureEvent>::BSTArrayIterator(NVFlex::SpawnCreatureEvent *);
template BSTArrayIterator<NVFlex::SpawnDebrisEvent>::BSTArrayIterator(NVFlex::SpawnDebrisEvent *);
template BSTArrayIterator<NVFlex::SpawnExplosionEvent>::BSTArrayIterator(NVFlex::SpawnExplosionEvent *);
template NiPointer<NVFlex::DebrisInstanceManager>::NiPointer<NVFlex::DebrisInstanceManager>();
template BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::~BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>();
template BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::~BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>();
template BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::~BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NVFlex::SpawnCreatureEvent>::~BSTArrayConstIterator<NVFlex::SpawnCreatureEvent>();
template BSTArrayConstIterator<NVFlex::SpawnDebrisEvent>::~BSTArrayConstIterator<NVFlex::SpawnDebrisEvent>();
template BSTArrayConstIterator<NVFlex::SpawnExplosionEvent>::~BSTArrayConstIterator<NVFlex::SpawnExplosionEvent>();
template BSTArrayIterator<NVFlex::SpawnCreatureEvent>::~BSTArrayIterator<NVFlex::SpawnCreatureEvent>();
template BSTArrayIterator<NVFlex::SpawnDebrisEvent>::~BSTArrayIterator<NVFlex::SpawnDebrisEvent>();
template BSTArrayIterator<NVFlex::SpawnExplosionEvent>::~BSTArrayIterator<NVFlex::SpawnExplosionEvent>();
template NiPointer<NVFlex::DebrisInstanceManager> & NiPointer<NVFlex::DebrisInstanceManager>::operator=(NVFlex::DebrisInstanceManager *);
template bool NiPointer<NVFlex::DebrisInstanceManager>::operator==(NVFlex::DebrisInstanceManager *) const;
template bool SettingT<INIPrefSettingCollection>::operator==(bool) const;
template bool BSTArrayConstIterator<NVFlex::SpawnCreatureEvent>::operator!=(BSTArrayConstIterator<NVFlex::SpawnCreatureEvent> const &) const;
template bool BSTArrayConstIterator<NVFlex::SpawnDebrisEvent>::operator!=(BSTArrayConstIterator<NVFlex::SpawnDebrisEvent> const &) const;
template bool BSTArrayConstIterator<NVFlex::SpawnExplosionEvent>::operator!=(BSTArrayConstIterator<NVFlex::SpawnExplosionEvent> const &) const;
template NiPointer<NVFlex::DebrisInstanceManager>::operator NVFlex::DebrisInstanceManager *() const;
template NVFlex::SpawnCreatureEvent & BSTArrayIterator<NVFlex::SpawnCreatureEvent>::operator*() const;
template NVFlex::SpawnDebrisEvent & BSTArrayIterator<NVFlex::SpawnDebrisEvent>::operator*() const;
template NVFlex::SpawnExplosionEvent & BSTArrayIterator<NVFlex::SpawnExplosionEvent>::operator*() const;
template BSTArrayIterator<NVFlex::SpawnCreatureEvent> & BSTArrayIterator<NVFlex::SpawnCreatureEvent>::operator++();
template BSTArrayIterator<NVFlex::SpawnDebrisEvent> & BSTArrayIterator<NVFlex::SpawnDebrisEvent>::operator++();
template BSTArrayIterator<NVFlex::SpawnExplosionEvent> & BSTArrayIterator<NVFlex::SpawnExplosionEvent>::operator++();
template unsigned int BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::Add(NVFlex::SpawnCreatureEvent const &);
template unsigned int BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::Add(NVFlex::SpawnDebrisEvent const &);
template unsigned int BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::Add(NVFlex::SpawnExplosionEvent const &);
template unsigned int BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::Clear(bool);
template NVFlex::DebrisInstanceManager * NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager>::Create();
template void NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager>::Destroy(NVFlex::DebrisInstanceManager *);
template void BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<NVFlex::DebrisInstanceManager, NVFlex::SingletonSDMOpShared>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<NVFlex::DebrisInstanceManager, NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager>>>::InitSDM();
template void BSTSingletonSDM<NVFlex::DebrisInstanceManager, NVFlex::SingletonSDMOpShared>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<NVFlex::DebrisInstanceManager, NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager>>>::KillSDM();
template BSTArrayIterator<NVFlex::SpawnCreatureEvent> BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NVFlex::SpawnDebrisEvent> BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NVFlex::SpawnExplosionEvent> BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NVFlex::SpawnCreatureEvent> BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NVFlex::SpawnDebrisEvent> BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NVFlex::SpawnExplosionEvent> BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSTArray<unsigned short, BSTArrayHeapAllocator>::BSTArray<unsigned short, BSTArrayHeapAllocator>();
template BSTArray<NiColorA, BSTArrayHeapAllocator>::BSTArray<NiColorA, BSTArrayHeapAllocator>();
template BSTArray<NiColorA, BSTArrayHeapAllocator>::~BSTArray<NiColorA, BSTArrayHeapAllocator>();
template void BSTArray<NiColorA, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiColorA, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
