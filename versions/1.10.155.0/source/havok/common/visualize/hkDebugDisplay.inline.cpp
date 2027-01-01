// The inline functions and templates of headers that the original's compiler wrote out for hkDebugDisplay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDebugDisplay;
class __declspec(dllexport) hkColor;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/color/hkcolor.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/hkdebugdisplay.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::constructWithCopy<hkDebugDisplayHandler *>(hkDebugDisplayHandler **, int, hkDebugDisplayHandler *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkDebugDisplayHandler *>(hkDebugDisplayHandler **, int, hkTrait::TraitBool<1>);
template hkArray<hkDebugDisplayHandler *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkDebugDisplayHandler *>::hkArrayBase();
template hkSingleton<hkDebugDisplay>::hkSingleton();
template hkArray<hkDebugDisplayHandler *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkDebugDisplayHandler *>::~hkArrayBase();
template hkDebugDisplayHandler *& hkArrayBase<hkDebugDisplayHandler *>::operator[](int);
template void hkArrayBase<hkDebugDisplayHandler *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDebugDisplayHandler *>::_pushBack(hkMemoryAllocator &, hkDebugDisplayHandler *const &);
template void hkArrayBase<hkDebugDisplayHandler *>::clear();
template void hkArray<hkDebugDisplayHandler *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkDebugDisplayHandler *>::getCapacity() const;
template int hkArrayBase<hkDebugDisplayHandler *>::getSize() const;
template int hkArrayBase<hkDebugDisplayHandler *>::indexOf(hkDebugDisplayHandler *const &, int, int) const;
template void hkArray<hkDebugDisplayHandler *, hkContainerHeapAllocator>::pushBack(hkDebugDisplayHandler *const &);
template void hkArrayBase<hkDebugDisplayHandler *>::removeAt(int);
