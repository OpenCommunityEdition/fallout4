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
    virtual BGSKeyword *GetDefaultKeyword() const { return 0; }
public:
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    void Load(TESFile *apFile);
    virtual void InitComponent(TESForm *apOwner);
    const BGSKeywordForm *GetInstanceKeywordData(const TBO_InstanceData *apData) const;
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword *> &arOutKeywordA, const TBO_InstanceData *apData) const;
    bool IsEmpty() const { return uiNumKeywords == 0; }
    static BGSKeywordForm *GetFormAsKeywordForm(TESForm *apForm);
    static const BGSKeywordForm *GetFormAsKeywordFormConst(const TESForm *apForm);
    void ClearAllKeywords();
    void AddKeyword(BGSKeyword *apKeyword);
    void RemoveKeyword(BGSKeyword *apKeyword);
    // The default keyword, if there is one, comes last.
    template <class Functor>
    void ForEachKeyword(Functor &arFunc) const {
        for (unsigned int i = 0; i < uiNumKeywords; ++i) {
            BSContainer::ForEachResult result = arFunc(pKeywordsA[i]);
            if (result != BSContainer::Continue)
                i = uiNumKeywords;
        }
        BGSKeyword *pdef = GetDefaultKeyword();
        if (pdef)
            arFunc(pdef);
    }

    template <class Functor>
    void ForEachKeyword(const Functor &arFunc) const {
        for (unsigned int i = 0; i < uiNumKeywords; ++i) {
            BSContainer::ForEachResult result = arFunc(pKeywordsA[i]);
            if (result != BSContainer::Continue)
                i = uiNumKeywords;
        }
        BGSKeyword *pdef = GetDefaultKeyword();
        if (pdef)
            arFunc(pdef);
    }
    static void ModKeywords(TBO_InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                            unsigned char acRank);
private:
    bool ContainsKeyword(const BGSKeyword *apKW) const {
        bool bfound = false;
        for (unsigned int i = 0; i < uiNumKeywords && !bfound; ++i)
            bfound = pKeywordsA[i] == apKW;
        return bfound;
    }
public:
    static const unsigned int uiComponentType = 'DWKC';
private:
    BGSKeyword **pKeywordsA;
    unsigned int uiNumKeywords;
};
