#include <string.h>
#include "bscore/memoryheap.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/gfx/gfx_streamcontext.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace GFx {

Stream::Stream(File *apFile, MemoryHeap *apMemoryHeap, Log *apLog, ParseControl *apParseControl) : FileName(apMemoryHeap),
               pBuffer(BuiltinBuffer), BufferSize(512) {
    Initialize(apFile, apLog, apParseControl);
}

Stream::Stream(const unsigned char *apValue, unsigned int auiValue, MemoryHeap *apMemoryHeap, Log *apLog, ParseControl *apParseControl) :
               FileName(apMemoryHeap), pBuffer(const_cast<unsigned char *>(apValue)) {
    if (apValue)
        BufferSize = auiValue;
    else
        BufferSize = 0;
    pInput = 0;
    pLog = apLog;
    pParseControl = apParseControl;
    ParseFlags = apParseControl ? apParseControl->GetParseFlags() : 0;
    CurrentByte = 0;
    UnusedBits = 0;
    FileName.Clear();
    TagStack[1] = 0;
    TagStackEntryCount = 0;
    TagStack[0] = 0;
    Pos = 0;
    ResyncFile = false;
    DataSize = BufferSize;
    FilePos = BufferSize;
}

Stream::~Stream() {}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::Stream::Initialize(Scaleform::File *pinput, Scaleform::Log *plog, Scaleform::GFx::ParseControl *pparseControl) {
    pInput = pinput;
    pLog = plog;
    pParseControl = pparseControl;
    ParseFlags = pparseControl ? pparseControl->GetParseFlags() : 0;
    CurrentByte = 0;
    UnusedBits = 0;
    if (pinput)
        FileName = pinput->GetFilePath();
    else
        FileName.Clear();
    TagStackEntryCount = 0;
    TagStack[0] = 0;
    TagStack[1] = 0;
    Pos = 0;
    DataSize = 0;
    ResyncFile = false;
    FilePos = pinput ? pinput->Tell() : 0;
}

namespace Scaleform { namespace GFx {

void Stream::ShutDown() {
    FileName.Clear();
    pInput = 0;
    pLog = 0;
    pParseControl = 0;
}

}}  // namespace Scaleform::GFx

unsigned int Scaleform::GFx::Stream::ReadUInt(unsigned int bitcount) {
    unsigned int uiValue = 0;
    unsigned int bitsNeeded = bitcount;
    while (static_cast<int>(bitsNeeded) > 0) {
        if (UnusedBits) {
            if (static_cast<int>(bitsNeeded) >= static_cast<int>(UnusedBits)) {
                uiValue |= CurrentByte << bitsNeeded - UnusedBits;
                bitsNeeded -= UnusedBits;
                UnusedBits = 0;
            } else {
                int remaining = UnusedBits - bitsNeeded;
                uiValue |= CurrentByte >> remaining;
                CurrentByte &= (1 << remaining) - 1;
                UnusedBits = remaining;
                bitsNeeded = 0;
            }
        } else {
            CurrentByte = ReadU8();
            UnusedBits = 8;
        }
    }
    return uiValue;
}

unsigned int Scaleform::GFx::Stream::ReadUInt1() {
    int iValue;
    if (!UnusedBits) {
        CurrentByte = ReadU8();
        UnusedBits = 7;
        iValue = CurrentByte >> 7;
        CurrentByte &= ~0x80;
    } else {
        --UnusedBits;
        iValue = CurrentByte >> UnusedBits;
        CurrentByte &= (1 << UnusedBits) - 1;
    }
    return iValue;
}

int Scaleform::GFx::Stream::ReadSInt(unsigned int bit) {
    unsigned int mask = ReadUInt(bit);
    unsigned char index = bit - 1;
    if (mask & 1 << index)
        mask |= 0xFFFFFFFF << bit;
    return mask;
}

bool Scaleform::GFx::Stream::PopulateBuffer(int requested) {
    if (!DataSize) {
        File *initialSource = pInput;
        if (initialSource) {
            unsigned int uiValue = initialSource->Tell();
            ResyncFile = false;
            FilePos = uiValue;
        }
    }
    if (Pos < DataSize) {
        memmove(pBuffer, &pBuffer[Pos], DataSize - Pos);
        DataSize -= Pos;
        Pos = 0;
    } else {
        Pos = 0;
        DataSize = 0;
    }
    File *source = pInput;
    if (source) {
        unsigned int space = BufferSize - DataSize;
        int read = source->Read(&pBuffer[DataSize], space);
        if (read < static_cast<int>(space)) {
            if (read > 0) {
                DataSize += read;
                FilePos += read;
            }
            memset(&pBuffer[DataSize], 0, BufferSize - DataSize);
            unsigned int available = DataSize - Pos;
            bool enough = requested <= static_cast<int>(available);
            if (static_cast<int>(available) < requested)
                DataSize = Pos + requested;
            return enough;
        }
        DataSize += read;
        FilePos += read;
        return true;
    }
    pBuffer = BuiltinBuffer;
    BufferSize = 512;
    memset(BuiltinBuffer, 0, 512);
    Pos = 0;
    DataSize = BufferSize;
    FilePos += BufferSize;
    return false;
}

namespace Scaleform { namespace GFx {

bool Stream::PopulateBuffer1() {
    return PopulateBuffer(1);
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::Stream::SyncFileStream() {
    File *file = pInput;
    int iValue = file->Seek(FilePos - DataSize + Pos, 0);
    if (iValue != -1) {
        Pos = 0;
        DataSize = 0;
        FilePos = iValue;
    }
}

int Scaleform::GFx::Stream::ReadToBuffer(unsigned char *pdestBuf, unsigned int sz) {
    unsigned int uiValue;
    int iValue;
    int iOtherValue;
    unsigned int uiOtherValue;
    uiOtherValue = 0;
    if (!DataSize) {
        iValue = (*pInput).Tell();
        ResyncFile = false;
        FilePos = iValue;
    }
    uiValue = Pos;
    if (uiValue < DataSize) {
        uiOtherValue = DataSize - uiValue;
        if (sz < uiOtherValue)
            uiOtherValue = sz;
        memmove(pdestBuf, &pBuffer[uiValue], uiOtherValue);
        Pos += uiOtherValue;
        sz -= uiOtherValue;
        pdestBuf = &pdestBuf[uiOtherValue];
    }
    if (Pos >= DataSize) {
        Pos = 0;
        DataSize = 0;
    }
    if (sz) {
        iOtherValue = (*pInput).Read(pdestBuf, sz);
        FilePos += iOtherValue;
        uiOtherValue += iOtherValue;
        if (iOtherValue < static_cast<int>(sz))
            memset(&pdestBuf[iOtherValue], 0, sz - iOtherValue);
    }
    return uiOtherValue;
}

void Scaleform::GFx::Stream::SetPosition(int position) {
    UnusedBits = 0;
    unsigned int available = FilePos - DataSize;
    if (position < static_cast<int>(available) || position >= static_cast<int>(FilePos)) {
        if (!ResyncFile && Pos + available == position)
            return;
        int iValue = (*pInput).Seek(position, 0);
        if (iValue >= 0) {
            ResyncFile = false;
            FilePos = position;
            Pos = 0;
            DataSize = 0;
        }
        return;
    }
    Pos = DataSize - FilePos + position;
}

Scaleform::GFx::TagType Scaleform::GFx::Stream::OpenTag(Scaleform::GFx::TagInfo *pTagInfo) {
    UnusedBits = 0;
    int tagOffset = Tell();
    int header = ReadU16();
    int tagType = header >> 6;
    int tagLength = header & 0x3F;
    if (tagLength == 63) {
        UnusedBits = 0;
        if (static_cast<int>(DataSize - Pos) < 4)
            PopulateBuffer(4);
        unsigned int uiValue = pBuffer[Pos + 3];
        uiValue = uiValue << 8 | pBuffer[Pos + 2];
        uiValue = uiValue << 8 | pBuffer[Pos + 1];
        uiValue = uiValue << 8 | pBuffer[Pos];
        Pos += 4;
        tagLength = uiValue;
    }
    pTagInfo->TagOffset = tagOffset;
    pTagInfo->TagType = static_cast<TagType>(tagType);
    pTagInfo->TagLength = tagLength;
    pTagInfo->TagDataOffset = Tell();
    if (ParseFlags & 1)
        LogParse("---------------Tag type = %d, Tag length = %d, offset = %d\n", tagType, tagLength, tagOffset);
    TagStack[TagStackEntryCount++] = Tell() + tagLength;
    return static_cast<TagType>(tagType);
}

Scaleform::GFx::TagType Scaleform::GFx::Stream::OpenTag() {
    UnusedBits = 0;
    if (static_cast<int>(DataSize - Pos) < 2)
        PopulateBuffer(2);
    unsigned short val = pBuffer[Pos + 1];
    val = val << 8 | pBuffer[Pos];
    Pos += 2;
    int tagHeader = val;
    int tagType = tagHeader >> 6;
    int tagLength = tagHeader & 0x3F;
    if (tagLength == 63) {
        UnusedBits = 0;
        if (static_cast<int>(DataSize - Pos) < 4)
            PopulateBuffer(4);
        unsigned int uiValue = pBuffer[Pos + 3];
        uiValue = uiValue << 8 | pBuffer[Pos + 2];
        uiValue = uiValue << 8 | pBuffer[Pos + 1];
        uiValue = uiValue << 8 | pBuffer[Pos];
        Pos += 4;
        tagLength = uiValue;
    }
    if (static_cast<unsigned char>(ParseFlags) & 1)
        LogParse("---------------Tag type = %d, Tag length = %d\n", tagType, tagLength);
    unsigned int endPos = FilePos - DataSize + Pos + tagLength;
    TagStack[TagStackEntryCount] = endPos;
    ++TagStackEntryCount;
    return static_cast<TagType>(tagType);
}

namespace Scaleform { namespace GFx {

void Stream::CloseTag() {
    --TagStackEntryCount;
    SetPosition(TagStack[TagStackEntryCount]);
    UnusedBits = 0;
}

}}  // namespace Scaleform::GFx

int Scaleform::GFx::Stream::GetTagEndPosition() {
    unsigned int index = TagStackEntryCount - 1;
    if (index < 2)
        return TagStack[index];
    return 0;
}

void Scaleform::GFx::Stream::ReadCxformRgb(Scaleform::Render::Cxform *pcxform) {
    Align();
    unsigned int hasAdd = ReadUInt1();
    unsigned int hasMult = ReadUInt1();
    unsigned int nbits = ReadUInt(4);
    if (hasMult) {
        pcxform->M[0][0] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][1] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][2] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][3] = 1.0f;
    } else {
        for (int i = 0; i < 4; ++i)
            pcxform->M[0][i] = 1.0f;
    }
    if (hasAdd) {
        pcxform->M[1][0] = ReadSInt(nbits);
        pcxform->M[1][1] = ReadSInt(nbits);
        pcxform->M[1][2] = ReadSInt(nbits);
        pcxform->M[1][3] = 1.0f;
    } else {
        for (int j = 0; j < 4; ++j)
            pcxform->M[1][j] = 0.0f;
    }
    pcxform->Normalize();
}

void Scaleform::GFx::Stream::ReadCxformRgba(Scaleform::Render::Cxform *pcxform) {
    Align();
    unsigned int hasAdd = ReadUInt1();
    unsigned int hasMult = ReadUInt1();
    unsigned int nbits = ReadUInt(4);
    if (hasMult) {
        pcxform->M[0][0] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][1] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][2] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][3] = ReadSInt(nbits) / 256.0f;
    } else {
        for (int i = 0; i < 4; ++i)
            pcxform->M[0][i] = 1.0f;
    }
    if (hasAdd) {
        pcxform->M[1][0] = ReadSInt(nbits);
        pcxform->M[1][1] = ReadSInt(nbits);
        pcxform->M[1][2] = ReadSInt(nbits);
        pcxform->M[1][3] = ReadSInt(nbits);
    } else {
        for (int j = 0; j < 4; ++j)
            pcxform->M[1][j] = 0.0f;
    }
    pcxform->Normalize();
}

void Scaleform::GFx::Stream::ReadRect(Scaleform::Render::Rect<float> *pr) {
    Align();
    unsigned int nbits = ReadUInt(5);
    pr->x1 = ReadSInt(nbits);
    pr->x2 = ReadSInt(nbits);
    pr->y1 = ReadSInt(nbits);
    pr->y2 = ReadSInt(nbits);
}

namespace Scaleform { namespace GFx {

void Stream::ReadPoint(Render::Point<float> *apPoint) {}

void Stream::ReadRgb(Render::Color *apColor) {
    UnusedBits = 0;
    if (static_cast<int>(DataSize - Pos) < 1)
        PopulateBuffer(1);
    unsigned char ucValue = pBuffer[Pos];
    ++Pos;
    apColor->Channels.Red = ucValue;
    UnusedBits = 0;
    if (static_cast<int>(DataSize - Pos) < 1)
        PopulateBuffer(1);
    unsigned char ucValue2 = pBuffer[Pos];
    ++Pos;
    apColor->Channels.Green = ucValue2;
    UnusedBits = 0;
    if (static_cast<int>(DataSize - Pos) < 1)
        PopulateBuffer(1);
    unsigned char ucValue3 = pBuffer[Pos];
    ++Pos;
    apColor->Channels.Blue = ucValue3;
    apColor->Channels.Alpha = 255;
}

void Stream::ReadRgba(Render::Color *apColor) {
    ReadRgb(apColor);
    UnusedBits = 0;
    if (static_cast<int>(DataSize - Pos) < 1)
        PopulateBuffer(1);
    unsigned char ucValue = pBuffer[Pos];
    ++Pos;
    apColor->Channels.Alpha = ucValue;
}

}}  // namespace Scaleform::GFx

unsigned long Scaleform::GFx::Stream::ReadVU32() {
    unsigned long uiValue = 0;
    unsigned int shift = 0;
    unsigned char b;
    do {
        b = ReadU8();
        uiValue |= (b & 0x7F) << shift;
        shift += 7;
    } while (shift < 32 && b & 0x80);
    return uiValue;
}

long Scaleform::GFx::Stream::ReadVS32() {
    long iValue = 0;
    unsigned int shift = 0;
    unsigned char b;
    do {
        b = ReadU8();
        iValue |= (b & 0x7F) << shift;
        shift += 7;
    } while (shift < 32 && b & 0x80);
    if (b & 0x40)
        return iValue - (1 << shift);
    return iValue;
}

namespace Scaleform { namespace GFx {

Log *Stream::GetLog() const {
    return pLog;
}

bool Stream::IsVerboseParse() const {
    return (ParseFlags & 1) != 0;
}

bool Stream::IsVerboseParseShape() const {
    return ((ParseFlags >> 4) & 1) != 0;
}

bool Stream::IsVerboseParseMorphShape() const {
    return ((ParseFlags >> 5) & 1) != 0;
}

bool Stream::IsVerboseParseAction() const {
    return ((ParseFlags >> 1) & 1) != 0;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::StreamContext::ReadCxformRgba(Scaleform::Render::Cxform *pcxform) {
    Align();
    unsigned int hasAdd = ReadUInt1();
    unsigned int hasMult = ReadUInt1();
    unsigned int nbits = ReadUInt(4);
    if (hasMult) {
        pcxform->M[0][0] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][1] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][2] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][3] = ReadSInt(nbits) / 256.0f;
    } else {
        for (int i = 0; i < 4; ++i)
            pcxform->M[0][i] = 1.0f;
    }
    if (hasAdd) {
        pcxform->M[1][0] = ReadSInt(nbits);
        pcxform->M[1][1] = ReadSInt(nbits);
        pcxform->M[1][2] = ReadSInt(nbits);
        pcxform->M[1][3] = ReadSInt(nbits);
    } else {
        for (int j = 0; j < 4; ++j)
            pcxform->M[1][j] = 0.0f;
    }
    pcxform->Normalize();
}
