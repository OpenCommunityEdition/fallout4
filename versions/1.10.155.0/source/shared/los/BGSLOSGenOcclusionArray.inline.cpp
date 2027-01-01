// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenOcclusionArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bshavok/bhkconvert.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/los/bgslosgenpagedstack.h"
#include "shared/los/bgslosgenparalleltaskmanager.h"
#include "shared/los/bgslosgenquadgrid.h"
#endif

#ifdef BETAVERSION
template int BSLimit<int>(int, int, int);
template BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::BGSLOSGenPagedStack(unsigned int);
template BSTPoint3<short, BSTPointDefaultOps<short>>::BSTPoint3(short, short, short);
template BSTPoint3<short, BSTPointDefaultOps<short>>::BSTPoint3();
template BSTPoint3Base<short>::BSTPoint3Base(BSTPoint3Base<short> const &);
template BSTPoint3Base<short>::BSTPoint3Base(short, short, short);
template BSTPoint3Base<short>::BSTPoint3Base();
template BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::~BGSLOSGenPagedStack();
template BSTPoint3<short, BSTPointDefaultOps<short>> & BSTPoint3<short, BSTPointDefaultOps<short>>::operator=(BSTPoint3<short, BSTPointDefaultOps<short>> const &);
template BSTPoint3Base<short> & BSTPoint3Base<short>::operator=(BSTPoint3Base<short> const &);
template short & BSTPoint3<short, BSTPointDefaultOps<short>>::operator[](unsigned int);
template int & BSTPoint3<int, BSTPointDefaultOps<int>>::operator[](unsigned int);
template int const & BSTPoint3<int, BSTPointDefaultOps<int>>::operator[](unsigned int) const;
template void BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::GetFileName(char *);
template void BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::LoadBuffer();
template void BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::PageBuffer();
template bool BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::Pop(BSTPoint3<short, BSTPointDefaultOps<short>> &);
template void BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::Push(BSTPoint3<short, BSTPointDefaultOps<short>> const &);
#endif
