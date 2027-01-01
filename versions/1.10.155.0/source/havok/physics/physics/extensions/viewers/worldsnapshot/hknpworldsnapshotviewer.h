#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpWorldSnapshotViewer : public hknpViewer {
public:
    enum Type {
        TYPE_XML_TAGFILE,
        TYPE_BINARY_TAGFILE,
        TYPE_COUNT_OF,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpWorldSnapshotViewer);
    static hkProcess *createXmlTagfile(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static hkProcess *createBinaryTagfile(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer(hkProcessFactory &);
    static const char *getNameXmlTagfile() { return "* Grab NP World Snapshot (Xml Tagfile)"; }
    static const char *getNameBinaryTagfile() { return "* Grab NP World Snapshot (Binary Tagfile)"; }
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hknpWorldSnapshotViewer();
    virtual int getProcessTag() { return s_tags[m_type]; }
    virtual void step(float);
protected:
    hknpWorldSnapshotViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &, Type);
    static int s_tags[2];
    Type m_type;
};
