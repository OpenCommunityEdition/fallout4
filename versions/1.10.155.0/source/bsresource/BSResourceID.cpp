#include "bsresource/bsresourceid.h"

namespace BSResource {

FileID::FileID(unsigned int auiFile, unsigned int auiExt) : uiFile(auiFile), uiExt(auiExt) {}

#ifdef BETAVERSION
FileID::~FileID() {
    uiExt = 0xDEADBEEF;
    uiFile = 0xDEADBEEF;
}
#endif

}  // namespace BSResource

BSResource::ID::ID(const char *apPath) : uiDir(0) {
    if (apPath)
        GenerateFromPath(*this, apPath);
}

void UnitTestBSResourceID() {}
