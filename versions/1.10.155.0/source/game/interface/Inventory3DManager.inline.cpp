// The inline functions and templates of headers that the original's compiler wrote out for Inventory3DManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EaseInEaseOutInterpolator;
namespace nsInventory3DManager { class __declspec(dllexport) NewInventoryMenuItemMaterialSwapMaterialLoadTask; }
namespace nsInventory3DManager { class __declspec(dllexport) NewInventoryMenuItemMaterialSwapTextureLoadTask; }
class __declspec(dllexport) Inventory3DManager;
namespace Interface3D { class __declspec(dllexport) Renderer; }
namespace nsInventory3DManager { class __declspec(dllexport) NewInventoryMenuItemLoadTask; }
class __declspec(dllexport) BGSTransform;
class __declspec(dllexport) TESObjectLIGH;
class __declspec(dllexport) TESBoundObject;

#include <iosfwd>
#include <string>
#include <xmemory0>
#include <xstddef>
#include <xstring>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmenu/bstinterpolator.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/inventory3dmanager.local.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/globalfunc.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/gameplay/bgstransform.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"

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

template void GetCurrentRotationPositionFunctor<RotationPositionInfo>::operator()<RotationPositionInfo>(RotationPositionInfo &, RotationPositionInfo, RotationPositionInfo, float) const;
template unsigned int BSCRC32::CRC<Inventory3DManager *>(Inventory3DManager *const &, unsigned int);
template unsigned int BSCRC32::CRC<Inventory3DManager *>(Inventory3DManager *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, unsigned int, Inventory3DManager *const &, BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::ConstructItems<TESForm *, TESBoundObject *, NiPointer<NiAVObject>, float, unsigned __int64, NiCamera *>(unsigned int, unsigned int, TESForm *, TESBoundObject *, NiPointer<NiAVObject>, float, unsigned __int64, NiCamera *);
template void BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (Inventory3DManager *const &, Inventory3DManager *const &)>(void (&)(Inventory3DManager *const &, Inventory3DManager *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiPointer<NiAVObject> const &, NiNode *const &)>(void (&)(NiPointer<NiAVObject> const &, NiNode *const &), bool);
template bool BSResource::QAvailable<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> const &);
template bool BSResource::QBusy<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, unsigned int, Inventory3DManager *const &, Inventory3DManager *const &, BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiPointer<NiAVObject> const &, NiNode *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(Inventory3DManager *const &, Inventory3DManager *const &, BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(NiPointer<NiAVObject> const &, NiNode *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry && std::move<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry &>(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry && std::move<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry &>(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry &);
template BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> && std::move<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &>(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::BSQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *, bool);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::BSQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *, bool);
template BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTTuple<BSFixedString, bool>>::BSTArrayConstIterator(BSTTuple<BSFixedString, bool> const *);
template BSTArrayConstIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::BSTArrayConstIterator(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry const *);
template BSTArrayConstIterator<LoadedInventoryModel>::BSTArrayConstIterator(LoadedInventoryModel const *);
template BSTArrayIterator<BSTTuple<BSFixedString, bool>>::BSTArrayIterator(BSTTuple<BSFixedString, bool> *);
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::BSTArrayIterator(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry *);
template BSTArrayIterator<LoadedInventoryModel>::BSTArrayIterator(LoadedInventoryModel *);
template BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiNode *, BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>>>::BSTHashMapBase();
template BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, ::GetCurrentRotationPositionFunctor>::BSTInterpolator();
template BSTScatterTable<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<Inventory3DManager *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::BSTScatterTableDefaultKVStorage(NiPointer<NiAVObject> const &, NiNode *const &);
template BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, Inventory3DManager *const &, Inventory3DManager *const &);
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, NiPointer<NiAVObject> const &, NiNode *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<NiPointer<NiAVObject>, NiNode *>::BSTScrapHashMap();
template BSTSet<Inventory3DManager *, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<Inventory3DManager *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<Inventory3DManager *, Inventory3DManager *>::BSTSetKeyValuePolicy(Inventory3DManager *const &, Inventory3DManager *const &);
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, 1>::BSTSmallArray();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, 1>::BSTSmallArray();
template BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::BSTSmartPointer(TESForm *);
template GetCurrentRotationPositionFunctor<RotationPositionInfo>::GetCurrentRotationPositionFunctor();
template NiPointer<BSShaderTextureSet>::NiPointer(BSShaderTextureSet *);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::NiPointer();
template BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::RHandleType(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &&);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &&, BSFixedString &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &&, BSFixedString &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::~BSQueuedResourceCollection();
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::~BSQueuedResourceCollection();
template BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<BSFixedString, bool>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::~BSTArrayConstIterator();
template BSTArrayConstIterator<LoadedInventoryModel>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<BSFixedString, bool>>::~BSTArrayIterator();
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::~BSTArrayIterator();
template BSTArrayIterator<LoadedInventoryModel>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiNode *, BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>>>::~BSTHashMapBase();
template BSTScatterTable<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<Inventory3DManager *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<NiPointer<NiAVObject>, NiNode *>::~BSTScrapHashMap();
template BSTSetBase<BSTSetTraits<Inventory3DManager *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<Inventory3DManager *, Inventory3DManager *>::~BSTSetKeyValuePolicy();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, 1>::~BSTSmallArray();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, 1>::~BSTSmallArray();
template BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::~HandleEntry();
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::~HandleEntry();
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask> & NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::operator=(nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask *);
template NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask> & NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::operator=(nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask *);
template void BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(Inventory3DManager *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiNode *const &);
template bool BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::operator!() const;
template bool NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>::operator==(nsInventory3DManager::NewInventoryMenuItemLoadTask *) const;
template bool BSTArrayConstIterator<BSTTuple<BSFixedString, bool>>::operator!=(BSTArrayConstIterator<BSTTuple<BSFixedString, bool>> const &) const;
template bool BSTArrayConstIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::operator!=(BSTArrayConstIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry> const &) const;
template bool BSTArrayConstIterator<LoadedInventoryModel>::operator!=(BSTArrayConstIterator<LoadedInventoryModel> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template LoadedInventoryModel & BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::operator[](unsigned int);
template LoadedInventoryModel const & BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>, nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask *>;
template struct EmitConversion<NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>, nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask *>;
template LoadedInventoryModel * BSTArrayIterator<LoadedInventoryModel>::operator->() const;
template nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask * NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::operator->() const;
template BSTTuple<BSFixedString, bool> & BSTArrayIterator<BSTTuple<BSFixedString, bool>>::operator*() const;
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry & BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::operator*() const;
template LoadedInventoryModel & BSTArrayIterator<LoadedInventoryModel>::operator*() const;
template BSTArrayIterator<BSTTuple<BSFixedString, bool>> & BSTArrayIterator<BSTTuple<BSFixedString, bool>>::operator++();
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry> & BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::operator++();
template BSTArrayIterator<LoadedInventoryModel> & BSTArrayIterator<LoadedInventoryModel>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template unsigned __int64 std::_Bitwise_hash<unsigned int>::operator()(unsigned int const &) const;
template unsigned __int64 std::hash<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>::operator()(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(Inventory3DManager *const &, Inventory3DManager *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(BSFixedString const &, BSFixedString const &) const;
template nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask * NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>::Acquire(nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask *);
template nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask * NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>::Acquire(nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask *);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::Add(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &&, bool, BSFixedString &&);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::Add(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &&, bool, BSFixedString &&);
template unsigned int BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::Add(BSTTuple<BSFixedString, bool> &&);
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry &&);
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry &&);
template bool BSTSetBase<BSTSetTraits<Inventory3DManager *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(Inventory3DManager *const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template unsigned int BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, Inventory3DManager *const &, Inventory3DManager *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, NiPointer<NiAVObject> const &, NiNode *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoClearHandles();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoClearHandles();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoForceLoad();
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoRegisterPostFlush();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoRegisterPostFlush();
template BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::ForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::ForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::GenerateKey();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::GenerateKey();
template void BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, ::GetCurrentRotationPositionFunctor>::GetCurrent(RotationPositionInfo &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry const & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::GetFirst() const;
template float BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, ::GetCurrentRotationPositionFunctor>::GetInterpolationValue();
template LoadedInventoryModel & BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::GetLast();
template BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> const *);
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> const *);
template float BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, ::GetCurrentRotationPositionFunctor>::GetPercent();
template TESForm * BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::GetPtr() const;
template unsigned int BSTScatterTableDefaultHashPolicy<Inventory3DManager *>::Hash(Inventory3DManager *const &) const;
template BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(Inventory3DManager *const &, Inventory3DManager *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiPointer<NiAVObject> const &, NiNode *const &);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::OnErrorImpl(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> const &, BSFixedString const &, BSResource::ErrorCode);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::OnErrorImpl(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> const &, BSFixedString const &, BSResource::ErrorCode);
template bool BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, ::GetCurrentRotationPositionFunctor>::QFinished() const;
template NiPointer<NiAVObject> const & BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::QKey() const;
template Inventory3DManager *const & BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>::QKey() const;
template NiPointer<NiAVObject> const & BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template Inventory3DManager *const & BSTSetKeyValuePolicy<Inventory3DManager *, Inventory3DManager *>::QKey() const;
template struct Emit<const BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, 1> & (nsInventory3DManager::NewInventoryMenuItemLoadTask::*)() const, &nsInventory3DManager::NewInventoryMenuItemLoadTask::QModelHandles>;
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, 1> & BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::QRequestedHandles();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, 1> const & BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::QRequestedHandles() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiNode *, BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>>>::QSize() const;
template unsigned int BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiNode *const & BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::QValue() const;
template Inventory3DManager *const & BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>::QValue() const;
template NiNode *const & BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template Inventory3DManager *const & BSTSetKeyValuePolicy<Inventory3DManager *, Inventory3DManager *>::QValue() const;
template BSTArrayIterator<LoadedInventoryModel> BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::RBegin();
template void BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, unsigned int, Inventory3DManager *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *, unsigned int, BSFixedString const &);
template bool BSTSetBase<BSTSetTraits<Inventory3DManager *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(Inventory3DManager *const &);
template bool BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(Inventory3DManager *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiNode *, BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>>>::SetAt(NiPointer<NiAVObject> const &, NiNode *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(Inventory3DManager *const &, Inventory3DManager *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(NiPointer<NiAVObject> const &, NiNode *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::SetValue(NiNode *const &);
template void BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>::SetValue(Inventory3DManager *const &);
template void BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::SetValue(NiNode *const &);
template void BSTSetKeyValuePolicy<Inventory3DManager *, Inventory3DManager *>::SetValue(Inventory3DManager *const &);
template void BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, ::GetCurrentRotationPositionFunctor>::StartInterpolation(EaseInEaseOutInterpolator &, GetCurrentRotationPositionFunctor<RotationPositionInfo> &, RotationPositionInfo, RotationPositionInfo, float, float);
template void BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, ::GetCurrentRotationPositionFunctor>::StartInterpolation(RotationPositionInfo, RotationPositionInfo, float, float);
template void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<LoadedInventoryModel, 160>::Swap(LoadedInventoryModel *, LoadedInventoryModel *);
template BSTArrayIterator<BSTTuple<BSFixedString, bool>> BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry> BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::begin();
template BSTArrayIterator<LoadedInventoryModel> BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<BSFixedString, bool>> BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry> BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::end();
template BSTArrayIterator<LoadedInventoryModel> BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template unsigned int BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::Add<TESForm *, TESBoundObject *, NiPointer<NiAVObject>, float, unsigned __int64, NiCamera *>(TESForm *, TESBoundObject *, NiPointer<NiAVObject>, float, unsigned __int64, NiCamera *);
template BSTScatterTableBase<BSTScatterTableTraits<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Inventory3DManager *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<Inventory3DManager *, Inventory3DManager *, ::BSTSetKeyValuePolicy> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::~BSTArray();
template void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoGetBusyHandleCount();
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoGetBusyHandleCount();
template void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<LoadedInventoryModel, 208>::Swap(LoadedInventoryModel *, LoadedInventoryModel *);
#endif
