#include "havok/common/base/system/io/oarchive/hkoarchive.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

hkOArchive::~hkOArchive() {}

void hkOArchive::writeArray8(const signed char *apValue, int aiValue) {
    writeArrayGeneric(apValue, 1, aiValue);
}

void hkOArchive::writeArray8u(const unsigned char *apValue, int aiValue) {
    writeArrayGeneric(apValue, 1, aiValue);
}

void hkOArchive::writeArray16(const short *apValue, int aiValue) {
    writeArrayGeneric(apValue, 2, aiValue);
}

void hkOArchive::writeArray16u(const unsigned short *apValue, int aiValue) {
    writeArrayGeneric(apValue, 2, aiValue);
}

void hkOArchive::writeArray32(const int *apValue, int aiValue) {
    writeArrayGeneric(apValue, 4, aiValue);
}

void hkOArchive::writeArray32u(const unsigned int *apValue, int aiValue) {
    writeArrayGeneric(apValue, 4, aiValue);
}

void hkOArchive::writeArray64(const __int64 *apValue, int aiValue) {
    writeArrayGeneric(apValue, 8, aiValue);
}

void hkOArchive::writeArray64u(const unsigned __int64 *apValue, int aiValue) {
    writeArrayGeneric(apValue, 8, aiValue);
}

void hkOArchive::writeArrayFloat32(const float *apValue, int aiValue) {
    writeArrayGeneric(apValue, 4, aiValue);
}

void hkOArchive::writeArrayDouble64(const double *apValue, int aiValue) {
    writeArrayGeneric(apValue, 8, aiValue);
}

int hkOArchive::writeRaw(const void *apBuffer, int aiValue) {
    return m_writer->write(apBuffer, aiValue);
}

void hkOArchive::setByteSwap(hkBool aBool) {
    m_byteSwap = aBool;
}

hkBool hkOArchive::getByteSwap() const {
    return m_byteSwap;
}

hkBool hkOArchive::isOk() const {
    return m_writer->isOk();
}

hkStreamWriter *hkOArchive::getStreamWriter() {
    return m_writer;
}
