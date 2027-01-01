// The inline functions and templates of headers that the original's compiler wrote out for BSPathingRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstscattertable.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/imovementparameters.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<IMovementParameters> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<IMovementParameters> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<IMovementParameters> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<IMovementParameters> const *&) const;
template AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterPathing<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterPathing<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int);
