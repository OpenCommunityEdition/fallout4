#pragma once
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"

namespace Scaleform { class File; class Log; class MemoryHeap; class String; }
namespace Scaleform { namespace GFx { class ParseControl; class Stream; struct TagInfo; }}
namespace Scaleform { namespace Render { class Color; class Cxform; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

struct TagInfo {
    Scaleform::GFx::TagType TagType;  // 0x0
    int TagOffset;  // 0x4
    int TagLength;  // 0x8
    int TagDataOffset;  // 0xc
};

class Stream : public Scaleform::GFx::LogBase<Scaleform::GFx::Stream> {
public:
    Stream(const unsigned char *, unsigned int, Scaleform::MemoryHeap *, Scaleform::Log *, Scaleform::GFx::ParseControl *);
    Stream(Scaleform::File *, Scaleform::MemoryHeap *, Scaleform::Log *, Scaleform::GFx::ParseControl *);
    virtual ~Stream();
    void Initialize(Scaleform::File *, Scaleform::Log *, Scaleform::GFx::ParseControl *);
    void ShutDown();
    void Align() { UnusedBits = 0; }
    unsigned int ReadUInt(unsigned int);
    int ReadSInt(unsigned int);
    unsigned int ReadUInt1();
    unsigned char ReadU8() {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }

    char ReadS8() { return static_cast<char>(ReadU8()); }
    unsigned short ReadU16() {
        EnsureBufferSize(2);
        const UInt16 value = UInt16(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return value;
    }

    short ReadS16() { return static_cast<short>(ReadU16()); }
    bool ReadU32(unsigned long *);
    unsigned long ReadU32() {
        EnsureBufferSize(4);
        const UInt32 value = (((((UInt32(pBuffer[Pos + 3]) << 8) | pBuffer[Pos + 2]) << 8) | pBuffer[Pos + 1]) << 8) | pBuffer[Pos];
        Pos += 4;
        return value;
    }

    long ReadS32() { return static_cast<long>(ReadU32()); }
    float ReadFloat() {
        union {
            UInt32 Bits;
            float Value;
        } value;
        value.Bits = ReadU32();
        return value.Value;
    }

    unsigned long ReadVU32();
    unsigned long ReadVU30();
    long ReadVS32();
    double ReadDouble();
    int Tell() { return FilePos - DataSize + Pos; }
    int GetTagEndPosition();
    void SetPosition(int);
    Scaleform::GFx::TagType OpenTag(Scaleform::GFx::TagInfo *);
    Scaleform::GFx::TagType OpenTag();
    void CloseTag();
    unsigned int ReadVariableCount() {
        unsigned count = ReadU8();
        if (count == 0xFF)
            count = ReadU16();
        return count;
    }

    Scaleform::File * GetUnderlyingFile() {
        SyncFileStream();
        ResyncFile = true;
        return pInput;
    }

    char * ReadString(Scaleform::MemoryHeap *);
    bool ReadString(Scaleform::String *);
    char * ReadStringWithLength(Scaleform::MemoryHeap *);
    bool ReadStringWithLength(Scaleform::String *);
    void SyncFileStream();
    Scaleform::String & GetFileName() { return FileName; }
    void ReadMatrix(Scaleform::Render::Matrix2x4<float> *);
    void ReadCxformRgb(Scaleform::Render::Cxform *);
    void ReadCxformRgba(Scaleform::Render::Cxform *);
    void ReadRect(Scaleform::Render::Rect<float> *);
    void ReadPoint(Scaleform::Render::Point<float> *);
    void ReadRgb(Scaleform::Render::Color *);
    void ReadRgba(Scaleform::Render::Color *);
    int ReadToBuffer(unsigned char *, unsigned int);
    Scaleform::Log * GetLog() const;
    bool IsVerboseParse() const;
    bool IsVerboseParseShape() const;
    bool IsVerboseParseMorphShape() const;
    bool IsVerboseParseAction() const;
    void LogTagBytes() { }
    void LogParseClass(const Scaleform::Render::Matrix2x4<float> &) { }
    void LogParseClass(const Scaleform::Render::Cxform &) { }
    void LogParseClass(const Scaleform::Render::Rect<float> &) { }
    void LogParseClass(Scaleform::Render::Color) { }
    Scaleform::GFx::ParseControl * GetParseControl() const { return pParseControl; }
    Scaleform::MemoryHeap * GetHeap() const { return FileName.GetHeap(); }
private:
    bool EnsureBufferSize1() {
        Align();
        if (static_cast<int>(DataSize - Pos) < 1)
            return PopulateBuffer1();
        return true;
    }

    bool EnsureBufferSize(int size) {
        Align();
        if (static_cast<int>(DataSize - Pos) < size)
            return PopulateBuffer(size);
        return true;
    }

    bool PopulateBuffer(int);
    bool PopulateBuffer1();
    Scaleform::Log * pLog;  // 0x8
    Scaleform::GFx::ParseControl * pParseControl;  // 0x10
    unsigned int ParseFlags;  // 0x18
    Scaleform::Ptr<Scaleform::File> pInput;  // 0x20
    unsigned char CurrentByte;  // 0x28
    unsigned char UnusedBits;  // 0x29
    Scaleform::StringDH FileName;  // 0x30
    int TagStack[2];  // 0x40
    unsigned int TagStackEntryCount;  // 0x48
    unsigned int Pos;  // 0x4c
    unsigned int DataSize;  // 0x50
    unsigned int FilePos;  // 0x54
    bool ResyncFile;  // 0x58
    unsigned char * pBuffer;  // 0x60
    unsigned int BufferSize;  // 0x68
    unsigned char BuiltinBuffer[512];  // 0x6c
#ifdef BETAVERSION
public:
    void LogBytes(unsigned int);
#endif
};

}  // namespace GFx

}  // namespace Scaleform
