#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hclAction;
class hclClothInstance;
class hclCollidable;
class hclWorldListener;
class hkJobQueue;
struct hkContainerHeapAllocator;

class hclWorld : public hkReferencedObject {
public:
    struct Options {
        Options();
        hkBool m_onTheFlyNotifications;  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclWorld(const hclWorld::Options &);
    virtual ~hclWorld();
    static void registerWithJobQueue(hkJobQueue *);
    void addClothInstance(hclClothInstance *);
    void removeClothInstance(hclClothInstance *);
    void registerWorldCollidable(const hclCollidable *);
    void unregisterWorldCollidable(const hclCollidable *);
protected:
    void addClothJobs(hkJobQueue *, int, float, void *);
    void addValidClothJobs(hkJobQueue *, int, float, void *);
public:
    void stepSingleThreaded(float, void *);
    void startStepMultiThreaded(hkJobQueue *, int, float, void *);
    void finishStepMultiThreaded(float);
    int calcStepBufferSize(int) const;
    void addWorldListener(hclWorldListener *);
    bool containsWorldListener(hclWorldListener *) const;
    void removeWorldListener(hclWorldListener *);
    void addAction(const hclAction *);
    void removeAction(const hclAction *);
    void setOnTheFlyNotificationsEnabled(hkBool);
    hkBool getOnTheFlyNotificationsEnabled() const;
    void triggerPreStepNotifications() const;
    void triggerPostStepNotifications() const;
    void reorderClothInstances();
    void firePostSimulateCallback(float);
    void useLockedCache(bool);
    void * _getNextAvailableBuffer();
    void _returnBuffer(void *);
    bool _reusingBuffers() const;
    bool _useLockedCache() const;
private:
    void allocateBuffers(void *, int);
    void _operatorSequenceInitStep(hkJobQueue *, float, bool, void *);
    void _fullClothInitStep(hkJobQueue *, float, bool, void *);
    void _calcBufferStrategy(int, bool &, unsigned int &) const;
    void _checkForRaceConditions() const;
public:
    hkArray<hclClothInstance *, hkContainerHeapAllocator> m_clothInstances;  // 0x10
    hkArray<const hclCollidable *, hkContainerHeapAllocator> m_worldCollidables;  // 0x20
    hkArray<const hclAction *, hkContainerHeapAllocator> m_actions;  // 0x30
private:
    hkArray<hclWorldListener *, hkContainerHeapAllocator> m_worldListeners;  // 0x40
    hkArray<void *, hkContainerHeapAllocator> m_buffers;  // 0x50
    hkArray<bool, hkContainerHeapAllocator> m_bufferInUse;  // 0x60
    hkCriticalSection m_buffersCriticalSection;  // 0x70
    hkBool m_useLockedCache;  // 0x98
    hkBool m_onTheFlyNotifications;  // 0x99
};
