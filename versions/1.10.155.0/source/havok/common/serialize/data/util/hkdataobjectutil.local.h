#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/serialize/data/util/hkdataobjecttonative.h"
#include "havok/common/serialize/packfile/hkpackfiledata.h"
#include "havok/common/serialize/util/hkserializemultimap.h"

class hkClass;
class hkClassNameRegistry;
class hkDataObject;
class hkObjectResource;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
struct hkDataObject_Handle;
struct hkResult;
template <class KEY, class VAL, class Allocator> class hkPointerMap;
template <class KEY> struct hkMapOperations;

struct Copier {
    class TrackedData : public hkPackfileData {
    public:
        void stopTrackingAllocations();
    };
    struct LiveObjectInfo {
        LiveObjectInfo();
        hkVariant m_variant;
        int m_refCount;
        int m_size;
    };
    struct PointerPatch {
        void *m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
    typedef hkPointerMap<void *, int, hkContainerHeapAllocator> ReferenceCountFromObjectPointer;
    typedef hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> IndexMapType;
    typedef hkMap<hkDataObject_Handle, LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> LiveObjectInfoFromHandle;
    Copier(const hkClassNameRegistry *, unsigned int, unsigned int);
    ~Copier();
    unsigned int isReferencedObject(const hkClass &);
    void markAsDone(const hkDataObject_Handle &, hkVariant &, int);
    hkResult resolvePointer(const PointerPatch &, const hkDataObject_Handle &);
    void finishAndTrackObjectsInPackfile(hkPackfileData *);
    void finishAndRefcountLiveObjects(const hkTypeInfoRegistry *);
    void postFinishObjects();
    hkResult processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut &);
    hkVariant abortDeepCopy();
    hkVariant deepCopyToNative(const hkDataObject &);
    hkObjectResource *toObject(const hkDataObject &, const hkTypeInfoRegistry *);
    hkPackfileData *toPackfile(const hkDataObject &);
    hkArray<hkDataObject_Handle, hkContainerHeapAllocator> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> > m_pointerPatchesFromHandle;
    hkMap<hkDataObject_Handle, LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle, hkContainerHeapAllocator> m_copyStack;
    hkArray<hkVariant, hkContainerHeapAllocator> m_postFinishObjects;
    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    unsigned int m_allocatedOnHeap;
    unsigned int m_destroyOnCopy;
};

namespace  {

struct TypeInfo {
    unsigned char m_type;
    unsigned char m_subType;
    unsigned char m_tupleSize;
    unsigned char _pad0;
};

}  // namespace
