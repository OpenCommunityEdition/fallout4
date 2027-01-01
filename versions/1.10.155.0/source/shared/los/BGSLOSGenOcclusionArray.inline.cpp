// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenOcclusionArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#endif

#ifdef BETAVERSION
template int BSLimit<int>(int, int, int);
template BSTPoint3<short, BSTPointDefaultOps<short>>::BSTPoint3<short, BSTPointDefaultOps<short>>(short, short, short);
template BSTPoint3<short, BSTPointDefaultOps<short>>::BSTPoint3<short, BSTPointDefaultOps<short>>();
template BSTPoint3Base<short>::BSTPoint3Base(BSTPoint3Base<short> const &);
template BSTPoint3Base<short>::BSTPoint3Base(short, short, short);
template BSTPoint3Base<short>::BSTPoint3Base();
template BSTPoint3Base<short> & BSTPoint3Base<short>::operator=(BSTPoint3Base<short> const &);
template short & BSTPoint3<short, BSTPointDefaultOps<short>>::operator[](unsigned int);
template int & BSTPoint3<int, BSTPointDefaultOps<int>>::operator[](unsigned int);
template int const & BSTPoint3<int, BSTPointDefaultOps<int>>::operator[](unsigned int) const;
#endif
