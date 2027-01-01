#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreeparser.h"
#include "havok/common/base/types/hkbasetypes.h"

hkTrackerTypeTreeNode::Type hkTrackerTypeTreeParser::_calcBuiltInType(const hkSubString &name) {
    int length = name.m_end - name.m_start;
    if (length > 0) {
        switch (*name.m_start) {
        case 'f':
            if (name == "float")
                return hkTrackerTypeTreeNode::TYPE_FLOAT32;
            break;
        case 'd':
            if (name == "double")
                return hkTrackerTypeTreeNode::TYPE_FLOAT64;
            break;
        case 's':
            if (name == "short")
                return hkTrackerTypeTreeNode::TYPE_INT16;
            break;
        case 'i':
            if (name == "int")
                return hkTrackerTypeTreeNode::TYPE_INT32;
            break;
        case 'l':
            if (name == "long")
                return hkTrackerTypeTreeNode::TYPE_INT32;
            break;
        case 'h':
            if (length < 2 || name.m_start[1] != 'k')
                break;
            if (name == "hkUint8")
                return hkTrackerTypeTreeNode::TYPE_UINT8;
            if (name == "hkInt8")
                return hkTrackerTypeTreeNode::TYPE_INT8;
            if (name == "hkUint16")
                return hkTrackerTypeTreeNode::TYPE_UINT16;
            if (name == "hkInt16")
                return hkTrackerTypeTreeNode::TYPE_INT16;
            if (name == "hkUint32")
                return hkTrackerTypeTreeNode::TYPE_UINT32;
            if (name == "hkInt32")
                return hkTrackerTypeTreeNode::TYPE_INT32;
            if (name == "hkUint64")
                return hkTrackerTypeTreeNode::TYPE_UINT64;
            if (name == "hkInt64")
                return hkTrackerTypeTreeNode::TYPE_INT64;
            if (name == "hkUlong")
                return hkTrackerTypeTreeNode::TYPE_UINT64;
            if (name == "hkLong")
                return hkTrackerTypeTreeNode::TYPE_INT64;
            if (name == "hkReal")
                return hkTrackerTypeTreeNode::TYPE_FLOAT32;
            if (name == "hkFloat32")
                return hkTrackerTypeTreeNode::TYPE_FLOAT32;
            if (name == "hkDouble64")
                return hkTrackerTypeTreeNode::TYPE_FLOAT64;
            break;
        case '_':
            if (name == "__int8")
                return hkTrackerTypeTreeNode::TYPE_INT8;
            if (name == "__int16")
                return hkTrackerTypeTreeNode::TYPE_INT16;
            if (name == "__int32")
                return hkTrackerTypeTreeNode::TYPE_INT32;
            if (name == "__int64")
                return hkTrackerTypeTreeNode::TYPE_INT64;
            if (name == "__uint8")
                return hkTrackerTypeTreeNode::TYPE_UINT8;
            if (name == "__uint16")
                return hkTrackerTypeTreeNode::TYPE_UINT16;
            if (name == "__uint32")
                return hkTrackerTypeTreeNode::TYPE_UINT32;
            if (name == "__uint64")
                return hkTrackerTypeTreeNode::TYPE_UINT64;
            break;
        case 'c':
            if (name == "char")
                return hkTrackerTypeTreeNode::TYPE_INT8;
            break;
        case 'v':
            if (name == "void")
                return hkTrackerTypeTreeNode::TYPE_VOID;
            break;
        case 'b':
            if (name == "bool")
                return hkTrackerTypeTreeNode::TYPE_BOOL;
            break;
        }
    }
    return hkTrackerTypeTreeNode::TYPE_UNKNOWN;
}
