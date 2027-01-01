#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics2012/collide/agent3/machine/nn/hkplinkedcollidable.h"

extern const hkClass hkpLinkedCollidableClass;
extern const hkClass hkpCollidableClass;

const hkInternalClassMember hkpLinkedCollidable::Members[] = {
    {"collisionEntries", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpLinkedCollidable, m_collisionEntries), 0},
};

const hkClass hkpLinkedCollidableClass(
    "hkpLinkedCollidable",
    &hkpCollidableClass,
    sizeof(hkpLinkedCollidable),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLinkedCollidable::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpLinkedCollidable::staticClass() {
    return hkpLinkedCollidableClass;
}
