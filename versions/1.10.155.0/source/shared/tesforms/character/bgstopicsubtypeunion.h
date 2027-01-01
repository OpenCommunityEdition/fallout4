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
        unsigned char eMode;  // 0x0
        unsigned int eGeneralTopicSubtype4CCOrSpecificTopicNumericID;  // 0x4
    };
    enum TOPIC_MODE {
        TOPIC_MODE_SPECIFIC,
        TOPIC_MODE_GENERAL,
    };
    BGSTopicSubtypeUnion();
    ~BGSTopicSubtypeUnion();
    TESTopicInfo * GetTopicInfo(TESObjectREFR * apSpeaker, TESObjectREFR * apTalkTarget, bool & arbDispositionFailureOut) const;
    TESTopic * QTopicSpecific() const;
    DIALOGUE_SUBTYPE QTopicSubtype() const;
    void SetTopic(TESTopic * apTopic);
    void SetTopicSubtype(DIALOGUE_SUBTYPE aeSubtype);
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & arBuf) const;
    void InitItem(TESForm * apOwner);
    void Load(TESFile * apFile);
    void Copy(const BGSTopicSubtypeUnion * apOther);
    bool Compare(const BGSTopicSubtypeUnion * apOther) const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BGSTopicSubtypeUnion::TOPIC_MODE eMode;  // 0x0
    union {
        DIALOGUE_SUBTYPE eGeneralTopicSubtype;  // 0x4
        unsigned int uiSpecificTopicID;  // 0x4
    };
};
