#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilewriter.local.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace {

const char *nameFromType(hkTypeManager::Type *type) {
    switch (type->getSubType()) {
    case hkTypeManager::SUB_TYPE_VOID:
        return "void";
    case hkTypeManager::SUB_TYPE_BYTE:
        return "byte";
    case hkTypeManager::SUB_TYPE_INT:
        return "int";
    case hkTypeManager::SUB_TYPE_REAL:
        return "real";
    case hkTypeManager::SUB_TYPE_CSTRING:
        return "string";
    case hkTypeManager::SUB_TYPE_POINTER:
        return "ref";
    case hkTypeManager::SUB_TYPE_CLASS:
        return "struct";
    case hkTypeManager::SUB_TYPE_TUPLE:
        if (type->getParent()->getSubType() != hkTypeManager::SUB_TYPE_REAL)
            return 0;
        switch (type->getTupleSize()) {
        case 4:
            return "vec4";
        case 8:
            return "vec8";
        case 12:
            return "vec12";
        case 16:
            return "vec16";
        default:
            return 0;
        }
    default:
        return 0;
    }
}

const char *Indenter::get() const {
    return &m_array[0];
}

unsigned int HandleOps::equal(const hkDataObject_Handle &arDataObject_Handle, const hkDataObject_Handle &arDataObject_Handle2) {
    if (arDataObject_Handle.p0 == arDataObject_Handle2.p0 && arDataObject_Handle.p1 == arDataObject_Handle2.p1)
        return 1;
    return 0;
}

}  // namespace

void SeenObjects::scanObjectMembers(const hkDataObject &obj) {
    for (int it = obj.getMemberIterator(); obj.isValid(it); it = obj.getNextMember(it)) {
        hkDataObject_Value val = obj.getMemberValue(it);
        hkTypeManager::Type *t = val.getType();
        if (t->findTerminal()->getSubType() == hkTypeManager::SUB_TYPE_CLASS) {
            switch (t->getSubType()) {
            case hkTypeManager::SUB_TYPE_ARRAY:
            case hkTypeManager::SUB_TYPE_TUPLE: {
                hkTypeManager::Type *elem = t->getParent();
                if (elem->getSubType() == hkTypeManager::SUB_TYPE_POINTER
                    && elem->getParent()->getSubType() == hkTypeManager::SUB_TYPE_CLASS) {
                    hkDataArray arr(val.m_impl->asArray(val.m_handle));
                    int n = arr.getSize();
                    for (int i = 0; i < n; ++i) {
                        hkDataObject elemObj(arr.getImplementation()->asObject(i));
                        scanObject(elemObj);
                    }
                } else if (elem->getSubType() == hkTypeManager::SUB_TYPE_CLASS) {
                    hkDataArray kDataArray(val.m_impl->asArray(val.m_handle));
                    int iValue = kDataArray.getSize();
                    for (int j = 0; j < iValue; ++j) {
                        hkDataObject kDataObject(kDataArray.getImplementation()->asObject(j));
                        scanObjectMembers(kDataObject);
                    }
                }
                break;
            }
            case hkTypeManager::SUB_TYPE_POINTER: {
                hkDataObject subObj(val.m_impl->asObject(val.m_handle));
                scanObject(subObj);
                break;
            }
            case hkTypeManager::SUB_TYPE_CLASS: {
                hkDataObject otherSubObj(val.m_impl->asObject(val.m_handle));
                scanObjectMembers(otherSubObj);
                break;
            }
            }
        }
    }
}

namespace {

const hkArray<hkDataClass, hkContainerHeapAllocator> &SeenObjects::getClasses() const {
    return m_classes;
}

const hkArray<hkDataObject_Handle, hkContainerHeapAllocator> &SeenObjects::getObjects() const {
    return m_objects;
}

}  // namespace
