#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxSpline : public hkReferencedObject {
public:
    enum ControlType {
        BEZIER_SMOOTH,
        BEZIER_CORNER,
        LINEAR,
        CUSTOM,
    };
    struct ControlPoint {
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        hkVector4f m_position;
        hkVector4f m_tangentIn;
        hkVector4f m_tangentOut;
        hkEnum<ControlType, unsigned char> m_inType;
        hkEnum<ControlType, unsigned char> m_outType;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxSpline);
    static const hkClass &staticClass();
    hkxSpline(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_controlPoints(flag) {}
    hkxSpline();
    void evaluateHermite(int, float, hkVector4f &);
    void evaluateByType(int, float, hkVector4f &);
    int getNumSections() const;
    static const hkInternalClassMember Members[];
    hkArray<ControlPoint, hkContainerHeapAllocator> m_controlPoints;
    hkBool m_isClosed;
};
