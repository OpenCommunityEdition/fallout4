#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class BufferedFile; class DelegatedFile; class File; }

namespace Scaleform {

class FileConstants {
public:
    enum Errors {
        Error_FileNotFound = 0x1001,
        Error_Access,
        Error_IOError,
        Error_DiskFull,
    };
    enum OpenFlags {
        Open_Read = 1,
        Open_Write,
        Open_ReadWrite,
        Open_Truncate,
        Open_Create = 8,
        Open_CreateOnly = 24,
        Open_Buffered = 32,
    };
    enum Modes {
        Mode_Read = 292,
        Mode_Write = 146,
        Mode_Execute = 73,
        Mode_ReadWrite = 438,
    };
    enum SeekOps {
        Seek_Set,
        Seek_Cur,
        Seek_End,
    };
};

class File : public Scaleform::RefCountBase<Scaleform::File, 2>, public Scaleform::FileConstants {
public:
    virtual const char * GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
    virtual __int64 LTell() = 0;
    virtual int GetLength() = 0;
    virtual __int64 LGetLength() = 0;
    virtual int GetErrorCode() = 0;
    virtual int Write(const unsigned char *, int) = 0;
    virtual int Read(unsigned char *, int) = 0;
    virtual int SkipBytes(int) = 0;
    virtual int BytesAvailable() = 0;
    virtual bool Flush() = 0;
    virtual int Seek(int, int) = 0;
    virtual __int64 LSeek(__int64, int) = 0;
    virtual int SeekToBegin();
    virtual bool ChangeSize(int) = 0;
    virtual int CopyFromStream(Scaleform::File *, int) = 0;
    virtual bool Close() = 0;
    File();
    bool IsEOF();
    int SeekToEnd();
    int Skip(int);
private:
    unsigned __int64 PRead64();
    unsigned long PRead32();
    unsigned short PRead16();
    unsigned char PRead8();
    void PWrite64(unsigned __int64);
    void PWrite32(unsigned long);
    void PWrite16(unsigned short);
    void PWrite8(unsigned char);
public:
    void WriteUByte(unsigned char);
    void WriteSByte(char);
    void WriteUInt8(unsigned char);
    void WriteSInt8(char);
    void WriteUInt16(unsigned short);
    void WriteSInt16(short);
    void WriteUInt32(unsigned long);
    void WriteSInt32(long);
    void WriteUInt64(unsigned __int64);
    void WriteSInt64(__int64);
    void WriteFloat(float);
    void WriteDouble(double);
    void WriteUByteBE(unsigned char);
    void WriteSByteBE(char);
    void WriteUInt8BE(unsigned short);
    void WriteSInt8BE(short);
    void WriteUInt16BE(unsigned short);
    void WriteSInt16BE(unsigned short);
    void WriteUInt32BE(unsigned long);
    void WriteSInt32BE(unsigned long);
    void WriteUInt64BE(unsigned __int64);
    void WriteSInt64BE(unsigned __int64);
    void WriteFloatBE(float);
    void WriteDoubleBE(double);
    unsigned char ReadUByte();
    char ReadSByte();
    unsigned char ReadUInt8();
    char ReadSInt8();
    unsigned short ReadUInt16();
    short ReadSInt16();
    unsigned long ReadUInt32();
    long ReadSInt32();
    unsigned __int64 ReadUInt64();
    __int64 ReadSInt64();
    float ReadFloat();
    double ReadDouble();
    unsigned char ReadUByteBE();
    char ReadSByteBE();
    unsigned char ReadUInt8BE();
    char ReadSInt8BE();
    unsigned short ReadUInt16BE();
    short ReadSInt16BE();
    unsigned long ReadUInt32BE();
    long ReadSInt32BE();
    unsigned __int64 ReadUInt64BE();
    __int64 ReadSInt64BE();
    float ReadFloatBE();
    double ReadDoubleBE();
};

class DelegatedFile : public Scaleform::File {
public:
    DelegatedFile(Scaleform::File *);
protected:
    DelegatedFile(const Scaleform::DelegatedFile &);
    DelegatedFile();
public:
    virtual const char * GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int GetErrorCode();
    virtual int Write(const unsigned char *, int);
    virtual int Read(unsigned char *, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int, int);
    virtual __int64 LSeek(__int64, int);
    virtual bool ChangeSize(int);
    virtual int CopyFromStream(Scaleform::File *, int);
    virtual bool Close();
protected:
    Scaleform::Ptr<Scaleform::File> pFile;  // 0x10
};

class BufferedFile : public Scaleform::DelegatedFile {
public:
    enum BufferModeType {
        NoBuffer,
        ReadBuffer,
        WriteBuffer,
    };
protected:
    bool SetBufferMode(Scaleform::BufferedFile::BufferModeType);
    void FlushBuffer();
    void LoadBuffer();
public:
    BufferedFile(Scaleform::File *);
protected:
    BufferedFile(const Scaleform::BufferedFile &);
    BufferedFile();
public:
    virtual ~BufferedFile();
    virtual int Tell();
    virtual __int64 LTell();
    virtual int GetLength();
    virtual __int64 LGetLength();
    virtual int Write(const unsigned char *, int);
    virtual int Read(unsigned char *, int);
    virtual int SkipBytes(int);
    virtual int BytesAvailable();
    virtual bool Flush();
    virtual int Seek(int, int);
    virtual __int64 LSeek(__int64, int);
    virtual bool ChangeSize(int);
    virtual int CopyFromStream(Scaleform::File *, int);
    virtual bool Close();
protected:
    unsigned char * pBuffer;  // 0x18
    Scaleform::BufferedFile::BufferModeType BufferMode;  // 0x20
    unsigned int Pos;  // 0x24
    unsigned int DataSize;  // 0x28
    unsigned __int64 FilePos;  // 0x30
};

class MemoryFile : public Scaleform::File {
public:
    virtual const char * GetFilePath();
    virtual bool IsValid() { return Valid; }
    virtual bool IsWritable() { return false; }
    virtual bool Flush() { return true; }
    virtual int GetErrorCode() { return 0; }
    virtual int Tell() { return FileIndex; }
    virtual __int64 LTell() { return FileIndex; }
    virtual int GetLength() { return FileSize; }
    virtual __int64 LGetLength() { return FileSize; }
    virtual bool Close() {
        Valid = false;
        return false;
    }
    virtual int CopyFromStream(Scaleform::File * pstream, int byteSize) { return 0; }
    virtual int Write(const unsigned char * pbuffer, int numBytes) { return 0; }
    virtual int Read(unsigned char * pbufer, int numBytes);
    virtual int SkipBytes(int numBytes);
    virtual int BytesAvailable();
    virtual int Seek(int offset, int origin);
    virtual __int64 LSeek(__int64 offset, int origin);
    virtual bool ChangeSize(int newSize) {
        FileSize = newSize;
        return true;
    }
    MemoryFile(const char * pfileName, const unsigned char * pBuffer, int buffSize);
    MemoryFile(const Scaleform::String & pfileName, const unsigned char * pBuffer, int buffSize);
private:
    Scaleform::String FilePath;  // 0x10
    const unsigned char * FileData;  // 0x18
    int FileSize;  // 0x20
    int FileIndex;  // 0x24
    bool Valid;  // 0x28
};

}  // namespace Scaleform
