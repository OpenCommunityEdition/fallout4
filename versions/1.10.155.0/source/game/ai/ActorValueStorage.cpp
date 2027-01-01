#include "bscore/bstarray.h"
#include "game/ai/actorvaluestorage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"

Modifiers::Modifiers() {
    fModifiers[0] = 0.0f;
    fModifiers[1] = 0.0f;
    fModifiers[2] = 0.0f;
}

Modifiers::Modifiers(const Modifiers &arThat) {
    fModifiers[0] = arThat.fModifiers[0];
    fModifiers[1] = arThat.fModifiers[1];
    fModifiers[2] = arThat.fModifiers[2];
}

Modifiers &Modifiers::operator=(const Modifiers &arThat) {
    fModifiers[0] = arThat.fModifiers[0];
    fModifiers[1] = arThat.fModifiers[1];
    fModifiers[2] = arThat.fModifiers[2];
    return *this;
}

bool Modifiers::operator==(const Modifiers &arThat) const {
    bool bsame = true;
    for (unsigned int i = 0; i < 3 && bsame; ++i)
        bsame = fModifiers[i] == arThat.fModifiers[i];
    return bsame;
}

void Modifiers::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned int icount = 0;
    apLoadGameBuffer->LoadData(&icount, 4);
    for (unsigned int i = 0; i < 3; ++i) {
        if (i < icount)
            apLoadGameBuffer->LoadData(&fModifiers[i], 4);
        else
            fModifiers[i] = 0.0f;
    }
}

void Modifiers::Revert() {
    fModifiers[0] = 0.0f;
    fModifiers[1] = 0.0f;
    fModifiers[2] = 0.0f;
}

bool ActorValueStorage::IsEmpty() const {
    if (BaseValuesA.QEmpty()) {
        if (ModifiersA.QEmpty())
            return true;
    }
    return false;
}

namespace {

void LoadValueData(BGSLoadFormBuffer *apLoadGameBuffer, float &arIntoData) {
    apLoadGameBuffer->LoadDataEndian(&arIntoData, 4, 4);
}

}  // namespace

void ActorValueStorage::Revert() {
    ClearData();
}
