// The inline functions and templates of headers that the original's compiler wrote out for BGSAIWorldLocationPrimitive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) FindTriangleForLocationFilterCheckDeltaZ;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) NiTransform;
struct __declspec(dllexport) FindTriangleForLocationFilter;
namespace DirectX { struct __declspec(dllexport) XMVECTORF32; }
class __declspec(dllexport) BSHandleRefObject;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSPathingLocation;
class __declspec(dllexport) BGSPrimitive;
class __declspec(dllexport) NiRefObject;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgsaiworldlocationprimitive.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/misc/handlemanager.h"
#include "shared/pathfinding/pathing/pathfind.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BGSLoadGameBuffer::LoadFormID<TESObjectREFR>(TESObjectREFR *&);
template bool BGSLoadGameBuffer::LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &);
template void BGSSaveGameBuffer::SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int);
template BSAutoLock<BSReadWriteLock, ::BSAutoLockWriteLockPolicy>::BSAutoLock(BSReadWriteLock &);
template BSAutoLockWriteLockPolicy<BSReadWriteLock>::BSAutoLockWriteLockPolicy();
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>::BSPointerHandle();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template BSUntypedPointerHandle<21, 5>::BSUntypedPointerHandle();
template NiPointer<BSHandleRefObject>::NiPointer();
template NiPointer<TESObjectREFR>::NiPointer();
template BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::Entry();
template BSAutoLock<BSReadWriteLock, ::BSAutoLockWriteLockPolicy>::~BSAutoLock();
template BSAutoLockWriteLockPolicy<BSReadWriteLock>::~BSAutoLockWriteLockPolicy();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>::~BSPointerHandleSmartPointer();
template NiPointer<BSHandleRefObject>::~NiPointer();
template NiPointer<TESObjectREFR>::~NiPointer();
template BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::~Entry();
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>::operator=(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template NiPointer<BSHandleRefObject> & NiPointer<BSHandleRefObject>::operator=(BSHandleRefObject *);
template NiPointer<TESObjectREFR> & NiPointer<TESObjectREFR>::operator=(TESObjectREFR *);
template bool BSUntypedPointerHandle<21, 5>::operator==(BSUntypedPointerHandle<21, 5> const &) const;
template bool NiPointer<TESObjectREFR>::operator!=(TESObjectREFR *) const;
template struct EmitConversion<NiPointer<TESObjectREFR>, TESObjectREFR *>;
template BSHandleRefObject * NiPointer<BSHandleRefObject>::operator->() const;
template TESObjectREFR * NiPointer<TESObjectREFR>::operator->() const;
template BSHandleRefObject * NiPointer<BSHandleRefObject>::Acquire(BSHandleRefObject *);
template TESObjectREFR * NiPointer<TESObjectREFR>::Acquire(TESObjectREFR *);
template struct Emit<unsigned int (*)(unsigned int &), &BSAtomicIncrement>;
template struct Emit<float (*)(float, float), &BSMIN>;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(TESObjectREFR *);
template struct Emit<const NiPoint3A & (TESObjectREFR::*)() const, &TESObjectREFR::GetAngleOnReference>;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetCurrentHandle(TESObjectREFR const *);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(TESObjectREFR *);
template struct Emit<TESBoundObject * (TESObjectREFR::*)() const, &TESObjectREFR::GetObjectReference>;
template ExtraDataList * BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &, NiPointer<TESObjectREFR> &);
template bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, NiPointer<TESObjectREFR> &);
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IncrementAge();
template bool BSUntypedPointerHandle<21, 5>::IsBitwiseNull() const;
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IsInUse() const;
template bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template bool BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IsValid(unsigned int) const;
template void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock &);
template struct Emit<float (*)(float), &NiSqrt>;
template unsigned int BSUntypedPointerHandle<21, 5>::QAge() const;
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::QAge() const;
template struct Emit<ExtraDataList & (TESObjectREFR::*)(), &TESObjectREFR::QExtra>;
template unsigned int BSUntypedPointerHandle<21, 5>::QIndex() const;
template Pathing & BSTSingletonSDM<Pathing, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Pathing & BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::QInstance();
template Pathing *& BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::QInstancePtr();
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::QNextFreeEntry() const;
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::QType() const;
template void NiPointer<BSHandleRefObject>::Release(BSHandleRefObject *);
template void NiPointer<TESObjectREFR>::Release(TESObjectREFR *);
template void BSUntypedPointerHandle<21, 5>::Set(unsigned int, unsigned int);
template void BSUntypedPointerHandle<21, 5>::SetBitwiseNull();
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::SetInUse();
template void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock &);
template BSHandleRefObject * NiPointer<BSHandleRefObject>::getPtr() const;
template struct Emit<float (*)(float), &sqrt>;
