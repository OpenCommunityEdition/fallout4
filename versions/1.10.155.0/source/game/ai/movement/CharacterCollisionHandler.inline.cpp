// The inline functions and templates of headers that the original's compiler wrote out for CharacterCollisionHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcharactercollisionhandler.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/charactercollisionhandler.h"
#include "game/ai/movement/movementmessageactorcollision.h"

template BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessageActorCollision, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSingletonExplicit<bhkCharacterCollisionHandler>::BSTSingletonExplicit();
template BSTSingletonSDM<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>();
template BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<MovementMessageActorCollision, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageActorCollision *);
template BSTSingletonExplicit<bhkCharacterCollisionHandler>::~BSTSingletonExplicit();
template BSTSingletonSDM<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>::~BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler, BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>();
template BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<MovementMessageActorCollision, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template MovementMessageActorCollision * BSTSmartPointerIntrusiveRefCount<MovementMessageActorCollision>::Acquire(MovementMessageActorCollision *);
template bhkCharacterCollisionHandler *& BSTSingletonExplicit<bhkCharacterCollisionHandler>::QinstancePtr();
template void BSTSmartPointerIntrusiveRefCount<MovementMessageActorCollision>::Release(MovementMessageActorCollision *);
