#pragma once
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hkBool;
class hkbCharacter;
class hkbEventQueue;
struct hkContainerHeapAllocator;
template <class T, class U, class V> class hkPointerMap;

class hkbSharedEventQueue {
public:
    struct QueueEntry {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkbEvent m_event;  // 0x0
        hkbCharacter * m_character;  // 0x18
        int m_characterId;  // 0x20
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void enqueue(hkbEvent, hkbCharacter *);
    void transferEvents(const hkPointerMap<const hkbCharacter *, hkbEventQueue *, hkContainerHeapAllocator> &);
    void sortDeterministically(const hkPointerMap<const hkbCharacter *, int, hkContainerHeapAllocator> &);
    int getSize() const;
private:
    static hkBool compareQueueEntries(const hkbSharedEventQueue::QueueEntry &, const hkbSharedEventQueue::QueueEntry &);
    hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator> m_queue;  // 0x0
    hkCriticalSection m_criticalSection;  // 0x10
};
