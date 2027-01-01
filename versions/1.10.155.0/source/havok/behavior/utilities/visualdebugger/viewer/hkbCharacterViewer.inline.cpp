// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template hkFixedArray<unsigned __int64>::hkFixedArray<unsigned __int64>();
template hkLocalBuffer<unsigned __int64>::hkLocalBuffer(int, char const *);
template hkPadSpu<unsigned __int64 *>::hkPadSpu<unsigned __int64 *>();
template hkLocalBuffer<unsigned __int64>::~hkLocalBuffer<unsigned __int64>();
template void hkPadSpu<unsigned __int64 *>::operator=(unsigned __int64 *);
template unsigned __int64 & hkFixedArray<unsigned __int64>::operator[](int);
template hkPadSpu<unsigned __int64 *>::operator unsigned __int64 *() const;
template unsigned __int64 * hkFixedArray<unsigned __int64>::begin();
template unsigned __int64 * hkPadSpu<unsigned __int64 *>::val() const;
#endif
