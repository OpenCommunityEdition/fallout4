#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/cloth/cloth/world/hclworldlistener.h"

class hclClothContext;
class hclClothInstance;
class hclWorld;
class hkProcessContext;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hclParticleRadiusViewer : public hkReferencedObject, public hclWorldListener, public hkProcess, public hclClothContextWorldListener {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclParticleRadiusViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclParticleRadiusViewer();
    virtual void worldAddedCallback(hclWorld *);
    virtual void worldRemovedCallback(hclWorld *);
    virtual void clothAddedCallback(hclClothInstance *);
    virtual void clothRemovedCallback(hclClothInstance *);
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    virtual void init();
    virtual int getProcessTag();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    __int64 getUnitSphereID();
    static int m_tag;
    static float m_displayScale;
    hclClothContext * m_context;  // 0x50
private:
    __int64 m_unitSphereID;  // 0x58
};
