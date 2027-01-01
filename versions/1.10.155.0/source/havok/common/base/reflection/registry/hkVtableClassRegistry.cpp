#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"

class Dummy;

void hkVtableClassRegistry::merge(const hkVtableClassRegistry &mergeFrom) {
    Dummy *iter = mergeFrom.m_map.getIterator();
    while (mergeFrom.m_map.isValid(iter)) {
        m_map.insert(mergeFrom.m_map.getKey(iter), mergeFrom.m_map.getValue(iter));
        iter = mergeFrom.m_map.getNext(iter);
    }
}
