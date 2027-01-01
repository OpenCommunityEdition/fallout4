#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/util/hkdataobjecttonative.h"
#include "havok/common/serialize/util/hkserializemultimap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/packfile/hkpackfiledata.h"

class hkClass;
class hkClassNameRegistry;
class hkDataObject;
class hkObjectResource;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
struct hkDataObject_Handle;
struct hkResult;
template <class T, class U, class V> class hkPointerMap;
template <class T> struct hkMapOperations;

struct Copier {
    class TrackedData : public hkPackfileData {
    public:
        void stopTrackingAllocations();
    };
    struct LiveObjectInfo {
        LiveObjectInfo();
        hkVariant m_variant;  // 0x0
        int m_refCount;  // 0x10
        int m_size;  // 0x14
    };
    struct PointerPatch {
        void * m_addr;  // 0x0
        hkBool m_isVariant;  // 0x8
        hkBool m_isOwning;  // 0x9
    };
    typedef hkPointerMap<void *, int, hkContainerHeapAllocator> ReferenceCountFromObjectPointer;
    typedef hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> IndexMapType;
    typedef hkMap<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> LiveObjectInfoFromHandle;
    Copier(const hkClassNameRegistry *, unsigned int, unsigned int);
    ~Copier();
    unsigned int isReferencedObject(const hkClass &);
    void markAsDone(const hkDataObject_Handle &, hkVariant &, int);
    hkResult resolvePointer(const Copier::PointerPatch &, const hkDataObject_Handle &);
    void finishAndTrackObjectsInPackfile(hkPackfileData *);
    void finishAndRefcountLiveObjects(const hkTypeInfoRegistry *);
    void postFinishObjects();
    hkResult processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut &);
    hkVariant abortDeepCopy();
    hkVariant deepCopyToNative(const hkDataObject &);
    hkObjectResource * toObject(const hkDataObject &, const hkTypeInfoRegistry *);
    hkPackfileData * toPackfile(const hkDataObject &);
    hkArray<hkDataObject_Handle, hkContainerHeapAllocator> m_todos;  // 0x0
    hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> > m_pointerPatchesFromHandle;  // 0x10
    hkMap<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> m_liveInfoFromHandle;  // 0x38
    hkArray<hkDataObject_Handle, hkContainerHeapAllocator> m_copyStack;  // 0x48
    hkArray<hkVariant, hkContainerHeapAllocator> m_postFinishObjects;  // 0x58
    hkRefPtr<const hkClassNameRegistry> m_classReg;  // 0x68
    hkRefPtr<hkPackfileData> m_trackedData;  // 0x70
    unsigned int m_allocatedOnHeap;  // 0x78
    unsigned int m_destroyOnCopy;  // 0x7c
};

namespace `anonymous-namespace' {

struct TypeInfo {
    unsigned char m_type;  // 0x0
    unsigned char m_subType;  // 0x1
    unsigned char m_tupleSize;  // 0x2
    unsigned char _pad0;  // 0x3
};

}  // namespace `anonymous-namespace'
