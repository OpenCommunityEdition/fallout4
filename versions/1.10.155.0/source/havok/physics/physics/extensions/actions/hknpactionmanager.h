#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hksignalslots.hxx"

class hknpAction;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T> class hkRefPtr;

class hknpActionManager : public hkReferencedObject {
public:
    struct ActionAddedSignal : public hkSignal1<hknpAction *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ActionAddedSignal);
        ActionAddedSignal(const ActionAddedSignal &);
        ActionAddedSignal() : hkSignal1<hknpAction *>("ActionAddedSignal") {}
    };
    struct ActionRemovedSignal : public hkSignal1<hknpAction *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ActionRemovedSignal);
        ActionRemovedSignal(const ActionRemovedSignal &);
        ActionRemovedSignal() : hkSignal1<hknpAction *>("ActionRemovedSignal") {}
    };
    struct Signals {
        ActionAddedSignal m_actionAdded;
        ActionRemovedSignal m_actionRemoved;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpActionManager);
    hknpActionManager(hknpWorld *);
    virtual ~hknpActionManager();
    hkResult addAction(hknpAction *);
    hkResult removeAction(hknpAction *);
    bool isActionAdded(hknpAction *) const;
    void applyActions(float);
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> &getActions();
    hknpWorld *getWorld() { return m_world; }
    Signals &getSignals();
protected:
    hknpWorld *m_world;
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> m_actions;
    hkBitField m_bodies;
    Signals m_signals;
};
