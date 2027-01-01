// The inline functions and templates of headers that the original's compiler wrote out for VDBOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstscattertable.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#endif

#ifdef BETAVERSION
template hkProcessFactory::ProcessIdPair const & hkArrayBase<hkProcessFactory::ProcessIdPair>::operator[](int) const;
template hkProcessFactory & hkSingleton<hkProcessFactory>::getInstance();
template int hkArrayBase<hkProcessFactory::ProcessIdPair>::getSize() const;
#endif
