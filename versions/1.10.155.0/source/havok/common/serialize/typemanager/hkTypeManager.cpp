#include <intrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/serialize/typemanager/hktypemanager.h"

int hkTypeManager::Type::getTupleSize() const {
    if (m_subType == hkTypeManager::SUB_TYPE_TUPLE)
        return m_extra.m_size;
    return -1;
}

const char *hkTypeManager::Type::getTypeName() const {
    if (m_subType == hkTypeManager::SUB_TYPE_CLASS)
        return m_extra.m_name;
    return 0;
}

unsigned int hkTypeManager::Type::_calcHash(const hkTypeManager::Type *node) {
    unsigned int hash = 0;
    do {
        hash = _rotl(hash, 1);
        SubType kind = node->m_subType;
        hash ^= kind * -1640531535;
        switch (kind) {
        case SUB_TYPE_CLASS:
            hash ^= static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(node));
            break;
        case SUB_TYPE_TUPLE:
            hash ^= node->m_extra.m_size;
            break;
        }
        node = node->m_parent;
    } while (node);
    return hash;
}

unsigned int hkTypeManager::Type::calcHash() const {
    unsigned int ui_calcHash = _calcHash(this);
    return ui_calcHash == 0xFFFFFFFF ? 0x7AF1F32A : ui_calcHash;
}

hkTypeManager::Type *hkTypeManager::Type::findTerminal() {
    Type *terminal = this;
    for (Type *parent = m_parent; parent; parent = parent->m_parent)
        terminal = parent;
    return terminal;
}

void hkTypeManager::Type::asText(const hkTypeManager::Type *node, hkOstream &builder) {
    if (!node)
        return;
    do {
        switch (node->m_subType) {
        case SUB_TYPE_INVALID:
            builder << "!";
            break;
        case SUB_TYPE_VOID:
            builder << "void";
            break;
        case SUB_TYPE_BYTE:
            builder << "byte";
            break;
        case SUB_TYPE_REAL:
            builder << "real";
            break;
        case SUB_TYPE_INT:
            builder << "int";
            break;
        case SUB_TYPE_CSTRING:
            builder << "cstring";
            break;
        case SUB_TYPE_CLASS: {
            const char *name = const_cast<Type *>(node)->getTypeName();
            if (name) {
                name = const_cast<Type *>(node)->getTypeName();
                builder << "class " << name;
            } else {
                builder << "homogeneous/variant class";
            }
            break;
        }
        case SUB_TYPE_POINTER:
            builder << "*";
            break;
        case SUB_TYPE_ARRAY:
            builder << "[]";
            break;
        case SUB_TYPE_TUPLE:
            builder << "{" << node->m_extra.m_size << "}";
            break;
        }
        node = node->m_parent;
    } while (node);
}

void hkTypeManager::Type::asText(hkOstream &arOstream) const {
    asText(this, arOstream);
}

hkStringPtr hkTypeManager::Type::asString() const {
    hkArray<char, hkContainerHeapAllocator> buf;
    hkOstream stream(buf);
    asText(stream);
    buf.pushBack('\0');
    return hkStringPtr(buf.begin());
}

hkBool hkTypeManager::Type::isEqual(const hkTypeManager::Type *apType) const {
    if (apType == this)
        return hkBool(true);
    return _isEqual(this, apType);
}

hkTypeManager::Type *hkTypeManager::getClass(const char *apArg2) const {
    return m_classMap.getWithDefault(apArg2, 0);
}

hkTypeManager::Type *hkTypeManager::replaceParent(hkTypeManager::Type *apType, hkTypeManager::Type *apType2) {
    if (apType->getParent() == apType2)
        return apType;
    switch (apType->getSubType()) {
    case SUB_TYPE_TUPLE:
        return makeTuple(apType2, apType->getTupleSize());
    case SUB_TYPE_ARRAY:
        return makeArray(apType2);
    case SUB_TYPE_POINTER:
        return makePointer(apType2);
    }
    return 0;
}

hkTypeManager::Type *hkTypeManager::makeArray(hkTypeManager::SubType aeSubType) {
    if (!m_builtInTypes[aeSubType])
        return 0;
    return makeArray(m_builtInTypes[aeSubType]);
}

hkTypeManager::Type *hkTypeManager::getClassPointer(const char *apString) {
    return makePointer(addClass(apString));
}

hkTypeManager::Type *hkTypeManager::getType(hkLegacyType::Type legacyType, const char *className, int tupleSize) {
    Type *type = 0;
    switch (legacyType & 0xF) {
    case 0:
        type = m_builtInTypes[1];
        break;
    case 1:
        type = m_builtInTypes[2];
        break;
    case 2:
        type = m_builtInTypes[4];
        break;
    case 3:
        type = m_builtInTypes[3];
        break;
    case 10:
        type = m_builtInTypes[5];
        break;
    case 4:
        type = makeTuple(m_builtInTypes[3], 4);
        break;
    case 5:
        type = makeTuple(m_builtInTypes[3], 8);
        break;
    case 6:
        type = makeTuple(m_builtInTypes[3], 12);
        break;
    case 7:
        type = makeTuple(m_builtInTypes[3], 16);
        break;
    case 8:
        if (className)
            type = makePointer(addClass(className));
        else
            type = makePointer(m_homogenousClass);
        break;
    case 9:
        type = className ? addClass(className) : m_homogenousClass;
        break;
    default:
        return 0;
    }
    if (type) {
        if (legacyType & 0x10)
            return makeArray(type);
        if (legacyType & 0x20)
            return makeTuple(type, tupleSize);
        return type;
    }
    return 0;
}

hkLegacyType::Type hkTypeManager::getTerminalLegacyType(hkTypeManager::Type *type, const char **classNameOut) {
    *classNameOut = 0;
    switch (type->getSubType()) {
    case SUB_TYPE_VOID:
    case SUB_TYPE_ARRAY:
        return hkLegacyType::TYPE_VOID;
    case SUB_TYPE_BYTE:
        return hkLegacyType::TYPE_BYTE;
    case SUB_TYPE_INT:
        return hkLegacyType::TYPE_INT;
    case SUB_TYPE_REAL:
        return hkLegacyType::TYPE_REAL;
    case SUB_TYPE_CSTRING:
        return hkLegacyType::TYPE_CSTRING;
    case SUB_TYPE_CLASS:
        *classNameOut = type->getTypeName();
        return hkLegacyType::TYPE_STRUCT;
    case SUB_TYPE_POINTER:
        if (type->getParent()->getSubType() != SUB_TYPE_CLASS)
            break;
        *classNameOut = type->getParent()->getTypeName();
        return hkLegacyType::TYPE_OBJECT;
    case SUB_TYPE_TUPLE:
        if (type->getParent()->getSubType() != SUB_TYPE_REAL)
            break;
        switch (type->getTupleSize()) {
        case 4:
            return hkLegacyType::TYPE_VEC_4;
        case 8:
            return hkLegacyType::TYPE_VEC_8;
        case 12:
            return hkLegacyType::TYPE_VEC_12;
        case 16:
            return hkLegacyType::TYPE_VEC_16;
        }
        break;
    }
    return hkLegacyType::TYPE_VOID;
}
