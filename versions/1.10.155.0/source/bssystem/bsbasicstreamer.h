#pragma once

class BSFixedString;
namespace BSStreamer { class ScrapAllocator; template <class T> class BaseT; template <int T> class StaticAllocator; }

namespace BSStreamer {

template <int T>
class StaticAllocator {
public:
    const unsigned char * QBuffer() const;
    static unsigned int QMaxSize();
protected:
    StaticAllocator(unsigned int);
    StaticAllocator();
private:
    unsigned char BufferA[T];
};

class ScrapAllocator {
public:
    const unsigned char * QBuffer() const;
    unsigned int QMaxSize() const;
protected:
    ScrapAllocator(unsigned int auiSize);
    ~ScrapAllocator();
    void Allocate();
    void Free();
private:
    unsigned char * BufferA;  // 0x0
    unsigned int uiSize;  // 0x8
};

template <class T>
class BaseT : public T {
    BaseT(const BSStreamer::BaseT<T> & abEndian);
    BaseT();
public:
    BaseT(unsigned int auiSize, bool abEndian);
    BaseT(bool abEndian);
    void Reset();
    void Skip(unsigned int auiCount);
    void SetVersion(unsigned short ausVersion);
    unsigned short QVersion() const;
    bool IsVersionGE(const unsigned short ausVersion) const;
    BSStreamer::BaseT<T> & operator<<(const char * apValue);
    BSStreamer::BaseT<T> & operator<<(const BSFixedString & apValue);
    const BSStreamer::BaseT<T> & operator>>(char * apValue) const;
    const BSStreamer::BaseT<T> & operator>>(BSFixedString & apValue) const;
    const unsigned int InBuffer() const;
private:
    const BSStreamer::BaseT<T> & operator=(const BSStreamer::BaseT<T> &);
    void Write(const unsigned char * apSource, unsigned int auiSize);
    void Read(unsigned char * apDest, unsigned int auiSize) const;
    unsigned char * pLoc;
    unsigned short usVersion;
};

template <int T>
class BasicStreamer : public BSStreamer::BaseT<BSStreamer::StaticAllocator<T> > {
public:
    typedef BSStreamer::BaseT<BSStreamer::StaticAllocator<T> > BaseType;
    BasicStreamer(bool abEndian);
};

class ScrapStreamer : public BSStreamer::BaseT<BSStreamer::ScrapAllocator> {
public:
    ScrapStreamer(unsigned int auiSize, bool abEndian);
};

}  // namespace BSStreamer
