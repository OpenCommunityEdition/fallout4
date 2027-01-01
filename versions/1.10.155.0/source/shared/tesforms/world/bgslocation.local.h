#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/tesforms/world/bgslocation.h"

class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BSTArrayHeapAllocator;
struct SpecialRefData;
struct UnloadedRefData;
template <class T> struct BSTScatterTableDefaultHashPolicy;

struct OverrideData {
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> AddedDataA;  // 0x0
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> RemovedDataSet;  // 0x18
};

class QueuedPromoteLocationReferencesTask : public QueuedPromoteReferencesTask {
public:
    QueuedPromoteLocationReferencesTask(BGSLocation * apLocation);
    virtual void Run();
    virtual void Finish();
protected:
    BGSLocation * pLocation;  // 0x78
};

class RefTypeFlagCheckCounter {
    RefTypeFlagCheckCounter();
public:
    RefTypeFlagCheckCounter(BGSLocation * apLoc, BGSListForm * apTypeList, BGSLocationRefType * apType, SpecialRefMetaData::FLAG aeFlag, bool abValue, bool abIgnoreDisabled);
    BSContainer::ForEachResult operator()(const SpecialRefData & aData);
    unsigned int QFoundCount();
    unsigned int QTotalCount();
private:
    BGSLocation * pOwnerLoc;  // 0x0
    BGSListForm * pSearchList;  // 0x8
    BGSLocationRefType * pSearchType;  // 0x10
    SpecialRefMetaData::FLAG eSearchFlag;  // 0x18
    bool bSearchValue;  // 0x1c
    bool bIgnoreDisabled;  // 0x1d
    unsigned int uiFoundCount;  // 0x20
    unsigned int uiTotalCount;  // 0x24
};

class KeywordDataFinder {
    KeywordDataFinder();
public:
    KeywordDataFinder(BGSKeyword * apKeyword);
    BSContainer::ForEachResult operator()(const BGSLocation::KEYWORD_DATA & aData);
    BGSLocation::KEYWORD_DATA * QFoundData();
private:
    BGSKeyword * pKeyword;  // 0x0
    BGSLocation::KEYWORD_DATA * pFoundData;  // 0x8
};
