// The inline functions and templates of headers that the original's compiler wrote out for hkbWorldViewerBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRemoteObjectServerSideListener;
class __declspec(dllexport) hkbBehaviorContextWorldListener;
class __declspec(dllexport) hkbWorldViewerBase;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned __int64 hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator>::StoreCast<hkbCharacter *>(hkbCharacter *);
template hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator>::~hkPointerMap();
template struct EmitConversion<hkEnum<hkbCharacterControlCommand::CharacterControlCommand, unsigned char>, hkbCharacterControlCommand::CharacterControlCommand>;
template hkBool hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator>::hasKey(hkbCharacter *) const;
template unsigned int hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator>::insert(hkbCharacter *, int);
template hkResult hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator>::remove(hkbCharacter *);
