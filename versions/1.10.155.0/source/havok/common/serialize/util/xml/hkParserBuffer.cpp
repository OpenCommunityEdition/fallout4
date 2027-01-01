#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/util/xml/hkparserbuffer.h"

namespace hkString { int strLen(const char *); }

hkBool hkParserBuffer::match(const char *apString) {
    return match(apString, hkString::strLen(apString));
}
