#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/tesfullname.h"

class BGSKeyword;
class BSTArrayHeapAllocator;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
struct INSTANCE_FILTER;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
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
        Data();
        ~Data();
        bool CompareName(const BGSMod::Template::Item::Data &) const;
        void ClearName();
        void CloneNameKeywords();
        void Load(BSStreamer::ScrapStreamer & arStream);
        unsigned int GetSaveSize() const;
        void Save(BSStreamer::ScrapStreamer &) const;
    private:
        BGSMod::Template::Item::Data & operator=(const BGSMod::Template::Item::Data &);
    public:
        BGSKeyword ** pNameKeywordA;  // 0x18
        unsigned short usLevelMin;  // 0x20
        unsigned short usLevelMax;  // 0x22
        unsigned short usParent;  // 0x24
        unsigned char cTierStartLevel;  // 0x26
        unsigned char cAltLevelsPerTier;  // 0x27
        unsigned char cKeywords;  // 0x28
        bool bDefault;  // 0x29
        bool bFullNameEditorOnly;  // 0x2a
    };
    Item(const BGSMod::Template::Item & arItem, BGSMod::Template::Item::Data & arData);
    Item(const BGSMod::Template::Item & arData);
    Item(BGSMod::Template::Item::Data & arData);
    Item();
    virtual ~Item();
    BGSMod::Template::Item::Data & GetData(BGSMod::Template::Item::Data & arDest) const;
    bool HasNameKeyword(const BGSKeyword * apKeyword) const;
    void SetFullNameEditorOnly(bool abTF);
    bool QFullNameEditorOnly() const;
    bool PassesFilter(const INSTANCE_FILTER & arFilter) const;
    void SetName(BGSMod::Template::Item::Data & arData);
    void ClearName();
    void SetLevelMin(unsigned int auiLevelMin);
    unsigned char QLevelMin() const;
    void SetLevelMax(unsigned int auiLevelMax);
    unsigned char QLevelMax() const;
    unsigned char GetCalcLevelMin() const;
    unsigned char GetCalcLevelMax() const;
    bool CheckLevel(unsigned char aucTestLevel) const;
    void SetParent(unsigned short ausParent);
    unsigned short QParent() const;
    BGSMod::Template::Item * GetParentItem() const;
    bool IsDescendantOf(const BGSMod::Template::Item & arAntecedant) const;
    BGSMod::Template::Items * QParentTemplate() const;
    unsigned char QTierStartLevel() const;
    unsigned char QAltLevelsPerTier() const;
    void SetDefault(bool abTF);
    bool QDefault() const;
    unsigned char QKeywordCount() const;
    void Set(BGSMod::Template::Item::Data & arData);
    bool Compare(const BGSMod::Template::Item &) const;
protected:
    void Load(TESFile * apFile);
    void Init(TESForm * apOwner);
    void SetTemplate(BGSMod::Template::Items * apTemplate);
private:
    void CopyNameTo(BGSMod::Template::Item::Data & arDest) const;
    BGSMod::Template::Items * pParentTemplate;  // 0x20
    BGSKeyword ** pNameKeywordA;  // 0x28
    unsigned short usParent;  // 0x30
    unsigned char cLevelMin;  // 0x32
    unsigned char cLevelMax;  // 0x33
    unsigned char cKeywords;  // 0x34
    unsigned char cTierStartLevel;  // 0x35
    unsigned char cAltLevelsPerTier;  // 0x36
    bool bDefault : 1;  // 0x37
    bool bFullNameEditorOnly : 1;  // 0x37
};

class Items : public BaseFormComponent {
public:
    typedef BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator> ItemArray;
    Items();
    virtual ~Items();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC, TESForm * apOwner);
    virtual void CopyComponent(BaseFormComponent *);
    virtual void InitComponent(TESForm * apOwner);
    void Load(TESFile * apFile);
    BGSMod::Template::Item * Add(BGSMod::Template::Item::Data & arData);
    unsigned int QCount() const;
    BGSMod::Template::Item * GetItem(unsigned int auiIndex) const;
    BGSMod::Template::Item * operator[](unsigned int) const;
    static bool CreateInstanceDataForReference(TESObjectREFR * apRef, const INSTANCE_FILTER * apInstanceFilter, bool abUseDefault);
    static bool CreateInstanceDataForObjectAndExtra(TESBoundObject & arObject, ExtraDataList & arExtra, const INSTANCE_FILTER * apInstanceFilter, bool abUseDefault);
    static const unsigned int uiComponentType;
protected:
    BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator> ItemA;  // 0x8
};

namespace Utility {

class CollectItemFunctor {
public:
    virtual bool GetPossibleOnly() = 0;
    virtual void Row_Prepare() = 0;
    virtual void Row_HandleAttachment(const BGSMod::Attachment::Instance *) = 0;
    virtual bool Row_CreateInstanceData(const TESBoundObject &, BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void Row_Process(const BGSMod::Template::Item *, bool) = 0;
    CollectItemFunctor(unsigned int);
    unsigned int GetLevel();
private:
    unsigned int uiLevel;  // 0x8
};

}  // namespace Utility

}  // namespace Template

}  // namespace BGSMod
