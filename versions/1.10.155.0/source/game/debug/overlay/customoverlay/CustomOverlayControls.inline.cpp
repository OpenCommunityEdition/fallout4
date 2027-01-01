// The inline functions and templates of headers that the original's compiler wrote out for CustomOverlayControls.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <functional>
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#endif

#ifdef BETAVERSION
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>();
template BSTPoint2Base<unsigned int>::BSTPoint2Base();
template std::function<void (char const *)>::function(std::function<void (char const *)> const &);
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator+(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &) const;
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator+=(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &);
template void BSTPointDefaultOps<unsigned int>::ComponentAdd(BSTPoint2Base<unsigned int> &, BSTPoint2Base<unsigned int> const &, BSTPoint2Base<unsigned int> const &);
#endif
