#pragma once
#include "bscore/bstobjectarena.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "bscore/bsttuple.h"
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bsmain/bsdatabuffer.h"

class BGSKeyword;
class BSDataBufferHeapAllocator;
class TESForm;
struct BSTObjectArenaScrapAlloc;
struct INSTANCE_FILTER;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace BGSMod { class Container; }
namespace BGSMod { namespace Attachment { class Mod; struct Instance; }}
namespace BGSMod { namespace Property { class BridgeI; class Mod; }}
namespace BSStreamer { class ScrapStreamer; }

namespace BGSMod {

namespace Attachment {

struct Instance {
    Instance(BGSMod::Attachment::Mod *apMod) : pMod(apMod), ucIndex(0), bOptional(false), bChildrenExclusive(false) {}
    void Init(TESForm *apOwner);
    bool Compare(const BGSMod::Attachment::Instance &arComp) const;
    void Save(BSStreamer::ScrapStreamer &arStream) const;
    void Load(BSStreamer::ScrapStreamer &arStream);
    BGSMod::Attachment::Mod *pMod;
    unsigned char ucIndex;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};

}  // namespace Attachment

enum BLOCKIDS {
    BID_OMOD,
    BID_PMOD,
};

struct ObjectIndexData {
    unsigned int uiObjectID;
    unsigned char ucIndex;
    unsigned char ucRank;
    unsigned char bDisabled;
};

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    struct Data {
        Data() : AttachmentA(0), PropertyModA(0), uiAttachmentCount(0), uiPropertyModCount(0) {}
        bool Compare(const BGSMod::Container::Data &arData) const;
        void Load(BSStreamer::ScrapStreamer &arStream);
        unsigned int GetSaveSize() const;
        void Save(BSStreamer::ScrapStreamer &arStream) const;

        template <class Functor>
        void ForEachAttachment(const Functor &arFunctor) const {
            if (AttachmentA) {
                for (unsigned int i = 0; i < uiAttachmentCount; ++i)
                    arFunctor(AttachmentA[i]);
            }
        }

        template <class Functor>
        void ForEachPropertyMod(const Functor &arFunctor) const {
            if (PropertyModA) {
                for (unsigned int i = 0; i < uiPropertyModCount; ++i)
                    arFunctor(PropertyModA[i]);
            }
        }

        BGSMod::Attachment::Instance *AttachmentA;
        BGSMod::Property::Mod *PropertyModA;
        unsigned int uiAttachmentCount;
        unsigned int uiPropertyModCount;
    };
    Container(const BGSMod::Container &arCopy, const BGSMod::Container::Data &arData);
    Container(const BGSMod::Container &arCopy);
    Container(const BGSMod::Container::Data &arCopy);
    Container() : BSTDataBuffer<2, BSDataBufferHeapAllocator>(0) {}
    void Set(const BGSMod::Container::Data &arData);
    void CollectAttachments(const INSTANCE_FILTER &arFilter, BSScrapArray<BGSMod::Attachment::Instance> &arOutModA,
                            BSScrapArray<const BGSKeyword *> &arOutParentA,
                            BSScrapArray<BSTTuple<const BGSKeyword *, unsigned int> > &arUsedParentsA) const;
    static BSTDataBuffer<1, BSDataBufferHeapAllocator> *MakeInstance(const BSScrapArray<const BGSMod::Container *> &arContA,
                                                                     BSTObjectArena<BGSMod::Attachment::Instance> *apModsA,
                                                                     TESForm *apParentForm, const INSTANCE_FILTER &arFilter);
    BGSMod::Attachment::Instance *Attachments(unsigned int &arCount) const {
        return GetBuffer<BGSMod::Attachment::Instance>(0, arCount);
    }
    BGSMod::Property::Mod *PropertyMods(unsigned int &arCount) const { return GetBuffer<BGSMod::Property::Mod>(1, arCount); }
    BGSMod::Container::Data &GetData(BGSMod::Container::Data &arDest) const {
        arDest.AttachmentA = Attachments(arDest.uiAttachmentCount);
        arDest.PropertyModA = PropertyMods(arDest.uiPropertyModCount);
        return arDest;
    }
    unsigned int GetNumOMods() const;
    unsigned int GetNumPMods() const {
        unsigned int uicount;
        GetBuffer<BGSMod::Property::Mod>(1, uicount);
        return uicount;
    }
    bool Compare(const BGSMod::Container &arComp) const;
protected:
    void SaveMods(BSStreamer::ScrapStreamer &arStream) const;
    void LoadMods(BSStreamer::ScrapStreamer &arStream);
    void SortPropertyMods(const BGSMod::Property::BridgeI *apBridge);
    void Init(TESForm *apOwner);
public:
    template <class Functor>
    BSContainer::ForEachResult ForEachAttachment(const Functor &arFunctor) {
        unsigned int uicount;
        BGSMod::Attachment::Instance *pdata = Attachments(uicount);
        BSContainer::ForEachResult eres = BSContainer::Continue;
        for (unsigned int i = 0; eres == BSContainer::Continue && i < uicount; ++i)
            eres = arFunctor(pdata[i]);
        return eres;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachAttachment(const Functor &arFunctor) const {
        unsigned int uicount;
        BGSMod::Attachment::Instance *pdata = Attachments(uicount);
        BSContainer::ForEachResult eres = BSContainer::Continue;
        for (unsigned int i = 0; eres == BSContainer::Continue && i < uicount; ++i)
            eres = arFunctor(pdata[i]);
        return eres;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachAttachmentMod(const Functor &arFunctor) {
        unsigned int uicount;
        BGSMod::Attachment::Instance *pdata = Attachments(uicount);
        BSContainer::ForEachResult eres = BSContainer::Continue;
        for (unsigned int i = 0; eres == BSContainer::Continue && i < uicount; ++i) {
            if (pdata[i].pMod)
                eres = arFunctor(pdata[i].pMod);
        }
        return eres;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachPropertyMod(const Functor &arFunctor) {
        unsigned int uicount;
        BGSMod::Property::Mod *pdata = PropertyMods(uicount);
        BSContainer::ForEachResult eres = BSContainer::Continue;
        for (unsigned int i = 0; eres == BSContainer::Continue && i < uicount; ++i)
            eres = arFunctor(pdata[i]);
        return eres;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachPropertyMod(const Functor &arFunctor) const {
        unsigned int uicount;
        BGSMod::Property::Mod *pdata = PropertyMods(uicount);
        BSContainer::ForEachResult eres = BSContainer::Continue;
        for (unsigned int i = 0; eres == BSContainer::Continue && i < uicount; ++i)
            eres = arFunctor(pdata[i]);
        return eres;
    }

    // Also those of the mods that are attached here, and of the mods attached to these.
    template <class Functor>
    BSContainer::ForEachResult ForAllPropertyMods(const Functor &arFunctor) {
        BSContainer::ForEachResult eresult = ForEachPropertyMod(arFunctor);
        if (eresult == BSContainer::Continue) {
            eresult = ForEachAttachmentMod([&](BGSMod::Attachment::Mod *apMod) -> BSContainer::ForEachResult {
                return apMod->ForAllPropertyMods(arFunctor);
            });
        }
        return eresult;
    }
};

}  // namespace BGSMod
