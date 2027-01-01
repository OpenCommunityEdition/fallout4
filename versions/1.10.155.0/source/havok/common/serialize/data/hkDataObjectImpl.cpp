#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

struct _hkDataObject_MemberHandle;

void hkDataObjectImpl::assignValueImpl(hkDataObjectImpl *dstObj, const _hkDataObject_MemberHandle *handle,
    const hkDataObject_Value &valueIn) {
    hkTypeManager::Type *type = valueIn.getType();
    switch (type->getSubType()) {
    case hkTypeManager::SUB_TYPE_CLASS:
    case hkTypeManager::SUB_TYPE_POINTER:
        dstObj->assign(handle, const_cast<hkDataObjectImpl *>(valueIn.asObject().getImplementation()));
        break;
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        dstObj->assign(handle, valueIn.asInt());
        break;
    case hkTypeManager::SUB_TYPE_REAL:
        dstObj->assign(handle, valueIn.asReal());
        break;
    case hkTypeManager::SUB_TYPE_TUPLE:
        if (type->getParent()->isReal()) {
            int numReals = type->getTupleSize();
            dstObj->assign(handle, valueIn.asVec(numReals), numReals);
        }
        break;
    case hkTypeManager::SUB_TYPE_CSTRING:
        dstObj->assign(handle, valueIn.asString());
        break;
    case hkTypeManager::SUB_TYPE_ARRAY:
    default:
        break;
    }
}
