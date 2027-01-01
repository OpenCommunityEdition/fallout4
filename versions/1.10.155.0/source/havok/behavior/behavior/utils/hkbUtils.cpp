#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class Dummy;

void hkbUtils::copyMapToArray(const hkPointerMap<int, bool, hkContainerHeapAllocator> &symbolsIn, hkArray<short,
    hkContainerHeapAllocator> &symbolsOut) {
    symbolsOut.reserveExactly(symbolsIn.getSize());
    Dummy *it = symbolsIn.getIterator();
    while (symbolsIn.isValid(it)) {
        symbolsOut.pushBack(static_cast<short>(symbolsIn.getKey(it)));
        it = symbolsIn.getNext(it);
    }
}
