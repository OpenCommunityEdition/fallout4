#pragma once
#include "bscore/bsassert.h"
#include "bssystem/bsfixedstring.h"
#include <string.h>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/BSBasicStreamer.h"

// Writes values one after the other into a buffer, and reads them back.
namespace BSStreamer {

template <int iSize>
class StaticAllocator {
public:
    const unsigned char *QBuffer() const { return BufferA; }
    static unsigned int QMaxSize() { return iSize; }

protected:
    StaticAllocator(unsigned int auiSize) {}
    StaticAllocator() {}

private:
    unsigned char BufferA[iSize];
};

class ScrapAllocator {
public:
    const unsigned char *QBuffer() const { return BufferA; }
    unsigned int QMaxSize() const { return uiSize; }

protected:
    ScrapAllocator(unsigned int auiSize) : uiSize(auiSize) { Allocate(); }
    ~ScrapAllocator() { Free(); }

    void Allocate();
    void Free();

private:
    unsigned char *BufferA;
    unsigned int uiSize;
};

template <class Allocator>
class BaseT : public Allocator {
    BaseT(const BaseT<Allocator> &);
    BaseT();

public:
    BaseT(bool abEndian) : pLoc(const_cast<unsigned char *>(this->QBuffer())), usVersion(0) {}
    BaseT(unsigned int auiSize, bool abEndian)
        : Allocator(auiSize), pLoc(const_cast<unsigned char *>(this->QBuffer())), usVersion(0) {}

    void Reset() { pLoc = const_cast<unsigned char *>(this->QBuffer()); }
    void Skip(unsigned int auiCount) { pLoc += auiCount; }

    void SetVersion(unsigned short ausVersion) { usVersion = ausVersion; }
    unsigned short QVersion() const { return usVersion; }
    bool IsVersionGE(const unsigned short ausVersion) const { return usVersion >= ausVersion; }

    template <class T>
    BaseT<Allocator> &operator<<(T aValue) {
        Write(reinterpret_cast<const unsigned char *>(&aValue), sizeof(T));
        return *this;
    }

    template <class T>
    const BaseT<Allocator> &operator>>(T &aValue) const {
        Read(reinterpret_cast<unsigned char *>(&aValue), sizeof(T));
        return *this;
    }

    // Strings have their length, with the terminator, before them.
    BaseT<Allocator> &operator<<(const BSFixedString &apValue) {
        unsigned int uiLength = apValue.QLength() + 1;
        const char *pString = apValue.QString();
        *this << uiLength;
        Write(reinterpret_cast<const unsigned char *>(pString), uiLength);
        return *this;
    }

    const BaseT<Allocator> &operator>>(BSFixedString &apValue) const {
        unsigned int uiLength;
        *this >> uiLength;
        if (uiLength != 0) {
            apValue = BSFixedString(reinterpret_cast<const char *>(pLoc));
            pLoc += uiLength;
        }
        return *this;
    }

    BaseT<Allocator> &operator<<(const char *apValue) {
        unsigned int uiLength = static_cast<unsigned int>(strlen(apValue)) + 1;
        *this << uiLength;
        Write(reinterpret_cast<const unsigned char *>(apValue), uiLength);
        return *this;
    }

    const BaseT<Allocator> &operator>>(char *apValue) const {
        unsigned int uiLength;
        *this >> uiLength;
        if (uiLength != 0) {
            strcpy_s(apValue, uiLength, reinterpret_cast<const char *>(pLoc));
            pLoc += uiLength;
        }
        return *this;
    }

    const unsigned int InBuffer() const { return static_cast<unsigned int>(pLoc - this->QBuffer()); }

private:
    const BaseT<Allocator> &operator=(const BaseT<Allocator> &);

    void Write(const unsigned char *apSource, unsigned int auiSize) {
        BSASSERT(269, pLoc + auiSize <= this->QBuffer() + this->QMaxSize(), "BasicStream:: Write past end");
        for (unsigned int i = 0; i < auiSize; ++i) {
            *pLoc = *apSource++;
            ++pLoc;
        }
    }

    void Read(unsigned char *apDest, unsigned int auiSize) const {
        BSASSERT(285, pLoc + auiSize <= this->QBuffer() + this->QMaxSize(), "BasicStream:: Read past end");
        for (unsigned int i = 0; i < auiSize; ++i) {
            *apDest++ = *pLoc;
            ++pLoc;
        }
    }

    mutable unsigned char *pLoc;
    unsigned short usVersion;
};

template <int iSize>
class BasicStreamer : public BaseT<StaticAllocator<iSize> > {
public:
    typedef BaseT<StaticAllocator<iSize> > BaseType;
    BasicStreamer(bool abEndian) : BaseType(abEndian) {}
};

class ScrapStreamer : public BaseT<ScrapAllocator> {
public:
    ScrapStreamer(unsigned int auiSize, bool abEndian) : BaseT<ScrapAllocator>(auiSize, abEndian) {}
};

}
