#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class BSNonReentrantSpinLock;
class BSThread;
class bhkThreadMemoryRouter;
template <class T, class U, int V, template <class> class W> class BSTStaticHashMap;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSource;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSThreadEvent { struct ThreadEvent; }

namespace `anonymous-namespace' {

class HavokThreadMemorySink : public BSTEventSink<BSThreadEvent::ThreadEvent>, public BSTSingletonSDM<HavokThreadMemorySink, BSTSingletonSDMOpStaticBuffer> {
public:
    typedef BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>, unsigned int> MapEntry;
    virtual BSEventNotifyControl ProcessEvent(const BSThreadEvent::ThreadEvent &, BSTEventSource<BSThreadEvent::ThreadEvent> *);
    HavokThreadMemorySink();
    virtual ~HavokThreadMemorySink();
    static BSTStaticHashMap<const BSThread *, BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>, unsigned int>, 96, BSTScatterTableDefaultHashPolicy> HavokThreadMemoryMap;
    static BSNonReentrantSpinLock MapLock;
};

}  // namespace `anonymous-namespace'
