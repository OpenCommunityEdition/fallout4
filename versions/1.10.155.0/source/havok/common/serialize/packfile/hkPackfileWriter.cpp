#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"

namespace hkString { int snprintf(char *, int, const char *, ...); }

void hkPackfileWriter::addSection(const char *apString) {
    sectionTagToIndex(apString);
}

void hkPackfileWriter::getCurrentVersion(char *apString, int aiValue) {
    hkString::snprintf(apString, aiValue, "%s", "hk_2014.1.0-r1");
}
