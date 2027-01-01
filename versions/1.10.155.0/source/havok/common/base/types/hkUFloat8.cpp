#include "havok/common/base/types/hkufloat8.h"

extern const unsigned short encodedFloats[256];

unsigned short hkUFloat8::getEncodedFloat(unsigned char aucValue) {
    return encodedFloats[aucValue];
}
