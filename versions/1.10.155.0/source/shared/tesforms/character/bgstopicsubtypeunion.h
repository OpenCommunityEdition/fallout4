#pragma once
#include "shared/tesforms/character/testopicdef.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSTopicSubtypeUnion;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class BGSTopicSubtypeUnion {
public:
    struct SaveData {
        unsigned char eMode;
        unsigned int eGeneralTopicSubtype4CCOrSpecificTopicNumericID;
    };
    enum TOPIC_MODE {
        TOPIC_MODE_SPECIFIC,
        TOPIC_MODE_GENERAL,
    };
    BGSTopicSubtypeUnion();
    ~BGSTopicSubtypeUnion();
    TESTopicInfo *GetTopicInfo(TESObjectREFR *apSpeaker, TESObjectREFR *apTalkTarget, bool &arbDispositionFailureOut) const;
    TESTopic *QTopicSpecific() const;
    DIALOGUE_SUBTYPE QTopicSubtype() const { return eMode == TOPIC_MODE_GENERAL ? eGeneralTopicSubtype : DST_COUNT; }
    void SetTopic(TESTopic *apTopic);
    void SetTopicSubtype(DIALOGUE_SUBTYPE aeSubtype);
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf) const;
    void InitItem(TESForm *apOwner);
    void Load(TESFile *apFile);
    void Copy(const BGSTopicSubtypeUnion *apOther);
    bool Compare(const BGSTopicSubtypeUnion *apOther) const;
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    BGSTopicSubtypeUnion::TOPIC_MODE eMode;
    union {
        DIALOGUE_SUBTYPE eGeneralTopicSubtype;
        unsigned int uiSpecificTopicID;
    };
};
