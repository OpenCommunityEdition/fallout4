#include "scaleform/gfx/gfx_zlibfile.h"
#include "scaleform/gfx/gfx_zlibfile.local.h"
#include "scaleform/kernel/sf_file.h"
#include "sdk/zlib/zlib127/zlib.h"

namespace Scaleform { namespace GFx {

ZLibFileImpl::~ZLibFileImpl() {}

void ZLibFileImpl::RewindUnusedBytes() {
    if (ZStream.avail_in > 0) {
        int iTell = pIn->Tell();
        pIn->Seek(iTell - ZStream.avail_in, 0);
    }
}

const char *ZLibFile::GetFilePath() {
    if (pImpl)
        return pImpl->pIn->GetFilePath();
    return 0;
}

bool ZLibFile::IsValid() {
    return pImpl != 0;
}

int ZLibFile::Tell() {
    if (!pImpl)
        return -1;
    return pImpl->UserPos;
}

__int64 ZLibFile::LTell() {
    return Tell();
}

__int64 ZLibFile::LGetLength() {
    return GetLength();
}

int ZLibFile::GetErrorCode() {
    if (pImpl)
        return pImpl->ErrorCode;
    return 0;
}

int ZLibFile::Write(const unsigned char *apValue, int aiValue) {
    return 0;
}

int ZLibFile::Read(unsigned char *apValue, int aiValue) {
    if (!pImpl)
        return -1;
    return pImpl->Inflate(apValue, aiValue);
}

int ZLibFile::SkipBytes(int aiValue) {
    return Seek(aiValue, 1);
}

bool ZLibFile::Flush() {
    return true;
}

__int64 ZLibFile::LSeek(__int64 aiValue, int aiValue2) {
    return Seek(aiValue, aiValue2);
}

bool ZLibFile::ChangeSize(int aiValue) {
    return false;
}

int ZLibFile::CopyFromStream(File *apFile, int aiValue) {
    return 0;
}

}}  // namespace Scaleform::GFx
