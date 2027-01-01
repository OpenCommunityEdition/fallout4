#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned __int64 m_hash;  // 0x0
        const hkReferencedObject * m_source;  // 0x8
        hkDisplayGeometryBuilder * m_builder;  // 0x10
    };
    typedef hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> HashCountMap;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkServerDebugDisplayHandler(hkDisplaySerializeOStream *, hkDisplaySerializeIStream *);
    virtual ~hkServerDebugDisplayHandler();
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned __int64, int, unsigned __int64, hkGeometry::GeometryType);
    virtual hkResult addGeometryInstance(unsigned __int64, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    virtual hkResult setGeometryPickable(hkBool, unsigned __int64, int);
    virtual hkResult setGeometryVisibility(int, bool, unsigned __int64, int);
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
    virtual int getProcessTag();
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
    hkCriticalSection * m_outstreamLock;  // 0x48
    hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingRequests;  // 0x50
    hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;  // 0x60
    hkReferencedObject * m_continueData;  // 0x70
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_hashCountMap;  // 0x78
    int m_simpleShapesPerPart;  // 0x88
    int m_simpleShapesPerFrame;  // 0x8c
    hkBool m_sendHashes;  // 0x90
};
