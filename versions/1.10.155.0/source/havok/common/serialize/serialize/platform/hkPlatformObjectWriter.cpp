#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

namespace hkDeepCopier { hkResult freeDeepCopy(void *); }

hkPlatformObjectWriter::Cache::Cache() {}

hkPlatformObjectWriter::Cache::~Cache() {
    for (int i = 0; i < m_allocations.getSize(); ++i)
        hkDeepCopier::freeDeepCopy(m_allocations[i]);
}

hkPlatformObjectWriter::~hkPlatformObjectWriter() {
    m_copier->removeReference();
    if (m_cache)
        m_cache->removeReference();
}

hkResult hkPlatformObjectWriter::writeRaw(hkStreamWriter *apStreamWriter, const void *apBuffer, int aiValue) {
    return hkResult(static_cast<hkResultEnum>(apStreamWriter->write(apBuffer, aiValue) != aiValue));
}

const hkStructureLayout &hkPlatformObjectWriter::getLayout() const {
    return m_copier->getLayoutOut();
}
