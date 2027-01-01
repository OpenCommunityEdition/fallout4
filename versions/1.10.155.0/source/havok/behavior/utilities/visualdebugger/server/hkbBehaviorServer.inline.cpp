// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorServer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkbEvent;
#endif

#ifdef BETAVERSION
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#endif

#ifdef BETAVERSION
template hkRefPtr<hkbProjectStringData>::hkRefPtr(hkRefPtr<hkbProjectStringData> const &);
template hkRefPtr<hkbProjectStringData>::hkRefPtr(hkbProjectStringData *);
template hkRefPtr<hkbBehaviorGraph> & hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::operator[](int);
template int hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::getSize() const;
#endif
