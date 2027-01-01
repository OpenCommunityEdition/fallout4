#pragma once
#include "bscore/bscrc32.h"
#include "bspathfinding/bspathingstream.h"

class BSFixedString;
class BSPathingStreamSimpleBufferRead;
class BSPathingStreamSimpleBufferWrite;

class BSPathingStreamSimpleBufferRead : public BSPathingStreamRead {
    BSPathingStreamSimpleBufferRead(const BSPathingStreamSimpleBufferRead &);
public:
    BSPathingStreamSimpleBufferRead(const char * apBuffer, unsigned int auiBufferSize) :
        pBuffer(apBuffer),
        pPointer(apBuffer),
        uiBufferSize(auiBufferSize) {
    }
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int icrc = 0;
        if (icrc == 0)
            BSCRC32::GenerateCRC(icrc, "BSPathingStreamSimpleBufferRead", BSCRC32::FORCE_CASE_NONE, 0);
        return icrc;
    }
    const char * QPointer() const;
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
    BSPathingStreamSimpleBufferRead & operator=(const BSPathingStreamSimpleBufferRead &);
    const char * pBuffer;  // 0x8
    const char * pPointer;  // 0x10
    unsigned int uiBufferSize;  // 0x18
};

class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
    BSPathingStreamSimpleBufferWrite(const BSPathingStreamSimpleBufferWrite &);
public:
    BSPathingStreamSimpleBufferWrite(char *, unsigned int);

    template <unsigned int SIZE>
    BSPathingStreamSimpleBufferWrite(char (&aBuffer)[SIZE]) : pBuffer(aBuffer), pPointer(aBuffer), uiBufferSize(SIZE) {}

    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int icrc = 0;
        if (icrc == 0)
            BSCRC32::GenerateCRC(icrc, "BSPathingStreamSimpleBufferWrite", BSCRC32::FORCE_CASE_NONE, 0);
        return icrc;
    }
    const char * QPointer() const;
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
    BSPathingStreamSimpleBufferWrite & operator=(const BSPathingStreamSimpleBufferWrite &);
    char * pBuffer;  // 0x8
    char * pPointer;  // 0x10
    unsigned int uiBufferSize;  // 0x18
};
