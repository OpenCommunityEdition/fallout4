#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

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
    unsigned int QUniqueID() const;
    bool QImmediate() const;
    const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * QMemberArray() const;
    const BGSStoryEventMember * GetMemberByID(unsigned int auiMemberID) const;
protected:
    unsigned int uiUniqueID;  // 0x0
    BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * pMemberArray;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;  // 0x10
    bool bImmediate;  // 0x20
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    BGSStoryEventManager();
    ~BGSStoryEventManager();
    unsigned int RegisterEvent(const char * apName, const char * apUniqueID, BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * apMemberArray, bool abImmediate);
    unsigned int QEventCount() const;
    const BGSRegisteredStoryEvent * GetEventData(unsigned int auiIndex) const;
    unsigned int GetEventIndex(unsigned int auiUniqueID) const;
    unsigned int GetEventMemberIndex(unsigned int auiEventIndex, unsigned int auiMemberUniqueID) const;
    const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator> * GetEventMemberArray(unsigned int auiIndex) const;
    void BuildDisplayStringsForEvent(char (*apBuffer)[260], const BGSStoryEvent & arEvent);
    void BuildDisplayStringForEvent(char * apBuffer, unsigned int auiBufSize, const BGSStoryEvent & arEvent);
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
};
