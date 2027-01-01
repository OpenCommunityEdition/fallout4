#include "bscore/memoryheap.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"

namespace Scaleform { namespace GFx {

Stream::Stream(File *apFile, MemoryHeap *apMemoryHeap, Log *apLog, ParseControl *apParseControl) : FileName(apMemoryHeap),
               pBuffer(BuiltinBuffer), BufferSize(512) {
    Initialize(apFile, apLog, apParseControl);
}

Stream::~Stream() {}

void Stream::ShutDown() {
    FileName.Clear();
    pInput = 0;
    pLog = 0;
    pParseControl = 0;
}

bool Stream::PopulateBuffer1() {
    return PopulateBuffer(1);
}

void Stream::CloseTag() {
    --TagStackEntryCount;
    SetPosition(TagStack[TagStackEntryCount]);
    UnusedBits = 0;
}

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
