#include "bssystem/bsbtar.h"
#include "bssystem/bsfixedstring.h"

namespace BTar {

SourceFile::SourceFile(const BSFixedString &aFileOnDisk) : FileOnDisk(aFileOnDisk), TarName(aFileOnDisk) {}

SourceFile::SourceFile(const BSFixedString &aFileOnDisk, const BSFixedString &aTarName) : FileOnDisk(aFileOnDisk), TarName(aTarName) {}

}  // namespace BTar
