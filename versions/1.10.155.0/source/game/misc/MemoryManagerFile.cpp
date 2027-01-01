#include "bssystem/bssystemfile.h"
#include "game/misc/memorymanagerfile.h"
#include "game/misc/memorymanagerfile.local.h"

MemoryManagerFile::MemoryManagerFile(const char *apFileName) : File(apFileName, BSSystemFile::AM_RDWR, BSSystemFile::OM_CREAT, false, 0,
                                     false) {}

MemoryManagerFile::~MemoryManagerFile() {}

namespace {

MemoryManagerFileFactory::~MemoryManagerFileFactory() {}

}  // namespace
