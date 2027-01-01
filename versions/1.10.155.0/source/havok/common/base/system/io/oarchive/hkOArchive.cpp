#include "havok/common/base/system/io/oarchive/hkoarchive.h"

void hkOArchive::writeArray8(const signed char *apValue, int aiValue) {
    writeArrayGeneric(apValue, 1, aiValue);
}

void hkOArchive::writeArray8u(const unsigned char *apValue, int aiValue) {
    writeArrayGeneric(apValue, 1, aiValue);
}

void hkOArchive::writeArray16(const short *apValue, int aiValue) {
    writeArrayGeneric(apValue, 2, aiValue);
}

void hkOArchive::writeArrayDouble64(const double *apValue, int aiValue) {
    writeArrayGeneric(apValue, 8, aiValue);
}
