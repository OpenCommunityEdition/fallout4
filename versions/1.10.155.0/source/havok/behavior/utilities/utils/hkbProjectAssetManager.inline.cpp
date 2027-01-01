// The inline functions and templates of headers that the original's compiler wrote out for hkbProjectAssetManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCharacter;
class __declspec(dllexport) hkbScriptAssetLoader;
class __declspec(dllexport) hkbProjectAssetManager;
class __declspec(dllexport) hkbWorld;

#include "havok/behavior/utilities/utils/hkbprojectassetmanager.h"
#include "havok/behavior/utilities/utils/hkbscriptassetloader.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template hkbProjectAssetManager::AnimationBindingSetInfo * hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::LoadCast<hkbProjectAssetManager::AnimationBindingSetInfo *>(unsigned __int64);
template hkbAnimationBindingSet const * hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::LoadCast<hkbAnimationBindingSet const *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::StoreCast<hkbProjectAssetManager::AnimationBindingSetInfo *>(hkbProjectAssetManager::AnimationBindingSetInfo *);
template unsigned __int64 hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::StoreCast<hkbAnimationBindingSet const *>(hkbAnimationBindingSet const *);
template hkEnum<hkbProjectAssetManager::AssetManagementMode, signed char>::hkEnum();
template hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkbAssetLoader>::hkRefPtr();
template hkRefPtr<hkbCharacterSetup>::hkRefPtr(hkbCharacterSetup *);
template hkRefPtr<hkbRagdollInterface>::hkRefPtr(hkbRagdollInterface *);
template hkRefPtr<hkbScriptAssetLoader>::hkRefPtr();
template hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::hkStringMap();
template hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::hkStringMap();
template hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::hkStringMap();
template hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::hkStringMap();
template hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkbAssetLoader>::~hkRefPtr();
template hkRefPtr<hkbScriptAssetLoader>::~hkRefPtr();
template hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::~hkStorageStringMap();
template hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::~hkStorageStringMap();
template hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::~hkStorageStringMap();
template hkStorageStringMap<hkbProjectData *, hkContainerHeapAllocator>::~hkStorageStringMap();
template hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::~hkStringMap();
template hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::~hkStringMap();
template hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::~hkStringMap();
template hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::~hkStringMap();
template void hkEnum<hkbProjectAssetManager::AssetManagementMode, signed char>::operator=(hkbProjectAssetManager::AssetManagementMode);
template void hkRefPtr<hkbAssetLoader>::operator=(hkbAssetLoader *);
template void hkRefPtr<hkbScriptAssetLoader>::operator=(hkbScriptAssetLoader *);
template hkBool hkEnum<hkbProjectAssetManager::AssetManagementMode, signed char>::operator==(hkbProjectAssetManager::AssetManagementMode) const;
template struct EmitConversion<hkRefPtr<hkbAssetLoader>, hkbAssetLoader *>;
template struct EmitConversion<hkRefPtr<hkbScriptAssetLoader>, hkbScriptAssetLoader *>;
template hkbAssetLoader * hkRefPtr<hkbAssetLoader>::operator->() const;
template hkbScriptAssetLoader * hkRefPtr<hkbScriptAssetLoader>::operator->() const;
template hkbProjectAssetManager::AnimationBindingSetInfo * hkPointerMapCast<hkbProjectAssetManager::AnimationBindingSetInfo *, unsigned __int64>::LoadCast(unsigned __int64);
template hkbAnimationBindingSet const * hkPointerMapCast<hkbAnimationBindingSet const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkbProjectAssetManager::AnimationBindingSetInfo *, unsigned __int64>::StoreCast(hkbProjectAssetManager::AnimationBindingSetInfo *);
template unsigned __int64 hkPointerMapCast<hkbAnimationBindingSet const *, unsigned __int64>::StoreCast(hkbAnimationBindingSet const *);
template void hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::clear();
template void hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::clear();
template void hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::clear();
template void hkStorageStringMap<hkbProjectData *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::clear();
template Dummy * hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::findKey(char const *) const;
template Dummy * hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::findKey(char const *) const;
template Dummy * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::findKey(char const *) const;
template Dummy * hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::findKey(char const *) const;
template Dummy * hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::getIterator() const;
template hkbAnimationBindingSet const * hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template char const * hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template char const * hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template char const * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template char const * hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template hkbProjectAssetManager::AnimationBindingSetInfo * hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbProjectAssetManager::CharacterInfo * hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbProjectAssetManager::ProjectDependencies * hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbBehaviorGraph * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbProjectData * hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbProjectAssetManager::AnimationBindingSetInfo * hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::getWithDefault(hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *) const;
template hkbProjectAssetManager::CharacterInfo * hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::getWithDefault(char const *, hkbProjectAssetManager::CharacterInfo *) const;
template hkbProjectAssetManager::ProjectDependencies * hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::getWithDefault(char const *, hkbProjectAssetManager::ProjectDependencies *) const;
template hkbProjectData * hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::getWithDefault(char const *, hkbProjectData *) const;
template unsigned int hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::insert(hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *);
template char const * hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::insert(char const *, hkbProjectAssetManager::CharacterInfo *);
template char const * hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::insert(char const *, hkbProjectAssetManager::ProjectDependencies *);
template char const * hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::insert(char const *, hkbBehaviorGraph *);
template char const * hkStorageStringMap<hkbProjectData *, hkContainerHeapAllocator>::insert(char const *, hkbProjectData *);
template void hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::insert(char const *, hkbProjectAssetManager::CharacterInfo *);
template void hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::insert(char const *, hkbProjectAssetManager::ProjectDependencies *);
template void hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::insert(char const *, hkbProjectData *);
template hkBool hkArrayBase<hkbCharacter *>::isEmpty() const;
template hkBool hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkResult hkPointerMap<hkbAnimationBindingSet const *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator>::remove(hkbAnimationBindingSet const *);
template void hkRefPtr<hkbCharacterSetup>::setAndDontIncrementRefCount(hkbCharacterSetup *);
template void hkRefPtr<hkbRagdollInterface>::setAndDontIncrementRefCount(hkbRagdollInterface *);
template void hkRefPtr<hkbScriptAssetLoader>::setAndDontIncrementRefCount(hkbScriptAssetLoader *);
template void hkStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator>::setValue(Dummy *, hkbProjectAssetManager::CharacterInfo *);
template void hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>::setValue(Dummy *, hkbProjectAssetManager::ProjectDependencies *);
template void hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::setValue(Dummy *, hkbBehaviorGraph *);
template void hkStringMap<hkbProjectData *, hkContainerHeapAllocator>::setValue(Dummy *, hkbProjectData *);
template hkbAssetLoader * hkRefPtr<hkbAssetLoader>::val() const;
template hkbScriptAssetLoader * hkRefPtr<hkbScriptAssetLoader>::val() const;

template hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::hkArray();
template hkPointerMap<void *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::~hkArray();
template hkPointerMap<void *, int, hkContainerHeapAllocator>::~hkPointerMap();
template void hkRefPtr<hkaSkeleton const>::operator=(hkRefPtr<hkaSkeleton const> const &);
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::clearAndDeallocate();
template hkbBehaviorGraph * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getWithDefault(char const *, hkbBehaviorGraph *) const;
template void hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::insert(char const *, hkbBehaviorGraph *);
