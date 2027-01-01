// The inline functions and templates of headers that the original's compiler wrote out for NVGodrays.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"

template BSTPoint3<float, BSTPointDefaultOps<float>> BSTPoint3<float, BSTPointDefaultOps<float>>::operator*(float) const;
template void BSTPointDefaultOps<float>::ComponentMultiply(BSTPoint3Base<float> &, BSTPoint3Base<float> const &, float);
