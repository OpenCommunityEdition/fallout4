#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/pathfinding/pathing/pathingstreammasterfile.h"

bool PathingStreamMasterFileRead::DoReadNumericID(unsigned int &arValue, bool &arValue2) {
    return DoReadNumericID(arValue);
}

unsigned int PathingStreamMasterFileRead::GetStaticDataVersionNumber() const {
    return pFile->GetFormData()->sFormVersion;
}

unsigned int PathingStreamMasterFileRead::GetDynamicDataVersionNumber() const {
    return 0;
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
