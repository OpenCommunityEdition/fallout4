#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/world/hknpworldcinfo.h"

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
    HK_DECLARE_CLASS_ALLOCATOR(hknpWorldSnapshot);
    static const hkClass &staticClass();
    hknpWorldSnapshot(hkFinishLoadedObjectFlag);
    hknpWorldSnapshot(const hknpWorld &);
    virtual ~hknpWorldSnapshot();
    hkResult save(hkStreamWriter *, hkSerializeUtil::SaveOptions) const;
    hkResult save(const char *) const;
    const hknpWorldCinfo &getWorldCinfo() const;
    hknpWorld *createWorld(const hknpWorldCinfo &) const;
    static const hkInternalClassMember Members[];
protected:
    hknpWorldCinfo m_worldCinfo;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraints;
};
