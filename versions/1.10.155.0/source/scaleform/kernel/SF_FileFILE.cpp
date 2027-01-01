#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_filefile.local.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform {

FILEFile::FILEFile(const String &arString, int aiValue, int aiValue2) : FileName(arString), OpenFlags(aiValue) {
    init();
}

FILEFile::FILEFile(const char *apString, int aiValue, int aiValue2) : FileName(apString), OpenFlags(aiValue) {
    init();
}

FILEFile::FILEFile(_iobuf *ap_iobuf, const char *apString, int aiValue) {
    FileName = apString;
    Opened = true;
    OpenFlags = 3;
    if (aiValue != 0)
        OpenFlags = 0x1003;
    fs = ap_iobuf;
    ErrorCode = 0;
    LastOp = 0;
}

bool FILEFile::IsValid() {
    return Opened;
}

bool FILEFile::IsWritable() {
    return IsValid() && (OpenFlags & Open_Write) != 0;
}

int FILEFile::GetLength() {
    int iTell = Tell();
    if (iTell >= 0) {
        Seek(0, 2);
        int iTell2 = Tell();
        Seek(iTell, 0);
        return iTell2;
    }
    return -1;
}

__int64 FILEFile::LGetLength() {
    return GetLength();
}

int FILEFile::GetErrorCode() {
    return ErrorCode;
}

int FILEFile::Write(const unsigned char *apValue, int aiValue) {
    if ((LastOp & ~0x2) != 0)
        fflush(fs);
    LastOp = 2;
    unsigned __int64 uiFwrite = fwrite(apValue, 1, aiValue, fs);
    if (static_cast<int>(static_cast<unsigned int>(uiFwrite)) < aiValue)
        ErrorCode = *_errno() == 2 ? 0x1001 : *_errno() != 13 && *_errno() != 1 ? *_errno() == 28 ? 4100 : 0x1003 : 0x1002;
    return uiFwrite;
}

int FILEFile::Read(unsigned char *apValue, int aiValue) {
    if (LastOp < 0 || LastOp > 1)
        fflush(fs);
    LastOp = 1;
    unsigned __int64 uiFread = fread(apValue, 1, aiValue, fs);
    if (static_cast<int>(static_cast<unsigned int>(uiFread)) < aiValue)
        ErrorCode = *_errno() == 2 ? 0x1001 : *_errno() != 13 && *_errno() != 1 ? *_errno() == 28 ? 4100 : 0x1003 : 0x1002;
    return uiFread;
}

int FILEFile::SkipBytes(int aiValue) {
    __int64 iLTell = LTell();
    __int64 iLSeek = LSeek(aiValue, 1);
    if (iLTell != -1 && iLSeek != -1)
        return iLSeek - iLTell;
    return -1;
}

bool FILEFile::Flush() {
    return fflush(fs) == 0;
}

__int64 FILEFile::LSeek(__int64 aiValue, int aiValue2) {
    return Seek(aiValue, aiValue2);
}

bool FILEFile::ChangeSize(int aiValue) {
    ErrorCode = 0x1003;
    return false;
}

}  // namespace Scaleform
