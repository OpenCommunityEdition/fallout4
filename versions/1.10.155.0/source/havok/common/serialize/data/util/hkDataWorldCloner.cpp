#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/util/hkdataworldcloner.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkDataWorldCloner::hkDataWorldCloner(hkDataWorld &arDataWorld, const hkDataWorld &arDataWorld2) : m_dstWorld(arDataWorld),
                                     m_srcWorld(arDataWorld2) {}

void hkDataWorldCloner::copyObjectMembers(hkDataObject &dstObject, const hkDataObject &srcObject) {
    hkDataClass dstClass = dstObject.getClass();
    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos;
    hkDataClass srcClass = srcObject.getClass();
    getClassMemberInfos(minfos, dstClass, srcClass);
    for (int i = 0; i < minfos.getSize(); ++i)
        copyValue(dstObject, srcObject, minfos[i]);
}
