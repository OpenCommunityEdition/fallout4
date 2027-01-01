#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/serialize/platform/hkplatformobjectwriter.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/common/visualize/serialize/hkobjectserialize.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int hkObjectSerialize::writeObject(hkDisplaySerializeOStream *s, unsigned char preObjectToken, const void *data, const hkClass &klass,
    bool writePacketSize, bool recur, bool writeClass, const hkVtableClassRegistry *classRegistry, hkPlatformObjectWriter::Cache *cache,
    hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> flags) {
    hkPointerMap<const void *, const hkClass *, hkContainerHeapAllocator> writtenObjects;
    return writeObject(s, preObjectToken, data, klass, writtenObjects, writePacketSize, recur, writeClass, classRegistry, cache, flags);
}
