#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmember.h"

class BGSLoadGameBuffer;
class BGSRegisteredStoryEvent;
class BGSSaveGameBuffer;
class BGSStoryEvent;
class BGSStoryEventManager;
class BGSStoryEventMember;
class BSTArrayHeapAllocator;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class DynamicMemoryManagementPol;

class BGSRegisteredStoryEvent {
public:
    BGSRegisteredStoryEvent(const char * apName, unsigned int auiUniqueID, BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * apMemberArray, bool abImmediate);
    BGSRegisteredStoryEvent();
    const char * QName() const;
    unsigned int QUniqueID() const { return uiUniqueID; }
    bool QImmediate() const { return bImmediate; }
    const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * QMemberArray() const { return pMemberArray; }
    const BGSStoryEventMember * GetMemberByID(unsigned int auiMemberID) const;
protected:
    unsigned int uiUniqueID;  // 0x0
    BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * pMemberArray;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;  // 0x10
    bool bImmediate;  // 0x20
};

#ifdef BETAVERSION
class BGSStoryEventDebugText {
public:
    BGSStoryEventDebugText(const BGSStoryEvent &arEvent, unsigned __int64 auiTimeStamp) : Event(arEvent), uiTimeStamp(auiTimeStamp) {}
    BGSStoryEventDebugText();
    const BGSStoryEvent &QEvent() const { return Event; }
    unsigned __int64 QTimeStamp() const { return uiTimeStamp; }
protected:
    BGSStoryEvent Event;
    unsigned __int64 uiTimeStamp;
};
#endif

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    BGSStoryEventManager();
    ~BGSStoryEventManager();
    unsigned int RegisterEvent(const char * apName, const char * apUniqueID, BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * apMemberArray, bool abImmediate);
    unsigned int QEventCount() const { return RegisteredEventArray.QSize(); }
    const BGSRegisteredStoryEvent * GetEventData(unsigned int auiIndex) const;
    unsigned int GetEventIndex(unsigned int auiUniqueID) const;
    unsigned int GetEventMemberIndex(unsigned int auiEventIndex, unsigned int auiMemberUniqueID) const;
    const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * GetEventMemberArray(unsigned int auiIndex) const;
    void BuildDisplayStringsForEvent(char (*apBuffer)[260], const BGSStoryEvent & arEvent);
    void BuildDisplayStringForEvent(char * apBuffer, unsigned int auiBufSize, const BGSStoryEvent & arEvent);

    template <class T>
    unsigned int AddEvent(const T &arEvent) {
        return AddEvent(T::QIndex(), &arEvent);
    }

protected:
    unsigned int AddEvent(unsigned int auiIndex, const void * apEvent);
public:
    void ProcessEvents();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
protected:
    static BGSStoryEventManager * pInstance;
    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;  // 0x0
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RegisteredEventIDMap;  // 0x18
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;  // 0x48
    BSSpinLock EventArrayLock;  // 0x60
#ifdef BETAVERSION
    BSTArray<BGSStoryEventDebugText, BSTArrayHeapAllocator> EventDebugTextArray;  // 0x70
#endif
#ifdef BETAVERSION   // only for the debug pages
public:
    const BSTArray<BGSStoryEventDebugText> *QDebugTextArray() const { return &EventDebugTextArray; }
#endif
};
