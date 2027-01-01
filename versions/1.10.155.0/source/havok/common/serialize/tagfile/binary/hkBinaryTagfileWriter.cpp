#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilewriter.local.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/tagfile/hktagfilewriter.h"

namespace {

unsigned int Writer::HandleOps::equal(const hkDataObject_Handle &arDataObject_Handle, const hkDataObject_Handle &arDataObject_Handle2) {
    if (arDataObject_Handle.p0 == arDataObject_Handle2.p0 && arDataObject_Handle.p1 == arDataObject_Handle2.p1)
        return 1;
    return 0;
}

void Writer::writeFloat(float afValue) {
    m_oa.writeFloat32(afValue);
}

void Writer::writeFloatArray(const float *apValue, int aiValue) {
    m_oa.writeArrayFloat32(apValue, aiValue);
}

unsigned char &Writer::MemberWriteFlags::memberInteresting(int aiValue) {
    return m_flags[aiValue];
}

void Writer::TodoItem::set(const hkDataObject_Handle &arDataObject_Handle, unsigned int auiValue) {
    handle.p0 = arDataObject_Handle.p0;
    void *pP1 = arDataObject_Handle.p1;
    isStruct = auiValue;
    handle.p1 = pP1;
}

unsigned int Writer::mayContainPointers(hkTypeManager::Type *apType) {
    return apType->findTerminal()->getSubType() == hkTypeManager::SUB_TYPE_CLASS;
}

Writer::ListenerCache::ListenerCache(hkTagfileWriter::AddDataObjectListener *apAddDataObjectListener) :
                                     m_listener(apAddDataObjectListener) {}

}  // namespace
