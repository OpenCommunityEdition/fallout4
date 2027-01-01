#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"

class hkDisplayGeometryBuilder;
class hkProcess;
class hkProcessContext;
class hkbCharacter;
class hkbCharacterDebugData;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbCharacterViewer : public hkbWorldViewerBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbCharacterViewer);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer();
    virtual int getProcessTag() { return m_tag; }
    static const char *getName() { return "Behavior Characters"; }
    hkbCharacterViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbCharacterViewer();
    virtual void showCharacter(hkbCharacter *);
    virtual void hideCharacter(hkbCharacter *);
    virtual void postGenerateCallback(hkbCharacter *, float);
protected:
    void skinCharacter(hkbCharacter *, hkbCharacterDebugData *) const;
    static int m_tag;
    hkDisplayGeometryBuilder *m_displayGeometryBuilder;
};
