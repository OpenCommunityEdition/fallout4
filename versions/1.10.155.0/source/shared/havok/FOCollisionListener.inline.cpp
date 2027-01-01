// The inline functions and templates of headers that the original's compiler wrote out for FOCollisionListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSCollisionSoundEvent;

#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhknpcollisionobject.h"
#include "game/misc/bgsimpactmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/ai/actorcause.h"
#include "shared/havok/focollisionlistener.h"

template BSTArray<FOCollisionListener::ObjectDamageImpactData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<FOCollisionListener::ObjectDamageImpactData>::BSTArrayConstIterator(FOCollisionListener::ObjectDamageImpactData const *);
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData>::BSTArrayIterator(FOCollisionListener::ObjectDamageImpactData *);
template BSTSingletonSDM<FOCollisionListener, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>();
template BSTSingletonSDMOpStaticBuffer<FOCollisionListener>::BSTSingletonSDMOpStaticBuffer();
template NiPointer<ActorCause>::NiPointer(ActorCause *);
template BSTArrayConstIterator<FOCollisionListener::ObjectDamageImpactData>::~BSTArrayConstIterator();
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData>::~BSTArrayIterator();
template BSTSingletonSDM<FOCollisionListener, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::~BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>();
template BSTSingletonSDMOpStaticBuffer<FOCollisionListener>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<bhkNPCollisionObject> & NiPointer<bhkNPCollisionObject>::operator=(bhkNPCollisionObject *);
template hkBool hkEnum<hknpContactSolverType::Enum, unsigned char>::operator==(hknpContactSolverType::Enum) const;
template bool BSTArrayConstIterator<FOCollisionListener::ObjectDamageImpactData>::operator!=(BSTArrayConstIterator<FOCollisionListener::ObjectDamageImpactData> const &) const;
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData> BSTArray<FOCollisionListener::ObjectDamageImpactData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<FOCollisionListener::ObjectDamageImpactData> BSTArray<FOCollisionListener::ObjectDamageImpactData, BSTArrayHeapAllocator>::end();
