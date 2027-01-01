#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyvalue.h"

PipboyObject::PipboyObject(PipboyValue *apParent) : PipboyValue(apParent), bNewlyCreated(true) {}

void PipboyObject::ClearDirtyToGame() {
    PipboyValue::ClearDirtyToGame();
    MemberMap.ForEach([](const BSFixedString &, PipboyValue *apMember) -> BSContainer::ForEachResult {
        if (apMember->QIsDirtyToGame())
            apMember->ClearDirtyToGame();
        return BSContainer::Continue;
    });
}

void PipboyObject::SerializeChanges(BSBinarySerializer &arSerializer, bool abFullSerialize) {
    MemberMap.ForEach([&](const BSFixedString &, PipboyValue *apMember) -> BSContainer::ForEachResult {
        if (abFullSerialize || apMember->QIsDirtyToCompanion())
            apMember->SerializeChanges(arSerializer, abFullSerialize);
        return BSContainer::Continue;
    });
    const bool hasAddedMembers = AddedMemberIds.QSize() > 0;
    const bool hasRemovedMembers = !RemovedMemberIds.QEmpty();
    if (hasAddedMembers || hasRemovedMembers || abFullSerialize || bNewlyCreated) {
        PipboyValue::SerializeChanges(arSerializer, abFullSerialize);
        const unsigned int addedMembers = abFullSerialize ? MemberMap.QSize() : AddedMemberIds.QSize();
        arSerializer.Serialize(static_cast<unsigned short>(addedMembers));
        if (hasAddedMembers || abFullSerialize) {
            MemberMap.ForEach([&](const BSFixedString &arKey, PipboyValue *apMember) -> BSContainer::ForEachResult {
                unsigned int uimemberId = apMember->GetId();
                if (abFullSerialize || AddedMemberIds.GetIsElement(uimemberId)) {
                    arSerializer.Serialize(uimemberId);
                    arSerializer.Serialize(arKey.QString(), arKey.QLength());
                }
                return BSContainer::Continue;
            });
        }
        const unsigned int removedMembers = abFullSerialize ? 0 : RemovedMemberIds.QSize();
        arSerializer.Serialize(static_cast<unsigned short>(removedMembers));
        if (hasRemovedMembers && !abFullSerialize) {
            RemovedMemberIds.ForEach([&](const unsigned int &removedMemberId) -> BSContainer::ForEachResult {
                arSerializer.Serialize(removedMemberId);
                return BSContainer::Continue;
            });
        }
        AddedMemberIds.Clear();
        RemovedMemberIds.Clear(true);
        bNewlyCreated = false;
    }
    ClearDirtyToCompanion();
}
