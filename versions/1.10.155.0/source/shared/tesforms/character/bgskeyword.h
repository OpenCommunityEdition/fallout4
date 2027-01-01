#pragma once
#include "bscore/bstarray.h"
#include "bscore/bscoremessage.h"
#include "bssystem/bsbasicstreamer.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class BGSAttractionRule;
class BGSKeyword;
class TESFile;
class TESForm;
template <class T, class U> class BSTArray;
template <int T> class BGSTypedKeywordValue;
template <int T> class BGSTypedKeywordValueArray;
namespace BSStreamer { class ScrapStreamer; }

class BGSKeyword : public TESForm {
public:
    enum KeywordType {
        NO_TYPE,
        ComponentTechLevel,
        AttachPoint,
        ComponentProperty,
        InstantiationFilter,
        ModAssociation,
        Sound,
        AnimArchetype,
        FunctionCall,
        RecipeFilter,
        AttractionType,
        DialogueSubtype,
        QuestTarget,
        AnimFlavor,
        AnimGender,
        AnimFaceArchetype,
        QuestGroup,
        AnimInjured,
        DispelEffect,
        TYPE_COUNT,
    };
    BGSKeyword();
    virtual ~BGSKeyword();
    static void KillSDM();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    bool QRestrictedKeyword() const { return (GetFormFlags() & 0x8000) ? true : false; }
    bool IsType(BGSKeyword::KeywordType aeType) const;
    virtual void InitItemImpl();
    const char *GetDisplayName() const;
    static BGSAttractionRule *GetAttractionRuleForKeyword(const BGSKeyword *apAttractionKeyword);
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword *apKeyword, BGSKeyword::KeywordType aeType);
    static BGSKeyword *GetTypedKeywordByIndex(BGSKeyword::KeywordType aeType, unsigned short aIndex);
    static unsigned int QNumTypedKeywordsByIndex(BGSKeyword::KeywordType aeType) {
        if (aeType < TYPE_COUNT)
            return pTypedKeywordsA[aeType].QSize();
        return 0;
    }
    static void ClearTypedKeywordArrays();
#ifndef BETAVERSION
    virtual bool SetFormEditorID(const char *apEditorID) {
        cFormEditorID = BSFixedString(apEditorID);
        return true;
    }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString(); }
#endif

    template <class Functor>
    static void ForEachKeywordOfType(KeywordType aeType, const Functor &arFunc) {
        if (aeType < TYPE_COUNT)
            pTypedKeywordsA[aeType].ForEach(arFunc);
    }

    static const unsigned int InvalidTypedKeywordIndexC = 0xFFFF;
    static const unsigned int uiTypeID = KYWD_ID;
protected:
    static BSTArray<BGSKeyword *> pTypedKeywordsA[19];
private:
#ifndef BETAVERSION
    BSFixedString cFormEditorID;
#endif
};

#ifdef BETAVERSION
namespace BSCoreMessage {
void Warning(WARNING_TYPES aeType, const char *apFormat, ...);
}
#endif

template <int T>
class BGSTypedKeywordValue {
public:
    BGSTypedKeywordValue() { Clear(); }
    void Clear() { KeywordIndex = BGSKeyword::InvalidTypedKeywordIndexC; }
    BGSKeyword *GetKeyword() const { return BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(T), KeywordIndex); }
    void SetKeyword(BGSKeyword *apKeyword) {
        KeywordIndex = BGSKeyword::GetIndexForTypedKeyword(apKeyword, static_cast<BGSKeyword::KeywordType>(T));
    }
    void Load(unsigned int auiID, TESForm *apOwner) {
        BGSKeyword *pkeyword = reinterpret_cast<BGSKeyword *>(static_cast<size_t>(auiID));
        TESForm::InitItemT(pkeyword, auiID, apOwner);
#ifdef BETAVERSION
        bool bvalid = false;
        if (pkeyword) {
            KeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pkeyword, static_cast<BGSKeyword::KeywordType>(T));
            bvalid = KeywordIndex != BGSKeyword::InvalidTypedKeywordIndexC;
        }
        if (!bvalid && auiID)
            BSWARNING(WARN_MASTERFILE, "Invalid Typed Keyword (%08X) on form '%s' (%08X)", auiID, apOwner->GetFormEditorID(),
                    apOwner->GetFormID());
#else
        if (pkeyword)
            KeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pkeyword, static_cast<BGSKeyword::KeywordType>(T));
#endif
    }
    void Load(BSStreamer::ScrapStreamer &arStream, TESForm *apOwner) {
        unsigned int uiid;
        arStream >> uiid;
        Load(uiid, apOwner);
    }
    void Load(TESFile *apFile, TESForm *apOwner) {
        unsigned int uitempint = 0;
        apFile->GetChunkData(uitempint);
        Load(uitempint, apOwner);
    }
    void Copy(const BGSTypedKeywordValue<T> &arCopyFrom, TESForm *apOwner) { KeywordIndex = arCopyFrom.KeywordIndex; }
protected:
    unsigned short KeywordIndex;
};

template <int T>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValueArray() {
        pArray = 0;
        uiSize = 0;
    }
    ~BGSTypedKeywordValueArray() { Clear(); }
    void Clear() {
        delete[] pArray;
        pArray = 0;
        uiSize = 0;
    }
    unsigned int QSize() const { return uiSize; }
    BGSKeyword *GetKeyword(unsigned int auiIndex) const { return auiIndex < uiSize ? pArray[auiIndex].GetKeyword() : 0; }
    unsigned int FindKeyword(BGSKeyword *apKeyword) const {
        unsigned int uiindex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiSize; ++i) {
            if (pArray[i].GetKeyword() == apKeyword) {
                uiindex = i;
                i = uiSize;
            }
        }
        return uiindex;
    }
    bool HasKeyword(BGSKeyword *apKeyword) const {
        unsigned int uiindex = FindKeyword(apKeyword);
        return uiindex != 0xFFFFFFFF;
    }
    void LoadData(TESFile *apFile, TESForm *apOwner) {
        unsigned int uidatasize = apFile->GetChunkSize();
        uiSize = uidatasize / sizeof(unsigned int);
        if (uiSize) {
            pArray = new BGSTypedKeywordValue<T>[uiSize];
            MemoryManager::AutoScrapBuffer buff(uiSize * sizeof(unsigned int), 8);
            unsigned int *pbuff = static_cast<unsigned int *>(buff.QPtr());
            apFile->GetChunkDataArray(pbuff, uiSize);
            for (unsigned int i = 0; i < uiSize; ++i)
                pArray[i].Load(pbuff[i], apOwner);
        }
    }
    void LoadData(BSStreamer::ScrapStreamer &arStream, TESForm *apOwner) {
        arStream >> uiSize;
        if (uiSize) {
            pArray = new BGSTypedKeywordValue<T>[uiSize];
            for (unsigned int i = 0; i < uiSize; ++i) {
                unsigned int uiid;
                arStream >> uiid;
                pArray[i].Load(uiid, apOwner);
            }
        }
    }

    // Calls aFunc(keyword) until it returns Stop.
    template <class Functor>
    void ForEachKeyword(const Functor &aFunc) const {
        for (unsigned int i = 0; i < uiSize; ++i) {
            if (aFunc(pArray[i].GetKeyword()) == BSContainer::Stop)
                break;
        }
    }
    template <class Functor>
    void ForEachKeyword(Functor &aFunc) const {
        for (unsigned int i = 0; i < uiSize; ++i) {
            if (aFunc(pArray[i].GetKeyword()) == BSContainer::Stop)
                break;
        }
    }

    void Copy(const BGSTypedKeywordValueArray<T> &arCopyFrom, TESForm *apOwner) {
        Clear();
        uiSize = arCopyFrom.uiSize;
        pArray = new BGSTypedKeywordValue<T>[uiSize];
        for (unsigned int i = 0; i < uiSize; ++i)
            pArray[i].Copy(arCopyFrom.pArray[i], apOwner);
    }
    void AddKeyword(BGSKeyword *apKeyword) {
        if (apKeyword) {
            if (!HasKeyword(apKeyword)) {
                BGSTypedKeywordValue<T> *pnewarray = new BGSTypedKeywordValue<T>[uiSize + 1];
                for (unsigned int i = 0; i < uiSize; ++i)
                    pnewarray[i].Copy(pArray[i], 0);
                pnewarray[uiSize].SetKeyword(apKeyword);
                delete[] pArray;
                pArray = pnewarray;
                ++uiSize;
            }
        }
    }
    void RemoveKeyword(BGSKeyword *apKeyword) {
        if (apKeyword) {
            unsigned int uiindex = FindKeyword(apKeyword);
            if (uiindex != 0xFFFFFFFF) {
                BGSTypedKeywordValue<T> *pnewarray = new BGSTypedKeywordValue<T>[uiSize - 1];
                unsigned int uinew = 0;
                for (unsigned int i = 0; i < uiSize; ++i) {
                    if (i != uiindex)
                        pnewarray[uinew++].Copy(pArray[i], 0);
                }
                delete[] pArray;
                pArray = pnewarray;
                --uiSize;
            }
        }
    }
protected:
    BGSTypedKeywordValue<T> *pArray;
    unsigned int uiSize;
};
