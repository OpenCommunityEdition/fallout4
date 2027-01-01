#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/viewers/hknpprocesscontext.h"

class hkDebugDisplayHandler;
class hkProcessContext;
class hkRotationf;
class hkSimdFloat32;
class hkVector4f;
class hknpProcessContext;
class hknpWorld;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpViewer : public hkReferencedObject, public hkProcess, protected hknpProcessContextListener {
public:
    virtual void onSetViewerSpecificBody() {}
    static void displayOrientedPoint(hkDebugDisplayHandler *, const hkVector4f &, const hkRotationf &, const hkSimdFloat32 &, unsigned int, int, int);
    static void displayArrow(hkDebugDisplayHandler *, const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, const hkSimdFloat32 &, int, int);
    HK_DECLARE_CLASS_ALLOCATOR(hknpViewer);
    hknpViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hknpViewer() {}
    void setViewerSpecificBody(const hknpWorld *, hknpBodyId);
    virtual void init();
    virtual void step(float) {}
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char) {}
    virtual void worldAddedCallback(hknpWorld *) {}
    virtual void worldRemovedCallback(hknpWorld *) {}
    virtual hkProcess *getProcess() {
        if (this)
            return this;
        return 0;
    }
protected:
    hknpProcessContext *m_context;
    hknpBodyId m_selectedBody;
    const hknpWorld *m_worldForViewerSpecificBody;
};
