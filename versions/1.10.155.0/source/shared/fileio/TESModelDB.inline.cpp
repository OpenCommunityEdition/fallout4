// The inline functions and templates of headers that the original's compiler wrote out for TESModelDB.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) NameContext; }
class __declspec(dllexport) NiControllerManager;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::BSAutoQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *);
template BSTSingletonExplicit<BSModelDB::BSModelProcessor>::BSTSingletonExplicit();
template BSTSmartPointer<BSMaterialDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(BSMaterialDB::QueuedHandles *);
template BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::~BSAutoQueuedResourceCollection();
template BSTSingletonExplicit<BSModelDB::BSModelProcessor>::~BSTSingletonExplicit();
template BSTSmartPointer<BSMaterialDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSMaterialDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<BSMaterialDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator=(BSMaterialDB::QueuedHandles *);
template bool BSTSmartPointer<BSMaterialDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator!() const;
template struct EmitConversion<NiPointer<NiAVObjectPalette>, NiAVObjectPalette *>;
template BSTSmartPointer<BSMaterialDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount> const & BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>::operator->();
template BSMaterialDB::QueuedHandles * BSTSmartPointer<BSMaterialDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator->() const;
template BSMaterialDB::QueuedHandles * BSTSmartPointerGamebryoRefCount<BSMaterialDB::QueuedHandles>::Acquire(BSMaterialDB::QueuedHandles *);
template bool BSTSingletonExplicit<BSModelDB::BSModelProcessor>::QInitialized();
template BSModelDB::BSModelProcessor & BSTSingletonExplicit<BSModelDB::BSModelProcessor>::QInstance();
template BSModelDB::BSModelProcessor *& BSTSingletonExplicit<BSModelDB::BSModelProcessor>::QinstancePtr();
template void BSTSmartPointerGamebryoRefCount<BSMaterialDB::QueuedHandles>::Release(BSMaterialDB::QueuedHandles *);

#ifdef BETAVERSION
template NiNode & NiPointer<NiNode>::operator*() const;
#endif
