// The inline functions and templates of headers that the original's compiler wrote out for hkCommandRouter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template hkProcess * hkPointerMultiMap<unsigned char, hkProcess *>::LoadCast<hkProcess *>(unsigned __int64);
template unsigned __int64 hkPointerMultiMap<unsigned char, hkProcess *>::StoreCast<unsigned char>(unsigned char);
template unsigned __int64 hkPointerMultiMap<unsigned char, hkProcess *>::StoreCast<hkProcess *>(hkProcess *);
template hkProcess * hkPointerMapCast<hkProcess *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<unsigned char, unsigned __int64>::StoreCast(unsigned char);
template unsigned __int64 hkPointerMapCast<hkProcess *, unsigned __int64>::StoreCast(hkProcess *);
template Dummy * hkPointerMultiMap<unsigned char, hkProcess *>::findKey(unsigned char) const;
template Dummy * hkPointerMultiMap<unsigned char, hkProcess *>::getNext(Dummy *, unsigned char) const;
template hkProcess * hkPointerMultiMap<unsigned char, hkProcess *>::getValue(Dummy *) const;
template hkBool hkPointerMultiMap<unsigned char, hkProcess *>::hasKey(unsigned char) const;
template void hkPointerMultiMap<unsigned char, hkProcess *>::insert(unsigned char, hkProcess *);
template hkBool hkPointerMultiMap<unsigned char, hkProcess *>::isValid(Dummy *) const;
template hkResult hkPointerMultiMap<unsigned char, hkProcess *>::remove(unsigned char, hkProcess *);
