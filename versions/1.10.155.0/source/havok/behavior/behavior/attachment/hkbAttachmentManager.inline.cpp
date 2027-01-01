// The inline functions and templates of headers that the original's compiler wrote out for hkbAttachmentManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbConstraintSetup;
struct __declspec(dllexport) hkbAttachmentInstance;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkbPhysicsInterface;

#include <xmmintrin.h>
#include "havok/behavior/behavior/attachment/hkbattachmentinstance.h"
#include "havok/behavior/behavior/attachment/hkbattachmentsetup.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkbGeneratorOutput * hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator>::LoadCast<hkbGeneratorOutput *>(unsigned __int64);
template void hkArrayUtil::constructWithCopy<hkbAttachmentInstance *>(hkbAttachmentInstance **, int, hkbAttachmentInstance *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbAttachmentInstance *>(hkbAttachmentInstance **, int, hkTrait::TraitBool<1>);
template hkbAttachmentInstance ** hkAllocateStack<hkbAttachmentInstance *>(int, char const *);
template void hkDeallocateStack<hkbAttachmentInstance *>(hkbAttachmentInstance **, int);
template hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbAttachmentInstance *>::hkArrayBase();
template hkEnum<hkbConstraintSetup::Type, signed char>::hkEnum(hkbConstraintSetup::Type);
template hkLocalArray<hkbAttachmentInstance *>::hkLocalArray(int);
template hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbAttachmentInstance *>::~hkArrayBase();
template hkLocalArray<hkbAttachmentInstance *>::~hkLocalArray();
template hkbAttachmentInstance *& hkArrayBase<hkbAttachmentInstance *>::operator[](int);
template struct EmitConversion<hkEnum<hkbAttachmentSetup::AttachmentType, signed char>, hkbAttachmentSetup::AttachmentType>;
template void hkArrayBase<hkbAttachmentInstance *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbAttachmentInstance *>::_pushBack(hkMemoryAllocator &, hkbAttachmentInstance *const &);
template void hkArrayBase<hkbAttachmentInstance *>::clear();
template void hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbAttachmentInstance *>::getCapacity() const;
template int hkArrayBase<hkbAttachmentInstance *>::getSize() const;
template hkbGeneratorOutput * hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator>::getWithDefault(hkbCharacter *, hkbGeneratorOutput *) const;
template int hkArrayBase<hkbAttachmentInstance *>::indexOf(hkbAttachmentInstance *const &, int, int) const;
template void hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>::pushBack(hkbAttachmentInstance *const &);
template void hkArrayBase<hkbAttachmentInstance *>::removeAtAndCopy(int);
template hkBool hkLocalArray<hkbAttachmentInstance *>::wasReallocated() const;
