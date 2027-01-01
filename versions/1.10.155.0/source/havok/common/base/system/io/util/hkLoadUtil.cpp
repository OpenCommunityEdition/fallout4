#include "havok/common/base/system/io/util/hkloadutil.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkLoadUtil::hkLoadUtil(const char *apString) : m_fileName(apString) {
    m_reader = 0;
}

hkLoadUtil::~hkLoadUtil() {}
