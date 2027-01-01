#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/ikeywordformbase.h"

class BGSKeyword;
class BGSKeywordForm;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESForm;
template <class T> class BSScrapArray;
namespace BGSMod { namespace Property { class Mod; }}

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
protected:
    virtual BGSKeyword * GetDefaultKeyword() const;
public:
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    void Load(TESFile * apFile);
    virtual void InitComponent(TESForm * apOwner);
    const BGSKeywordForm * GetInstanceKeywordData(const TBO_InstanceData * apData) const;
    virtual bool HasKeyword(const BGSKeyword * apKeyword, const TBO_InstanceData * apData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword *> & arOutKeywordA, const TBO_InstanceData * apData) const;
    bool IsEmpty() const;
    static BGSKeywordForm * GetFormAsKeywordForm(TESForm * apForm);
    static const BGSKeywordForm * GetFormAsKeywordFormConst(const TESForm * apForm);
    void ClearAllKeywords();
    void AddKeyword(BGSKeyword * apKeyword);
    void RemoveKeyword(BGSKeyword * apKeyword);
    static void ModKeywords(TBO_InstanceData & arData, const BGSMod::Property::Mod & arMod, const TESBoundObject * apObj, unsigned char acRank);
private:
    bool ContainsKeyword(const BGSKeyword * apKW) const;
public:
    static const unsigned int uiComponentType;
private:
    BGSKeyword ** pKeywordsA;  // 0x10
    unsigned int uiNumKeywords;  // 0x18
};
