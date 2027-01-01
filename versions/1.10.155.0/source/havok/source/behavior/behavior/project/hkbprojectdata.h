#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbProjectStringData;
struct hkInternalClassMember;

class hkbProjectData : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbProjectData);
    static const hkClass & staticClass();
    hkbProjectData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_stringData(flag) {}
    hkbProjectData();
    const hkbProjectStringData * getStringData() const;
    void setStringData(hkbProjectStringData *);
    static const hkInternalClassMember Members[0];
    hkVector4f m_worldUpWS;  // 0x10
    hkRefPtr<hkbProjectStringData> m_stringData;  // 0x20
    hkEnum<hkbTransitionEffect::EventMode, signed char> m_defaultEventMode;  // 0x28
};
