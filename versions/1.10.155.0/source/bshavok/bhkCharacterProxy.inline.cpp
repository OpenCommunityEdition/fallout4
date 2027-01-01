// The inline functions and templates of headers that the original's compiler wrote out for bhkCharacterProxy.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBSCharacterProxy;

#include "bshavok/bhkcharacterproxy.h"
#include "bshavok/bhkconvert.h"
#ifdef BETAVERSION
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkrefptr.h"
#endif

#ifdef BETAVERSION
template hkReferencedObject * hkRefPtr<hkReferencedObject>::operator->() const;
#endif
