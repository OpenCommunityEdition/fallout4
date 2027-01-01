// The inline functions and templates of headers that the original's compiler wrote out for hkFreeList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkFreeList;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkFreeList::Element ** hkAllocateStack<hkFreeList::Element *>(int, char const *);
template void hkDeallocateStack<hkFreeList::Element *>(hkFreeList::Element **, int);
template void hkAlgorithm::quickSort<hkFreeList::Element *, hkBool (*)(hkFreeList::Element const *, hkFreeList::Element const *)>(hkFreeList::Element **, int, hkBool (*)(hkFreeList::Element const *, hkFreeList::Element const *));
template void hkAlgorithm::quickSortRecursive<hkFreeList::Element *, hkBool (*)(hkFreeList::Element const *, hkFreeList::Element const *)>(hkFreeList::Element **, int, int, hkBool (*)(hkFreeList::Element const *, hkFreeList::Element const *));
template hkFreeList::Block * hkAlgorithm::sortList<hkFreeList::Block>(hkFreeList::Block *);
template hkFreeList::Element * hkAlgorithm::sortList<hkFreeList::Element>(hkFreeList::Element *);
template hkEnum<hkMemorySnapshot::StatusBits, signed char>::hkEnum(hkMemorySnapshot::StatusBits);
template hkFixedArray<hkFreeList::Element *>::hkFixedArray();
template hkLocalBuffer<hkFreeList::Element *>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkFreeList::Element **>::hkPadSpu();
template hkLocalBuffer<hkFreeList::Element *>::~hkLocalBuffer();
template void hkPadSpu<hkFreeList::Element **>::operator=(hkFreeList::Element **);
template hkBool hkEnum<hkMemorySnapshot::StatusBits, signed char>::operator==(hkMemorySnapshot::StatusBits) const;
template hkFreeList::Element *& hkFixedArray<hkFreeList::Element *>::operator[](int);
template hkPadSpu<hkFreeList::Element **>::operator hkFreeList::Element **() const;
template hkFreeList::Element ** hkFixedArray<hkFreeList::Element *>::begin();
template hkFreeList::Element ** hkPadSpu<hkFreeList::Element **>::val() const;
