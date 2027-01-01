#pragma once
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
    Instance(BGSMod::Attachment::Mod * apMod);
    void Init(TESForm * apOwner);
    bool Compare(const BGSMod::Attachment::Instance & arComp) const;
    void Save(BSStreamer::ScrapStreamer & arStream) const;
    void Load(BSStreamer::ScrapStreamer & arStream);
    BGSMod::Attachment::Mod * pMod;  // 0x0
    unsigned char ucIndex;  // 0x8
    bool bOptional : 1;  // 0x9
    bool bChildrenExclusive : 1;  // 0x9
};

}  // namespace Attachment

enum BLOCKIDS {
    BID_OMOD,
    BID_PMOD,
};

struct ObjectIndexData {
    unsigned int uiObjectID;  // 0x0
    unsigned char ucIndex;  // 0x4
    unsigned char ucRank;  // 0x5
    unsigned char bDisabled;  // 0x6
};

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    struct Data {
        Data();
        bool Compare(const BGSMod::Container::Data & arData) const;
        void Load(BSStreamer::ScrapStreamer & arStream);
        unsigned int GetSaveSize() const;
        void Save(BSStreamer::ScrapStreamer & arStream) const;
        BGSMod::Attachment::Instance * AttachmentA;  // 0x0
        BGSMod::Property::Mod * PropertyModA;  // 0x8
        unsigned int uiAttachmentCount;  // 0x10
        unsigned int uiPropertyModCount;  // 0x14
    };
    Container(const BGSMod::Container & arCopy, const BGSMod::Container::Data & arData);
    Container(const BGSMod::Container & arCopy);
    Container(const BGSMod::Container::Data & arCopy);
    Container();
    void Set(const BGSMod::Container::Data & arData);
    void CollectAttachments(const INSTANCE_FILTER & arFilter, BSScrapArray<BGSMod::Attachment::Instance> & arOutModA, BSScrapArray<const BGSKeyword *> & arOutParentA, BSScrapArray<BSTTuple<const BGSKeyword *, unsigned int> > & arUsedParentsA) const;
    static BSTDataBuffer<1, BSDataBufferHeapAllocator> * MakeInstance(const BSScrapArray<const BGSMod::Container *> & arContA, BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32> * apModsA, TESForm * apParentForm, const INSTANCE_FILTER & arFilter);
    BGSMod::Attachment::Instance * Attachments(unsigned int & arCount) const;
    BGSMod::Property::Mod * PropertyMods(unsigned int & arCount) const;
    BGSMod::Container::Data & GetData(BGSMod::Container::Data & arDest) const;
    unsigned int GetNumOMods() const;
    unsigned int GetNumPMods() const;
    bool Compare(const BGSMod::Container & arComp) const;
protected:
    void SaveMods(BSStreamer::ScrapStreamer & arStream) const;
    void LoadMods(BSStreamer::ScrapStreamer & arStream);
    void SortPropertyMods(const BGSMod::Property::BridgeI * apBridge);
    void Init(TESForm * apOwner);
};

}  // namespace BGSMod
