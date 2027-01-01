#pragma once
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class hkClass;
class hkProcessContext;
class hkbBehaviorContext;
class hkbCharacter;
class hkbCharacterControlCommand;
class hkbWorld;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbWorldViewerBase : public hkReferencedObject, public hkProcess, protected hkbBehaviorContextWorldListener, public hkbWorldListener, public hkRemoteObjectServerSideListener {
public:
    virtual void showCharacter(hkbCharacter *) {}
    virtual void hideCharacter(hkbCharacter *) {}
    virtual bool isVisible(hkbCharacter *);
    HK_DECLARE_CLASS_ALLOCATOR(hkbWorldViewerBase);
    hkbWorldViewerBase(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbWorldViewerBase();
    virtual hkProcess::ProcessType getType() const { return hkProcess::HK_PROCESS_TYPE_BEHAVIOR; }
    virtual void worldAddedCallback(hkbWorld *);
    virtual void worldRemovedCallback(hkbWorld *);
    virtual void characterAddedToContextCallback(hkbCharacter *);
    virtual void characterRemovedFromContextCallback(hkbCharacter *);
    virtual void init();
    virtual void receiveObjectCallback(hkReferencedObject *, const hkClass *);
protected:
    void handleCharacterControlCommand(hkbCharacterControlCommand &);
    hkbBehaviorContext * m_context;  // 0x58
    hkPointerMap<hkbCharacter *, int, hkContainerHeapAllocator> m_isVisible;  // 0x60
};
