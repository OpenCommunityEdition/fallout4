#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilecommon.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilereader.h"
#include "havok/common/serialize/tagfile/hktagfilereader.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilereader.local.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkBinaryTagfileReader::hkBinaryTagfileReader() {}

hkDataObject hkBinaryTagfileReader::load(hkStreamReader *apStreamReader, hkDataWorld &arDataWorld) {
    Reader kReader(apStreamReader, &arDataWorld);
    return kReader.readObjectTree();
}

hkResult hkBinaryTagfileReader::readHeader(hkStreamReader *apStreamReader, hkBinaryTagfile::Header &arHeader) {
    Reader kReader(apStreamReader, 0);
    return kReader.readHeader(arHeader);
}
