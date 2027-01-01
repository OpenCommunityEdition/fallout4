// The inline functions and templates of headers that the original's compiler wrote out for MovementManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementarbitrationaverage.h"
#include "bspathfinding/movementarbitrationmaxweight.h"
#include "bspathfinding/movementarbitrationscheme.h"
#include "bspathfinding/movementarbitrationvectoradd.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmanager.h"
#include "bspathfinding/movementmanager.local.h"
#include "bspathfinding/movementmessageblocked.h"
#include "bspathfinding/movementmodifiers.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(NullMovementSelectIdleResult *);
template BSTSingletonExplicit<MovementManager>::BSTSingletonExplicit();
template BSTSmartPointer<MovementArbitrationAverageFloat, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationAverageFloat *);
template BSTSmartPointer<MovementArbitrationMaxWeightParameters, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationMaxWeightParameters *);
template BSTSmartPointer<MovementArbitrationMaxWeightPoint, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationMaxWeightPoint *);
template BSTSmartPointer<MovementArbitrationVectorAdd, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationVectorAdd *);
template BSTSmartPointer<MovementMessageBlocked, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageBlocked *);
template MovementArbitrationAverage<float>::MovementArbitrationAverage();
template MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::MovementArbitrationMaxWeight();
template MovementArbitrationMaxWeight<NiPoint3>::MovementArbitrationMaxWeight();
template MovementArbitrationScheme<float>::MovementArbitrationScheme();
template MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::MovementArbitrationScheme();
template MovementArbitrationScheme<NiPoint3>::MovementArbitrationScheme();
template WeightedModifier<float>::WeightedModifier();
template WeightedModifier<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::WeightedModifier();
template WeightedModifier<NiPoint3>::WeightedModifier();
template BSTSingletonExplicit<MovementManager>::~BSTSingletonExplicit();
template BSTSmartPointer<MovementArbitrationAverageFloat, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementArbitrationMaxWeightParameters, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementArbitrationMaxWeightPoint, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementArbitrationVectorAdd, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementMessageBlocked, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template MovementArbitrationAverage<float>::~MovementArbitrationAverage();
template MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::~MovementArbitrationMaxWeight();
template MovementArbitrationMaxWeight<NiPoint3>::~MovementArbitrationMaxWeight();
template MovementArbitrationScheme<float>::~MovementArbitrationScheme();
template MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::~MovementArbitrationScheme();
template MovementArbitrationScheme<NiPoint3>::~MovementArbitrationScheme();
template MovementArbitrationAverageFloat * BSTSmartPointerIntrusiveRefCount<MovementArbitrationAverageFloat>::Acquire(MovementArbitrationAverageFloat *);
template MovementArbitrationMaxWeightParameters * BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightParameters>::Acquire(MovementArbitrationMaxWeightParameters *);
template MovementArbitrationMaxWeightPoint * BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightPoint>::Acquire(MovementArbitrationMaxWeightPoint *);
template MovementArbitrationVectorAdd * BSTSmartPointerIntrusiveRefCount<MovementArbitrationVectorAdd>::Acquire(MovementArbitrationVectorAdd *);
template MovementMessageBlocked * BSTSmartPointerIntrusiveRefCount<MovementMessageBlocked>::Acquire(MovementMessageBlocked *);
template NullMovementSelectIdleResult * BSTSmartPointerIntrusiveRefCount<NullMovementSelectIdleResult>::Acquire(NullMovementSelectIdleResult *);
template bool MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::Arbitrate(WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>> &, BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> &);
template bool MovementArbitrationMaxWeight<NiPoint3>::Arbitrate(WeightedModifierVisitor<NiPoint3> &, NiPoint3 &);
template bool MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::DoArbitrate(WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>> &, BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> &);
template bool MovementArbitrationMaxWeight<NiPoint3>::DoArbitrate(WeightedModifierVisitor<NiPoint3> &, NiPoint3 &);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationAverageFloat>::Release(MovementArbitrationAverageFloat *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightParameters>::Release(MovementArbitrationMaxWeightParameters *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationMaxWeightPoint>::Release(MovementArbitrationMaxWeightPoint *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationVectorAdd>::Release(MovementArbitrationVectorAdd *);
template void BSTSmartPointerIntrusiveRefCount<MovementMessageBlocked>::Release(MovementMessageBlocked *);

#ifdef BETAVERSION
template bool BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationAverageFloat, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationMaxWeightParameters, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationMaxWeightPoint, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationVectorAdd, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementMessageBlocked, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
