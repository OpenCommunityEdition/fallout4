#pragma once
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hksignalslots.hxx"
#include "havok/physics/physics/dynamics/motion/hknpmotionproperties.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpWorld;
struct hkInternalClassMember;
struct hknpMotionPropertiesId;

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    struct MotionPropertiesAddedSignal : public hkSignal1<hknpMotionPropertiesId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MotionPropertiesAddedSignal);
        MotionPropertiesAddedSignal(const MotionPropertiesAddedSignal &);
        MotionPropertiesAddedSignal() : hkSignal1<hknpMotionPropertiesId>("MotionPropertiesAddedSignal") {}
    };
    struct MotionPropertiesModifiedSignal : public hkSignal1<hknpMotionPropertiesId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MotionPropertiesModifiedSignal);
        MotionPropertiesModifiedSignal(const MotionPropertiesModifiedSignal &);
        MotionPropertiesModifiedSignal() : hkSignal1<hknpMotionPropertiesId>("MotionPropertiesModifiedSignal") {}
    };
    struct MotionPropertiesRemovedSignal : public hkSignal1<hknpMotionPropertiesId> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MotionPropertiesRemovedSignal);
        MotionPropertiesRemovedSignal(const MotionPropertiesRemovedSignal &);
        MotionPropertiesRemovedSignal() : hkSignal1<hknpMotionPropertiesId>("MotionPropertiesRemovedSignal") {}
    };
    typedef hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations> FreeListArray;
    HK_DECLARE_CLASS_ALLOCATOR(hknpMotionPropertiesLibrary);
    static const hkClass &staticClass();
    hknpMotionPropertiesLibrary(hkFinishLoadedObjectFlag);
    hknpMotionPropertiesLibrary(int);
    void initialize(const hknpWorld *);
    hknpMotionPropertiesId addEntry(const hknpMotionProperties &);
    const hknpMotionProperties &getEntry(hknpMotionPropertiesId id) const;
    void updateEntry(hknpMotionPropertiesId, const hknpMotionProperties &);
    void removeEntry(hknpMotionPropertiesId);
    void removeUnusedEntries(const hknpWorld *, int);
    const hknpMotionProperties *getBuffer() const;
    int getCapacity() const;
    hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::Iterator getIterator() const;
    static const hkInternalClassMember Members[];
    MotionPropertiesAddedSignal m_entryAddedSignal;
    MotionPropertiesModifiedSignal m_entryModifiedSignal;
    MotionPropertiesRemovedSignal m_entryRemovedSignal;
protected:
    hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations> m_entries;
};

#include "havok/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.inl"
