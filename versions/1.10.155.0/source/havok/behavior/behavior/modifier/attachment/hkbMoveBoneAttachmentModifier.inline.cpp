// The inline functions and templates of headers that the original's compiler wrote out for hkbMoveBoneAttachmentModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbMoveBoneAttachmentModifier;

#include "havok/behavior/behavior/modifier/attachment/hkbmoveboneattachmentmodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkaBoneAttachment *const & hkArrayBase<hkaBoneAttachment *>::operator[](int) const;
template hkLocalFrame * hkRefPtr<hkLocalFrame>::operator->() const;
template struct Emit<const hkArray<hkaBoneAttachment *, hkContainerHeapAllocator> & (hkbCharacter::*)() const, &hkbCharacter::getBoneAttachments>;
