#pragma once
#include "bssystem/bstsmartpointer.h"
#include "bscore/bsstring.h"
#include "bsmain/bsmodeldb.h"
#include "shared/extradata/extradatalist.h"

class Actor;
class ActorValueInfo;
class BGSAttachParentArray;
class BGSLoadFormBuffer;
class BGSObjectInstanceExtra;
class BGSSaveFormBuffer;
class BSDataBufferHeapAllocator;
class BSFadeNode;
class NiNode;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
struct INSTANCE_FILTER;
struct QueueData;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class BSScrapArray;
template <int T, class U> class BSTDataBuffer;
namespace BGSMod { struct ObjectIndexData; }
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BGSMod { namespace Template { class Item; }}
namespace BSModelDB { class HandleListHead; }
namespace TESModelDB { class TESQueuedHandles; }

class BGSObjectInstanceExtra : public BSExtraData {
public:
    typedef BSTDataBuffer<1, BSDataBufferHeapAllocator> ModValues;
    typedef BGSMod::ObjectIndexData ModIndexData;
    typedef BGSMod::Template::Item TemplateItem;
    BGSObjectInstanceExtra(const BGSObjectInstanceExtra &arCopy);
    BGSObjectInstanceExtra(const BGSMod::Template::Item *apItem, TESForm *apParentForm, const INSTANCE_FILTER *apFilter);
    BGSObjectInstanceExtra() : BSExtraData(EXTRA_OBJECTINSTANCE), pValues(0) {}
    virtual ~BGSObjectInstanceExtra();
    unsigned short QItemIndex() const;
    const BGSMod::Template::Item *GetItem(const TESBoundObject &arObject) const;
    unsigned int GetNumMods(bool abIgnoreCollections) const;
    unsigned int Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> &arQueue, BSModelDB::DBTraits::ArgsType &arArgs,
                       bool aForPlayer);
    unsigned int Queue(const QueueData &arData) const;
    unsigned int Queue(TESModelDB::TESQueuedHandles &arQueue, BSModelDB::DBTraits::ArgsType &arArgs, bool aForPlayer) const;
    unsigned int Attach3D(QueueData &arData) const;
    unsigned int LoadAndAttach3D(NiNode *apParent, const BSModelDB::DBTraits::ArgsType &arArgs, TESObjectREFR *apOwnerRef,
                                 BSModelDB::HandleListHead *apHandleList, bool abFirstPerson,
                                 const TBO_InstanceData *apOverrideInstanceData, bool aForceHiResLOD) const;
    void AddMod(const BGSMod::Attachment::Mod &arNewMod, unsigned char ucAttachIndex, unsigned char aucRank, bool abRemoveInvalidMods);
    bool HasMod(const BGSMod::Attachment::Mod &arSearchMod);
    unsigned int RemoveMod(const BGSMod::Attachment::Mod *apMod, unsigned char aucAttachIndex);
    unsigned int RemoveInvalidMods(const BGSAttachParentArray *apBaseObjectParentA);
    static unsigned int TryQueue(const QueueData &arData);
    static unsigned int TryAttach3D(QueueData &arData);
    static BGSObjectInstanceExtra *MakeCopy(const BSExtraData &arCopy);
    static BGSMod::Attachment::Mod *GetModFromID(unsigned int auiID);
    static bool AttachModToReference(TESObjectREFR &arRef, BGSMod::Attachment::Mod &arNewMod, unsigned int uiAttachIndex,
                                     unsigned int auiRank);
    static bool AlreadyAttached(const BSFadeNode &arRoot, const BGSMod::Attachment::Mod &arMod, const char *apSuffix);
    bool GenerateName(const TESBoundObject &arObject, TBO_InstanceData *apInstanceData, BSString &arOut);
    bool RemoveModsOnLimb(Actor &arActor, const ActorValueInfo &arActorValue, unsigned int &arModsRemaining,
                          BSScrapArray<const BGSMod::Attachment::Mod *> *apModsRemoved);
    bool UpdateLimbSubsegmentDamage(Actor &arActor, const ActorValueInfo &arActorValue, float aOriginalCondition, float aNewCondition);
    void RecreateSubsegmentDamage(const TESObjectREFR &arRef, bool abForce) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void CreateBaseInstanceData(const TESBoundObject *apObject, BSTSmartPointer<TBO_InstanceData> &arpInstanceData) const;
    virtual bool CompareForUI(const BSExtraData *apCompare) const;

    template <class Functor>
    void ForEachModIndexData(const Functor &arFunctor) const {
        if (pValues) {
            unsigned int uimodcount;
            ModIndexData *pmods = pValues->GetBuffer<ModIndexData>(BGSMod::BID_OMOD, uimodcount);
            for (unsigned int i = 0; i < uimodcount; ++i) {
                if (arFunctor(pmods[i]) == BSContainer::Stop)
                    break;
            }
        }
    }

    // Calls arFunctor(mod, data) for the mods that are attached.
    template <class Functor>
    void ForEachMod(const Functor &arFunctor) const {
        ForEachModIndexData([&](ModIndexData &arData) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            BGSMod::Attachment::Mod *pmod = GetModFromID(arData.uiObjectID);
            if (pmod)
                eresult = arFunctor(*pmod, arData);
            return eresult;
        });
    }

    template <class Functor>
    void ForEachAttachmentAndIndex(const Functor &arFunctor, bool abIgnoreCollections) const {
        ForEachMod([&](BGSMod::Attachment::Mod &arMod, ModIndexData &arData) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (!arData.bDisabled && !(abIgnoreCollections && arMod.QModCollection()))
                eresult = arFunctor(arMod, arData.ucIndex);
            return eresult;
        });
    }

    template <class Functor>
    void ForEachAttachmentIndexAndRank(const Functor &arFunctor, bool abIgnoreCollections) const {
        ForEachMod([&](BGSMod::Attachment::Mod &arMod, ModIndexData &arData) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (!arData.bDisabled && !(abIgnoreCollections && arMod.QModCollection()))
                eresult = arFunctor(arMod, arData.ucIndex, arData.ucRank);
            return eresult;
        });
    }
private:
    virtual bool CompareImpl(const BSExtraData &arCompare) const;
public:
    // Calls arFunctor(mod, property mod, rank) for what the template item of the object (with no mod) and the mods change. In the order of
    // the operations these go by the priority of the mods, and for each priority first all that set, then what multiplies and what adds.
    template <class Functor>
    void ForEachObjectModPropertyModAndRank(const Functor &arFunctor, const TESBoundObject *apObject, bool abInOpOrder) const {
        if (pValues || usItemIndex != 0xFFFF) {
            const BGSMod::Attachment::Mod *pcurrentmod = 0;
            unsigned char ccurrentrank = 1;
            BGSMod::Property::OP efilter = abInOpOrder ? BGSMod::Property::OP_SET : BGSMod::Property::OP_COUNT;
            bool bfoundmul = false;
            bool bfoundadd = false;
            auto propvisitor = [&](const BGSMod::Property::Mod &arProp) -> BSContainer::ForEachResult {
                if (efilter != BGSMod::Property::OP_COUNT) {
                    if (arProp.QOp() == BGSMod::Property::OP_MUL)
                        bfoundmul = true;
                    else if (arProp.QOp() == BGSMod::Property::OP_ADD)
                        bfoundadd = true;
                }
                BSContainer::ForEachResult eresult = BSContainer::Continue;
                if (efilter == BGSMod::Property::OP_COUNT || arProp.QOp() == efilter)
                    eresult = arFunctor(pcurrentmod, arProp, ccurrentrank);
                return eresult;
            };

            BSScrapArray<char> priorityA(32);
            priorityA.Add(static_cast<char>(0));
            if (abInOpOrder) {
                ForEachAttachmentAndIndex([&priorityA](const BGSMod::Attachment::Mod &arMod, unsigned int) -> BSContainer::ForEachResult {
                    char cnewpri = arMod.QPriority();
                    unsigned int uiindex;
                    for (uiindex = 0; uiindex < priorityA.QSize(); ++uiindex) {
                        char cpri = priorityA[uiindex];
                        if (cpri == cnewpri) {
                            uiindex = 0xFFFFFFFF;
                            break;
                        }
                        if (cpri > cnewpri)
                            break;
                    }
                    if (uiindex != 0xFFFFFFFF)
                        priorityA.Insert(uiindex, cnewpri);
                    return BSContainer::Continue;
                }, true);
            }

            unsigned int uiindex = 0;
            while (uiindex < priorityA.QSize()) {
                char cpri = priorityA[uiindex];
                ++uiindex;
                efilter = abInOpOrder ? BGSMod::Property::OP_SET : BGSMod::Property::OP_COUNT;
                unsigned int uipass = 0;
                while (uipass < BGSMod::Property::OP_COUNT) {
                    if (apObject && cpri == 0) {
                        const BGSMod::Template::Item *pitem = GetItem(*apObject);
                        while (pitem) {
                            pitem->ForEachPropertyMod(propvisitor);
                            pitem = pitem->GetParentItem();
                        }
                    }
                    ForEachAttachmentIndexAndRank([&](const BGSMod::Attachment::Mod &arMod, unsigned char,
                                                      unsigned char acRank) -> BSContainer::ForEachResult {
                        if (!abInOpOrder || arMod.QPriority() == cpri) {
                            pcurrentmod = &arMod;
                            ccurrentrank = acRank;
                            arMod.ForEachPropertyMod(propvisitor);
                            pcurrentmod = 0;
                            ccurrentrank = 1;
                        }
                        return BSContainer::Continue;
                    }, false);

                    if (!abInOpOrder)
                        break;
                    ++uipass;
                    if (uipass == BGSMod::Property::OP_MUL) {
                        if (!bfoundmul)
                            uipass = BGSMod::Property::OP_ADD;
                        else
                            efilter = BGSMod::Property::OP_MUL;
                    }
                    if (uipass == BGSMod::Property::OP_ADD) {
                        if (!bfoundadd)
                            break;
                        efilter = BGSMod::Property::OP_ADD;
                    }
                }
            }
        }
    }
private:
    const BSTDataBuffer<1, BSDataBufferHeapAllocator> *pValues;
    unsigned short usItemIndex;
};
