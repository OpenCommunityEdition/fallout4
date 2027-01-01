// The inline functions and templates of headers that the original's compiler wrote out for ExtraDataObjects.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSAnimationSequencer;
class __declspec(dllexport) BSNonReentrantSpinLock;
struct __declspec(dllexport) BSPathingSplineKey;
struct __declspec(dllexport) D3DXMATRIX;
class __declspec(dllexport) NiUpdateData;
class __declspec(dllexport) hkBool;
struct __declspec(dllexport) hknpMotionPropertiesId;
class __declspec(dllexport) BSPathingSpline;
class __declspec(dllexport) ExtraPatrolRefInUseData;
class __declspec(dllexport) ExtraRoomRefData;
class __declspec(dllexport) BGSObjectInstance;
namespace TESObjectACTIDefs { struct __declspec(dllexport) RadioReceiverData; }
class __declspec(dllexport) BSFixedStringCS;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BGSBaseAlias;
class __declspec(dllexport) BGSLoadGameSubBuffer;
class __declspec(dllexport) BGSSaveLoadBuffer;
class __declspec(dllexport) ExtraDismemberedLimbs;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) IAnimationGraphManagerHolder;
class __declspec(dllexport) BGSPrimitive;
class __declspec(dllexport) TaskQueueInterface;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BGSRefAlias;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) ExtraTextDisplayData;
class __declspec(dllexport) BSFixedString;
class __declspec(dllexport) BGSOverridePackCollection;
class __declspec(dllexport) BSInputEnableLayer;
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) BGSSaveGameBuffer;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) Setting;
class __declspec(dllexport) hknpBody;
#ifdef BETAVERSION
class __declspec(dllexport) NiBound;
#endif

#include <new>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathingspline.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/refrinteraction.h"
#include "game/magic/magiccaster.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "sdk/directx/include/d3dx9math.h"
#include "shared/ai/package.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/extradataobjects.local.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsoverridepackcollection.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/water/bgswatercollisionmanager.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nibound.h"
#endif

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

template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template bool operator==<BGSKeyword const *, bool>(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &);
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator==<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator==<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator!=<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::Add<BSFixedString const &>(BSFixedString const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::Add<BSFixedString const &, BSFixedString const &>(BSFixedString const &, BSFixedString const &);
template unsigned int BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::Add<unsigned int, int>(unsigned int, int);
template unsigned int BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::Add<BGSKeyword *, TESObjectREFR *>(BGSKeyword *, TESObjectREFR *);
template unsigned int BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::Add<TESFaction *, char>(TESFaction *, char);
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::Add<char const *>(char const *);
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Add<BGSKeyword const *, bool>(BGSKeyword const *, bool);
template unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, int>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, int);
template unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int);
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template unsigned int ArrayPartitionRecursive<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), unsigned int, unsigned int);
template unsigned int ArrayPartitionRecursive<ExtraLinkedRef::LinkedRef, ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>, BSTSmallArrayHeapAllocator<16>>(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> &, ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<ExtraLinkedRef::LinkedRef, ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>, BSTSmallArrayHeapAllocator<16>>(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> &, ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef> const &, unsigned int, unsigned int);
template unsigned int BSCRC32::CRC<BGSMaterialType const *>(BGSMaterialType const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSMaterialType const *>(BGSMaterialType const *const &, unsigned int, BSIntToType<8>);
template bool CompareArrays<float, ArrayEqualFunctor<float, float>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<float, BSTArrayHeapAllocator> const &, BSTArray<float, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<float, float> const &);
template bool CompareArrays<float, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<float, BSTArrayHeapAllocator> const &, BSTArray<float, BSTArrayHeapAllocator> const &);
template bool CompareArrays<BGSLocationRefType *, ArrayEqualFunctor<BGSLocationRefType *, BGSLocationRefType *>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<BGSLocationRefType *, BGSLocationRefType *> const &);
template bool CompareArrays<BGSLocationRefType *, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &);
template bool CompareArrays<ExtraLinkedRef::LinkedRef, ArrayEqualFunctor<ExtraLinkedRef::LinkedRef, ExtraLinkedRef::LinkedRef>, BSTSmallArrayHeapAllocator<16>, BSTSmallArrayHeapAllocator<16>>(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> const &, BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> const &, ArrayEqualFunctor<ExtraLinkedRef::LinkedRef, ExtraLinkedRef::LinkedRef> const &);
template bool CompareArrays<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>, BSTSmallArrayHeapAllocator<16>>(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> const &, BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> const &);
template bool CompareArrays<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template bool CompareArrays<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &);
template void BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::ConstructItems<BSMagicShaderParticles *const &>(unsigned int, unsigned int, BSMagicShaderParticles *const &);
template void BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::ConstructItems<DismemberedLimb *const &>(unsigned int, unsigned int, DismemberedLimb *const &);
template void BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::ConstructItems<bhkNPCollisionObject *const &>(unsigned int, unsigned int, bhkNPCollisionObject *const &);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BGSKeyword const *, bool> const &>(unsigned int, unsigned int, BSTTuple<BGSKeyword const *, bool> const &);
template void BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BSFixedString, TESForm *> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, TESForm *> const &);
template void BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::ConstructItems<BGSRefAliasInstanceData const &>(unsigned int, unsigned int, BGSRefAliasInstanceData const &);
template void BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::ConstructItems<ExtraPowerLinks::Element const &>(unsigned int, unsigned int, ExtraPowerLinks::Element const &);
template void BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::ConstructItems<FACTION_RANK const &>(unsigned int, unsigned int, FACTION_RANK const &);
template void BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::ConstructItems<SubGraphData const &>(unsigned int, unsigned int, SubGraphData const &);
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::ConstructItems<SubgraphHandle const &>(unsigned int, unsigned int, SubgraphHandle const &);
template void BSTArray<AITimeStamp, BSTArrayHeapAllocator>::ConstructItems<AITimeStamp const &>(unsigned int, unsigned int, AITimeStamp const &);
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::ConstructItems<BSFixedString const &, BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &, BSFixedString const &);
template void BSTArray<bool, BSScrapArrayAllocator>::ConstructItems<bool const &>(unsigned int, unsigned int, bool const &);
template void BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::ConstructItems<unsigned int, int>(unsigned int, unsigned int, unsigned int, int);
template void BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::ConstructItems<BGSKeyword *, TESObjectREFR *>(unsigned int, unsigned int, BGSKeyword *, TESObjectREFR *);
template void BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::ConstructItems<TESFaction *, char>(unsigned int, unsigned int, TESFaction *, char);
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<char const *>(unsigned int, unsigned int, char const *);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::ConstructItems<BGSKeyword const *, bool>(unsigned int, unsigned int, BGSKeyword const *, bool);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, int>(unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, int);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>(unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::ConstructItems<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(unsigned int, unsigned int, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::CopyTo<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &) const;
template unsigned int Find<TESQuest *, ArrayEqualFunctor<TESQuest *, TESQuest *>, BSTArrayHeapAllocator, TESQuest *>(BSTArray<TESQuest *, BSTArrayHeapAllocator> const &, TESQuest *const &, unsigned int, ArrayEqualFunctor<TESQuest *, TESQuest *> const &);
template unsigned int Find<TESQuest *, BSTArrayHeapAllocator, TESQuest *>(BSTArray<TESQuest *, BSTArrayHeapAllocator> const &, TESQuest *const &);
template unsigned int Find<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, TupleUtils::FirstObjectComparisonFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> const &);
template unsigned int Find<BSTTuple<BSFixedString, BSFixedString>, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString> const &);
template unsigned int Find<ExtraGuardedRefData::GuardInfo, bool (*)(ExtraGuardedRefData::GuardInfo const &, unsigned int const &), BSTArrayHeapAllocator, unsigned int>(BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, bool (*const &)(ExtraGuardedRefData::GuardInfo const &, unsigned int const &));
template unsigned int Find<ExtraGuardedRefData::GuardInfo, ArrayEqualFunctor<ExtraGuardedRefData::GuardInfo, ExtraGuardedRefData::GuardInfo>, BSTArrayHeapAllocator, ExtraGuardedRefData::GuardInfo>(BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator> const &, ExtraGuardedRefData::GuardInfo const &, unsigned int, ArrayEqualFunctor<ExtraGuardedRefData::GuardInfo, ExtraGuardedRefData::GuardInfo> const &);
template unsigned int Find<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator, ExtraGuardedRefData::GuardInfo>(BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator> const &, ExtraGuardedRefData::GuardInfo const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator, BSTTuple<BGSKeyword const *, bool>>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BSTTuple<BGSKeyword const *, bool> const &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &));
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator, BSTTuple<BGSKeyword const *, bool>>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BSTTuple<BGSKeyword const *, bool> const &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), bool &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<BGSKeyword const *, bool>, int (BGSKeyword const *, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BGSKeyword const *const &, int (&)(BGSKeyword const *, BSTTuple<BGSKeyword const *, bool> const &), bool &);
template unsigned int FindFirstGreaterEqualSorted<BGSRefAliasInstanceData, int (BGSRefAliasInstanceData const &, BGSRefAliasInstanceData const &), BSTArrayHeapAllocator, BGSRefAliasInstanceData>(BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> const &, BGSRefAliasInstanceData const &, int (&)(BGSRefAliasInstanceData const &, BGSRefAliasInstanceData const &));
template unsigned int FindFirstGreaterEqualSorted<BGSRefAliasInstanceData, int (BGSRefAliasInstanceData const &, BGSRefAliasInstanceData const &), BSTArrayHeapAllocator, BGSRefAliasInstanceData>(BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> const &, BGSRefAliasInstanceData const &, int (&)(BGSRefAliasInstanceData const &, BGSRefAliasInstanceData const &), bool &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTArray<TESPackage *, BSTArrayHeapAllocator> *>(BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &, BSTArray<TESPackage *, BSTArrayHeapAllocator> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTSmallArray<BSMagicShaderParticles *, 5> *>(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSKeywordForm *>(BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &, BGSKeywordForm *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSOverridePackCollection *>(BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &, BGSOverridePackCollection *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSMaterialType const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>>(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> &) const;
template bool TESFile::GetChunkDataStruct<ExtraPowerLinks::Element>(ExtraPowerLinks::Element &);
template bool TESFile::GetChunkDataStruct<OWNERSHIP_SAVE_DATA>(OWNERSHIP_SAVE_DATA &);
template TESRace * GetFormAsTypeChecked<TESRace>(TESForm *);
template bool IsInArray<TESForm *, ArrayEqualFunctor<TESForm *, TESForm *>, BSTArrayHeapAllocator, TESForm *>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, TESForm *const &, ArrayEqualFunctor<TESForm *, TESForm *> const &);
template bool IsInArray<TESForm *, BSTArrayHeapAllocator, TESForm *>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, TESForm *const &);
template bool IsInArray<BSTTuple<BSFixedString, BSFixedString>, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> const &, BSFixedString const &, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &)>(void (&)(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BGSActionData *const &)>(void (&)(BSFixedString const &, BGSActionData *const &), bool);
template bool BGSLoadGameBuffer::LoadFormID<BGSKeyword const>(BGSKeyword const *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSKeyword>(BGSKeyword *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSProjectile>(BGSProjectile *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSSoundOutput>(BGSSoundOutput *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSVoiceType>(BGSVoiceType *&);
template void QuickSort<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &));
template void QuickSort<ExtraLinkedRef::LinkedRef, ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>, BSTSmallArrayHeapAllocator<16>>(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> &, ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef> const &);
template void QuickSort<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> &);
template bool RemoveFirstEqual<BSTTuple<BSFixedString, BSFixedString>, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> &, BSFixedString const &, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString> const &);
template bool RemoveFirstEqualFast<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSScrapArrayAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword const *const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template bool RemoveFirstEqualFast<BGSKeyword const *, BSScrapArrayAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword const *const &);
template void ReplaceTagsWithText<TextPairParserFunc>(BSStringT<char, -1, ::DynamicMemoryManagementPol> &, TextPairParserFunc &);
template void BGSSaveGameBuffer::SaveSimpleData<NiColorA>(NiColorA);
template void BGSSaveGameBuffer::SaveSimpleData<__int64>(__int64);
template void BGSSaveGameBuffer::SaveSimpleData<unsigned __int64>(unsigned __int64);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedFind<BSTTuple<BGSKeyword const *, bool>, int (BGSKeyword const *, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BGSKeyword const *const &, int (&)(BGSKeyword const *, BSTTuple<BGSKeyword const *, bool> const &));
template unsigned int SortedInsert<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &, BSTTuple<BGSKeyword const *, bool> const &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &));
template unsigned int SortedInsert<BGSRefAliasInstanceData, int (BGSRefAliasInstanceData const &, BGSRefAliasInstanceData const &), BSTArrayHeapAllocator>(BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> &, BGSRefAliasInstanceData const &, int (&)(BGSRefAliasInstanceData const &, BGSRefAliasInstanceData const &));
template void hkArrayUtil::constructWithCopy<hknpBodyId>(hknpBodyId *, int, hknpBodyId const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpBodyId>(hknpBodyId *, int, hkTrait::TraitBool<0>);
template hknpBodyId const * hkAddByteOffsetConst<hknpBodyId>(hknpBodyId const *, __int64);
template hknpBodyId * hkAllocateStack<hknpBodyId>(int, char const *);
template void hkDeallocateStack<hknpBodyId>(hknpBodyId *, int);
template IKeywordFormBase const *&& std::move<IKeywordFormBase const *&>(IKeywordFormBase const *&);
template BreakableFXManager::ActiveFX && std::move<BreakableFXManager::ActiveFX &>(BreakableFXManager::ActiveFX &);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> && std::move<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &);
template BSScrapArray<bhkNPCollisionObject *>::BSScrapArray(unsigned int);
template BSScrapArray<IKeywordFormBase const *>::BSScrapArray(unsigned int);
template BSScrapArray<SubgraphIdentifier>::BSScrapArray(unsigned int);
template BSScrapArray<BSStaticStringT<260>>::BSScrapArray(unsigned int);
template BSScrapArray<bool>::BSScrapArray(unsigned int);
template BSSimpleList<ExtraFollowerSwimBreadcrumb *>::BSSimpleList();
template BSSimpleList<REF_ACTIVATE_DATA *>::BSSimpleList();
template BSSimpleList<RunOncePackage *>::BSSimpleList();
template BSSimpleList<Crime *>::BSSimpleList();
template BSSimpleList<SayOnceTopicInfos *>::BSSimpleList();
template BSTArray<CellGrassData *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::BSTArray(unsigned int, unsigned int);
template BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::BSTArray(BSTArray<FACTION_RANK, BSTArrayHeapAllocator> const &);
template BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<AITimeStamp, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPoint3, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<bool, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<40> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<112> *);
template BSTArrayConstIterator<float>::BSTArrayConstIterator(float const *);
template BSTArrayConstIterator<BSMagicShaderParticles *>::BSTArrayConstIterator(BSMagicShaderParticles *const *);
template BSTArrayConstIterator<DismemberedLimb *>::BSTArrayConstIterator(DismemberedLimb *const *);
template BSTArrayConstIterator<TESForm *>::BSTArrayConstIterator(TESForm *const *);
template BSTArrayConstIterator<TESPackage *>::BSTArrayConstIterator(TESPackage *const *);
template BSTArrayConstIterator<bhkNPCollisionObject *>::BSTArrayConstIterator(bhkNPCollisionObject *const *);
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>>::BSTArrayConstIterator(BSTTuple<BGSKeyword const *, bool> const *);
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>>::BSTArrayConstIterator(BSTTuple<BSFixedString, TESForm *> const *);
template BSTArrayConstIterator<BSTTuple<BSFixedString, BSFixedString>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<BSFixedString, BSFixedString>> const &);
template BSTArrayConstIterator<BreakableFXManager::ActiveFX>::BSTArrayConstIterator(BreakableFXManager::ActiveFX const *);
template BSTArrayConstIterator<BreakableFXManager::ActiveFX>::BSTArrayConstIterator(BSTArrayConstIterator<BreakableFXManager::ActiveFX> const &);
template BSTArrayConstIterator<BGSRefAliasInstanceData>::BSTArrayConstIterator(BGSRefAliasInstanceData const *);
template BSTArrayConstIterator<BGSRefAliasInstanceData>::BSTArrayConstIterator(BSTArrayConstIterator<BGSRefAliasInstanceData> const &);
template BSTArrayConstIterator<ExtraFollower::FollowerInfo>::BSTArrayConstIterator(BSTArrayConstIterator<ExtraFollower::FollowerInfo> const &);
template BSTArrayConstIterator<ExtraLinkedRef::LinkedRef>::BSTArrayConstIterator(BSTArrayConstIterator<ExtraLinkedRef::LinkedRef> const &);
template BSTArrayConstIterator<MarkerUsedData>::BSTArrayConstIterator(MarkerUsedData const *);
template BSTArrayConstIterator<SubgraphIdentifier>::BSTArrayConstIterator(SubgraphIdentifier const *);
template BSTArrayConstIterator<ExtraAttachedArrows3D::DataItem>::BSTArrayConstIterator(ExtraAttachedArrows3D::DataItem const *);
template BSTArrayIterator<BSMagicShaderParticles *>::BSTArrayIterator(BSMagicShaderParticles **);
template BSTArrayIterator<DismemberedLimb *>::BSTArrayIterator(DismemberedLimb **);
template BSTArrayIterator<TESForm *>::BSTArrayIterator(TESForm **);
template BSTArrayIterator<bhkNPCollisionObject *>::BSTArrayIterator(bhkNPCollisionObject **);
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>>::BSTArrayIterator(BSTTuple<BSFixedString, TESForm *> *);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> const &);
template BSTArrayIterator<BreakableFXManager::ActiveFX>::BSTArrayIterator(BreakableFXManager::ActiveFX *);
template BSTArrayIterator<BreakableFXManager::ActiveFX>::BSTArrayIterator(BSTArrayIterator<BreakableFXManager::ActiveFX> const &);
template BSTArrayIterator<BGSRefAliasInstanceData>::BSTArrayIterator(BGSRefAliasInstanceData *);
template BSTArrayIterator<BGSRefAliasInstanceData>::BSTArrayIterator(BSTArrayIterator<BGSRefAliasInstanceData> const &);
template BSTArrayIterator<ExtraFollower::FollowerInfo>::BSTArrayIterator(ExtraFollower::FollowerInfo *);
template BSTArrayIterator<ExtraFollower::FollowerInfo>::BSTArrayIterator(BSTArrayIterator<ExtraFollower::FollowerInfo> const &);
template BSTArrayIterator<ExtraLinkedRef::LinkedRef>::BSTArrayIterator(BSTArrayIterator<ExtraLinkedRef::LinkedRef> const &);
template BSTArrayIterator<MarkerUsedData>::BSTArrayIterator(MarkerUsedData *);
template BSTArrayIterator<SubgraphIdentifier>::BSTArrayIterator(SubgraphIdentifier *);
template BSTArrayIterator<ExtraAttachedArrows3D::DataItem>::BSTArrayIterator(ExtraAttachedArrows3D::DataItem *);
template BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>::BSTDefaultScatterTable(unsigned int);
template BSTDefaultScatterTable<BSFixedString, BGSActionData *>::BSTDefaultScatterTable();
template BSTHashMap<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTDefaultScatterTable>::BSTHashMap(unsigned int);
template BSTHashMap<BSFixedString, BGSActionData *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSActionData *, BSTDefaultScatterTable<BSFixedString, BGSActionData *>>>::BSTHashMapBase();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTable<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>::BSTScatterTableDefaultKVStorage(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmallArray<BSMagicShaderParticles *, 5>::BSTSmallArray(unsigned int, unsigned int);
template BSTSmallArray<ExtraLinkedRef::LinkedRef, 1>::BSTSmallArray();
template BSTSmallArray<ExtraLinkedRefChildren::LinkedRefChild, 1>::BSTSmallArray();
template BSTSmallArray<SubgraphHandle, 2>::BSTSmallArray();
template BSTSmallArray<SubgraphIdentifier, 2>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<16>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<40>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BGSWaterCollisionManager::BGSWaterUpdateI *);
template BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BShkbHkxDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer();
template BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(TBO_InstanceData *);
template BSTTuple<BGSKeyword const *, bool>::BSTTuple(BGSKeyword const *const &, bool const &);
template BSTTuple<BGSKeyword const *, bool>::BSTTuple(BSTTuple<BGSKeyword const *, bool> const &);
template BSTTuple<BGSKeyword const *, bool>::BSTTuple();
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::BSTTuple(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned int const &);
template BSTTuple<BSFixedString, TESForm *>::BSTTuple(BSTTuple<BSFixedString, TESForm *> const &);
template BSTTuple<BSFixedString, TESForm *>::BSTTuple();
template BSTTuple<BSFixedString, BSFixedString>::BSTTuple(BSFixedString const &, BSFixedString const &);
template BSTTuple<BSFixedString, BSFixedString>::BSTTuple();
template TupleUtils::FirstObjectComparisonFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::FirstObjectComparisonFunctor();
template TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString>::FirstObjectComparisonFunctor();
template NiPointer<AddCellGrassTask>::NiPointer();
template NiPointer<BSLight>::NiPointer(NiPointer<BSLight> const &);
template NiPointer<BSLines>::NiPointer();
template NiPointer<BSMultiBound>::NiPointer();
template NiPointer<BSMultiBoundRoom>::NiPointer();
template NiPointer<BSOcclusionShape>::NiPointer();
template NiPointer<BSPortal>::NiPointer();
template NiPointer<NiLight>::NiPointer(NiPointer<NiLight> const &);
template NiPointer<QueuedFile>::NiPointer(QueuedFile *);
template BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::RHandleType(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template hkArray<hknpBodyId, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpBodyId>::hkArrayBase();
template hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::hkHandle();
template hkLocalArray<hknpBodyId>::hkLocalArray(int);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(SubGraphData *, BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(SubgraphHandle *, BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSSimpleList<SayOnceTopicInfos *>::~BSSimpleList();
template BSTArray<CellGrassData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::~BSTArray();
template BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<AITimeStamp, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPoint3, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<bool, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<float>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSMagicShaderParticles *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DismemberedLimb *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESForm *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESPackage *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkNPCollisionObject *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BreakableFXManager::ActiveFX>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSRefAliasInstanceData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<MarkerUsedData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<SubgraphIdentifier>::~BSTArrayConstIterator();
template BSTArrayConstIterator<ExtraAttachedArrows3D::DataItem>::~BSTArrayConstIterator();
template BSTArrayIterator<BSMagicShaderParticles *>::~BSTArrayIterator();
template BSTArrayIterator<DismemberedLimb *>::~BSTArrayIterator();
template BSTArrayIterator<TESForm *>::~BSTArrayIterator();
template BSTArrayIterator<bhkNPCollisionObject *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>>::~BSTArrayIterator();
template BSTArrayIterator<BreakableFXManager::ActiveFX>::~BSTArrayIterator();
template BSTArrayIterator<BGSRefAliasInstanceData>::~BSTArrayIterator();
template BSTArrayIterator<ExtraFollower::FollowerInfo>::~BSTArrayIterator();
template BSTArrayIterator<MarkerUsedData>::~BSTArrayIterator();
template BSTArrayIterator<SubgraphIdentifier>::~BSTArrayIterator();
template BSTArrayIterator<ExtraAttachedArrows3D::DataItem>::~BSTArrayIterator();
template BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BGSActionData *>::~BSTDefaultScatterTable();
template BSTHashMap<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, BGSActionData *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSActionData *, BSTDefaultScatterTable<BSFixedString, BGSActionData *>>>::~BSTHashMapBase();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSFixedString, BGSActionData *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSmallArray<SubgraphHandle, 2>::~BSTSmallArray();
template BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BShkbHkxDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>::~BSTTuple();
template BSTTuple<BSFixedString, bool>::~BSTTuple();
template NiPointer<BSLight>::~NiPointer();
template NiPointer<BSLines>::~NiPointer();
template NiPointer<BSOcclusionShape>::~NiPointer();
template NiPointer<NiLight>::~NiPointer();
template NiPointer<QueuedFile>::~NiPointer();
template BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::~RHandleType();
template hkArray<hknpBodyId, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpBodyId>::~hkArrayBase();
template hkLocalArray<hknpBodyId>::~hkLocalArray();
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>::operator=(BSUntypedPointerHandle<21, 5> const &);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> const & BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>::operator=(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> const &);
template BSTArrayIterator<BreakableFXManager::ActiveFX> const & BSTArrayIterator<BreakableFXManager::ActiveFX>::operator=(BSTArrayIterator<BreakableFXManager::ActiveFX> const &);
template BSTArrayIterator<BGSRefAliasInstanceData> const & BSTArrayIterator<BGSRefAliasInstanceData>::operator=(BSTArrayIterator<BGSRefAliasInstanceData> const &);
template BSTArrayIterator<ExtraFollower::FollowerInfo> const & BSTArrayIterator<ExtraFollower::FollowerInfo>::operator=(BSTArrayIterator<ExtraFollower::FollowerInfo> const &);
template BSTArrayIterator<ExtraLinkedRef::LinkedRef> const & BSTArrayIterator<ExtraLinkedRef::LinkedRef>::operator=(BSTArrayIterator<ExtraLinkedRef::LinkedRef> const &);
template BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSAnimationGraphManager *);
template BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSInputEnableLayer *);
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>::operator=(BShkbAnimationGraph *);
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::operator=(BipedAnim *);
template BSTSmartPointer<BShkbHkxDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<BShkbHkxDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator=(BShkbHkxDB::QueuedHandles *);
template BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>::operator=(ExtraAnimSounds::SoundData *);
template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTTuple<BGSKeyword const *, bool> & BSTTuple<BGSKeyword const *, bool>::operator=(BSTTuple<BGSKeyword const *, bool> const &);
template NiPointer<BSLines> & NiPointer<BSLines>::operator=(BSLines *);
template NiPointer<QueuedFile> & NiPointer<QueuedFile>::operator=(QueuedFile *);
template hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant> & hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::operator=(hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSInputEnableLayer const *) const;
template bool BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>::operator==(BShkbAnimationGraph const *) const;
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator==(RefrInteraction const *) const;
template bool NiPointer<NiAVObject>::operator==(NiPointer<NiAVObject> const &) const;
template struct Emit<bool (ExtraAttachedArrows3D::DataItem::*)(const ExtraAttachedArrows3D::DataItem &) const, &ExtraAttachedArrows3D::DataItem::operator==>;
template struct Emit<bool (ExtraGuardedRefData::GuardInfo::*)(const ExtraGuardedRefData::GuardInfo &) const, &ExtraGuardedRefData::GuardInfo::operator==>;
template bool BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template struct Emit<bool (ExtraLinkedRef::LinkedRef::*)(const ExtraLinkedRef::LinkedRef &) const, &ExtraLinkedRef::LinkedRef::operator==>;
template struct Emit<bool (ExtraAnimSounds::SoundData::*)(const ExtraAnimSounds::SoundData &) const, &ExtraAnimSounds::SoundData::operator==>;
template bool BSTArrayConstIterator<float>::operator!=(BSTArrayConstIterator<float> const &) const;
template bool BSTArrayConstIterator<BSMagicShaderParticles *>::operator!=(BSTArrayConstIterator<BSMagicShaderParticles *> const &) const;
template bool BSTArrayConstIterator<DismemberedLimb *>::operator!=(BSTArrayConstIterator<DismemberedLimb *> const &) const;
template bool BSTArrayConstIterator<TESForm *>::operator!=(BSTArrayConstIterator<TESForm *> const &) const;
template bool BSTArrayConstIterator<TESPackage *>::operator!=(BSTArrayConstIterator<TESPackage *> const &) const;
template bool BSTArrayConstIterator<bhkNPCollisionObject *>::operator!=(BSTArrayConstIterator<bhkNPCollisionObject *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>>::operator!=(BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>> const &) const;
template bool BSTArrayConstIterator<BreakableFXManager::ActiveFX>::operator!=(BSTArrayConstIterator<BreakableFXManager::ActiveFX> const &) const;
template bool BSTArrayConstIterator<BGSRefAliasInstanceData>::operator!=(BSTArrayConstIterator<BGSRefAliasInstanceData> const &) const;
template bool BSTArrayConstIterator<MarkerUsedData>::operator!=(BSTArrayConstIterator<MarkerUsedData> const &) const;
template bool BSTArrayConstIterator<SubgraphIdentifier>::operator!=(BSTArrayConstIterator<SubgraphIdentifier> const &) const;
template bool BSTArrayConstIterator<ExtraAttachedArrows3D::DataItem>::operator!=(BSTArrayConstIterator<ExtraAttachedArrows3D::DataItem> const &) const;
template bool BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSInputEnableLayer const *) const;
template bool BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BShkbAnimationGraph const *) const;
template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator!=(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template struct Emit<bool (ExtraAnimSounds::SoundData::*)(const ExtraAnimSounds::SoundData &) const, &ExtraAnimSounds::SoundData::operator!=>;
template float const & BSTArray<float, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSMagicShaderParticles *& BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::operator[](unsigned int);
template DismemberedLimb *const & BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESQuest *const & BSTArray<TESQuest *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bhkNPCollisionObject *& BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSKeyword const *& BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSKeyword const *& BSTArray<BGSKeyword const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSKeyword const *, bool> & BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSKeyword const *, bool> const & BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> & BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> const & BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSFixedString, BSFixedString> & BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSFixedString, BSFixedString> const & BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSRefAliasInstanceData & BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::operator[](unsigned int);
template ExtraPowerLinks::Element & BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::operator[](unsigned int);
template ExtraGuardedRefData::GuardInfo const & BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ExtraLinkedRef::LinkedRef & BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int);
template ExtraLinkedRef::LinkedRef const & BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template MarkerUsedData & BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::operator[](unsigned int);
template MarkerUsedData const & BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template SubGraphData & BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::operator[](unsigned int);
template SubgraphHandle & BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template BSTSmallArray<SubgraphHandle, 2> & BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSObjectInstance const & BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSFixedString & BSTArray<BSFixedString, BSTArrayHeapAllocator>::operator[](unsigned int);
template ExtraAttachedArrows3D::DataItem & BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator>::operator[](unsigned int);
template ExtraAttachedArrows3D::DataItem const & BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool & BSTArray<bool, BSScrapArrayAllocator>::operator[](unsigned int);
template hknpMotion const & hkArrayBase<hknpMotion>::operator[](int) const;
template struct EmitConversion<NiPointer<BSLines>, BSLines *>;
template BGSRefAliasInstanceData const * BSTArrayConstIterator<BGSRefAliasInstanceData>::operator->() const;
template BGSRefAliasInstanceData * BSTArrayIterator<BGSRefAliasInstanceData>::operator->() const;
template BSAnimationGraphManager * BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSInputEnableLayer * BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BipedAnim * BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BShkbHkxDB::QueuedHandles * BSTSmartPointer<BShkbHkxDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator->() const;
template ExtraAnimSounds::SoundData * BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSLines * NiPointer<BSLines>::operator->() const;
template NiAVObject * NiPointer<NiAVObject>::operator->() const;
template NiNode * NiPointer<NiNode>::operator->() const;
template float const & BSTArrayConstIterator<float>::operator*() const;
template TESPackage *const & BSTArrayConstIterator<TESPackage *>::operator*() const;
template BSTTuple<BGSKeyword const *, bool> const & BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>>::operator*() const;
template BSTTuple<BSFixedString, TESForm *> const & BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>>::operator*() const;
template FACTION_RANK const & BSTArrayConstIterator<FACTION_RANK>::operator*() const;
template ExtraLinkedRef::LinkedRef const & BSTArrayConstIterator<ExtraLinkedRef::LinkedRef>::operator*() const;
template MarkerUsedData const & BSTArrayConstIterator<MarkerUsedData>::operator*() const;
template BSMagicShaderParticles *& BSTArrayIterator<BSMagicShaderParticles *>::operator*() const;
template DismemberedLimb *& BSTArrayIterator<DismemberedLimb *>::operator*() const;
template TESForm *& BSTArrayIterator<TESForm *>::operator*() const;
template bhkNPCollisionObject *& BSTArrayIterator<bhkNPCollisionObject *>::operator*() const;
template BSTTuple<BSFixedString, TESForm *> & BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>>::operator*() const;
template BreakableFXManager::ActiveFX & BSTArrayIterator<BreakableFXManager::ActiveFX>::operator*() const;
template BGSRefAliasInstanceData & BSTArrayIterator<BGSRefAliasInstanceData>::operator*() const;
template ExtraFollower::FollowerInfo & BSTArrayIterator<ExtraFollower::FollowerInfo>::operator*() const;
template MarkerUsedData & BSTArrayIterator<MarkerUsedData>::operator*() const;
template SubgraphIdentifier & BSTArrayIterator<SubgraphIdentifier>::operator*() const;
template ExtraAttachedArrows3D::DataItem & BSTArrayIterator<ExtraAttachedArrows3D::DataItem>::operator*() const;
template BSAnimationGraphManager & BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BShkbHkxDB::QueuedHandles & BSTSmartPointer<BShkbHkxDB::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator*() const;
template ExtraAnimSounds::SoundData & BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template SubGraphData & BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template SubgraphHandle & BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<float> & BSTArrayConstIterator<float>::operator++();
template BSTArrayConstIterator<TESPackage *> & BSTArrayConstIterator<TESPackage *>::operator++();
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>> & BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>>::operator++();
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>> & BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>>::operator++();
template BSTArrayConstIterator<BGSRefAliasInstanceData> & BSTArrayConstIterator<BGSRefAliasInstanceData>::operator++();
template BSTArrayConstIterator<FACTION_RANK> & BSTArrayConstIterator<FACTION_RANK>::operator++();
template BSTArrayConstIterator<ExtraLinkedRef::LinkedRef> & BSTArrayConstIterator<ExtraLinkedRef::LinkedRef>::operator++();
template BSTArrayConstIterator<MarkerUsedData> & BSTArrayConstIterator<MarkerUsedData>::operator++();
template BSTArrayIterator<BSMagicShaderParticles *> & BSTArrayIterator<BSMagicShaderParticles *>::operator++();
template BSTArrayIterator<DismemberedLimb *> & BSTArrayIterator<DismemberedLimb *>::operator++();
template BSTArrayIterator<TESForm *> & BSTArrayIterator<TESForm *>::operator++();
template BSTArrayIterator<bhkNPCollisionObject *> & BSTArrayIterator<bhkNPCollisionObject *>::operator++();
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>> & BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>>::operator++();
template BSTArrayIterator<BreakableFXManager::ActiveFX> & BSTArrayIterator<BreakableFXManager::ActiveFX>::operator++();
template BSTArrayIterator<BGSRefAliasInstanceData> & BSTArrayIterator<BGSRefAliasInstanceData>::operator++();
template BSTArrayIterator<ExtraFollower::FollowerInfo> & BSTArrayIterator<ExtraFollower::FollowerInfo>::operator++();
template BSTArrayIterator<MarkerUsedData> & BSTArrayIterator<MarkerUsedData>::operator++();
template BSTArrayIterator<SubgraphIdentifier> & BSTArrayIterator<SubgraphIdentifier>::operator++();
template BSTArrayIterator<ExtraAttachedArrows3D::DataItem> & BSTArrayIterator<ExtraAttachedArrows3D::DataItem>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<float, float>::operator()(float const &, float const &) const;
template bool ArrayEqualFunctor<TESQuest *, TESQuest *>::operator()(TESQuest *const &, TESQuest *const &) const;
template bool ArrayEqualFunctor<BSTTuple<BGSKeyword const *, bool>, BSTTuple<BGSKeyword const *, bool>>::operator()(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &) const;
template bool ArrayEqualFunctor<ExtraGuardedRefData::GuardInfo, ExtraGuardedRefData::GuardInfo>::operator()(ExtraGuardedRefData::GuardInfo const &, ExtraGuardedRefData::GuardInfo const &) const;
template bool ArrayEqualFunctor<ExtraLinkedRef::LinkedRef, ExtraLinkedRef::LinkedRef>::operator()(ExtraLinkedRef::LinkedRef const &, ExtraLinkedRef::LinkedRef const &) const;
template bool ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>::operator()(BGSObjectInstance const &, BGSObjectInstance const &) const;
template bool ArrayEqualFunctor<ExtraAttachedArrows3D::DataItem, ExtraAttachedArrows3D::DataItem>::operator()(ExtraAttachedArrows3D::DataItem const &, ExtraAttachedArrows3D::DataItem const &) const;
template int ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>::operator()(ExtraLinkedRef::LinkedRef const &, ExtraLinkedRef::LinkedRef const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>::operator()(BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString>::operator()(BSTTuple<BSFixedString, BSFixedString> const &, BSFixedString const &) const;
template BShkbHkxDB::QueuedHandles * BSTSmartPointerGamebryoRefCount<BShkbHkxDB::QueuedHandles>::Acquire(BShkbHkxDB::QueuedHandles *);
template BShkbAnimationGraph * BSTSmartPointerIntrusiveRefCount<BShkbAnimationGraph>::Acquire(BShkbAnimationGraph *);
template ExtraAnimSounds::SoundData * BSTSmartPointerIntrusiveRefCount<ExtraAnimSounds::SoundData>::Acquire(ExtraAnimSounds::SoundData *);
template BSLines * NiPointer<BSLines>::Acquire(BSLines *);
template QueuedFile * NiPointer<QueuedFile>::Acquire(QueuedFile *);
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::Acquire(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *const &);
template unsigned int BSTArray<float, BSTArrayHeapAllocator>::Add(float const &);
template unsigned int BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::Add(BSMagicShaderParticles *const &);
template unsigned int BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::Add(DismemberedLimb *const &);
template unsigned int BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::Add(bhkNPCollisionObject *const &);
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add(IKeywordFormBase const *&&);
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Add(BSTTuple<BGSKeyword const *, bool> const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::Add(BSTTuple<BSFixedString, TESForm *> const &);
template unsigned int BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::Add(BreakableFXManager::ActiveFX &&);
template unsigned int BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::Add(ExtraPowerLinks::Element const &);
template unsigned int BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::Add(FACTION_RANK const &);
template unsigned int BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::Add(SubGraphData const &);
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::Add(SubgraphHandle const &);
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &&);
template unsigned int BSTArray<AITimeStamp, BSTArrayHeapAllocator>::Add(AITimeStamp const &);
template unsigned int BSTArray<bool, BSScrapArrayAllocator>::Add(bool const &);
template unsigned int BSTArray<float, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::AddUninitialized();
template unsigned int BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
template unsigned int BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::AddUninitialized();
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<AITimeStamp, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<bool, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<40>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<112>::Allocate(unsigned int, unsigned int);
template struct Emit<unsigned __int64 (*)(), &BSGetTickCount>;
template struct Emit<int (*)(unsigned short, int), &BSMIN>;
template struct Emit<void (*)(float &, float, float), &BSWrap>;
template struct Emit<int (*)(char *, const char *, unsigned __int64), &BSstrncpy>;
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::Clear(bool);
template void BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::Clear(bool);
template void BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::Clear(bool);
template void BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<bool, BSScrapArrayAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>>>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<float, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSKeyword const *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<bool, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<40>::Deallocate();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bool, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template DismemberedLimb *const & BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template TESPackage *const & BSTArray<TESPackage *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template ExtraGuardedRefData::GuardInfo const & BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template MarkerUsedData const & BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template AITimeStamp const & BSTArray<AITimeStamp, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>>>::GetAt(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *>>>::GetAt(BGSRefAlias const *const &, BSTArray<TESPackage *, BSTArrayHeapAllocator> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSRefAlias const *, BGSKeywordForm *>>>::GetAt(BGSRefAlias const *const &, BGSKeywordForm *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *, BGSOverridePackCollection *, BSTDefaultScatterTable<BGSRefAlias const *, BGSOverridePackCollection *>>>::GetAt(BGSRefAlias const *const &, BGSOverridePackCollection *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>>>>::GetAt(BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> &) const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSMaterialType const *const &) const;
template BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &) const;
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSRefAlias const *const &, BSTArray<TESPackage *, BSTArrayHeapAllocator> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSRefAlias const *const &, BGSKeywordForm *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSRefAlias const *const &, BGSOverridePackCollection *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> &) const;
template struct Emit<unsigned __int64 (ExtraAttachedArrows3D::DataItem::*)() const, &ExtraAttachedArrows3D::DataItem::GetClockTicksElapsed>;
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>);
template unsigned int BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BreakableFXManager::ActiveFX>);
template unsigned int BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSRefAliasInstanceData>);
template unsigned int BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<ExtraFollower::FollowerInfo>);
template unsigned int BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::GetIndex(BSTArrayIterator<ExtraLinkedRef::LinkedRef>);
template TESObjectREFR *const & BSSimpleList<TESObjectREFR *>::GetItem() const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template BSSimpleList<TESObjectREFR *> * BSSimpleList<TESObjectREFR *>::GetNext() const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>::Hash(BGSMaterialType const *const &) const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::InitialReserve(unsigned int);
template bool BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<bool, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTTuple<BGSKeyword const *, bool> const &);
template bool BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::Insert(unsigned int, BGSRefAliasInstanceData const &);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSSimpleList<REF_ACTIVATE_DATA *>::ItemsInList() const;
template unsigned int BSSimpleList<TESObjectREFR *>::ItemsInList() const;
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<AITimeStamp, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<float (*)(float), &NiAbs>;
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BGSActionData *const &);
template char const * BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page const *);
template SubGraphData const * BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template SubgraphHandle const * BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page const *);
template void BSResource::EntryBucketQueue<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, 2>::Push(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *, unsigned int);
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::QAllocSize() const;
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;
template unsigned int BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<40>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<112>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<40>::QBuffer();
template bool BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>>>::QContainsKey(BGSMaterialType const *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSMaterialType const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(BGSMaterialType const *const &) const;
template bool BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::QEmpty() const;
template BSResource::EntryDB<LipSynchAnimDB::DBTraits> & BSTSingletonSDM<BSResource::EntryDB<LipSynchAnimDB::DBTraits>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template AnimationClipDataSingleton & BSTSingletonSDM<AnimationClipDataSingleton, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSCreatedObjectManager & BSTSingletonSDM<BGSCreatedObjectManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSStoryTeller & BSTSingletonSDM<BGSStoryTeller, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSInputEnableManager & BSTSingletonSDM<BSInputEnableManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::EntryDB<LipSynchAnimDB::DBTraits> & BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>, BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>>::QInstance();
template AnimationClipDataSingleton & BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>::QInstance();
template BGSCreatedObjectManager & BSTSingletonSDMBase<BSTSDMTraits<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>>>::QInstance();
template BGSStoryTeller & BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>::QInstance();
template BSInputEnableManager & BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>::QInstance();
template BSResource::EntryDB<LipSynchAnimDB::DBTraits> *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>, BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>>::QInstancePtr();
template AnimationClipDataSingleton *& BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>::QInstancePtr();
template BGSCreatedObjectManager *& BSTSingletonSDMBase<BSTSDMTraits<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager>>>::QInstancePtr();
template BGSStoryTeller *& BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>::QInstancePtr();
template BSInputEnableManager *& BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>::QInstancePtr();
template BGSMaterialType const *const & BSTScatterTableDefaultKVStorage<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>::QKey() const;
template BGSRefAlias const *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *>::QKey() const;
template BGSRefAlias const *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BGSKeywordForm *>::QKey() const;
template BGSRefAlias const *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BGSOverridePackCollection *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BGSActionData *>::QKey() const;
template BGSMaterialType const *const & BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSRefAlias const *const & BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSRefAlias const *const & BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSRefAlias const *const & BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>>>>::QSize() const;
template unsigned int BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTSmallArray<BSMagicShaderParticles *, 5> *const & BSTScatterTableDefaultKVStorage<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>::QValue() const;
template BSTArray<TESPackage *, BSTArrayHeapAllocator> *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *>::QValue() const;
template BGSKeywordForm *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BGSKeywordForm *>::QValue() const;
template BGSOverridePackCollection *const & BSTScatterTableDefaultKVStorage<BGSRefAlias const *, BGSOverridePackCollection *>::QValue() const;
template BGSActionData *const & BSTScatterTableDefaultKVStorage<BSFixedString, BGSActionData *>::QValue() const;
template BSTSmallArray<BSMagicShaderParticles *, 5> *const & BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArray<TESPackage *, BSTArrayHeapAllocator> *const & BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSKeywordForm *const & BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSOverridePackCollection *const & BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSActionData *const & BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::QueueRelease(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<40>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<112>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerGamebryoRefCount<BShkbHkxDB::QueuedHandles>::Release(BShkbHkxDB::QueuedHandles *);
template void BSTSmartPointerIntrusiveRefCount<BShkbAnimationGraph>::Release(BShkbAnimationGraph *);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::Release(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void NiPointer<BSLines>::Release(BSLines *);
template void NiPointer<QueuedFile>::Release(QueuedFile *);
template void BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::Release(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::Remove(unsigned int, unsigned int);
template void BSSimpleList<SayOnceTopicInfos *>::RemoveAll(void (*)(BSSimpleList<SayOnceTopicInfos *> *, void *), void *);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>);
template BSTArrayIterator<BreakableFXManager::ActiveFX> BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BreakableFXManager::ActiveFX>);
template BSTArrayIterator<ExtraFollower::FollowerInfo> BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<ExtraFollower::FollowerInfo>);
template BSTArrayIterator<ExtraLinkedRef::LinkedRef> BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::RemoveAt(BSTArrayIterator<ExtraLinkedRef::LinkedRef>);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BreakableFXManager::ActiveFX> BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BreakableFXManager::ActiveFX>);
template void BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<ExtraFollower::FollowerInfo> BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<ExtraFollower::FollowerInfo>);
template void BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<ExtraLinkedRef::LinkedRef> BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::RemoveFast(BSTArrayIterator<ExtraLinkedRef::LinkedRef>);
template void BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<AITimeStamp, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSSimpleList<SayOnceTopicInfos *>::RemoveHead(void (*)(BSSimpleList<SayOnceTopicInfos *> *, void *), void *);
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::RemoveLast();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void BSTTuple<BGSKeyword const *, bool>::Set(BSTTuple<BGSKeyword const *, bool> const &);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::SetAllocSize(unsigned int);
template bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>>>::SetAt(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>>>>::SetAt(BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template void NiTFlags<unsigned __int64, NiAVObject>::SetBit(bool, unsigned __int64);
template void BSSimpleList<ExtraFollowerSwimBreadcrumb *>::SetItem(ExtraFollowerSwimBreadcrumb *const &);
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<float, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSKeyword const *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::SetSize(unsigned int);
template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::SetSize(unsigned int);
template bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<bool, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>::SetValue(BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>>::SetValue(BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTTuple<BGSKeyword const *, bool>, 16>::Swap(BSTTuple<BGSKeyword const *, bool> *, BSTTuple<BGSKeyword const *, bool> *);
template void BSTArrayInternal::SwapItems<ExtraLinkedRef::LinkedRef, 16>::Swap(ExtraLinkedRef::LinkedRef *, ExtraLinkedRef::LinkedRef *);
template void hkArrayBase<hknpBodyId>::_clearAndDeallocate(hkMemoryAllocator &);
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<float> BSTArray<float, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSMagicShaderParticles *> BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::begin();
template BSTArrayIterator<DismemberedLimb *> BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<TESPackage *> BSTArray<TESPackage *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>> BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>> BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>> BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BreakableFXManager::ActiveFX> BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSRefAliasInstanceData> BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSRefAliasInstanceData> BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<ExtraFollower::FollowerInfo> BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<ExtraLinkedRef::LinkedRef> BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::begin() const;
template BSTArrayIterator<MarkerUsedData> BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<MarkerUsedData> BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<ExtraAttachedArrows3D::DataItem> BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::begin() const;
template hknpBodyId * hkArrayBase<hknpBodyId>::begin();
template void hkArrayBase<hknpBodyId>::clear();
template void hkArray<hknpBodyId, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<float> BSTArray<float, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSMagicShaderParticles *> BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::end();
template BSTArrayIterator<DismemberedLimb *> BSTArray<DismemberedLimb *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<TESPackage *> BSTArray<TESPackage *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>> BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>> BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>> BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BreakableFXManager::ActiveFX> BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSRefAliasInstanceData> BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSRefAliasInstanceData> BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<ExtraFollower::FollowerInfo> BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<ExtraLinkedRef::LinkedRef> BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>::end() const;
template BSTArrayIterator<MarkerUsedData> BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<MarkerUsedData> BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::end();
template BSTArrayIterator<ExtraAttachedArrows3D::DataItem> BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator>::end();
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::end() const;
template hknpBodyId * hkArrayBase<hknpBodyId>::end();
template int hkArrayBase<hknpBodyId>::getCapacity() const;
template Actor * NiPointer<Actor>::getPtr() const;
template int hkArrayBase<hknpBodyId>::getSize() const;
template int hkArrayBase<hknpBodyId>::indexOf(hknpBodyId const &, int, int) const;
template hkBool hkArrayBase<hknpBodyId>::isEmpty() const;
template void hkArrayBase<hknpBodyId>::popBack(int);
template unsigned int hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::value() const;
template unsigned short hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::valueUnchecked() const;
template hkBool hkLocalArray<hknpBodyId>::wasReallocated() const;
template struct Emit<const hknpMotion & (hknpWorld::*)(hknpMotionId) const, &hknpWorld::getMotion>;

#ifdef BETAVERSION
template bool CompareArrays<BSTTuple<BGSKeyword const *, bool>, ArrayEqualFunctor<BSTTuple<BGSKeyword const *, bool>, BSTTuple<BGSKeyword const *, bool>>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<BSTTuple<BGSKeyword const *, bool>, BSTTuple<BGSKeyword const *, bool>> const &);
template bool CompareArrays<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &);
template bool CompareArrays<BGSObjectInstance, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &, BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance> const &);
template bool CompareArrays<BGSObjectInstance, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &, BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &);
template bool CompareArrays<ExtraAttachedArrows3D::DataItem, ArrayEqualFunctor<ExtraAttachedArrows3D::DataItem, ExtraAttachedArrows3D::DataItem>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator> const &, BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<ExtraAttachedArrows3D::DataItem, ExtraAttachedArrows3D::DataItem> const &);
template bool CompareArrays<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator> const &, BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator> const &);
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> &) const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator!=(RefrInteraction const *) const;
template bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSTArrayIterator<BGSRefAliasInstanceData> BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSRefAliasInstanceData>);
template BSTArrayIterator<BGSRefAliasInstanceData> BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSRefAliasInstanceData>);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const ExtraPowerLinks::Element & a0) { ::new (p) ExtraPowerLinks::Element(a0); }
void EmitCall2(void *p) { ::new (p) ExtraPowerLinks::Element(); }
void EmitCall3(void *p, BGSKeyword * a0, TESObjectREFR * a1) { ::new (p) ExtraLinkedRef::LinkedRef(a0, a1); }
void EmitCall4(void *p) { ::new (p) ExtraLinkedRef::LinkedRef(); }
void EmitCall5(void *p) { ::new (p) ExtraAnimSounds::SoundData(); }
#pragma inline_depth()
