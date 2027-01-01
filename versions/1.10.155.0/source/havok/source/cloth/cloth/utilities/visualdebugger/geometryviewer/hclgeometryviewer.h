#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/cloth/cloth/world/hclworldlistener.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class hclClothContext;
class hclClothInstance;
class hclClothPickingAction;
class hclSimClothInstance;
class hclWorld;
class hkProcessContext;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hclGeometryViewer : public hkReferencedObject, public hclWorldListener, public hclClothContextWorldListener, public hkProcess {
public:
    virtual void pickObject(unsigned __int64, const hkVector4f &);
    virtual void dragObject(const hkVector4f &);
    virtual void releaseObject();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void registerViewer();
    virtual int getProcessTag();
    hclGeometryViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclGeometryViewer();
    virtual void clothAddedCallback(hclClothInstance *);
    virtual void clothRemovedCallback(hclClothInstance *);
    virtual void postSimulationCallback(hclWorld *, float);
    virtual void worldAddedCallback(hclWorld *);
    virtual void worldRemovedCallback(hclWorld *);
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual void init();
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    static int m_tag;
    static int s_defaultGeometryColor;
    static float m_displayScale;
    hclClothContext * m_context;  // 0x50
    hclSimClothInstance * m_pickedCloth;  // 0x58
    hclClothPickingAction * m_action;  // 0x60
    hkQsTransformf m_instanceDebugDisplayInverseTransform;  // 0x70
    hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator> m_instanceToStateMap;  // 0xa0
};
