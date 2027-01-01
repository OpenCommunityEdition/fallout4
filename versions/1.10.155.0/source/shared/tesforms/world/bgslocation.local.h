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
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> AddedDataA;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> RemovedDataSet;
};

class QueuedPromoteLocationReferencesTask : public QueuedPromoteReferencesTask {
public:
    QueuedPromoteLocationReferencesTask(BGSLocation *apLocation);
    virtual void Run();
    virtual void Finish();
protected:
    BGSLocation *pLocation;
};

class RefTypeFlagCheckCounter {
    RefTypeFlagCheckCounter();
public:
    RefTypeFlagCheckCounter(BGSLocation *apLoc, BGSListForm *apTypeList, BGSLocationRefType *apType, SpecialRefMetaData::FLAG aeFlag, bool abValue, bool abIgnoreDisabled);
    BSContainer::ForEachResult operator()(const SpecialRefData &aData);
    unsigned int QFoundCount();
    unsigned int QTotalCount();
private:
    BGSLocation *pOwnerLoc;
    BGSListForm *pSearchList;
    BGSLocationRefType *pSearchType;
    SpecialRefMetaData::FLAG eSearchFlag;
    bool bSearchValue;
    bool bIgnoreDisabled;
    unsigned int uiFoundCount;
    unsigned int uiTotalCount;
};

class KeywordDataFinder {
    KeywordDataFinder();
public:
    KeywordDataFinder(BGSKeyword *apKeyword);
    BSContainer::ForEachResult operator()(const BGSLocation::KEYWORD_DATA &aData);
    BGSLocation::KEYWORD_DATA *QFoundData();
private:
    BGSKeyword *pKeyword;
    BGSLocation::KEYWORD_DATA *pFoundData;
};
