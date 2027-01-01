// The inline functions and templates of headers that the original's compiler wrote out for hkpWorldCallbackUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::destruct<void *>(void **, int, hkTrait::TraitBool<1>);
template void *& hkArrayBase<void *>::operator[](int);
template void *& hkSmallArray<void *>::operator[](int);
template int hkArrayBase<void *>::getSize() const;
template int hkSmallArray<void *>::getSize() const;
template void hkArrayBase<void *>::removeAtAndCopy(int);
#endif
