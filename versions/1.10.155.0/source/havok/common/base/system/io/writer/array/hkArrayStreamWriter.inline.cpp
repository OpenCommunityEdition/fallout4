// The inline functions and templates of headers that the original's compiler wrote out for hkArrayStreamWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMemoryTrackStreamReader;
class __declspec(dllexport) hkMemoryTrack;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/writer/array/hkarraystreamwriter.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::constructWithCopy<unsigned char *>(unsigned char **, int, unsigned char *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<unsigned char *>(unsigned char **, int, hkTrait::TraitBool<1>);
template unsigned char * hkAllocateChunk<unsigned char>(int, int);
template void hkDeallocateChunk<unsigned char>(unsigned char *, int, int);
template hkArray<unsigned char *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<unsigned char *>::hkArrayBase();
template hkArray<unsigned char *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<unsigned char *>::~hkArrayBase();
template unsigned char *& hkArrayBase<unsigned char *>::operator[](int);
template void hkArrayBase<unsigned char *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<unsigned char *>::_pushBack(hkMemoryAllocator &, unsigned char *const &);
template void hkArrayBase<unsigned char *>::clear();
template void hkArray<unsigned char *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<unsigned char *>::getCapacity() const;
template void hkArray<unsigned char *, hkContainerHeapAllocator>::pushBack(unsigned char *const &);
template void hkArrayBase<unsigned char *>::removeAtAndCopy(int);
template void hkArrayBase<char>::setSizeUnchecked(int);
