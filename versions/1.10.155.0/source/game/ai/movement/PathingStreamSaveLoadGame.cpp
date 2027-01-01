#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/pathingstreamsaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

PathingStreamLoadGame::PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) : apLoadGameBuffer(apBuffer) {}

PathingStreamLoadGame::~PathingStreamLoadGame() {}

bool PathingStreamLoadGame::DoRead(bool &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 1, 1);
    return true;
}

bool PathingStreamLoadGame::DoRead(char &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 1, 1);
    return true;
}

bool PathingStreamLoadGame::DoRead(unsigned char &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 1, 1);
    return true;
}

bool PathingStreamLoadGame::DoRead(short &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 2, 2);
    return true;
}

bool PathingStreamLoadGame::DoRead(unsigned short &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 2, 2);
    return true;
}

bool PathingStreamLoadGame::DoRead(int &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 4, 4);
    return true;
}

bool PathingStreamLoadGame::DoRead(unsigned int &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 4, 4);
    return true;
}

bool PathingStreamLoadGame::DoRead(__int64 &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 8, 8);
    return true;
}

bool PathingStreamLoadGame::DoRead(unsigned __int64 &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 8, 8);
    return true;
}

bool PathingStreamLoadGame::DoRead(float &arRetInt) {
    apLoadGameBuffer->LoadDataEndian(&arRetInt, 4, 4);
    return true;
}

bool PathingStreamLoadGame::DoReadNumericID(unsigned int &arRetID) {
    apLoadGameBuffer->LoadFormID(arRetID);
    return true;
}

bool PathingStreamLoadGame::DoReadNumericID(unsigned int &arRetID, bool &arbSavedNonNull) {
    arbSavedNonNull = apLoadGameBuffer->LoadFormID(arRetID);
    return true;
}

bool PathingStreamLoadGame::DoRead(BSFixedString &arRetInt) {
    apLoadGameBuffer->LoadStringA(arRetInt);
    return true;
}

unsigned int PathingStreamLoadGame::GetStaticDataVersionNumber() const {
    return 0;
}

unsigned int PathingStreamLoadGame::GetDynamicDataVersionNumber() const {
    return apLoadGameBuffer->GetVersion();
}

PathingStreamSaveGame::PathingStreamSaveGame(BGSSaveGameBuffer *apBuffer) : apSaveGameBuffer(apBuffer) {}

PathingStreamSaveGame::~PathingStreamSaveGame() {}

bool PathingStreamSaveGame::DoWriteNumericID(unsigned int arRetID) {
    apSaveGameBuffer->SaveFormID(arRetID, 0);
    return true;
}

bool PathingStreamSaveGame::DoWrite(const BSFixedString &aInt) {
    apSaveGameBuffer->SaveString(aInt.QString(), 0);
    return true;
}
