#pragma once
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSPathEventManager;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
struct BSPathEvent;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

struct BSPathEvent {
    unsigned int iEventId;  // 0x0
    bool bResult;  // 0x4
};

class BSPathEventManager : public BSTSingletonSDM<BSPathEventManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<BSPathEvent> {
public:
    virtual ~BSPathEventManager();
    BSPathEventManager();
    unsigned int AddRequest(const BSPathingRequest * apRequest);
    void TriggerEvents(const BSPathingRequest * apRequest, bool abResult);
    void SaveGame(BSPathingStreamWrite &) const;
    void LoadGame(BSPathingStreamRead &);
private:
    BSTHashMap<const BSPathingRequest *, BSTArray<unsigned int, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> PathingCallbacks;  // 0x68
    unsigned int uiNextUniqueID;  // 0x98
};
