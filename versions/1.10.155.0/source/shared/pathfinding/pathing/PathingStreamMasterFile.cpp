#include "shared/pathfinding/pathing/pathingstreammasterfile.h"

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
