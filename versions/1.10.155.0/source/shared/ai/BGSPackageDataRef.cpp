#include "bscore/bsstring.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/packagetarget.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

const BSFixedString kPackageDataRef2TypeName("SingleRef");

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSPackageDataRef::GetRefOrContainer(AITargetContext &arContext) const {
    return Pointer->GetRef(arContext);
}

unsigned int BGSPackageDataRef::GetAcquireType() const {
    return 1;
}

bool BGSPackageDataRef::GetHasFurtherTargets() const {
    return false;
}

void BGSPackageDataRef::AdvanceToNextTarget() {
}

int BGSPackageDataRef::GetCount() const {
    return 1;
}

void BGSPackageDataRef::RemapInterruptData(PACK_INTERRUPT_TARGET aePACK_INTERRUPT_TARGET,
                                           PACK_INTERRUPT_LOCATION aePACK_INTERRUPT_LOCATION,
                                           BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aPointerHandle) {
    if (Pointer->GetTargType() == PTT_INTERRUPT_DATA && Pointer->GetTargInterruptData() == aePACK_INTERRUPT_TARGET) {
        Pointer->SetTargType(PTT_REFERENCE);
        Pointer->SetTargReference(aPointerHandle);
    }
}

void BGSPackageDataRef::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf, TESForm *apParentForm) const {
    if (Pointer)
        Pointer->GetDescription(arBuf, apParentForm);
}

void BGSPackageDataRef::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    Pointer->SaveGame(apSaveGameBuffer);
}

void BGSPackageDataRef::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Pointer->LoadGame(apLoadGameBuffer);
}

void BGSPackageDataRef::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Pointer->LoadGame(apLoadGameBuffer);
}

void UnitTestBGSPackageDataRef() {
    BGSPackageDataList PackageDataList;
    const IBSTCreator<IPackageData> *pret = BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256,
        BSTSingletonImplicit> >::QInstance().GetFactory(kPackageDataRef2TypeName);
    BGSPackageDataRef *plocData = static_cast<BGSPackageDataRef *>(pret ? const_cast<IBSTCreator<IPackageData> *>(pret)->Create() : 0);
    PackageDataList.Add(plocData, 255);
    PackageDataList.DeleteData();
}
