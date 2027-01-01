// The inline functions and templates of headers that the original's compiler wrote out for BGSAIWorldLocationPrimitive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) NiTransform;
namespace DirectX { struct __declspec(dllexport) XMVECTORF32; }
class __declspec(dllexport) BSHandleRefObject;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSPathingLocation;
class __declspec(dllexport) BGSPrimitive;
class __declspec(dllexport) NiRefObject;

#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bspathfinding/bspathinglocation.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgsaiworldlocationprimitive.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/pathfinding/pathing/pathfind.h"
#include "shared/tesforms/world/tesobjectcell.h"

template BSAutoLock<BSReadWriteLock, ::BSAutoLockWriteLockPolicy>::BSAutoLock(BSReadWriteLock &);
template BSAutoLockWriteLockPolicy<BSReadWriteLock>::BSAutoLockWriteLockPolicy();
template BSUntypedPointerHandle<21, 5>::BSUntypedPointerHandle();
template NiPointer<BSHandleRefObject>::NiPointer();
template BSAutoLock<BSReadWriteLock, ::BSAutoLockWriteLockPolicy>::~BSAutoLock();
template BSAutoLockWriteLockPolicy<BSReadWriteLock>::~BSAutoLockWriteLockPolicy();
template NiPointer<BSHandleRefObject>::~NiPointer();
template NiPointer<BSHandleRefObject> & NiPointer<BSHandleRefObject>::operator=(BSHandleRefObject *);
template bool BSUntypedPointerHandle<21, 5>::operator==(BSUntypedPointerHandle<21, 5> const &) const;
template BSHandleRefObject * NiPointer<BSHandleRefObject>::Acquire(BSHandleRefObject *);
template ExtraDataList * BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IncrementAge();
template bool BSUntypedPointerHandle<21, 5>::IsBitwiseNull() const;
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IsInUse() const;
template bool BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IsValid(unsigned int) const;
template void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock &);
template unsigned int BSUntypedPointerHandle<21, 5>::QAge() const;
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::QAge() const;
template unsigned int BSUntypedPointerHandle<21, 5>::QIndex() const;
template Pathing & BSTSingletonSDM<Pathing, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Pathing & BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::QInstance();
template Pathing *& BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::QInstancePtr();
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::QNextFreeEntry() const;
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::QType() const;
template void NiPointer<BSHandleRefObject>::Release(BSHandleRefObject *);
template void BSUntypedPointerHandle<21, 5>::Set(unsigned int, unsigned int);
template void BSUntypedPointerHandle<21, 5>::SetBitwiseNull();
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::SetInUse();
template void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock &);
template BSHandleRefObject * NiPointer<BSHandleRefObject>::getPtr() const;
