// The inline functions and templates of headers that the original's compiler wrote out for hkbProjectAssetManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbScriptAssetLoader;

#include "havok/behavior/utilities/utils/hkbscriptassetloader.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbRagdollInterface>::hkRefPtr(hkbRagdollInterface *);
template hkRefPtr<hkbScriptAssetLoader>::hkRefPtr<hkbScriptAssetLoader>();
template hkRefPtr<hkbScriptAssetLoader>::~hkRefPtr<hkbScriptAssetLoader>();
template void hkRefPtr<hkbScriptAssetLoader>::operator=(hkbScriptAssetLoader *);
template hkbScriptAssetLoader * hkRefPtr<hkbScriptAssetLoader>::operator->() const;
template void hkRefPtr<hkbRagdollInterface>::setAndDontIncrementRefCount(hkbRagdollInterface *);
template void hkRefPtr<hkbScriptAssetLoader>::setAndDontIncrementRefCount(hkbScriptAssetLoader *);
template hkbScriptAssetLoader * hkRefPtr<hkbScriptAssetLoader>::val() const;
