// The inline functions and templates of headers that the original's compiler wrote out for hkpWorldOperationUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkReferencedObject;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template void hkDeallocateStack<signed char>(signed char *, int);
template hkFixedArray<signed char>::hkFixedArray<signed char>();
template hkPadSpu<signed char *>::hkPadSpu<signed char *>();
template hkLocalBuffer<signed char>::~hkLocalBuffer<signed char>();
template void hkPadSpu<signed char *>::operator=(signed char *);
template signed char & hkFixedArray<signed char>::operator[](int);
template hkPadSpu<signed char *>::operator signed char *() const;
template signed char * hkFixedArray<signed char>::begin();
template signed char * hkPadSpu<signed char *>::val() const;
#endif
