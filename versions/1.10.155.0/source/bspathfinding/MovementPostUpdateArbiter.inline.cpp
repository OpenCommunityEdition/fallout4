// The inline functions and templates of headers that the original's compiler wrote out for MovementPostUpdateArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementpostupdatearbiter.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>::BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>();
template AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>();
template BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>::~BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>();
template MovementArbiter * BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>::Create() const;
template void BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>::Destroy(MovementArbiter const *) const;
