#include "bssystem/bsfile.h"
#include "shared/los/bgslosgenfile.h"

BGSLOSGenFile::~BGSLOSGenFile() {
    delete pFile;
}
