#pragma once
#include <utility>
#include "bscore/bsassert.h"
#include "bsmain/bsmodeldb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#ifdef BS_ALT_BGSMOD_OBJECT   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\extradata\\../TESForms/Objects/BGSMod_Object.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\objects\\BGSMod_Object.h"
#endif

class BGSKeyword;
class ExtraDataList;
class NiAVObject;
class NiNode;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESObjectMISC;
class TESObjectREFR;
struct INSTANCE_FILTER;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class BSScrapArray;
namespace BGSMod { namespace Attachment { class LoadData; class Mod; template <int iStackSize> class LoadDataT; }}
namespace BSModelDB { class HandleListHead; }
namespace BSStreamer { class ScrapStreamer; }
namespace TESModelDB { class TESQueuedHandles; }

namespace BGSMod {

namespace Attachment {

// What the attaching of mods to a reference goes through: the objects to attach to, the last of them on top.
template <int iStackSize>
class LoadDataT {
    LoadDataT(const BGSMod::Attachment::LoadDataT<iStackSize> &);

public:
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

    LoadDataT(TESObjectREFR *apOwner, NiNode *apParent, const BSModelDB::DBTraits::ArgsType &arArgs,
              BSModelDB::HandleListHead *apHandleList)
        : Args(arArgs), pHandleList(apHandleList), pOwner(apOwner), spParent(apParent), uiStackCount(0), uiIterator(0) {}

    void Push(NiAVObject *apObject) {
        BSASSERT(111, uiStackCount < iStackSize, "LoadData stack overflow.");
        spStackA[uiStackCount++] = apObject;
    }
    const NiPointer<NiAVObject> &operator[](unsigned int auiIndex) {
        BSASSERT(119, auiIndex < uiStackCount, "Index out of bounds.");
        return spStackA[auiIndex];
    }

    const NiPointer<NiNode> &QParent() const { return spParent; }
    TESObjectREFR *QOwner() const { return pOwner; }
    const NiPointer<NiAVObject> &Pop();
    void Reset() { uiIterator = 0; }
    const NiPointer<NiAVObject> &GetNext() { return (*this)[uiIterator++]; }

    void AddHandle(ModelHandle &&aHandle) {
        if (pHandleList)
            pHandleList->Add(std::move(aHandle));
        else if (pOwner && pOwner->GetLoadedData())
            pOwner->GetLoadedData()->HandleList.Add(std::move(aHandle));
    }

    // Down from the one below the top, and then all from the bottom up, until arFunctor(object) returns Stop.
    template <class Functor>
    void ForEachStackEntry(const Functor &arFunctor) {
        unsigned int uicount = uiStackCount;
        if (uicount) {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            --uicount;
            while (uicount && eresult == BSContainer::Continue)
                eresult = arFunctor(spStackA[--uicount]);
            for (unsigned int i = 0; eresult == BSContainer::Continue && i < uiStackCount; ++i)
                eresult = arFunctor(spStackA[i]);
        }
    }

private:
    BGSMod::Attachment::LoadDataT<iStackSize> &operator=(const BGSMod::Attachment::LoadDataT<iStackSize> &);

public:
    const BSModelDB::DBTraits::ArgsType &Args;

private:
    NiPointer<NiAVObject> spStackA[iStackSize];
    BSModelDB::HandleListHead *pHandleList;
    TESObjectREFR *pOwner;
    NiPointer<NiNode> spParent;
    unsigned int uiStackCount;
    unsigned int uiIterator;
};

class LoadData : public BGSMod::Attachment::LoadDataT<100> {
public:
    LoadData(TESObjectREFR *apOwner, NiNode *apParent, const BSModelDB::DBTraits::ArgsType &arArgs, BSModelDB::HandleListHead *apHandleList)
        : BGSMod::Attachment::LoadDataT<100>(apOwner, apParent, arArgs, apHandleList) {}
};

class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap, public BGSMod::Container {
public:
    struct Data : public BGSMod::Container::Data {
        Data() {
            cTargetFormType = 43;
            cMaxRank = 0;
            cLvlsPerTierScaledOffset = 0;
            bOptional = false;
            bChildrenExclusive = false;
        }
        bool Compare(const BGSMod::Attachment::Mod::Data &) const;
        void Load(BSStreamer::ScrapStreamer &arStream);
        unsigned int GetSaveSize() const;
        void Save(BSStreamer::ScrapStreamer &) const;
        unsigned char cTargetFormType;
        unsigned char cMaxRank;
        unsigned char cLvlsPerTierScaledOffset;
        bool bOptional;
        bool bChildrenExclusive;
    };
    Mod(const BGSMod::Attachment::Mod::Data &arData);
    Mod();
    virtual ~Mod();
    BGSMod::Attachment::Mod::Data &GetData(BGSMod::Attachment::Mod::Data &arDest) const {
        arDest.bOptional = bOptional;
        arDest.bChildrenExclusive = bChildrenExclusive;
        arDest.cTargetFormType = cTargetFormType;
        arDest.cMaxRank = cMaxRank;
        arDest.cLvlsPerTierScaledOffset = cLvlsPerTierScaledOffset;
        BGSMod::Container::GetData(arDest);
        return arDest;
    }
    void Set(const BGSMod::Attachment::Mod::Data &arData);
    ENUM_FORM_ID QTarget() const { return static_cast<ENUM_FORM_ID>(cTargetFormType); }
    void SetTarget(ENUM_FORM_ID aeTarget) { cTargetFormType = aeTarget; }
    unsigned char QMaxRank() const { return cMaxRank; }
    void SetMaxRank(unsigned char acVal) { cMaxRank = acVal; }
    unsigned char QLvlsPerTierScaledOffset() const { return cLvlsPerTierScaledOffset; }
    void SetLvlsPerTierScaledOffset(unsigned char acVal) { cLvlsPerTierScaledOffset = acVal; }
    char QPriority() const { return cPriority; }
    const BGSTypedKeywordValue<2> &QAttachPoint() const { return pAttachPoint; }
    bool QLegendaryMod() const { return (GetFormFlags() & 0x10) ? true : false; }
    bool QOptional() const { return bOptional; }
    void SetOptional(bool abTF) { bOptional = abTF; }
    bool QChildrenExclusive() const { return bChildrenExclusive; }
    void SetChildrenExclusive(bool abTF) { bChildrenExclusive = abTF; }
    bool CanBeUsedOnForm(TESForm *apForm, const ExtraDataList &arExtra) const;
    bool HasAttachParent(BGSKeyword *apAttachPoint) const;
    const BGSAttachParentArray &QAttachParents() const { return AttachParents; }
    bool HasFilterKeyword(BGSKeyword *apKeyword) const { return FilterKeywords.HasKeyword(apKeyword); }
    unsigned int GetFilterChance(const INSTANCE_FILTER &arFilter, const BGSMod::Attachment::Mod *apParentMod, bool &arbOutDefault) const;
    TESObjectMISC *GetLooseMod() const;
    void SetLooseMod(TESObjectMISC *apMod);
    bool QModCollection() const { return (GetFormFlags() & 0x80) ? true : false; }
    bool GetHighResOrFirstPersonModelName(bool abFirstPerson, char *apOutModelNameBuffer, unsigned int auiOutModelNameBufferSize) const;
    bool GetHighResLODModel(char *asBuffer, unsigned int auiBufferSize) const;
    bool GetFirstPersonModel(char *asBuffer, unsigned int auiBufferSize) const;
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject &arObject, const BGSMod::Attachment::Mod &arMod);
    static void FindModsForLooseMod(TESObjectMISC *apLooseMod, BSScrapArray<BGSMod::Attachment::Mod *> &arModA);
    static unsigned char CalculateModRank(TESForm *apForm, BGSMod::Attachment::Mod &arMod, const INSTANCE_FILTER &arFilter, bool abEpic);
    static const char *GetRankSuffix(unsigned int auiRank);
    unsigned int Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> &arQueue, BSModelDB::DBTraits::ArgsType &arArgs, bool aForPlayer);
    unsigned int Queue(TESModelDB::TESQueuedHandles &arQueue, BSModelDB::DBTraits::ArgsType &arArgs, bool aForPlayer) const;
    NiNode *Demand3D(BGSMod::Attachment::LoadData &arData, bool abHighResLODModel, bool abFirstPerson) const;
private:
    unsigned int Attach3D(NiNode *apParent, NiNode *apChild, const char *apSuffix) const;
public:
    unsigned int Attach3D(BGSMod::Attachment::LoadData &arData, const char *apSuffix) const;
    bool TryAttach3DRecurse(NiNode *apRoot, const char *apSuffix, const TBO_InstanceData *apBaseInstanceData) const;
private:
    void Reset();
    void Endian();
    BGSTypedKeywordValueArray<5> *AddModAssociationArray() const;
    BGSTypedKeywordValueArray<5> *GetModAssociationArray() const;
    void FreeModAssociationArray() const;
public:
    template <class Functor>
    void ForEachFilterKeyword(const Functor &arFunc) const { FilterKeywords.ForEachKeyword(arFunc); }
public:
    static const unsigned int uiTypeID = OMOD_ID;
private:
    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
    unsigned char cMaxRank;
    unsigned char cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};

}  // namespace Attachment

}  // namespace BGSMod
