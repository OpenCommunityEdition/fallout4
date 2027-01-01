#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hknpDestructionShapeProperties : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpDestructionShapeProperties);
    static const hkClass &staticClass();
    hknpDestructionShapeProperties(hkFinishLoadedObjectFlag);
    hknpDestructionShapeProperties();
    virtual ~hknpDestructionShapeProperties();
    static const hkInternalClassMember Members[];
    hkTransformf m_worldFromShape;
    hkBool m_isHierarchicalCompound;
    hkBool m_hasDestructionShapes;
};
