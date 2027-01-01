#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/common/visualize/hkprocess.h"

class hkBool;
class hkDisplayGeometry;
class hkMatrix4f;
class hkProcessContext;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDebugDisplayProcess();
    virtual ~hkDebugDisplayProcess();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerProcess();
    virtual int getProcessTag();
    static int getProcessTagStatic();
    static const char * getName();
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned __int64, int, unsigned __int64, hkGeometry::GeometryType);
    virtual hkResult addGeometryInstance(unsigned __int64, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    virtual hkResult setGeometryPickable(hkBool, unsigned __int64, int);
    virtual hkResult setGeometryVisibility(int, bool, unsigned __int64, int);
    virtual hkResult setGeometryColor(unsigned int, unsigned __int64, int);
    virtual hkResult setGeometryTransparency(float, unsigned __int64, int);
    virtual hkResult updateGeometry(const hkMatrix4f &, unsigned __int64, int);
    virtual hkResult updateGeometry(const hkTransformf &, unsigned __int64, int);
    virtual hkResult skinGeometry(unsigned __int64 *, int, const hkMatrix4f *, int, const hkMatrix4f &, int);
    virtual hkResult removeGeometry(unsigned __int64, int, unsigned __int64);
    virtual hkResult updateCamera(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, float, const char *);
    virtual hkResult displayPoint(const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayLine(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayPoint2d(const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayLine2d(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayTriangle2d(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayText2d(const char *, const hkVector4f &, float, unsigned int, int, int);
    virtual hkResult displayText(const char *, unsigned int, int, int);
    virtual hkResult display3dText(const char *, const hkVector4f &, unsigned int, int, int);
    virtual hkResult displayAnnotation(const char *, int, int);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, unsigned int, int, int);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned int, int, int);
    virtual hkResult sendMemStatsDump(const char *, int);
    virtual hkResult holdImmediate();
protected:
    static int m_tag;
};
