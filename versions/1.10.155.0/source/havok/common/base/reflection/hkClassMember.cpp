#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkBool hkClassMember::isNotOwner() const {
    return hkBool((m_flags.get() & 0x200) ? true : false);
}
