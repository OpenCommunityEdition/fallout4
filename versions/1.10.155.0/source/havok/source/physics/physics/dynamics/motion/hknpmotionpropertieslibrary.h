#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpWorld;
struct hkInternalClassMember;
struct hknpMotionPropertiesId;

class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
    struct MotionPropertiesAddedSignal : public hkSignal1<hknpMotionPropertiesId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionPropertiesAddedSignal(const hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal &);
        MotionPropertiesAddedSignal();
    };
    struct MotionPropertiesModifiedSignal : public hkSignal1<hknpMotionPropertiesId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionPropertiesModifiedSignal(const hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal &);
        MotionPropertiesModifiedSignal();
    };
    struct MotionPropertiesRemovedSignal : public hkSignal1<hknpMotionPropertiesId> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionPropertiesRemovedSignal(const hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal &);
        MotionPropertiesRemovedSignal();
    };
    typedef hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations> FreeListArray;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMotionPropertiesLibrary(hkFinishLoadedObjectFlag);
    hknpMotionPropertiesLibrary(int);
    void initialize(const hknpWorld *);
    hknpMotionPropertiesId addEntry(const hknpMotionProperties &);
    const hknpMotionProperties & getEntry(hknpMotionPropertiesId id) const;
    void updateEntry(hknpMotionPropertiesId, const hknpMotionProperties &);
    void removeEntry(hknpMotionPropertiesId);
    void removeUnusedEntries(const hknpWorld *, int);
    const hknpMotionProperties * getBuffer() const;
    int getCapacity() const;
    hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::Iterator getIterator() const;
    static const hkInternalClassMember Members[0];
    hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal m_entryAddedSignal;  // 0x10
    hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal m_entryModifiedSignal;  // 0x18
    hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal m_entryRemovedSignal;  // 0x20
protected:
    hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations> m_entries;  // 0x28
};
