// The inline functions and templates of headers that the original's compiler wrote out for MovementManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementarbitrationaverage.h"
#include "bspathfinding/movementarbitrationmaxweight.h"
#include "bspathfinding/movementarbitrationscheme.h"
#include "bspathfinding/movementarbitrationvectoradd.h"
#include "bspathfinding/movementmanager.h"
#include "bspathfinding/movementmessageblocked.h"
#include "bspathfinding/movementmodifiers.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bspathfinding/imovementselectidle.h"
#endif

template BSTSingletonExplicit<MovementManager>::BSTSingletonExplicit<MovementManager>();
template BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationAverageFloat *);
template BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationMaxWeightParameters *);
template BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationMaxWeightPoint *);
template BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationVectorAdd *);
template BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageBlocked *);
template MovementArbitrationAverage<float>::MovementArbitrationAverage<float>();
template MovementArbitrationScheme<float>::MovementArbitrationScheme<float>();
template MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>::MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>();
template MovementArbitrationScheme<NiPoint3>::MovementArbitrationScheme<NiPoint3>();
template WeightedModifier<float>::WeightedModifier<float>();
template WeightedModifier<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>::WeightedModifier<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>();
template WeightedModifier<NiPoint3>::WeightedModifier<NiPoint3>();
template BSTSingletonExplicit<MovementManager>::~BSTSingletonExplicit<MovementManager>();
template BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount>();
template MovementArbitrationAverage<float>::~MovementArbitrationAverage<float>();
template MovementArbitrationScheme<float>::~MovementArbitrationScheme<float>();
template MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>::~MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>();
template MovementArbitrationScheme<NiPoint3>::~MovementArbitrationScheme<NiPoint3>();
template MovementArbitrationAverageFloat * BSTSmartPointerIntrusiveRefCount<MovementArbitrationAverageFloat>::Acquire(MovementArbitrationAverageFloat *);
template MovementArbitrationMaxWeightParameters * BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightParameters>::Acquire(MovementArbitrationMaxWeightParameters *);
template MovementArbitrationMaxWeightPoint * BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightPoint>::Acquire(MovementArbitrationMaxWeightPoint *);
template MovementArbitrationVectorAdd * BSTSmartPointerIntrusiveRefCount<MovementArbitrationVectorAdd>::Acquire(MovementArbitrationVectorAdd *);
template MovementMessageBlocked * BSTSmartPointerIntrusiveRefCount<MovementMessageBlocked>::Acquire(MovementMessageBlocked *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationAverageFloat>::Release(MovementArbitrationAverageFloat *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightParameters>::Release(MovementArbitrationMaxWeightParameters *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightPoint>::Release(MovementArbitrationMaxWeightPoint *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationVectorAdd>::Release(MovementArbitrationVectorAdd *);
template void BSTSmartPointerIntrusiveRefCount<MovementMessageBlocked>::Release(MovementMessageBlocked *);

#ifdef BETAVERSION
template bool BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
