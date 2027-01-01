#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/cloth/cloth/world/hclworldlistener.h"

class hclClothContext;
class hclClothInstance;
class hclSimClothInstance;
class hclWorld;
class hkDebugDisplayHandler;
class hkProcessContext;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hclSimClothViewerBase : public hkReferencedObject, public hclWorldListener, public hclClothContextWorldListener {
public:
    struct SimClothViewerOptions {
        enum DisplayOptions {
            DISPLAY_NONE,
            DISPLAY_WHITE,
            DISPLAY_YELLOW,
            DISPLAY_BLUE,
            DISPLAY_RED,
            DISPLAY_GREEN,
            DISPLAY_ORDER,
            DISPLAY_STRETCH,
        };
        SimClothViewerOptions();
        static float m_displayScale;
        hkBool m_displayParticles;  // 0x0
        hkBool m_displayVolumeTransforms;  // 0x1
        hclSimClothViewerBase::SimClothViewerOptions::DisplayOptions m_standardLinkDisplay;  // 0x4
        hclSimClothViewerBase::SimClothViewerOptions::DisplayOptions m_stretchLinkDisplay;  // 0x8
        hclSimClothViewerBase::SimClothViewerOptions::DisplayOptions m_bendLinkDisplay;  // 0xc
        hclSimClothViewerBase::SimClothViewerOptions::DisplayOptions m_bendStiffnessDisplay;  // 0x10
        hclSimClothViewerBase::SimClothViewerOptions::DisplayOptions m_normalDisplay;  // 0x14
        hclSimClothViewerBase::SimClothViewerOptions::DisplayOptions m_compressibleLinkDisplay;  // 0x18
    };
    virtual int getCurrentTag();
    virtual void baseStep(float, hkDebugDisplayHandler *, int);
    virtual void baseInit();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimClothViewerBase(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclSimClothViewerBase();
    virtual void worldAddedCallback(hclWorld *);
    virtual void worldRemovedCallback(hclWorld *);
    virtual void clothAddedCallback(hclClothInstance *);
    virtual void clothRemovedCallback(hclClothInstance *);
    virtual void preSimulationCallback(hclWorld *, float);
    virtual void postSimulationCallback(hclWorld *, float);
    static void debugDisplaySimCloth(const hclSimClothInstance *, const hclSimClothViewerBase::SimClothViewerOptions &);
    hclSimClothViewerBase::SimClothViewerOptions m_options;  // 0x20
    hclClothContext * m_context;  // 0x40
};

class hclSimParticlePositionViewer : public hclSimClothViewerBase, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimParticlePositionViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclSimParticlePositionViewer();
    virtual int getProcessTag();
    virtual int getCurrentTag();
    virtual void init();
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};

class hclSimNormalsViewer : public hclSimClothViewerBase, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimNormalsViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclSimNormalsViewer();
    virtual int getProcessTag();
    virtual int getCurrentTag();
    virtual void init();
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};

class hclSimStandardLinksViewer : public hclSimClothViewerBase, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimStandardLinksViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclSimStandardLinksViewer();
    virtual int getProcessTag();
    virtual int getCurrentTag();
    virtual void init();
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};

class hclSimStretchLinksViewer : public hclSimClothViewerBase, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimStretchLinksViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclSimStretchLinksViewer();
    virtual int getProcessTag();
    virtual int getCurrentTag();
    virtual void init();
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};

class hclSimBendLinksViewer : public hclSimClothViewerBase, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimBendLinksViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclSimBendLinksViewer();
    virtual int getProcessTag();
    virtual int getCurrentTag();
    virtual void init();
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};

class hclSimBendStiffnessViewer : public hclSimClothViewerBase, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimBendStiffnessViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclSimBendStiffnessViewer();
    virtual int getProcessTag();
    virtual int getCurrentTag();
    virtual void init();
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};

class hclSimVolumeTransformsViewer : public hclSimClothViewerBase, public hkProcess {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimVolumeTransformsViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hclSimVolumeTransformsViewer();
    virtual int getProcessTag();
    virtual int getCurrentTag();
    virtual void init();
    virtual void postSimulationCallback(hclWorld *, float);
    static void registerViewer();
    static const char * getName();
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int m_tag;
};
