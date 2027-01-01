#include "bssystem/bsbtar.h"
#include "bssystem/bsfixedstring.h"

BTar::SourceFile::SourceFile(const BSFixedString &aFileOnDisk) : FileOnDisk(aFileOnDisk), TarName(aFileOnDisk) {
}

BTar::SourceFile::SourceFile(const BSFixedString &aFileOnDisk, const BSFixedString &aTarName) : FileOnDisk(aFileOnDisk),
    TarName(aTarName) {
}
