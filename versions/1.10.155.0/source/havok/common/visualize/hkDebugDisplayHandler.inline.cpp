// The inline functions and templates of headers that the original's compiler wrote out for hkDebugDisplayHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDisplayGeometry;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::destruct<hkDisplayGeometry *>(hkDisplayGeometry **, int, hkTrait::TraitBool<1>);
template hkMatrix4f * hkAllocateStack<hkMatrix4f>(int, char const *);
template void hkDeallocateStack<hkMatrix4f>(hkMatrix4f *, int);
template void hkReferencedObject::removeReferences<hkDisplayGeometry>(hkDisplayGeometry const *const *, int, int);
template hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::hkArray(hkDisplayGeometry **, int, int);
template hkArrayBase<hkDisplayGeometry *>::hkArrayBase(hkDisplayGeometry **, int, int);
template hkFixedArray<hkMatrix4f>::hkFixedArray();
template hkInplaceArray<hkDisplayGeometry *, 1, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkDisplayGeometry *, 8, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalBuffer<hkMatrix4f>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkMatrix4f *>::hkPadSpu();
template hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkDisplayGeometry *>::~hkArrayBase();
template hkInplaceArray<hkDisplayGeometry *, 1, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkDisplayGeometry *, 8, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalBuffer<hkMatrix4f>::~hkLocalBuffer();
template void hkPadSpu<hkMatrix4f *>::operator=(hkMatrix4f *);
template hkDisplayGeometry *& hkArrayBase<hkDisplayGeometry *>::operator[](int);
template hkMatrix4f & hkFixedArray<hkMatrix4f>::operator[](int);
template struct EmitConversion<hkPadSpu<hkMatrix4f *>, hkMatrix4f *>;
template void hkArrayBase<hkDisplayGeometry *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDisplayGeometry ** hkArrayBase<hkDisplayGeometry *>::begin();
template hkMatrix4f * hkFixedArray<hkMatrix4f>::begin();
template void hkArrayBase<hkDisplayGeometry *>::clear();
template void hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkDisplayGeometry *>::getSize() const;
template void hkArrayBase<hkDisplayGeometry *>::pushBackUnchecked(hkDisplayGeometry *const &);
template void hkArrayBase<hkDisplayGeometry *>::removeAt(int);
template hkMatrix4f * hkPadSpu<hkMatrix4f *>::val() const;
