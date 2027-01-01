#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkAlignSceneToNodeOptions : public hkReferencedObject {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkAlignSceneToNodeOptions);
    hkAlignSceneToNodeOptions(hkFinishLoadedObjectFlag);
    hkAlignSceneToNodeOptions();
    void setNodeName(const char *);
    const hkStringPtr &getNodeName();
    static const hkInternalClassMember Members[];
    hkBool m_invert;
    hkBool m_transformPositionX;
    hkBool m_transformPositionY;
    hkBool m_transformPositionZ;
    hkBool m_transformRotation;
    hkBool m_transformScale;
    hkBool m_transformSkew;
    int m_keyframe;
private:
    hkStringPtr m_nodeName;
};
