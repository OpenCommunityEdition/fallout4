// The inline functions and templates of headers that the original's compiler wrote out for DataFilesOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) MenuCursor;
#endif

#ifdef BETAVERSION
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/menucursor.h"
#endif

#ifdef BETAVERSION
template unsigned int & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator[](unsigned int);
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator-=(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &);
template void BSTPointDefaultOps<unsigned int>::ComponentSub(BSTPoint2Base<unsigned int> &, BSTPoint2Base<unsigned int> const &, BSTPoint2Base<unsigned int> const &);
template MenuCursor *& BSTSingletonSDMBase<BSTSDMTraits<MenuCursor, BSTSingletonSDMOpStaticBuffer<MenuCursor>>>::QInstancePtr();
#endif
