#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hclBufferUsageTracker;
class hclClothInstance;
class hclSimClothInstance;
class hclTransformSetUsageTracker;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hclConstraintSet : public hkReferencedObject {
public:
    enum MaxConstraintSetSize {
        MAX_CONSTRAINT_SET_SIZE = 128,
    };
    class PreserveVelocityFunctor {
    public:
        PreserveVelocityFunctor(hkVector4f &, const hkVector4f &);
        void updateVelocity(const hkVector4f &);
        hkVector4f m_origVel;  // 0x0
        hkVector4f & m_prevPos;  // 0x10
    };
    class EmptyFunctor {
    public:
        EmptyFunctor(hkVector4f &, const hkVector4f &);
        void updateVelocity(const hkVector4f &) {}
    };
    virtual hkReferencedObject * createInstanceData(const hclSimClothInstance *) const;
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hclConstraintSet);
    static const hkClass & staticClass();
    hclConstraintSet(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag) {}
    hclConstraintSet(hclConstraintSetType type);
    virtual ~hclConstraintSet();
    hclConstraintSetType getType() const { return m_type; }
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
protected:
    hkEnum<hclConstraintSetType, unsigned int> m_type;  // 0x18
};
