// The inline functions and templates of headers that the original's compiler wrote out for MovementPostUpdateArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementDeltaStore;
class __declspec(dllexport) IMovementQueryDeltas;
struct __declspec(dllexport) MovementHandlerOutputDataSmallDelta;

#include "bscore/bscoremath.h"
#include "bspathfinding/imovementquerydeltas.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementpostupdatearbiter.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>::BSTDerivedCreator();
template AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory();
template BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>::~BSTDerivedCreator();
template MovementArbiter * BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>::Create() const;
template void BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>::Destroy(MovementArbiter const *) const;
