// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterDebugData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#endif

#ifdef BETAVERSION
template hkRefPtr<hkMeshBody>::hkRefPtr(hkRefPtr<hkMeshBody> const &);
template hkRefPtr<hkMeshBody>::hkRefPtr();
template void hkRefPtr<hkMeshBody>::operator=(hkMeshBody *);
template hkbCharacterStringData::FileNameMeshNamePair const & hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::operator[](int) const;
template void hkArrayBase<unsigned __int64>::removeAtAndCopy(int);
#endif
