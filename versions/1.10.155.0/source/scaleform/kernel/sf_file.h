#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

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

class File : public RefCountBase<File, 2>, public FileConstants {
public:
    virtual const char *GetFilePath() = 0;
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
    virtual int Seek(int offset, int origin = Seek_Set) = 0;
    virtual __int64 LSeek(__int64 offset, int origin = Seek_Set) = 0;
    virtual int SeekToBegin() { return Seek(0); }
    virtual bool ChangeSize(int) = 0;
    virtual int CopyFromStream(File *, int) = 0;
    virtual bool Close() = 0;
    File() { }
    bool IsEOF() { return !BytesAvailable(); }
    int SeekToEnd() { return Seek(0, Seek_End); }
    int Skip(int numBytes) { return Seek(numBytes, Seek_Cur); }
private:
    UPInt PRead64() {
        UInt64 v = 0;
        Read((UByte *)&v, 8);
        return v;
    }
    unsigned long PRead32() {
        UInt32 v = 0;
        Read((UByte *)&v, 4);
        return v;
    }
    unsigned short PRead16() {
        UInt16 v = 0;
        Read((UByte *)&v, 2);
        return v;
    }
    unsigned char PRead8() {
        UByte v = 0;
        Read((UByte *)&v, 1);
        return v;
    }
    void PWrite64(UPInt v) { Write((UByte *)&v, 8); }
    void PWrite32(unsigned long v) { Write((UByte *)&v, 4); }
    void PWrite16(unsigned short v) { Write((UByte *)&v, 2); }
    void PWrite8(unsigned char v) { Write((UByte *)&v, 1); }
public:
    void WriteUByte(unsigned char v) { PWrite8((UByte)v); }
    void WriteSByte(char v) { PWrite8((UByte)v); }
    void WriteUInt8(unsigned char v) { PWrite8((UByte)v); }
    void WriteSInt8(char v) { PWrite8((UByte)v); }
    void WriteUInt16(unsigned short v) { PWrite16(Alg::ByteUtil::SystemToLE(v)); }
    void WriteSInt16(short v) { PWrite16(Alg::ByteUtil::SystemToLE(v)); }
    void WriteUInt32(unsigned long v) { PWrite32(Alg::ByteUtil::SystemToLE(v)); }
    void WriteSInt32(long v) { PWrite32(Alg::ByteUtil::SystemToLE(v)); }
    void WriteUInt64(UPInt v) { PWrite64(Alg::ByteUtil::SystemToLE(v)); }
    void WriteSInt64(__int64 v) { PWrite64(Alg::ByteUtil::SystemToLE(v)); }
    void WriteFloat(float v) {
        v = Alg::ByteUtil::SystemToLE(v);
        Write((UByte *)&v, sizeof(v));
    }
    void WriteDouble(double v) {
        v = Alg::ByteUtil::SystemToLE(v);
        Write((UByte *)&v, sizeof(v));
    }
    void WriteUByteBE(unsigned char v) { PWrite8((UByte)v); }
    void WriteSByteBE(char v) { PWrite8((UByte)v); }
    void WriteUInt8BE(unsigned short v) { PWrite8((UByte)v); }
    void WriteSInt8BE(short v) { PWrite8((UByte)v); }
    void WriteUInt16BE(unsigned short v) { PWrite16(Alg::ByteUtil::SystemToBE(v)); }
    void WriteSInt16BE(unsigned short v) { PWrite16(Alg::ByteUtil::SystemToBE(v)); }
    void WriteUInt32BE(unsigned long v) { PWrite32(Alg::ByteUtil::SystemToBE(v)); }
    void WriteSInt32BE(unsigned long v) { PWrite32(Alg::ByteUtil::SystemToBE(v)); }
    void WriteUInt64BE(UPInt v) { PWrite64(Alg::ByteUtil::SystemToBE(v)); }
    void WriteSInt64BE(UPInt v) { PWrite64(Alg::ByteUtil::SystemToBE(v)); }
    void WriteFloatBE(float v) {
        v = Alg::ByteUtil::SystemToBE(v);
        Write((UByte *)&v, sizeof(v));
    }
    void WriteDoubleBE(double v) {
        v = Alg::ByteUtil::SystemToBE(v);
        Write((UByte *)&v, sizeof(v));
    }
    unsigned char ReadUByte() { return Alg::ByteUtil::LEToSystem(PRead8()); }
    char ReadSByte() { return (char)Alg::ByteUtil::LEToSystem(PRead8()); }
    unsigned char ReadUInt8() { return Alg::ByteUtil::LEToSystem(PRead8()); }
    char ReadSInt8() { return (char)Alg::ByteUtil::LEToSystem(PRead8()); }
    unsigned short ReadUInt16() { return Alg::ByteUtil::LEToSystem(PRead16()); }
    short ReadSInt16() { return (short)Alg::ByteUtil::LEToSystem(PRead16()); }
    unsigned long ReadUInt32() { return Alg::ByteUtil::LEToSystem(PRead32()); }
    long ReadSInt32() { return (long)Alg::ByteUtil::LEToSystem(PRead32()); }
    UPInt ReadUInt64() { return Alg::ByteUtil::LEToSystem(PRead64()); }
    __int64 ReadSInt64() { return (__int64)Alg::ByteUtil::LEToSystem(PRead64()); }
    float ReadFloat() {
        float v = 0;
        Read((UByte *)&v, sizeof(v));
        return Alg::ByteUtil::LEToSystem(v);
    }
    double ReadDouble() {
        double v = 0;
        Read((UByte *)&v, sizeof(v));
        return Alg::ByteUtil::LEToSystem(v);
    }
    unsigned char ReadUByteBE() { return Alg::ByteUtil::BEToSystem(PRead8()); }
    char ReadSByteBE() { return (char)Alg::ByteUtil::BEToSystem(PRead8()); }
    unsigned char ReadUInt8BE() { return Alg::ByteUtil::BEToSystem(PRead8()); }
    char ReadSInt8BE() { return (char)Alg::ByteUtil::BEToSystem(PRead8()); }
    unsigned short ReadUInt16BE() { return Alg::ByteUtil::BEToSystem(PRead16()); }
    short ReadSInt16BE() { return (short)Alg::ByteUtil::BEToSystem(PRead16()); }
    unsigned long ReadUInt32BE() { return Alg::ByteUtil::BEToSystem(PRead32()); }
    long ReadSInt32BE() { return (long)Alg::ByteUtil::BEToSystem(PRead32()); }
    UPInt ReadUInt64BE() { return Alg::ByteUtil::BEToSystem(PRead64()); }
    __int64 ReadSInt64BE() { return (__int64)Alg::ByteUtil::BEToSystem(PRead64()); }
    float ReadFloatBE() {
        float v = 0;
        Read((UByte *)&v, sizeof(v));
        return Alg::ByteUtil::BEToSystem(v);
    }
    double ReadDoubleBE() {
        double v = 0;
        Read((UByte *)&v, sizeof(v));
        return Alg::ByteUtil::BEToSystem(v);
    }
};

class DelegatedFile : public File {
public:
    DelegatedFile(File *pfile) : pFile(pfile) { }
protected:
    DelegatedFile(const DelegatedFile &) : File() { }
    DelegatedFile() : pFile(0) { }
public:
    virtual const char *GetFilePath() { return pFile->GetFilePath(); }
    virtual bool IsValid() { return pFile && pFile->IsValid(); }
    virtual bool IsWritable() { return pFile->IsWritable(); }
    virtual int Tell() { return pFile->Tell(); }
    virtual __int64 LTell() { return pFile->LTell(); }
    virtual int GetLength() { return pFile->GetLength(); }
    virtual __int64 LGetLength() { return pFile->LGetLength(); }
    virtual int GetErrorCode() { return pFile->GetErrorCode(); }
    virtual int Write(const unsigned char *pbuffer, int numBytes) { return pFile->Write(pbuffer, numBytes); }
    virtual int Read(unsigned char *pbuffer, int numBytes) { return pFile->Read(pbuffer, numBytes); }
    virtual int SkipBytes(int numBytes) { return pFile->SkipBytes(numBytes); }
    virtual int BytesAvailable() { return pFile->BytesAvailable(); }
    virtual bool Flush() { return pFile->Flush(); }
    virtual int Seek(int offset, int origin = Seek_Set) { return pFile->Seek(offset, origin); }
    virtual __int64 LSeek(__int64 offset, int origin = Seek_Set) { return pFile->LSeek(offset, origin); }
    virtual bool ChangeSize(int newSize) { return pFile->ChangeSize(newSize); }
    virtual int CopyFromStream(File *pstream, int byteSize) { return pFile->CopyFromStream(pstream, byteSize); }
    virtual bool Close() { return pFile->Close(); }
protected:
    Ptr<File> pFile;
};

class BufferedFile : public DelegatedFile {
public:
    enum BufferModeType {
        NoBuffer,
        ReadBuffer,
        WriteBuffer,
    };
protected:
    bool SetBufferMode(BufferedFile::BufferModeType);
    void FlushBuffer();
    void LoadBuffer();
public:
    BufferedFile(File *);
protected:
    BufferedFile(const BufferedFile &);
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
    virtual int CopyFromStream(File *, int);
    virtual bool Close();
protected:
    unsigned char *pBuffer;
    BufferedFile::BufferModeType BufferMode;
    unsigned int Pos;
    unsigned int DataSize;
    UPInt FilePos;
};

class MemoryFile : public File {
public:
    virtual const char *GetFilePath() { return FilePath.ToCStr(); }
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
    virtual int CopyFromStream(File *pstream, int byteSize) { return 0; }
    virtual int Write(const unsigned char *pbuffer, int numBytes) { return 0; }
    virtual int Read(unsigned char *pbufer, int numBytes) {
        if (FileIndex + numBytes > FileSize)
            numBytes = FileSize - FileIndex;

        if (numBytes > 0) {
            ::memcpy(pbufer, &FileData[FileIndex], numBytes);
            FileIndex += numBytes;
        }
        return numBytes;
    }

    virtual int SkipBytes(int numBytes) {
        if (FileIndex + numBytes > FileSize)
            numBytes = FileSize - FileIndex;
        FileIndex += numBytes;
        return numBytes;
    }

    virtual int BytesAvailable() { return FileSize - FileIndex; }

    virtual int Seek(int offset, int origin = Seek_Set) {
        switch (origin) {
        case Seek_Set: FileIndex = offset; break;
        case Seek_Cur: FileIndex += offset; break;
        case Seek_End: FileIndex = FileSize - offset; break;
        }
        return FileIndex;
    }

    virtual __int64 LSeek(__int64 offset, int origin = Seek_Set) { return (SInt64)Seek((int)offset, origin); }

    virtual bool ChangeSize(int newSize) {
        FileSize = newSize;
        return true;
    }
    // The data stays with the caller.
    MemoryFile(const char *pfileName, const unsigned char *pBuffer, int buffSize) : FilePath(pfileName) {
        FileData = pBuffer;
        FileSize = buffSize;
        FileIndex = 0;
        Valid = (pfileName && pBuffer && buffSize > 0) ? true : false;
    }

    MemoryFile(const String &pfileName, const unsigned char *pBuffer, int buffSize) : FilePath(pfileName) {
        FileData = pBuffer;
        FileSize = buffSize;
        FileIndex = 0;
        Valid = (!pfileName.IsEmpty() && pBuffer && buffSize > 0) ? true : false;
    }
private:
    String FilePath;
    const unsigned char *FileData;
    int FileSize;
    int FileIndex;
    bool Valid;
};

}  // namespace Scaleform
