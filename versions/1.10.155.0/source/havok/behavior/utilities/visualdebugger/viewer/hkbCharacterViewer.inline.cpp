// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbcharacterdebugdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template hkFixedArray<unsigned __int64>::hkFixedArray();
template hkLocalBuffer<unsigned __int64>::hkLocalBuffer(int, char const *);
template hkPadSpu<unsigned __int64 *>::hkPadSpu();
template hkLocalBuffer<unsigned __int64>::~hkLocalBuffer();
template void hkPadSpu<unsigned __int64 *>::operator=(unsigned __int64 *);
template hkbCharacterDebugData::AttachmentIdPair const & hkArrayBase<hkbCharacterDebugData::AttachmentIdPair>::operator[](int) const;
template hkbCharacterDebugData::MeshBodyIdPair const & hkArrayBase<hkbCharacterDebugData::MeshBodyIdPair>::operator[](int) const;
template unsigned __int64 & hkFixedArray<unsigned __int64>::operator[](int);
template hkPadSpu<unsigned __int64 *>::operator unsigned __int64 *() const;
template unsigned __int64 * hkFixedArray<unsigned __int64>::begin();
template unsigned __int64 * hkPadSpu<unsigned __int64 *>::val() const;
#endif
