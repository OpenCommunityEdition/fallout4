#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/dynamics/phantom/hkpphantom.h"

extern const hkClass hkpPhantomClass;
extern const hkClass hkpWorldObjectClass;

const hkInternalClassMember hkpPhantom::Members[] = {
    {"overlapListeners", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpPhantom, m_overlapListeners), 0},
    {"phantomListeners", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpPhantom, m_phantomListeners), 0},
};

const hkClass hkpPhantomClass(
    "hkpPhantom",
    &hkpWorldObjectClass,
    sizeof(hkpPhantom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPhantom::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpPhantom::staticClass() {
    return hkpPhantomClass;
}
