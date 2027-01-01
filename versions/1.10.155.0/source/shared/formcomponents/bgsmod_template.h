#pragma once
#include "bssystem/bstsmartpointer.h"
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/tesfullname.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\objects\\../../FormComponents/BGSMod_Template.h"

class BGSKeyword;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
struct INSTANCE_FILTER;
template <class T, template <class> class U> class BSTSmartPointer;
namespace BGSMod { namespace Attachment { struct Instance; }}
namespace BGSMod { namespace Template { class Item; class Items; }}
namespace BSStreamer { class ScrapStreamer; }

namespace BGSMod {

namespace Template {

class Item : public TESFullName, public BGSMod::Container {
public:
    struct Data : public BGSMod::Container::Data {
    private:
        Data(const BGSMod::Template::Item::Data &);
    public:
        Data() :
            pNameKeywordA(0),
            usLevelMin(0),
            usLevelMax(0),
            usParent(0xFFFF),
            cTierStartLevel(0),
            cAltLevelsPerTier(0),
            cKeywords(0),
            bDefault(false),
            bFullNameEditorOnly(false) {
        }
        ~Data() {}
        bool CompareName(const BGSMod::Template::Item::Data &) const;
        void ClearName();
        void CloneNameKeywords();
        void Load(BSStreamer::ScrapStreamer &arStream);
        unsigned int GetSaveSize() const;
        void Save(BSStreamer::ScrapStreamer &) const;
    private:
        BGSMod::Template::Item::Data &operator=(const BGSMod::Template::Item::Data &);
    public:
        BGSKeyword **pNameKeywordA;
        unsigned short usLevelMin;
        unsigned short usLevelMax;
        unsigned short usParent;
        unsigned char cTierStartLevel;
        unsigned char cAltLevelsPerTier;
        unsigned char cKeywords;
        bool bDefault;
        bool bFullNameEditorOnly;
    };
    Item(const BGSMod::Template::Item &arItem, BGSMod::Template::Item::Data &arData);
    Item(const BGSMod::Template::Item &arData);
    Item(BGSMod::Template::Item::Data &arData) : pParentTemplate(0), pNameKeywordA(0), cKeywords(0), bDefault(false),
            bFullNameEditorOnly(false) { Set(arData); }
    Item() :
        pParentTemplate(0), pNameKeywordA(0), usParent(0xFFFF), cLevelMin(0), cLevelMax(0), cKeywords(0), cTierStartLevel(0),
                cAltLevelsPerTier(0), bDefault(false),
        bFullNameEditorOnly(false) {}
    virtual ~Item() {
        cKeywords = 0;
        delete[] pNameKeywordA;
        pNameKeywordA = 0;
    }
    BGSMod::Template::Item::Data &GetData(BGSMod::Template::Item::Data &arDest) const {
        arDest.cKeywords = cKeywords;
        arDest.pNameKeywordA = pNameKeywordA;
        arDest.usLevelMin = cLevelMin;
        arDest.usLevelMax = cLevelMax;
        arDest.usParent = usParent;
        arDest.cTierStartLevel = cTierStartLevel;
        arDest.cAltLevelsPerTier = cAltLevelsPerTier;
        arDest.bFullNameEditorOnly = bFullNameEditorOnly;
        arDest.bDefault = bDefault;
        BGSMod::Container::GetData(arDest);
        return arDest;
    }
    bool HasNameKeyword(const BGSKeyword *apKeyword) const {
        bool bfound = false;
        if (cKeywords) {
            BSASSERT(208, pNameKeywordA, "Null keyword array pointer");
            for (unsigned int i = 0; i < cKeywords && !bfound; ++i)
                bfound = pNameKeywordA[i] == apKeyword;
        }
        if (!bfound) {
            const BGSMod::Template::Item *pparent = GetParentItem();
            if (pparent)
                bfound = pparent->HasNameKeyword(apKeyword);
        }
        return bfound;
    }
    void SetFullNameEditorOnly(bool abTF) { bFullNameEditorOnly = abTF; }
    bool QFullNameEditorOnly() const { return bFullNameEditorOnly; }
    bool PassesFilter(const INSTANCE_FILTER &arFilter) const;
    void SetName(BGSMod::Template::Item::Data &arData);
    void ClearName();
    void SetLevelMin(unsigned int auiLevelMin) { cLevelMin = auiLevelMin; }
    unsigned char QLevelMin() const { return cLevelMin; }
    void SetLevelMax(unsigned int auiLevelMax) { cLevelMax = auiLevelMax; }
    unsigned char QLevelMax() const { return cLevelMax; }
    unsigned char GetCalcLevelMin() const;
    unsigned char GetCalcLevelMax() const;
    bool CheckLevel(unsigned char aucTestLevel) const;
    void SetParent(unsigned short ausParent) { usParent = ausParent; }
    unsigned short QParent() const { return usParent; }
    BGSMod::Template::Item *GetParentItem() const;
    bool IsDescendantOf(const BGSMod::Template::Item &arAntecedant) const;
    BGSMod::Template::Items *QParentTemplate() const { return pParentTemplate; }
    unsigned char QTierStartLevel() const { return cTierStartLevel; }
    unsigned char QAltLevelsPerTier() const { return cAltLevelsPerTier; }
    void SetDefault(bool abTF) { bDefault = abTF; }
    bool QDefault() const { return bDefault; }
    unsigned char QKeywordCount() const { return cKeywords; }
    void Set(BGSMod::Template::Item::Data &arData);
    bool Compare(const BGSMod::Template::Item &) const;
protected:
    void Load(TESFile *apFile);
    void Init(TESForm *apOwner);
    void SetTemplate(BGSMod::Template::Items *apTemplate) { pParentTemplate = apTemplate; }
private:
    void CopyNameTo(BGSMod::Template::Item::Data &arDest) const;
public:
    template <class Functor>
    void ForNameKeyword(Functor aFunctor, bool abRecurse) const {
        if (cKeywords) {
            BSASSERT(179, pNameKeywordA, "Null keyword array pointer");
            for (unsigned int i = 0; i < cKeywords; ++i) {
                if (aFunctor(pNameKeywordA[i]) == BSContainer::Stop)
                    return;
            }
        }
        if (abRecurse) {
            BGSMod::Template::Item *pparent = GetParentItem();
            if (pparent)
                pparent->ForNameKeyword(aFunctor, abRecurse);
        }
    }

    // The attachments of this item and then of its parents, without those whose attach point an item before has used.
    template <class Functor>
    void ForEachUniqueAttachmentInHierarchy(const Functor &arFunc) const {
        BSTScrapHashMap<BGSKeyword *, unsigned int> usedattachpointmap;
        unsigned int uiindex = 0;
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        const BGSMod::Template::Item *pitem = this;
        while (pitem && eresult == BSContainer::Continue) {
            pitem->ForEachAttachment([&](const BGSMod::Attachment::Instance &arInst) -> BSContainer::ForEachResult {
                if (arInst.pMod) {
                    BGSKeyword *pkeyword = arInst.pMod->QAttachPoint().GetKeyword();
                    unsigned int uiusedindex = 0xFFFFFFFF;
                    if (pkeyword && !usedattachpointmap.GetAt(pkeyword, uiusedindex))
                        usedattachpointmap.SetAt(pkeyword, uiindex);
                    if (uiusedindex == 0xFFFFFFFF || uiusedindex == uiindex)
                        eresult = arFunc(arInst);
                }
                return eresult;
            });
            if (eresult == BSContainer::Continue) {
                ++uiindex;
                pitem = pitem->GetParentItem();
            }
        }
    }
private:
    BGSMod::Template::Items *pParentTemplate;
    BGSKeyword **pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

class Items : public BaseFormComponent {
public:
    typedef BSTArray<BGSMod::Template::Item *> ItemArray;
    Items() {}
    virtual ~Items();
    virtual unsigned int GetFormComponentType() const { return 'TJBO'; }
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *) {}
    virtual void InitComponent(TESForm *apOwner);
    void Load(TESFile *apFile);
    BGSMod::Template::Item *Add(BGSMod::Template::Item::Data &arData);
    unsigned int QCount() const { return ItemA.QSize(); }
    BGSMod::Template::Item *GetItem(unsigned int auiIndex) const { return ItemA[auiIndex]; }
    BGSMod::Template::Item *operator[](unsigned int) const;
    static bool CreateInstanceDataForReference(TESObjectREFR *apRef, const INSTANCE_FILTER *apInstanceFilter, bool abUseDefault);
    static bool CreateInstanceDataForObjectAndExtra(TESBoundObject &arObject, ExtraDataList &arExtra,
                                                    const INSTANCE_FILTER *apInstanceFilter, bool abUseDefault);

    template <class Functor>
    void ForEachItem(const Functor &arFunctor) const { ItemA.ForEach(arFunctor); }

    static const unsigned int uiComponentType = 'TJBO';
protected:
    BSTArray<BGSMod::Template::Item *> ItemA;
};

namespace Utility {

class CollectItemFunctor {
public:
    virtual bool GetPossibleOnly() = 0;
    virtual void Row_Prepare() = 0;
    virtual void Row_HandleAttachment(const BGSMod::Attachment::Instance *) = 0;
    virtual bool Row_CreateInstanceData(const TESBoundObject &, BSTSmartPointer<TBO_InstanceData> &) = 0;
    virtual void Row_Process(const BGSMod::Template::Item *, bool) = 0;
    CollectItemFunctor(unsigned int);
    unsigned int GetLevel();
private:
    unsigned int uiLevel;
};

}  // namespace Utility

}  // namespace Template

}  // namespace BGSMod

#ifdef BETAVERSION
namespace BGSMod { namespace Attachment { class Mod; }}

namespace BGSMod { namespace Template { namespace Utility {

class OutputModsFunctor {
public:
    virtual void OutputTemplateItem(const char *) = 0;
    virtual void OutputMod(const BGSMod::Attachment::Mod &, unsigned char) = 0;
    virtual void OutputPropertyMod(const char *) = 0;
};

}}}  // namespace BGSMod::Template::Utility
#endif
