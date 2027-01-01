#pragma once
#include "bsanimation/animationstancedata.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class AnimationStanceDataHelperSingleton;
class BSFixedString;
class IAnimationStanceData;
struct SubgraphIdentifier;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; }

class AnimationStanceDataHelperSingleton : public BSTSingletonSDM<AnimationStanceDataHelperSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationStanceDataHelperSingleton();
    ~AnimationStanceDataHelperSingleton();
    bool GetStanceDataForSubgraph(const SubgraphIdentifier & arIdentifierC, BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> & arspStanceData) const;
    bool AddStanceDataForSubgraph(const SubgraphIdentifier & arIdentifierC, const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> & aspStanceData);
    void RemoveStanceDataForSubgraph(const SubgraphIdentifier & arIdentifierC);
private:
    BSTHashMap<SubgraphIdentifier, BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> StanceDataMap;  // 0x8
    BSReadWriteLock InternalsLock;  // 0x38
#ifdef BETAVERSION
public:
    bool GetDataModifiedTime(const SubgraphIdentifier &arIdentifierC, _FILETIME &arOut) const;
    void SetStanceDataForSubgraph(const SubgraphIdentifier &arIdentifierC, BSTSmartPointer<IAnimationStanceData> &arspStanceData);
#endif
};

class AnimationStanceDataSingletonDBData : public BSAnimationDBData {
public:
    AnimationStanceDataSingletonDBData() {}
    virtual ~AnimationStanceDataSingletonDBData();
private:
    virtual const BSFixedString & GetDBDataTypeImpl() const;
    virtual bool LoadImpl(const char * apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream);
    SubgraphIdentifier IdentifierForData;  // 0x8
};
