#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "bspathfinding/bspathingstream.h"
#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/pathing/pathingstreammasterfile.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Pathfinding\\Pathing\\PathingStreamMasterFile.cpp"

bool PathingStreamMasterFileRead::DoRead(bool &arRetBool) {
    BSmemcpy(&arRetBool, 1, pPointer, 1);
    ++pPointer;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(char &arRetChar) {
    BSmemcpy(&arRetChar, 1, pPointer, 1);
    ++pPointer;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(unsigned char &arRetByte) {
    BSmemcpy(&arRetByte, 1, pPointer, 1);
    ++pPointer;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(short &arRetShort) {
    BSmemcpy(&arRetShort, 2, pPointer, 2);
    pPointer += 2;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(unsigned short &arRetShort) {
    BSmemcpy(&arRetShort, 2, pPointer, 2);
    pPointer += 2;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(int &arRetInt) {
    BSmemcpy(&arRetInt, 4, pPointer, 4);
    pPointer += 4;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(unsigned int &arRetInt) {
    BSmemcpy(&arRetInt, 4, pPointer, 4);
    pPointer += 4;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(__int64 &arRetInt) {
    BSmemcpy(&arRetInt, 8, pPointer, 8);
    pPointer += 8;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(unsigned __int64 &arRetInt) {
    BSmemcpy(&arRetInt, 8, pPointer, 8);
    pPointer += 8;
    return true;
}

bool PathingStreamMasterFileRead::DoRead(float &arRetFloat) {
    BSmemcpy(&arRetFloat, 4, pPointer, 4);
    pPointer += 4;
    return true;
}

bool PathingStreamMasterFileRead::DoReadNumericID(unsigned int &arRetID) {
    BSmemcpy(&arRetID, 4, pPointer, 4);
    TESFile *pFile = this->pFile;
    pPointer += 4;
    TESForm::AddCompileIndex(arRetID, pFile);
    return true;
}

bool PathingStreamMasterFileRead::DoReadNumericID(unsigned int &arValue, bool &arValue2) {
    return DoReadNumericID(arValue);
}

unsigned int PathingStreamMasterFileRead::GetStaticDataVersionNumber() const {
    return pFile->GetFormData()->sFormVersion;
}

unsigned int PathingStreamMasterFileRead::GetDynamicDataVersionNumber() const {
    BSASSERT(161, false, "This stream type doesn't return a dynamic version number");
    return 0;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(bool aBool) {
    BSmemcpy(pPointer, 1, &aBool, 1);
    ++pPointer;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(char aChar) {
    BSmemcpy(pPointer, 1, &aChar, 1);
    ++pPointer;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(unsigned char aByte) {
    BSmemcpy(pPointer, 1, &aByte, 1);
    ++pPointer;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(short aShort) {
    BSmemcpy(pPointer, 2, &aShort, 2);
    pPointer += 2;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(unsigned short aShort) {
    BSmemcpy(pPointer, 2, &aShort, 2);
    pPointer += 2;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(int aInt) {
    BSmemcpy(pPointer, 4, &aInt, 4);
    pPointer += 4;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(unsigned int aInt) {
    BSmemcpy(pPointer, 4, &aInt, 4);
    pPointer += 4;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(__int64 aInt) {
    BSmemcpy(pPointer, 8, &aInt, 8);
    pPointer += 8;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(unsigned __int64 aInt) {
    BSmemcpy(pPointer, 8, &aInt, 8);
    pPointer += 8;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(float aFloat) {
    BSmemcpy(pPointer, 4, &aFloat, 4);
    pPointer += 4;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWriteNumericID(unsigned int aID) {
    BSmemcpy(pPointer, 4, &aID, 4);
    pPointer += 4;
    return true;
}

bool MasterFilePathingStreamWriteToBuffer::DoWrite(const BSFixedString &arText) {
    unsigned int isize = arText.QLength();
    unsigned int ebx = isize;
    Write(isize);
    if (ebx) {
        BSmemcpy(pPointer, ebx, arText.QString(), ebx);
        pPointer += ebx;
    }
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(bool arText) {
    ++iSize;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(char arText) {
    ++iSize;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(unsigned char arText) {
    ++iSize;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(short arText) {
    iSize += 2;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(unsigned short arText) {
    iSize += 2;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(int arText) {
    iSize += 4;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(unsigned int arText) {
    iSize += 4;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(__int64 arText) {
    iSize += 8;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(unsigned __int64 arText) {
    iSize += 8;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(float arText) {
    iSize += 4;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWriteNumericID(unsigned int auiValue) {
    iSize += 4;
    return true;
}

bool MasterFilePathingStreamGetSize::DoWrite(const BSFixedString &arText) {
    iSize += 4;
    iSize += arText.QLength();
    return true;
}
