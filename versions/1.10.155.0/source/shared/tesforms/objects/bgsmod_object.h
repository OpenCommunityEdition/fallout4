#pragma once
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
namespace BGSMod { namespace Attachment { class LoadData; class Mod; template <int T> class LoadDataT; }}
namespace BSModelDB { class HandleListHead; }
namespace BSStreamer { class ScrapStreamer; }
namespace TESModelDB { class TESQueuedHandles; }

namespace BGSMod {

namespace Attachment {

template <int T>
class LoadDataT {
    // TODO LoadDataT: DEPENDENT LoadDataT(const BGSMod::Attachment::LoadDataT<T> &)
    // TODO LoadDataT: DEPENDENT LoadDataT(TESObjectREFR *, NiNode *, const BSModelDB::DBTraits::ArgsType &, BSModelDB::HandleListHead *)
    // TODO Push: DEPENDENT Push(NiAVObject *)
    // TODO operator[]: const NiPointer<NiAVObject> & operator[](DEPENDENT)
public:
    const NiPointer<NiNode> & QParent() const;
    TESObjectREFR * QOwner() const;
    const NiPointer<NiAVObject> & Pop();
    // TODO Reset: DEPENDENT Reset()
    const NiPointer<NiAVObject> & GetNext();
    // TODO AddHandle: DEPENDENT AddHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &&)
private:
    BGSMod::Attachment::LoadDataT<T> & operator=(const BGSMod::Attachment::LoadDataT<T> &);
    // TODO uiStackCount: its type differs between instantiations, such as unsigned int
    // TODO uiIterator: its type differs between instantiations, such as unsigned int
public:
    const BSModelDB::DBTraits::ArgsType & Args;
private:
    NiPointer<NiAVObject> spStackA[100];
    BSModelDB::HandleListHead * pHandleList;
    TESObjectREFR * pOwner;
    NiPointer<NiNode> spParent;
};

class LoadData : public BGSMod::Attachment::LoadDataT<100> {
public:
    LoadData(TESObjectREFR * apOwner, NiNode * apParent, const BSModelDB::DBTraits::ArgsType & arArgs, BSModelDB::HandleListHead * apHandleList);
};

class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap, public BGSMod::Container {
public:
    struct Data : public BGSMod::Container::Data {
        Data();
        bool Compare(const BGSMod::Attachment::Mod::Data &) const;
        void Load(BSStreamer::ScrapStreamer & arStream);
        unsigned int GetSaveSize() const;
        void Save(BSStreamer::ScrapStreamer &) const;
        unsigned char cTargetFormType;  // 0x18
        unsigned char cMaxRank;  // 0x19
        unsigned char cLvlsPerTierScaledOffset;  // 0x1a
        bool bOptional;  // 0x1b
        bool bChildrenExclusive;  // 0x1c
    };
    Mod(const BGSMod::Attachment::Mod::Data & arData);
    Mod();
    virtual ~Mod();
    BGSMod::Attachment::Mod::Data & GetData(BGSMod::Attachment::Mod::Data & arDest) const;
    void Set(const BGSMod::Attachment::Mod::Data & arData);
    ENUM_FORM_ID QTarget() const;
    void SetTarget(ENUM_FORM_ID aeTarget);
    unsigned char QMaxRank() const;
    void SetMaxRank(unsigned char acVal);
    unsigned char QLvlsPerTierScaledOffset() const;
    void SetLvlsPerTierScaledOffset(unsigned char acVal);
    char QPriority() const;
    const BGSTypedKeywordValue<2> & QAttachPoint() const;
    bool QLegendaryMod() const;
    bool QOptional() const;
    void SetOptional(bool abTF);
    bool QChildrenExclusive() const;
    void SetChildrenExclusive(bool abTF);
    bool CanBeUsedOnForm(TESForm * apForm, const ExtraDataList & arExtra) const;
    bool HasAttachParent(BGSKeyword * apAttachPoint) const;
    const BGSAttachParentArray & QAttachParents() const;
    bool HasFilterKeyword(BGSKeyword * apKeyword) const;
    unsigned int GetFilterChance(const INSTANCE_FILTER & arFilter, const BGSMod::Attachment::Mod * apParentMod, bool & arbOutDefault) const;
    TESObjectMISC * GetLooseMod() const;
    void SetLooseMod(TESObjectMISC * apMod);
    bool QModCollection() const;
    bool GetHighResOrFirstPersonModelName(bool abFirstPerson, char * apOutModelNameBuffer, unsigned int auiOutModelNameBufferSize) const;
    bool GetHighResLODModel(char * asBuffer, unsigned int auiBufferSize) const;
    bool GetFirstPersonModel(char * asBuffer, unsigned int auiBufferSize) const;
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject & arObject, const BGSMod::Attachment::Mod & arMod);
    static void FindModsForLooseMod(TESObjectMISC * apLooseMod, BSScrapArray<BGSMod::Attachment::Mod *> & arModA);
    static unsigned char CalculateModRank(TESForm * apForm, BGSMod::Attachment::Mod & arMod, const INSTANCE_FILTER & arFilter, bool abEpic);
    static const char * GetRankSuffix(unsigned int auiRank);
    unsigned int Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> & arQueue, BSModelDB::DBTraits::ArgsType & arArgs, bool aForPlayer);
    unsigned int Queue(TESModelDB::TESQueuedHandles & arQueue, BSModelDB::DBTraits::ArgsType & arArgs, bool aForPlayer) const;
    NiNode * Demand3D(BGSMod::Attachment::LoadData & arData, bool abHighResLODModel, bool abFirstPerson) const;
private:
    unsigned int Attach3D(NiNode * apParent, NiNode * apChild, const char * apSuffix) const;
public:
    unsigned int Attach3D(BGSMod::Attachment::LoadData & arData, const char * apSuffix) const;
    bool TryAttach3DRecurse(NiNode * apRoot, const char * apSuffix, const TBO_InstanceData * apBaseInstanceData) const;
private:
    void Reset();
    void Endian();
    BGSTypedKeywordValueArray<5> * AddModAssociationArray() const;
    BGSTypedKeywordValueArray<5> * GetModAssociationArray() const;
    void FreeModAssociationArray() const;
public:
    static const unsigned int uiTypeID;
private:
    BGSAttachParentArray AttachParents;  // 0x98
    BGSTypedKeywordValueArray<4> FilterKeywords;  // 0xb0
    BGSTypedKeywordValue<2> pAttachPoint;  // 0xc0
    unsigned char cTargetFormType;  // 0xc2
    unsigned char cMaxRank;  // 0xc3
    unsigned char cLvlsPerTierScaledOffset;  // 0xc4
    char cPriority;  // 0xc5
    bool bOptional : 1;  // 0xc6
    bool bChildrenExclusive : 1;  // 0xc6
};

}  // namespace Attachment

}  // namespace BGSMod
