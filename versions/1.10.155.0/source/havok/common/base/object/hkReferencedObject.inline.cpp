// The inline functions and templates of headers that the original's compiler wrote out for hkReferencedObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBaseObject;
class __declspec(dllexport) hkFinishLoadedObjectFlag;
struct __declspec(dllexport) hkSingletonInitNode;
class __declspec(dllexport) hkTypeInfo;
class __declspec(dllexport) hkMemoryRouter;

#include "havok/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hkreferencedobject.local.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/object/hksingleton.h"

template hkReferencedObject const *const * hkAddByteOffsetConst<hkReferencedObject const *>(hkReferencedObject const *const *, __int64);
template hkSingleton<hkReferencedObjectLock>::hkSingleton();
template hkReferencedObjectLock & hkSingleton<hkReferencedObjectLock>::getInstance();
template void hkSingleton<hkReferencedObjectLock>::replaceInstance(hkReferencedObjectLock *);
