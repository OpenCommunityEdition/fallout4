#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hknpDestructionShapeProperties : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpDestructionShapeProperties(hkFinishLoadedObjectFlag);
    hknpDestructionShapeProperties();
    virtual ~hknpDestructionShapeProperties();
    static const hkInternalClassMember Members[0];
    hkTransformf m_worldFromShape;  // 0x10
    hkBool m_isHierarchicalCompound;  // 0x50
    hkBool m_hasDestructionShapes;  // 0x51
};
