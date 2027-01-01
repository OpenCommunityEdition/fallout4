#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/util/hkdataworldcloner.h"

hkDataWorldCloner::hkDataWorldCloner(hkDataWorld &arDataWorld, const hkDataWorld &arDataWorld2) : m_dstWorld(arDataWorld),
                                     m_srcWorld(arDataWorld2) {}
