#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/common/visualize/hkprocess.h"

class hkAabb;
class hkCriticalSection;
class hkDisplayGeometry;
class hkDisplayGeometryBuilder;
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkMatrix4f;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T> class hkArrayBase;

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    struct UnbuiltGeometryInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UnbuiltGeometryInfo);
        unsigned __int64 m_hash;
        const hkReferencedObject *m_source;
        hkDisplayGeometryBuilder *m_builder;
    };
    typedef hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> HashCountMap;
    HK_DECLARE_CLASS_ALLOCATOR(hkServerDebugDisplayHandler);
    hkServerDebugDisplayHandler(hkDisplaySerializeOStream *, hkDisplaySerializeIStream *);
    virtual ~hkServerDebugDisplayHandler();
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned __int64, int, unsigned __int64, hkGeometry::GeometryType);
    virtual hkResult addGeometryInstance(unsigned __int64, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    virtual hkResult setGeometryPickable(hkBool, unsigned __int64, int);
    virtual hkResult setGeometryVisibility(int, bool, unsigned __int64, int) { return hkResult(HK_FAILURE); }
    virtual hkResult setGeometryColor(unsigned int, unsigned __int64, int);
    virtual hkResult setGeometryTransparency(float, unsigned __int64, int);
    virtual hkResult updateGeometry(const hkMatrix4f &, unsigned __int64, int);
    virtual hkResult updateGeometry(const hkTransformf &, unsigned __int64, int);
    virtual hkResult updateGeometries(const hkTransformf *, const unsigned __int64 *, int, int);
    virtual hkResult updateGeometryVerts(unsigned __int64, const hkArray<hkVector4f, hkContainerHeapAllocator> &, int);
    virtual hkResult skinGeometry(unsigned __int64 *, int, const hkMatrix4f *, int, const hkMatrix4f &, int);
    virtual hkResult removeGeometry(unsigned __int64, int, unsigned __int64);
    virtual hkResult updateCamera(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, float, const char *);
    virtual hkResult displayPoint(const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayLine(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayText(const char *, unsigned int, int, int);
    virtual hkResult display3dText(const char *, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayPoint2d(const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayLine2d(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayTriangle2d(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayText2d(const char *, const hkVector4f &, float, unsigned int, int, int);
    virtual hkResult displayAnnotation(const char *, int, int);
    virtual hkResult displayBone(const hkVector4f &, const hkVector4f &, const hkQuaternionf &, unsigned int, int);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, unsigned int, int, int);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned int, int, int);
    virtual hkResult sendMemStatsDump(const char *, int);
    virtual hkResult holdImmediate();
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual int getProcessTag() { return -1; }
    virtual void step(float);
protected:
    void sendGeometryData(const hkArrayBase<hkDisplayGeometry *> &);
public:
    virtual hkResult addGeometryLazily(const hkReferencedObject *, hkDisplayGeometryBuilder *, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    virtual hkBool doesSupportHashes() const;
    virtual hkResult addGeometryHash(const hkReferencedObject *, hkDisplayGeometryBuilder *, const unsigned __int64 &, const hkAabb &, unsigned int, const hkTransformf &, unsigned __int64, int);
protected:
    hkResult addGeometryPart(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned __int64, int, unsigned __int64, hkBool);
    hkResult addGeometryInParts(const hkReferencedObject *, hkDisplayGeometryBuilder *, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    void processGeometryWithHashRequested(const unsigned __int64 &);
    void processGeometryWithHashNotRequested(const unsigned __int64 &);
    void buildAndSendGeometries();
    hkResult useGeometryForHash(const hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &, const unsigned __int64 &, hkBool);
    int findIndexForGeometryAwaitingRequest(const unsigned __int64 &) const;
    void addUseOfSourceAndGeometry(const hkReferencedObject *, const hkDisplayGeometryBuilder *);
    void removeUseOfSourceAndGeometry(const hkReferencedObject *, const hkDisplayGeometryBuilder *);
    hkCriticalSection *m_outstreamLock;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingRequests;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;
    hkReferencedObject *m_continueData;
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_hashCountMap;
    int m_simpleShapesPerPart;
    int m_simpleShapesPerFrame;
    hkBool m_sendHashes;
};
