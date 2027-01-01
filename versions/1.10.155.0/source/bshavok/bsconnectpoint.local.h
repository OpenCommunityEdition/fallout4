#pragma once
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "bscore/bststatichashmap.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedString;
class BSFlattenedBoneRef;
class NiAVObject;
class NiNode;
class NiObjectNET;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace BSConnectPoint { class ChildOrigin; class ConnectPointName; }

namespace BSConnectPoint {

class ConnectPointName {
public:
    ConnectPointName(const BSFixedString &arName, const char *apSuffix);
    ConnectPointName(const BSFixedString &arName);
    void Init(const BSFixedString &arName);
    const char *QBaseName() const;
    const char *QSuffix() const;
    void SetSuffix(const char *apSuffix);
    bool SuffixEqual(const BSConnectPoint::ConnectPointName &arSrc) const;
    bool BaseEqual(const BSConnectPoint::ConnectPointName &arSrc) const;
    bool operator==(const BSConnectPoint::ConnectPointName &arSrc) const;
    void AppendBase(const char *);
    BSFixedString GetFullName(const char *apPrefix, const char *apExtraBase);
private:
    char BaseNameA[128];
    char SuffixA[128];
};

class SkinAttach {
    NiNode *KillOldBones(NiNode *apSource, bool &arbKeptAnyBones);
    void SaveOriginData(NiObjectNET *apObject, NiNode *apOrigin, unsigned int auiID, unsigned char aucIndex, bool abKeptBones);
public:
    SkinAttach(NiNode *apSource, NiNode *apParent, const unsigned int auiAttachingFormID, unsigned char aucIndex);
private:
    BSTStaticHashMap<NiPointer<NiAVObject>, BSFlattenedBoneRef, 256, BSTScatterTableDefaultHashPolicy> KillMap;
    NiPointer<BSConnectPoint::ChildOrigin> spOriginData;
};

}  // namespace BSConnectPoint
