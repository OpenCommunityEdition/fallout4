// The inline functions and templates of headers that the original's compiler wrote out for CharacterCollisionHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCharacterCollisionHandler;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcharactercollisionhandler.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/charactercollisionhandler.h"
#include "game/ai/movement/movementmessageactorcollision.h"

template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessageActorCollision, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSingletonExplicit<bhkCharacterCollisionHandler>::BSTSingletonExplicit();
template BSTSingletonSDM<CharacterCollisionHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<MovementMessageActorCollision, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageActorCollision *);
template BSTSingletonExplicit<bhkCharacterCollisionHandler>::~BSTSingletonExplicit();
template BSTSingletonSDM<CharacterCollisionHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<MovementMessageActorCollision, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template MovementMessageActorCollision * BSTSmartPointerIntrusiveRefCount<MovementMessageActorCollision>::Acquire(MovementMessageActorCollision *);
template bhkCharacterCollisionHandler *& BSTSingletonExplicit<bhkCharacterCollisionHandler>::QinstancePtr();
template void BSTSmartPointerIntrusiveRefCount<MovementMessageActorCollision>::Release(MovementMessageActorCollision *);
