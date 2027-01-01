// The inline functions and templates of headers that the original's compiler wrote out for ExtraDataObjects.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSAnimationSequencer;
class __declspec(dllexport) BSNonReentrantSpinLock;
struct __declspec(dllexport) D3DXMATRIX;
class __declspec(dllexport) NiUpdateData;
class __declspec(dllexport) hkBool;
class __declspec(dllexport) BSFixedStringCS;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BGSBaseAlias;
class __declspec(dllexport) BGSLoadGameSubBuffer;
class __declspec(dllexport) BGSSaveLoadBuffer;
class __declspec(dllexport) BGSPrimitive;
class __declspec(dllexport) TaskQueueInterface;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) BGSRefAlias;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSFixedString;
class __declspec(dllexport) BGSOverridePackCollection;
class __declspec(dllexport) BGSSaveGameBuffer;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) Setting;
#ifdef BETAVERSION
class __declspec(dllexport) NiBound;
#endif

#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bsportal.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/refrinteraction.h"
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
#include "gamebryo/corelibs/nimain/nimatrix3.h"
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
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "sdk/directx/include/d3dx9math.h"
#include "shared/ai/package.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsoverridepackcollection.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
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
#include "shared/tesforms/world/bgslocationreftype.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nibound.h"
#endif

template bool operator==<BGSKeyword const *, bool>(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &);
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator==<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator==<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator!=<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::Add<BSFixedString const &>(BSFixedString const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::Add<BSFixedString const &, BSFixedString const &>(BSFixedString const &, BSFixedString const &);
template unsigned int BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::Add<TESFaction *, char>(TESFaction *, char);
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::Add<char const *>(char const *);
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Add<BGSKeyword const *, bool>(BGSKeyword const *, bool);
template unsigned int ArrayPartitionRecursive<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), unsigned int, unsigned int);
template unsigned int BSCRC32::CRC<BGSMaterialType const *>(BGSMaterialType const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSMaterialType const *>(BGSMaterialType const *const &, unsigned int, BSIntToType<8>);
template bool CompareArrays<float, ArrayEqualFunctor<float, float>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<float, BSTArrayHeapAllocator> const &, BSTArray<float, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<float, float> const &);
template bool CompareArrays<float, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<float, BSTArrayHeapAllocator> const &, BSTArray<float, BSTArrayHeapAllocator> const &);
template bool CompareArrays<BGSLocationRefType *, ArrayEqualFunctor<BGSLocationRefType *, BGSLocationRefType *>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<BGSLocationRefType *, BGSLocationRefType *> const &);
template bool CompareArrays<BGSLocationRefType *, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &);
template void BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::ConstructItems<BSMagicShaderParticles *const &>(unsigned int, unsigned int, BSMagicShaderParticles *const &);
template void BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::ConstructItems<bhkNPCollisionObject *const &>(unsigned int, unsigned int, bhkNPCollisionObject *const &);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BGSKeyword const *, bool> const &>(unsigned int, unsigned int, BSTTuple<BGSKeyword const *, bool> const &);
template void BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BSFixedString, TESForm *> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, TESForm *> const &);
template void BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::ConstructItems<FACTION_RANK const &>(unsigned int, unsigned int, FACTION_RANK const &);
template void BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::ConstructItems<SubGraphData const &>(unsigned int, unsigned int, SubGraphData const &);
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::ConstructItems<SubgraphHandle const &>(unsigned int, unsigned int, SubgraphHandle const &);
template void BSTArray<AITimeStamp, BSTArrayHeapAllocator>::ConstructItems<AITimeStamp const &>(unsigned int, unsigned int, AITimeStamp const &);
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::ConstructItems<BSFixedString const &, BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &, BSFixedString const &);
template void BSTArray<bool, BSScrapArrayAllocator>::ConstructItems<bool const &>(unsigned int, unsigned int, bool const &);
template void BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::ConstructItems<TESFaction *, char>(unsigned int, unsigned int, TESFaction *, char);
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<char const *>(unsigned int, unsigned int, char const *);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::ConstructItems<BGSKeyword const *, bool>(unsigned int, unsigned int, BGSKeyword const *, bool);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::CopyTo<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &) const;
template unsigned int Find<TESQuest *, ArrayEqualFunctor<TESQuest *, TESQuest *>, BSTArrayHeapAllocator, TESQuest *>(BSTArray<TESQuest *, BSTArrayHeapAllocator> const &, TESQuest *const &, unsigned int, ArrayEqualFunctor<TESQuest *, TESQuest *> const &);
template unsigned int Find<TESQuest *, BSTArrayHeapAllocator, TESQuest *>(BSTArray<TESQuest *, BSTArrayHeapAllocator> const &, TESQuest *const &);
template unsigned int Find<BSTTuple<BSFixedString, BSFixedString>, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator, BSTTuple<BGSKeyword const *, bool>>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BSTTuple<BGSKeyword const *, bool> const &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &));
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator, BSTTuple<BGSKeyword const *, bool>>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BSTTuple<BGSKeyword const *, bool> const &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), bool &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<BGSKeyword const *, bool>, int (BGSKeyword const *, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BGSKeyword const *const &, int (&)(BGSKeyword const *, BSTTuple<BGSKeyword const *, bool> const &), bool &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTArray<TESPackage *, BSTArrayHeapAllocator> *>(BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &, BSTArray<TESPackage *, BSTArrayHeapAllocator> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTSmallArray<BSMagicShaderParticles *, 5> *>(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSKeywordForm *>(BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &, BGSKeywordForm *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSOverridePackCollection *>(BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &, BGSOverridePackCollection *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSMaterialType const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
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
template bool RemoveFirstEqual<BSTTuple<BSFixedString, BSFixedString>, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> &, BSFixedString const &, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString> const &);
template bool RemoveFirstEqualFast<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSScrapArrayAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword const *const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template bool RemoveFirstEqualFast<BGSKeyword const *, BSScrapArrayAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword const *const &);
template void BGSSaveGameBuffer::SaveSimpleData<NiColorA>(NiColorA);
template void BGSSaveGameBuffer::SaveSimpleData<__int64>(__int64);
template void BGSSaveGameBuffer::SaveSimpleData<unsigned __int64>(unsigned __int64);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedFind<BSTTuple<BGSKeyword const *, bool>, int (BGSKeyword const *, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BGSKeyword const *const &, int (&)(BGSKeyword const *, BSTTuple<BGSKeyword const *, bool> const &));
template unsigned int SortedInsert<BSTTuple<BGSKeyword const *, bool>, int (BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &), BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> &, BSTTuple<BGSKeyword const *, bool> const &, int (&)(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &));
template void hkArrayUtil::constructWithCopy<hknpBodyId>(hknpBodyId *, int, hknpBodyId const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpBodyId>(hknpBodyId *, int, hkTrait::TraitBool<0>);
template hknpBodyId const * hkAddByteOffsetConst<hknpBodyId>(hknpBodyId const *, __int64);
template hknpBodyId * hkAllocateStack<hknpBodyId>(int, char const *);
template void hkDeallocateStack<hknpBodyId>(hknpBodyId *, int);
template IKeywordFormBase const *&& std::move<IKeywordFormBase const *&>(IKeywordFormBase const *&);
template BSScrapArray<bhkNPCollisionObject *>::BSScrapArray(unsigned int);
template BSScrapArray<IKeywordFormBase const *>::BSScrapArray(unsigned int);
template BSScrapArray<SubgraphIdentifier>::BSScrapArray(unsigned int);
template BSScrapArray<BSStaticStringT<260>>::BSScrapArray(unsigned int);
template BSScrapArray<bool>::BSScrapArray(unsigned int);
template BSSimpleList<Crime *>::BSSimpleList();
template BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::BSTArray(unsigned int, unsigned int);
template BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::BSTArray(BSTArray<FACTION_RANK, BSTArrayHeapAllocator> const &);
template BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::BSTArray();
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
template BSTArrayConstIterator<TESForm *>::BSTArrayConstIterator(TESForm *const *);
template BSTArrayConstIterator<TESPackage *>::BSTArrayConstIterator(TESPackage *const *);
template BSTArrayConstIterator<bhkNPCollisionObject *>::BSTArrayConstIterator(bhkNPCollisionObject *const *);
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>>::BSTArrayConstIterator(BSTTuple<BGSKeyword const *, bool> const *);
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>>::BSTArrayConstIterator(BSTTuple<BSFixedString, TESForm *> const *);
template BSTArrayConstIterator<BSTTuple<BSFixedString, BSFixedString>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<BSFixedString, BSFixedString>> const &);
template BSTArrayConstIterator<SubgraphIdentifier>::BSTArrayConstIterator(SubgraphIdentifier const *);
template BSTArrayIterator<BSMagicShaderParticles *>::BSTArrayIterator(BSMagicShaderParticles **);
template BSTArrayIterator<TESForm *>::BSTArrayIterator(TESForm **);
template BSTArrayIterator<bhkNPCollisionObject *>::BSTArrayIterator(bhkNPCollisionObject **);
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>>::BSTArrayIterator(BSTTuple<BSFixedString, TESForm *> *);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> const &);
template BSTArrayIterator<SubgraphIdentifier>::BSTArrayIterator(SubgraphIdentifier *);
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
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmallArray<BSMagicShaderParticles *, 5>::BSTSmallArray(unsigned int, unsigned int);
template BSTSmallArray<SubgraphHandle, 2>::BSTSmallArray();
template BSTSmallArray<SubgraphIdentifier, 2>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<16>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<40>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(TBO_InstanceData *);
template BSTTuple<BGSKeyword const *, bool>::BSTTuple(BGSKeyword const *const &, bool const &);
template BSTTuple<BGSKeyword const *, bool>::BSTTuple(BSTTuple<BGSKeyword const *, bool> const &);
template BSTTuple<BGSKeyword const *, bool>::BSTTuple();
template BSTTuple<BSFixedString, TESForm *>::BSTTuple(BSTTuple<BSFixedString, TESForm *> const &);
template BSTTuple<BSFixedString, TESForm *>::BSTTuple();
template BSTTuple<BSFixedString, BSFixedString>::BSTTuple(BSFixedString const &, BSFixedString const &);
template BSTTuple<BSFixedString, BSFixedString>::BSTTuple();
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
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(SubGraphData *, BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(SubgraphHandle *, BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::~BSTArray();
template BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::~BSTArray();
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
template BSTArrayConstIterator<TESForm *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESPackage *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkNPCollisionObject *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<SubgraphIdentifier>::~BSTArrayConstIterator();
template BSTArrayIterator<BSMagicShaderParticles *>::~BSTArrayIterator();
template BSTArrayIterator<TESForm *>::~BSTArrayIterator();
template BSTArrayIterator<bhkNPCollisionObject *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>>::~BSTArrayIterator();
template BSTArrayIterator<SubgraphIdentifier>::~BSTArrayIterator();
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
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> const & BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>::operator=(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> const &);
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::operator=(BipedAnim *);
template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTTuple<BGSKeyword const *, bool> & BSTTuple<BGSKeyword const *, bool>::operator=(BSTTuple<BGSKeyword const *, bool> const &);
template NiPointer<BSLines> & NiPointer<BSLines>::operator=(BSLines *);
template NiPointer<QueuedFile> & NiPointer<QueuedFile>::operator=(QueuedFile *);
template hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant> & hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::operator=(hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template bool BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSInputEnableLayer const *) const;
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator==(RefrInteraction const *) const;
template bool NiPointer<NiAVObject>::operator==(NiPointer<NiAVObject> const &) const;
template bool BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<float>::operator!=(BSTArrayConstIterator<float> const &) const;
template bool BSTArrayConstIterator<BSMagicShaderParticles *>::operator!=(BSTArrayConstIterator<BSMagicShaderParticles *> const &) const;
template bool BSTArrayConstIterator<TESForm *>::operator!=(BSTArrayConstIterator<TESForm *> const &) const;
template bool BSTArrayConstIterator<TESPackage *>::operator!=(BSTArrayConstIterator<TESPackage *> const &) const;
template bool BSTArrayConstIterator<bhkNPCollisionObject *>::operator!=(BSTArrayConstIterator<bhkNPCollisionObject *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>>::operator!=(BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>> const &) const;
template bool BSTArrayConstIterator<SubgraphIdentifier>::operator!=(BSTArrayConstIterator<SubgraphIdentifier> const &) const;
template bool BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSInputEnableLayer const *) const;
template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator!=(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template float const & BSTArray<float, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSMagicShaderParticles *& BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::operator[](unsigned int);
template TESQuest *const & BSTArray<TESQuest *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bhkNPCollisionObject *& BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSKeyword const *& BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSKeyword const *& BSTArray<BGSKeyword const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSKeyword const *, bool> & BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSKeyword const *, bool> const & BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSFixedString, BSFixedString> & BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSFixedString, BSFixedString> const & BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template SubGraphData & BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::operator[](unsigned int);
template SubgraphHandle & BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template BSTSmallArray<SubgraphHandle, 2> & BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSObjectInstance const & BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSFixedString & BSTArray<BSFixedString, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool & BSTArray<bool, BSScrapArrayAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<float, float>::operator()(float const &, float const &) const;
template bool ArrayEqualFunctor<TESQuest *, TESQuest *>::operator()(TESQuest *const &, TESQuest *const &) const;
template bool ArrayEqualFunctor<BSTTuple<BGSKeyword const *, bool>, BSTTuple<BGSKeyword const *, bool>>::operator()(BSTTuple<BGSKeyword const *, bool> const &, BSTTuple<BGSKeyword const *, bool> const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<BSFixedString, BSFixedString>::operator()(BSTTuple<BSFixedString, BSFixedString> const &, BSFixedString const &) const;
template BSLines * NiPointer<BSLines>::Acquire(BSLines *);
template QueuedFile * NiPointer<QueuedFile>::Acquire(QueuedFile *);
template BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::Acquire(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *const &);
template unsigned int BSTArray<float, BSTArrayHeapAllocator>::Add(float const &);
template unsigned int BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::Add(BSMagicShaderParticles *const &);
template unsigned int BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::Add(bhkNPCollisionObject *const &);
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add(IKeywordFormBase const *&&);
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Add(BSTTuple<BGSKeyword const *, bool> const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::Add(BSTTuple<BSFixedString, TESForm *> const &);
template unsigned int BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::Add(FACTION_RANK const &);
template unsigned int BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::Add(SubGraphData const &);
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::Add(SubgraphHandle const &);
template unsigned int BSTArray<AITimeStamp, BSTArrayHeapAllocator>::Add(AITimeStamp const &);
template unsigned int BSTArray<bool, BSScrapArrayAllocator>::Add(bool const &);
template unsigned int BSTArray<float, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::AddUninitialized();
template unsigned int BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::AddUninitialized();
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<AITimeStamp, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<bool, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<40>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<112>::Allocate(unsigned int, unsigned int);
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::Clear(bool);
template void BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Clear(bool);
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
template void BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<bool, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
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
template void BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bool, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template TESPackage *const & BSTArray<TESPackage *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template AITimeStamp const & BSTArray<AITimeStamp, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>>>::GetAt(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *>>>::GetAt(BGSRefAlias const *const &, BSTArray<TESPackage *, BSTArrayHeapAllocator> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *, BGSKeywordForm *, BSTDefaultScatterTable<BGSRefAlias const *, BGSKeywordForm *>>>::GetAt(BGSRefAlias const *const &, BGSKeywordForm *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *, BGSOverridePackCollection *, BSTDefaultScatterTable<BGSRefAlias const *, BGSOverridePackCollection *>>>::GetAt(BGSRefAlias const *const &, BGSOverridePackCollection *&) const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSMaterialType const *const &) const;
template BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSRefAlias const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSRefAlias const *const &, BSTArray<TESPackage *, BSTArrayHeapAllocator> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSRefAlias const *const &, BGSKeywordForm *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSRefAlias const *const &, BGSOverridePackCollection *&) const;
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>);
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>::Hash(BGSMaterialType const *const &) const;
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSKeywordForm *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *, BGSOverridePackCollection *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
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
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTTuple<BGSKeyword const *, bool> const &);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<AITimeStamp, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BGSActionData *const &);
template char const * BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page const *);
template SubGraphData const * BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template SubgraphHandle const * BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page const *);
template void BSResource::EntryBucketQueue<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, 2>::Push(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *, unsigned int);
template unsigned int BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::QAllocSize() const;
template unsigned int BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;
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
template unsigned int BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::QSize() const;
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
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::Release(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void NiPointer<BSLines>::Release(BSLines *);
template void NiPointer<QueuedFile>::Release(QueuedFile *);
template void BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::Release(BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> *);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<AITimeStamp, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::RemoveLast();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void BSTTuple<BGSKeyword const *, bool>::Set(BSTTuple<BGSKeyword const *, bool> const &);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::SetAllocSize(unsigned int);
template bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, BSTDefaultScatterTable<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>>>::SetAt(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSMaterialType const *const &, BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void NiTFlags<unsigned __int64, NiAVObject>::SetBit(bool, unsigned __int64);
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<float, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSKeyword const *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::SetSize(unsigned int);
template bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<bool, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *>::SetValue(BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSmallArray<BSMagicShaderParticles *, 5> *const &);
template void BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void hkArrayBase<hknpBodyId>::_clearAndDeallocate(hkMemoryAllocator &);
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<float> BSTArray<float, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSMagicShaderParticles *> BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::begin();
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<TESPackage *> BSTArray<TESPackage *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>> BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>> BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>> BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::begin();
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::begin() const;
template hknpBodyId * hkArrayBase<hknpBodyId>::begin();
template void hkArrayBase<hknpBodyId>::clear();
template void hkArray<hknpBodyId, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<float> BSTArray<float, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSMagicShaderParticles *> BSTArray<BSMagicShaderParticles *, BSTSmallArrayHeapAllocator<40>>::end();
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<TESPackage *> BSTArray<TESPackage *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BGSKeyword const *, bool>> BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<BSFixedString, TESForm *>> BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BSFixedString, TESForm *>> BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<SubgraphIdentifier> BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>::end();
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::end() const;
template hknpBodyId * hkArrayBase<hknpBodyId>::end();
template int hkArrayBase<hknpBodyId>::getCapacity() const;
template int hkArrayBase<hknpBodyId>::getSize() const;
template int hkArrayBase<hknpBodyId>::indexOf(hknpBodyId const &, int, int) const;
template hkBool hkArrayBase<hknpBodyId>::isEmpty() const;
template void hkArrayBase<hknpBodyId>::popBack(int);
template unsigned int hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::value() const;
template unsigned short hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::valueUnchecked() const;
template hkBool hkLocalArray<hknpBodyId>::wasReallocated() const;

#ifdef BETAVERSION
template bool CompareArrays<BSTTuple<BGSKeyword const *, bool>, ArrayEqualFunctor<BSTTuple<BGSKeyword const *, bool>, BSTTuple<BGSKeyword const *, bool>>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<BSTTuple<BGSKeyword const *, bool>, BSTTuple<BGSKeyword const *, bool>> const &);
template bool CompareArrays<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &, BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator> const &);
template bool CompareArrays<BGSObjectInstance, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &, BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> const &);
template BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSMaterialType const *, BSTSmallArray<BSMagicShaderParticles *, 5> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template bool BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator!=(RefrInteraction const *) const;
template bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
#endif
