#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_sysfile.h"
#include "scaleform/kernel/sf_sysfile.local.h"

namespace Scaleform {

UnopenedFile::UnopenedFile() {}

UnopenedFile::~UnopenedFile() {}

const char *UnopenedFile::GetFilePath() {
    return 0;
}

bool UnopenedFile::IsValid() {
    return false;
}

bool UnopenedFile::IsWritable() {
    return false;
}

int UnopenedFile::Tell() {
    return 0;
}

__int64 UnopenedFile::LTell() {
    return 0;
}

int UnopenedFile::GetLength() {
    return 0;
}

__int64 UnopenedFile::LGetLength() {
    return 0;
}

int UnopenedFile::GetErrorCode() {
    return 0x1001;
}

int UnopenedFile::Write(const unsigned char *apValue, int aiValue) {
    return -1;
}

int UnopenedFile::Read(unsigned char *apValue, int aiValue) {
    return -1;
}

int UnopenedFile::SkipBytes(int aiValue) {
    return 0;
}

int UnopenedFile::BytesAvailable() {
    return 0;
}

bool UnopenedFile::Flush() {
    return false;
}

int UnopenedFile::Seek(int aiValue, int aiValue2) {
    return -1;
}

__int64 UnopenedFile::LSeek(__int64 aiValue, int aiValue2) {
    return -1;
}

bool UnopenedFile::ChangeSize(int aiValue) {
    return false;
}

int UnopenedFile::CopyFromStream(File *apFile, int aiValue) {
    return -1;
}

bool UnopenedFile::Close() {
    return false;
}

bool UnopenedFile::CloseCancel() {
    return false;
}

int SysFile::GetErrorCode() {
    if (pFile)
        return pFile->GetErrorCode();
    return 0x1001;
}

bool SysFile::IsValid() {
    return pFile && pFile->IsValid();
}

}  // namespace Scaleform
