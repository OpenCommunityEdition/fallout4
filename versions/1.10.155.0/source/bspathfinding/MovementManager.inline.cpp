// The inline functions and templates of headers that the original's compiler wrote out for MovementManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bspathfinding/movementarbitrationaverage.h"
#include "bspathfinding/movementarbitrationmaxweight.h"
#include "bspathfinding/movementarbitrationvectoradd.h"
#include "bspathfinding/movementmanager.h"
#include "bspathfinding/movementmessageblocked.h"
#include "bssystem/bstsmartpointer.h"

template BSTSingletonExplicit<MovementManager>::BSTSingletonExplicit<MovementManager>();
template BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationAverageFloat *);
template BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationMaxWeightParameters *);
template BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationMaxWeightPoint *);
template BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbitrationVectorAdd *);
template BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageBlocked *);
template BSTSingletonExplicit<MovementManager>::~BSTSingletonExplicit<MovementManager>();
template BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount>();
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
