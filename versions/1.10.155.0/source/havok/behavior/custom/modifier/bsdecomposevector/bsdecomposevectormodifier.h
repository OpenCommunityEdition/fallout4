#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSDecomposeVectorModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSDecomposeVectorModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSDecomposeVectorModifier(const BSDecomposeVectorModifier &);
public:
    BSDecomposeVectorModifier(hkFinishLoadedObjectFlag);
    BSDecomposeVectorModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void update(const hkbContext &, float);
    static const hkInternalClassMember Members[0];
    hkVector4f m_vector;  // 0x60
    float m_x;  // 0x70
    float m_y;  // 0x74
    float m_z;  // 0x78
    float m_w;  // 0x7c
};
