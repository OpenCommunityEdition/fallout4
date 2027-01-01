#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/cloth/cloth/world/hclworldlistener.h"

class hclClothContext;
class hclCollidable;
class hclShape;
class hclWorld;
class hkDisplayGeometry;
class hkProcessContext;
class hkQsTransformf;
class hkTransformf;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hclCollidableViewer : public hkReferencedObject, public hclWorldListener, public hkProcess, public hclClothContextWorldListener {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclCollidableViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclCollidableViewer();
    virtual void worldAddedCallback(hclWorld *);
    virtual void worldRemovedCallback(hclWorld *);
    virtual void collidableAddedCallback(const hclCollidable *);
    virtual void collidableRemovedCallback(const hclCollidable *);
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    virtual void step(float);
    virtual void init();
    virtual int getProcessTag();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    void collidableAddedWithTransform(const hclCollidable *, const hkQsTransformf &);
    static hkDisplayGeometry * buildDisplayGeometry(const hclShape &, const hkTransformf &, float, unsigned int &);
    static float m_displayScale;
    static int m_tag;
    hclClothContext * m_context;  // 0x50
};
