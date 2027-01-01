#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"

class hkProcess;
class hkProcessContext;
class hkQsTransformf;
class hkVector4f;
class hkbCharacter;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbParametricMotionGeneratorViewer : public hkbWorldViewerBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbParametricMotionGeneratorViewer);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer();
    virtual int getProcessTag() { return m_tag; }
    static const char *getName() { return "Parametric Motion Generators"; }
    hkbParametricMotionGeneratorViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbParametricMotionGeneratorViewer();
    virtual void postGenerateCallback(hkbCharacter *, float);
protected:
    hkVector4f transformVertexToWorld(const hkVector4f &, const hkVector4f &, const hkQsTransformf &, const hkVector4f &) const;
    static int m_tag;
};
