// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbWorldListener;
class __declspec(dllexport) hkbCharacterDebugData;
class __declspec(dllexport) hkbSkinLoader;
class __declspec(dllexport) hkbBehaviorServer;
class __declspec(dllexport) hkbCharacterViewer;
class __declspec(dllexport) hkxSceneViewer;

#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbcharacterdebugdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkbCharacterDebugData * hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::LoadCast<hkbCharacterDebugData *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::StoreCast<hkbCharacter *>(hkbCharacter *);
template unsigned __int64 hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::StoreCast<hkbCharacterDebugData *>(hkbCharacterDebugData *);
template void hkArrayUtil::constructWithCopy<hkbBehaviorContextWorldListener *>(hkbBehaviorContextWorldListener **, int, hkbBehaviorContextWorldListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbWorld *>(hkbWorld **, int, hkbWorld *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBehaviorContextWorldListener *>(hkbBehaviorContextWorldListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbWorld *>(hkbWorld **, int, hkTrait::TraitBool<1>);
template hkArray<hkbBehaviorContextWorldListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbWorld *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbBehaviorContextWorldListener *>::hkArrayBase();
template hkArrayBase<hkbWorld *>::hkArrayBase();
template hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkbAssetLoader>::hkRefPtr(hkbAssetLoader *);
template hkRefPtr<hkbSkinLoader>::hkRefPtr(hkbSkinLoader *);
template hkArray<hkbBehaviorContextWorldListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbWorld *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbBehaviorContextWorldListener *>::~hkArrayBase();
template hkArrayBase<hkbWorld *>::~hkArrayBase();
template hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkbSkinLoader>::~hkRefPtr();
template hkbBehaviorContextWorldListener *& hkArrayBase<hkbBehaviorContextWorldListener *>::operator[](int);
template hkbWorld *& hkArrayBase<hkbWorld *>::operator[](int);
template struct EmitConversion<hkRefPtr<hkbSkinLoader>, hkbSkinLoader *>;
template hkbCharacterDebugData * hkPointerMapCast<hkbCharacterDebugData *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkbCharacterDebugData *, unsigned __int64>::StoreCast(hkbCharacterDebugData *);
template void hkArrayBase<hkbBehaviorContextWorldListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbWorld *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBehaviorContextWorldListener *>::_pushBack(hkMemoryAllocator &, hkbBehaviorContextWorldListener *const &);
template void hkArrayBase<hkbWorld *>::_pushBack(hkMemoryAllocator &, hkbWorld *const &);
template void hkArrayBase<hkbBehaviorContextWorldListener *>::clear();
template void hkArrayBase<hkbWorld *>::clear();
template void hkArray<hkbBehaviorContextWorldListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbWorld *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbBehaviorContextWorldListener *>::getCapacity() const;
template int hkArrayBase<hkbWorld *>::getCapacity() const;
template Dummy * hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkbBehaviorContextWorldListener *>::getSize() const;
template int hkArrayBase<hkbWorld *>::getSize() const;
template hkbCharacterDebugData * hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbCharacterDebugData * hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::getWithDefault(hkbCharacter *, hkbCharacterDebugData *) const;
template int hkArrayBase<hkbBehaviorContextWorldListener *>::indexOf(hkbBehaviorContextWorldListener *const &, int, int) const;
template int hkArrayBase<hkbWorld *>::indexOf(hkbWorld *const &, int, int) const;
template unsigned int hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::insert(hkbCharacter *, hkbCharacterDebugData *);
template hkBool hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkbBehaviorContextWorldListener *, hkContainerHeapAllocator>::pushBack(hkbBehaviorContextWorldListener *const &);
template void hkArray<hkbWorld *, hkContainerHeapAllocator>::pushBack(hkbWorld *const &);
template hkResult hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::remove(hkbCharacter *);
template void hkArrayBase<hkbBehaviorContextWorldListener *>::removeAt(int);
template void hkArrayBase<hkbWorld *>::removeAt(int);
template void hkRefPtr<hkbSkinLoader>::setAndDontIncrementRefCount(hkbSkinLoader *);
template hkbSkinLoader * hkRefPtr<hkbSkinLoader>::val() const;
