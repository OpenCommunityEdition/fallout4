#include "bscore/bstevent.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/package.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace Trespass { namespace { BSTEventSource<Trespass::Event> &QEventSource(); } }

namespace Trespass {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfTrespass(const Actor *apTrespasser) {
    const Actor *pValue = apTrespasser;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&pValue));
}

}  // namespace Trespass

TrespassPackage::TrespassPackage() : iCrimeNumber(-1) {
    fwarningtimer = 0.0f;
    iwarning = 0;
    pOwner = 0;
    iwarninglevel = 3;
}

TrespassPackage::TrespassPackage(Actor *apCriminal, TESForm *apOwner, int aiwarninglevel) : fwarningtimer(0.0f), iwarning(0),
    pOwner(apOwner) {
    SetPackType(PTYPE_TRESPASS);
    PackData.iPackFlags |= 6;
    PackageLocation loc;
    loc.SetLocReference(apCriminal);
    SetPackageLocation(&loc);
    PackageTarget newtarget;
    SetPackageTarget(&newtarget);
    SetProcedureType(PACKAGE_PROCEDURE_TRESPASS);
    pPackTarg->SetTargType(PTT_REFERENCE);
    pPackTarg->SetTargReference(apCriminal);
    pPackTarg->SetTargValue(400);
    iCrimeNumber = -1;
    iwarninglevel = aiwarninglevel;
    iNumberActors = 0;
}

TrespassPackage::~TrespassPackage() {
    PlayerCharacter *global = pPlayer;
    if (global)
        global->QExtra().ClearTrespassPackage(this);
}

void TrespassPackage::ModWarning(int ainumb) {
    iwarning += ainumb;
}

void TrespassPackage::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESPackage::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fwarningtimer, sizeof(fwarningtimer), 0);
    apSaveGameBuffer->SaveData(&iwarning, sizeof(iwarning), 0);
    apSaveGameBuffer->SaveData(&iCrimeNumber, sizeof(iCrimeNumber), 0);
    apSaveGameBuffer->SaveData(&iwarninglevel, sizeof(iwarninglevel), 0);
    apSaveGameBuffer->SaveData(&iNumberActors, sizeof(iNumberActors), 0);
    apSaveGameBuffer->SaveFormID(pOwner, 0);
}

void TrespassPackage::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESPackage::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fwarningtimer, sizeof(fwarningtimer));
    apLoadGameBuffer->LoadData(&iwarning, sizeof(iwarning));
    apLoadGameBuffer->LoadData(&iCrimeNumber, sizeof(iCrimeNumber));
    apLoadGameBuffer->LoadData(&iwarninglevel, sizeof(iwarninglevel));
    apLoadGameBuffer->LoadData(&iNumberActors, sizeof(iNumberActors));
    apLoadGameBuffer->LoadFormID(pOwner);
}
