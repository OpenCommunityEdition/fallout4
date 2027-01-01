#pragma once
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class AnimationSpeedInformation;
class AnimationSpeedInformationHelperSingleton;
class BSFixedString;
struct SubgraphIdentifier;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; }

class AnimationSpeedInformationHelperSingleton : public BSTSingletonSDM<AnimationSpeedInformationHelperSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationSpeedInformationHelperSingleton();
    ~AnimationSpeedInformationHelperSingleton();
    const AnimationSpeedInformation * GetSpeedInformationForSubgraph(const SubgraphIdentifier & arIdentifierC) const;
    bool AddSpeedInformationForSubgraph(const SubgraphIdentifier & arIdentifierC, const AnimationSpeedInformation * apSpeedInformation);
    void RemoveSpeedInformationForSubgraph(const SubgraphIdentifier & arIdentifierC);
private:
    BSTHashMap<SubgraphIdentifier, const AnimationSpeedInformation *, BSTDefaultScatterTable> SpeedInfoMap;  // 0x8
    BSReadWriteLock InternalsLock;  // 0x38
#ifdef BETAVERSION
public:
    bool GetDataModifiedTime(const SubgraphIdentifier &arIdentifierC, _FILETIME &arOut) const;
#endif
};

class AnimationSpeedInformationDBData : public AnimationSpeedInformation, public BSAnimationDBData {
public:
    AnimationSpeedInformationDBData() {}
    virtual ~AnimationSpeedInformationDBData();
private:
    virtual const BSFixedString & GetDBDataTypeImpl() const;
    virtual bool LoadImpl(const char * apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream);
    SubgraphIdentifier IdentifierForData;  // 0x38
};
