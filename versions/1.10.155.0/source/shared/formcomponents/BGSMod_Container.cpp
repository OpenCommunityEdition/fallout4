#include "bscore/bsassert.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobject.h"

namespace {

SettingT<GameSettingCollection> iLootJoyEpicCollectionLevelsAllowedBelow("iLootJoyEpicCollectionLevelsAllowedBelow", 5);

}  // namespace

namespace BGSMod {

void Attachment::Instance::Init(TESForm *apOwner) {
    unsigned int itempInt;
    if (!TESForm::InitItemT(pMod, itempInt, apOwner)) {
        BSWARNING(WARN_FORMS, "Could not find object mod (%08X) for '%s' (%08X).", itempInt, apOwner->GetFormEditorID(), apOwner->GetFormID());
        pMod = nullptr;
    }
}

bool Attachment::Instance::Compare(const Attachment::Instance &arComp) const {
    return pMod != arComp.pMod || ucIndex != arComp.ucIndex || bOptional != arComp.bOptional ||
           bChildrenExclusive != arComp.bChildrenExclusive;
}

void Attachment::Instance::Save(BSStreamer::ScrapStreamer &arStream) const {
    if (pMod)
        arStream << pMod->GetFormID() << ucIndex << static_cast<bool>(bOptional) << static_cast<bool>(bChildrenExclusive);
}

void Attachment::Instance::Load(BSStreamer::ScrapStreamer &arStream) {
    unsigned int uiid;
    arStream >> uiid;
    *reinterpret_cast<unsigned __int64 *>(&pMod) = uiid;
    if (arStream.QVersion() > 48) {
        bool boptional;
        bool bchildrenExclusive;
        arStream >> ucIndex >> boptional >> bchildrenExclusive;
        bOptional = boptional;
        bChildrenExclusive = bchildrenExclusive;
    } else {
        ucIndex = 0;
        bOptional = true;
        bChildrenExclusive = true;
    }
}

Container::Container(const Container &arCopy) : BSTDataBuffer<2, BSDataBufferHeapAllocator>(0) {
    Data copyData;
    arCopy.GetData(copyData);
    Set(copyData);
}

Container::Container(const Container &arCopy, const Container::Data &arData) : BSTDataBuffer<2, BSDataBufferHeapAllocator>(0) {
    Data copyData;
    arCopy.GetData(copyData);

    Data newData(copyData);
    newData.uiAttachmentCount += arData.uiAttachmentCount;
    newData.uiPropertyModCount += arData.uiPropertyModCount;
    newData.AttachmentA = nullptr;
    newData.PropertyModA = nullptr;
    Set(newData);

    unsigned int uicount = 0;
    Attachment::Instance *poModA = arData.AttachmentA;
    ForEachAttachment([&](Attachment::Instance &arMod) -> BSContainer::ForEachResult {
        if (uicount < copyData.uiAttachmentCount) {
            ++uicount;
            arMod = *copyData.AttachmentA++;
        } else {
            arMod = *poModA++;
        }
        return BSContainer::Continue;
    });

    uicount = 0;
    Property::Mod *pmodA = arData.PropertyModA;
    ForEachPropertyMod([&](Property::Mod &arMod) -> BSContainer::ForEachResult {
        if (uicount < copyData.uiPropertyModCount) {
            ++uicount;
            arMod = *copyData.PropertyModA++;
        } else {
            arMod = *pmodA++;
        }
        return BSContainer::Continue;
    });
}

void Container::Set(const Container::Data &arData) {
    unsigned int uinonEmptyAttachments = arData.uiAttachmentCount;
    unsigned int uinonEmptyPropMods = arData.uiPropertyModCount;
    arData.ForEachAttachment([&](const Attachment::Instance &arMod) -> BSContainer::ForEachResult {
        if (!arMod.pMod)
            --uinonEmptyAttachments;
        return BSContainer::Continue;
    });
    arData.ForEachPropertyMod([&](const Property::Mod &arMod) -> BSContainer::ForEachResult {
        if (!arMod.GetIsValid())
            --uinonEmptyPropMods;
        return BSContainer::Continue;
    });

    if (SetSize(uinonEmptyAttachments * sizeof(Attachment::Instance) + arData.uiPropertyModCount * sizeof(Property::Mod))) {
        AllocateBlock<Attachment::Instance>(BID_OMOD, uinonEmptyAttachments);
        AllocateBlock<Property::Mod>(BID_PMOD, uinonEmptyPropMods);
        if (arData.AttachmentA) {
            Attachment::Instance *pmods = arData.AttachmentA;
            ForEachAttachment([&](Attachment::Instance &arMod) -> BSContainer::ForEachResult {
                while (!pmods->pMod)
                    ++pmods;
                arMod = *pmods++;
                return BSContainer::Continue;
            });
        }
        if (arData.PropertyModA) {
            Property::Mod *pmods = arData.PropertyModA;
            ForEachPropertyMod([&](Property::Mod &arMod) -> BSContainer::ForEachResult {
                while (!pmods->GetIsValid())
                    ++pmods;
                arMod = *pmods++;
                return BSContainer::Continue;
            });
        }
    }
}

}  // namespace BGSMod

bool BGSMod::Container::Data::Compare(const BGSMod::Container::Data &arData) const {
    bool bdifferent = false;
    if (uiAttachmentCount != arData.uiAttachmentCount) {
        bdifferent = true;
    } else if (uiPropertyModCount != arData.uiPropertyModCount) {
        bdifferent = true;
    } else {
        unsigned int i;
        for (i = 0; !bdifferent && i < uiAttachmentCount; ++i) {
            if (AttachmentA[i].pMod == arData.AttachmentA[i].pMod && AttachmentA[i].ucIndex == arData.AttachmentA[i].ucIndex
                && AttachmentA[i].bOptional == arData.AttachmentA[i].bOptional
                && AttachmentA[i].bChildrenExclusive == arData.AttachmentA[i].bChildrenExclusive)
                bdifferent = false;
            else
                bdifferent = true;
        }
        for (i = 0; !bdifferent && i < uiPropertyModCount; ++i)
            bdifferent = PropertyModA[i].Compare(arData.PropertyModA[i]);
    }
    return bdifferent;
}

namespace BGSMod {

unsigned int Container::Data::GetSaveSize() const {
    unsigned int uisize = sizeof(uiAttachmentCount) + sizeof(uiPropertyModCount);
    ForEachAttachment([&](const Attachment::Instance &arMod) -> BSContainer::ForEachResult {
        Attachment::Mod::Data data;
        if (arMod.pMod) {
            arMod.pMod->GetData(data);
            uisize += data.GetSaveSize();
        }
        return BSContainer::Continue;
    });
    ForEachPropertyMod([&](const Property::Mod &) -> BSContainer::ForEachResult {
        uisize += 24;
        return BSContainer::Continue;
    });
    return uisize;
}

void Container::Data::Save(BSStreamer::ScrapStreamer &arStream) const {
    arStream << uiAttachmentCount << uiPropertyModCount;
}

void Container::SaveMods(BSStreamer::ScrapStreamer &arStream) const {
    ForEachAttachment([&](const Attachment::Instance &arMod) -> BSContainer::ForEachResult {
        arMod.Save(arStream);
        return BSContainer::Continue;
    });
    ForEachPropertyMod([&](const Property::Mod &arMod) -> BSContainer::ForEachResult {
        arMod.Save(arStream);
        return BSContainer::Continue;
    });
}

void Container::LoadMods(BSStreamer::ScrapStreamer &arStream) {
    ForEachAttachment([&](Attachment::Instance &arMod) -> BSContainer::ForEachResult {
        arMod.Load(arStream);
        return BSContainer::Continue;
    });
    ForEachPropertyMod([&](Property::Mod &arMod) -> BSContainer::ForEachResult {
        arMod.Load(arStream);
        return BSContainer::Continue;
    });
}

#ifndef BETAVERSION
void Container::Init(TESForm *apOwner) {
    ForEachAttachment([&](Attachment::Instance &arMod) -> BSContainer::ForEachResult {
        arMod.Init(apOwner);
        return BSContainer::Continue;
    });
    ForEachPropertyMod([&](Property::Mod &arMod) -> BSContainer::ForEachResult {
        arMod.Init(apOwner);
        return BSContainer::Continue;
    });

    const Property::BridgeI *pbridge = nullptr;
#ifdef BETAVERSION
    unsigned char ctype = apOwner->GetFormTypeAsChar();
    if (ctype == OMOD_ID)
        ctype = static_cast<Attachment::Mod *>(apOwner)->QTarget();
    pbridge = TESBoundObject::GetPropertyBridge(ctype);
    if (pbridge) {
        ForEachPropertyMod([&](Property::Mod &arMod) -> BSContainer::ForEachResult {
            const char *pname = pbridge->GetPropertyName(arMod.QTarget());
            if (!arMod.TestType(pname))
                BSWARNING(WARN_FORMS, "Property '%s' on object '%s' (%08X) has type that does not match target.", pname,
                          apOwner->GetFormEditorID(), apOwner->GetFormID());
            return BSContainer::Continue;
        });
    }
#endif
    SortPropertyMods(pbridge);
}
#endif

}  // namespace BGSMod
