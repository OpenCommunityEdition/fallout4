#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkAabb;
class hkBool;
class hkClass;
class hkClassMember;
class hkCriticalSection;
class hkDebugDisplay;
class hkDebugDisplayHandler;
class hkDisplayGeometry;
class hkMatrix4f;
class hkQsTransformf;
class hkTransformf;
class hkVector4f;
struct debugRenderNow;
struct debugRenderNowCallbacks;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

struct debugRenderNowCallbacks {
    typedef hkBool (*HideMemberFunc)(const hkClassMember &);
    virtual ~debugRenderNowCallbacks();
    virtual void handleKey(unsigned char);
    virtual void render(debugRenderNow *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(debugRenderNowCallbacks);
    debugRenderNowCallbacks();
    void setTweakee(void *, const hkClass *);
    void *m_tweakee;
    const hkClass *m_tweakeeClass;
    hkBool (*m_hideMembers)(const hkClassMember &);
    hkBool m_doRenderCallback;
};

struct debugRenderNow : public hkBaseObject {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(debugRenderNow);
    debugRenderNow();
    virtual ~debugRenderNow();
    debugRenderNow &setTitle(const char *);
    debugRenderNow &setCamera(const hkVector4f &);
    debugRenderNow &clearDebug(hkBool);
    debugRenderNow &wait(hkBool);
    debugRenderNow &setCallbacks(debugRenderNowCallbacks *);
    static debugRenderNowCallbacks *s_callbacks;
    const char *m_title;
    hkBool m_clearDebug;
    hkBool m_wait;
    hkBool m_cameraSet;
    hkVector4f m_cameraTo;
};

class hkDebugDisplay : public hkReferencedObject, public hkSingleton<hkDebugDisplay> {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDebugDisplay);
    hkDebugDisplay();
    virtual ~hkDebugDisplay();
    void addDebugDisplayHandler(hkDebugDisplayHandler *);
    void removeDebugDisplayHandler(hkDebugDisplayHandler *);
    void clear();
    void addGeometry(hkDisplayGeometry *, unsigned __int64, int, unsigned __int64);
    void addGeometry(const hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    void addGeometryInstance(unsigned __int64, const hkTransformf &, unsigned __int64, int, unsigned __int64);
    void setGeometryPickable(hkBool, unsigned __int64, int);
    void setGeometryColor(unsigned int, unsigned __int64, int);
    void updateGeometry(const hkQsTransformf &, unsigned __int64, int);
    void updateGeometry(const hkMatrix4f &, unsigned __int64, int);
    void updateGeometry(const hkTransformf &, unsigned __int64, int);
    void skinGeometry(unsigned __int64 *, int, const hkQsTransformf *, int, const hkQsTransformf &, int);
    void skinGeometry(unsigned __int64 *, int, const hkMatrix4f *, int, const hkMatrix4f &, int);
    void removeGeometry(unsigned __int64, int, unsigned __int64);
    void updateCamera(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, float, const char *);
    void displayPoint(const hkVector4f &, unsigned int, int, int);
    void displayLine(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayLineModelSpace(const hkTransformf &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayLineModelSpace(const hkQsTransformf &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayRay(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayRayModelSpace(const hkTransformf &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayRayModelSpace(const hkQsTransformf &, const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayArrow(const hkVector4f &, const hkVector4f &, unsigned int, int, int);
    void displayStar(const hkVector4f &, float, unsigned int, int, int);
    void displayStarModelSpace(const hkTransformf &, const hkVector4f &, float, unsigned int, int, int);
    void displayStarModelSpace(const hkQsTransformf &, const hkVector4f &, float, unsigned int, int, int);
    void displayPlane(const hkVector4f &, const hkVector4f &, float, unsigned int, int, int);
    void displayModelSpacePose(int, const short *, const hkQsTransformf *, const hkQsTransformf &, int, int, unsigned int);
    void displayLocalSpacePose(int, const short *, const hkQsTransformf *, const hkQsTransformf &, int, int, unsigned int);
    void displayText(const char *, unsigned int, int, int);
    void display3dText(const char *, const hkVector4f &, unsigned int, int, int);
    void displayFrame(const hkQsTransformf &, float, int, int);
    void displayFrame(const hkTransformf &, float, int, int);
    void displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, unsigned int, int, int);
    void displayGeometry(const hkArrayBase<hkDisplayGeometry *> &, const hkTransformf &, unsigned int, int, int);
    void displayAabb(const hkTransformf &, const hkAabb &, unsigned int, int, int);
    void displayAabb(const hkAabb &, unsigned int, int, int);
    void displayLitTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int);
protected:
    hkArray<hkDebugDisplayHandler *, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection *m_arrayLock;
};
