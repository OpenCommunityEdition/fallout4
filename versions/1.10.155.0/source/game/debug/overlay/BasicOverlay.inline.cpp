// The inline functions and templates of headers that the original's compiler wrote out for BasicOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSGUIOverlay;
#endif

#ifdef BETAVERSION
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bsmenu/bsguioverlay.h"
#include "bssystem/bstsmartpointer.h"
#endif

#ifdef BETAVERSION
// template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BasicOverlay *);
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator-(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &) const;
#ifndef BETAVERSION
template BasicOverlay * BSTSmartPointerIntrusiveRefCount<BasicOverlay>::Acquire(BasicOverlay *);
#endif
#endif
