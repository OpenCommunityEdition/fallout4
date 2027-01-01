// The inline functions and templates of headers that the original's compiler wrote out for TESCamera.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) TESCamera;
#endif

#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/camera/tescamerastate.h"
#ifdef BETAVERSION
#include "shared/camera/tescamera.h"
#endif

template BSTPoint2Base<float>::BSTPoint2Base(BSTPoint2Base<float> const &);
template BSTPoint3Base<float>::BSTPoint3Base(BSTPoint3Base<float> const &);
template BSTSmartPointer<TESCameraState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTPoint2Base<float> & BSTPoint2Base<float>::operator=(BSTPoint2Base<float> const &);
template BSTPoint3<float, BSTPointDefaultOps<float>> & BSTPoint3<float, BSTPointDefaultOps<float>>::operator+=(BSTPoint3<float, BSTPointDefaultOps<float>> const &);
template void BSTPointDefaultOps<float>::ComponentAdd(BSTPoint3Base<float> &, BSTPoint3Base<float> const &, BSTPoint3Base<float> const &);
