#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

hkResult hkStreamWriter::seek(int aiValue, hkStreamWriter::SeekWhence aeSeekWhence) {
    return hkResult(HK_FAILURE);
}

int hkStreamWriter::tell() const {
    return -1;
}
