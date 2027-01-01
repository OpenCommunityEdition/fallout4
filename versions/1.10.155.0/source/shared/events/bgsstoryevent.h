#pragma once

class BGSKeyword;
class BGSLoadGameBuffer;
class BGSLocation;
class BGSSaveGameBuffer;
class BGSStoryEvent;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class BGSStoryEvent {
public:
    BGSStoryEvent(unsigned int auiIndex, const void * apEventData);
    BGSStoryEvent(const BGSStoryEvent & arEvent);
    BGSStoryEvent();
    BGSStoryEvent & operator=(const BGSStoryEvent & arEvent);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRef(unsigned int auiMemberIndex) const;
    TESForm * QForm(unsigned int auiMemberIndex) const;
    BGSLocation * QLocation(unsigned int auiMemberIndex) const;
    unsigned int QValue(unsigned int auiMemberIndex) const;
    BGSKeyword * QKeyword(unsigned int auiMemberIndex) const;
    TESForm * QBaseForm(unsigned int auiMemberIndex) const;
    unsigned int QEventIndex() const { return uiIndex; }
    unsigned int QEventID() const { return uiID; }
    unsigned int AssignNextID();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    unsigned __int64 * QMemberArray();
    void SetMember(unsigned int auiMemberIndex, BGSKeyword * auiValue);
    void SetMember(unsigned int auiMemberIndex, unsigned int auiValue) { MemberArray[auiMemberIndex] = auiValue; }
    void SetMember(unsigned int auiMemberIndex, BGSLocation * auiValue);
    void SetMember(unsigned int auiMemberIndex, TESForm * auiValue);
    void SetMember(unsigned int auiMemberIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > auiValue);
    bool CheckMemberType(unsigned int auiMemberIndex, int aiMemberType) const;
public:
    static const unsigned int MAX_MEMBER_COUNT;
    static const unsigned int MAX_MEMBER_SIZE;
protected:
    static unsigned int uiNextID;
#ifdef BETAVERSION
public:
    unsigned int uiLifeTime;  // 0x0
    unsigned int uiFrames;  // 0x4
protected:
#endif
    unsigned int uiID;  // 0x0
    unsigned int uiIndex;  // 0x4
    unsigned __int64 MemberArray[6];  // 0x8
};
