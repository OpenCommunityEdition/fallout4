#pragma once
#include "bscore/bscrc32.h"
#include "bspathfinding/bspathingstream.h"

class BSFixedString;
class MasterFilePathingStreamGetSize;
class MasterFilePathingStreamWriteToBuffer;
class PathingStreamMasterFileRead;
class TESFile;

class PathingStreamMasterFileRead : public BSPathingStreamRead {
    PathingStreamMasterFileRead(const PathingStreamMasterFileRead &);
public:
    PathingStreamMasterFileRead(char *apBuffer, TESFile *apFile) : pPointer(apBuffer), pFile(apFile) {}
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int icrc = 0;
        if (!icrc)
            BSCRC32::GenerateCRC(icrc, "PathingStreamMasterFileRead");
        return icrc;
    }
private:
    virtual bool DoRead(BSFixedString & arRetInt);
    virtual bool DoRead(float & arRetInt);
    virtual bool DoRead(unsigned __int64 & arRetInt);
    virtual bool DoRead(__int64 & arRetInt);
    virtual bool DoRead(unsigned int & arRetInt);
    virtual bool DoRead(int & arRetInt);
    virtual bool DoRead(unsigned short & arRetInt);
    virtual bool DoRead(short & arRetInt);
    virtual bool DoRead(unsigned char & arRetInt);
    virtual bool DoRead(char & arRetInt);
    virtual bool DoRead(bool & arRetInt);
    virtual bool DoReadNumericID(unsigned int &, bool &);
    virtual bool DoReadNumericID(unsigned int & arRetID);
    virtual unsigned int GetStaticDataVersionNumber() const;
    virtual unsigned int GetDynamicDataVersionNumber() const;
    PathingStreamMasterFileRead & operator=(const PathingStreamMasterFileRead &);
    char * pPointer;  // 0x8
    TESFile * pFile;  // 0x10
};

class MasterFilePathingStreamWriteToBuffer : public BSPathingStreamWrite {
    MasterFilePathingStreamWriteToBuffer(const MasterFilePathingStreamWriteToBuffer &);
public:
    MasterFilePathingStreamWriteToBuffer(char *);
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int icrc = 0;
        if (!icrc)
            BSCRC32::GenerateCRC(icrc, "MasterFilePathingStreamWriteToBuffer");
        return icrc;
    }
private:
    virtual bool DoWrite(const BSFixedString & aInt);
    virtual bool DoWrite(float aInt);
    virtual bool DoWrite(unsigned __int64 aInt);
    virtual bool DoWrite(__int64 aInt);
    virtual bool DoWrite(unsigned int aInt);
    virtual bool DoWrite(int aInt);
    virtual bool DoWrite(unsigned short aInt);
    virtual bool DoWrite(short aInt);
    virtual bool DoWrite(unsigned char aInt);
    virtual bool DoWrite(char aInt);
    virtual bool DoWrite(bool aInt);
    virtual bool DoWriteNumericID(unsigned int aID);
    MasterFilePathingStreamWriteToBuffer & operator=(const MasterFilePathingStreamWriteToBuffer &);
    char * pPointer;  // 0x8
};

class MasterFilePathingStreamGetSize : public BSPathingStreamWrite {
    MasterFilePathingStreamGetSize(const MasterFilePathingStreamGetSize &);
public:
    MasterFilePathingStreamGetSize();
    unsigned int QSizeInBytes() const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int icrc = 0;
        if (!icrc)
            BSCRC32::GenerateCRC(icrc, "MasterFilePathingStreamGetSize");
        return icrc;
    }
private:
    virtual bool DoWrite(const BSFixedString & arText);
    virtual bool DoWrite(float arText);
    virtual bool DoWrite(unsigned __int64 arText);
    virtual bool DoWrite(__int64 arText);
    virtual bool DoWrite(unsigned int arText);
    virtual bool DoWrite(int arText);
    virtual bool DoWrite(unsigned short arText);
    virtual bool DoWrite(short arText);
    virtual bool DoWrite(unsigned char arText);
    virtual bool DoWrite(char arText);
    virtual bool DoWrite(bool arText);
    virtual bool DoWriteNumericID(unsigned int);
    MasterFilePathingStreamGetSize & operator=(const MasterFilePathingStreamGetSize &);
    unsigned int iSize;  // 0x8
};
