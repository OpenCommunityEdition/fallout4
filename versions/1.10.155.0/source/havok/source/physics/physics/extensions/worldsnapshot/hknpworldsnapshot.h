#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStreamWriter;
class hkStringPtr;
class hknpBody;
class hknpConstraintCinfo;
class hknpMotion;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
namespace hkSerializeUtil { struct SaveOptions; }

class hknpWorldSnapshot : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpWorldSnapshot(hkFinishLoadedObjectFlag);
    hknpWorldSnapshot(const hknpWorld &);
    virtual ~hknpWorldSnapshot();
    hkResult save(hkStreamWriter *, hkSerializeUtil::SaveOptions) const;
    hkResult save(const char *) const;
    const hknpWorldCinfo & getWorldCinfo() const;
    hknpWorld * createWorld(const hknpWorldCinfo &) const;
    static const hkInternalClassMember Members[0];
protected:
    hknpWorldCinfo m_worldCinfo;  // 0x10
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;  // 0x110
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;  // 0x120
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;  // 0x130
    hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraints;  // 0x140
};
