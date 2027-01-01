#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilewriter.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/tagfile/hktagfilewriter.h"

namespace {

unsigned int Writer::HandleOps::equal(const hkDataObject_Handle &arDataObject_Handle, const hkDataObject_Handle &arDataObject_Handle2) {
    if (arDataObject_Handle.p0 == arDataObject_Handle2.p0 && arDataObject_Handle.p1 == arDataObject_Handle2.p1)
        return 1;
    return 0;
}

Writer::ListenerCache::ListenerCache(hkTagfileWriter::AddDataObjectListener *apAddDataObjectListener) : m_listener(apAddDataObjectListener) {}

}  // namespace
