#pragma once
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"
#include "shared/tesforms/character/testopicdef.h"

class PackageEventAction;
class TESFile;
class TESForm;
class TESIdleForm;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;

class PackageEventAction {
public:
    PackageEventAction();
    ~PackageEventAction();
    TESIdleForm * QIdle() const { return pIdle; }
    TESTopic * QTopicSpecific() const;
    DIALOGUE_SUBTYPE QTopicSubtype() const;
    TESTopicInfo * GetTopicInfo(TESObjectREFR * apSpeaker) const;
    void SetIdle(TESIdleForm * apIdle);
    void SetTopic(TESTopic *);
    void SetTopicSubtype(DIALOGUE_SUBTYPE);
    void SetType(PACK_EVENT_ACTION_TYPE aeType) { eType = aeType; }
    PACK_EVENT_ACTION_TYPE GetType() const { return eType; }
    void ClearData();
    void Load(TESFile * apFile);
    void InitItem(TESForm * apOwner);
    bool Compare(PackageEventAction * apCompare);
    void Copy(PackageEventAction * apCopy);
private:
    TESIdleForm * pIdle;  // 0x0
    PACK_EVENT_ACTION_TYPE eType;  // 0x8
    BGSTopicSubtypeUnion TopicSubtypeUnion;  // 0xc
#ifdef BETAVERSION
public:
    const char *GetDebugName() const;
#endif
};
