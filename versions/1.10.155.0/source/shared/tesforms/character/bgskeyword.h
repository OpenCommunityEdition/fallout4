#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class BGSAttractionRule;
class BGSKeyword;
class BSTArrayHeapAllocator;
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
    virtual bool Load(TESFile * apFile);
    bool QRestrictedKeyword() const;
    bool IsType(BGSKeyword::KeywordType aeType) const;
    virtual void InitItemImpl();
    const char * GetDisplayName() const;
    static BGSAttractionRule * GetAttractionRuleForKeyword(const BGSKeyword * apAttractionKeyword);
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword * apKeyword, BGSKeyword::KeywordType aeType);
    static BGSKeyword * GetTypedKeywordByIndex(BGSKeyword::KeywordType aeType, unsigned short aIndex);
    static unsigned int QNumTypedKeywordsByIndex(BGSKeyword::KeywordType aeType);
    static void ClearTypedKeywordArrays();
    virtual bool SetFormEditorID(const char *);
    virtual const char * GetFormEditorID() const;
    static const unsigned int InvalidTypedKeywordIndexC;
    static const unsigned int uiTypeID;
protected:
    static BSTArray<BGSKeyword *, BSTArrayHeapAllocator> pTypedKeywordsA[19];
private:
    BSFixedString cFormEditorID;  // 0x20
};

template <int T>
class BGSTypedKeywordValue {
public:
    BGSTypedKeywordValue();
    void Clear();
    BGSKeyword * GetKeyword() const;
    void SetKeyword(BGSKeyword * apKeyword);
    void Load(unsigned int auiID, TESForm * apOwner);
    void Load(BSStreamer::ScrapStreamer & auiID, TESForm * apOwner);
    void Load(TESFile * auiID, TESForm * apOwner);
    void Copy(const BGSTypedKeywordValue<T> & arCopyFrom, TESForm * apOwner);
protected:
    unsigned short KeywordIndex;
};

template <int T>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValueArray();
    ~BGSTypedKeywordValueArray();
    void Clear();
    unsigned int QSize() const;
    BGSKeyword * GetKeyword(unsigned int auiIndex) const;
    unsigned int FindKeyword(BGSKeyword * apKeyword) const;
    bool HasKeyword(BGSKeyword * apKeyword) const;
    void LoadData(BSStreamer::ScrapStreamer & apFile, TESForm * apOwner);
    void LoadData(TESFile * apFile, TESForm * apOwner);
    void Copy(const BGSTypedKeywordValueArray<T> & arCopyFrom, TESForm * apOwner);
    void AddKeyword(BGSKeyword * apKeyword);
    void RemoveKeyword(BGSKeyword * apKeyword);
protected:
    BGSTypedKeywordValue<T> * pArray;
    unsigned int uiSize;
};
