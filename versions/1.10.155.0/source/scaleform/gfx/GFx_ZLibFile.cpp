#include "scaleform/gfx/gfx_zlibfile.h"
#include "scaleform/gfx/gfx_zlibfile.local.h"
#include "scaleform/kernel/sf_file.h"
#include "sdk/zlib/zlib127/zlib.h"

namespace Scaleform { namespace GFx {

ZLibFileImpl::~ZLibFileImpl() {}

}}  // namespace Scaleform::GFx

int Scaleform::GFx::ZLibFileImpl::SetPosition(int offset) {
    unsigned char aBuffer[4096];
    if (offset < LogicalStreamPos) {
        if (offset >= LogicalStreamPos - BacktrackSize) {
            UserPos = offset;
            return offset;
        }
        Reset();
    } else if (offset > LogicalStreamPos)
        UserPos = LogicalStreamPos;
    while (UserPos < offset) {
        int count = offset - UserPos;
        int chunk = 4096;
        if (count < chunk)
            chunk = count;
        if (!Inflate(aBuffer, chunk))
            break;
    }
    return UserPos;
}

namespace Scaleform { namespace GFx {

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

}}  // namespace Scaleform::GFx

int Scaleform::GFx::ZLibFile::GetLength() {
    ZLibFileImpl *sub = pImpl;
    if (!sub)
        return 0;
    if (sub->ErrorCode)
        return 0;
    int saved = sub->UserPos;
    int iValue = Seek(0, 2);
    Seek(saved, 0);
    return iValue;
}

namespace Scaleform { namespace GFx {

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

}}  // namespace Scaleform::GFx

int Scaleform::GFx::ZLibFile::BytesAvailable() {
    ZLibFileImpl *sub = pImpl;
    if (!sub)
        return 0;
    if (sub->ErrorCode)
        return 0;
    int saved = sub->UserPos;
    int a = Seek(0, 2);
    int b = Seek(saved, 0);
    return a - saved;
}

namespace Scaleform { namespace GFx {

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
