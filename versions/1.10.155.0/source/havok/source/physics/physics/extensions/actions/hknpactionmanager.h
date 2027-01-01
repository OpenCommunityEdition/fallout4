#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hksignalslots.hxx"

class hknpAction;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T> class hkRefPtr;

class hknpActionManager : public hkReferencedObject {
public:
    struct ActionAddedSignal : public hkSignal1<hknpAction *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ActionAddedSignal(const hknpActionManager::ActionAddedSignal &);
        ActionAddedSignal();
    };
    struct ActionRemovedSignal : public hkSignal1<hknpAction *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ActionRemovedSignal(const hknpActionManager::ActionRemovedSignal &);
        ActionRemovedSignal();
    };
    struct Signals {
        hknpActionManager::ActionAddedSignal m_actionAdded;  // 0x0
        hknpActionManager::ActionRemovedSignal m_actionRemoved;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpActionManager(hknpWorld *);
    virtual ~hknpActionManager();
    hkResult addAction(hknpAction *);
    hkResult removeAction(hknpAction *);
    bool isActionAdded(hknpAction *) const;
    void applyActions(float);
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> & getActions();
    hknpWorld * getWorld();
    hknpActionManager::Signals & getSignals();
protected:
    hknpWorld * m_world;  // 0x10
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> m_actions;  // 0x18
    hkBitField m_bodies;  // 0x28
    hknpActionManager::Signals m_signals;  // 0x40
};
