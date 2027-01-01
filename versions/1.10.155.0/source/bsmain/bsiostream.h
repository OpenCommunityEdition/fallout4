#pragma once
#include "bsmain/bstiostream.h"
#include "bsresource/bsresourceconstants.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

struct BSIOStreamTraits;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Location; class Stream; }

struct BSIOStreamTraits {
    BSIOStreamTraits(const BSIOStreamTraits & aRhs);
    BSIOStreamTraits(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, bool abWriteable, bool abFullReadHint);
    BSIOStreamTraits(const char * apNameText, bool abWriteable, BSResource::Location * apOptionalStart, bool abFullReadHint);
    BSIOStreamTraits();
    ~BSIOStreamTraits();
    const BSIOStreamTraits & operator=(const BSIOStreamTraits &);
    bool QValid() const { return bValid; }
    unsigned int QTotalSize() const;
    const char * QFileName() const;
    void CloseStream();
    unsigned int Read(void * apDest, unsigned int auiBytes);
    unsigned int Write(const void * apSource, unsigned int auiBytes);
    unsigned int Seek(int aiOffset, BSResource::SeekMode aeSeekMode);
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // 0x0
    bool bValid;  // 0x8
    BSFixedString FileName;  // 0x10
};

class BSIStream : public BSTIOStream::TIStream<BSIOStreamTraits> {
public:
    typedef BSTIOStream::TIStream<BSIOStreamTraits> BaseType;
    BSIStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspSream, bool abFullReadHint);
    BSIStream(const char * apNameText, BSResource::Location * apOptionalStart, bool abFullReadHint);
    virtual ~BSIStream();
    unsigned int Seek(int aiOffset, BSResource::SeekMode aeSeekMode);
};

class BSOStream : public BSTIOStream::TOStream<BSIOStreamTraits> {
public:
    typedef BSTIOStream::TOStream<BSIOStreamTraits> BaseType;
    BSOStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspSream);
    BSOStream(const char * apNameText, BSResource::Location * apOptionalStart);
    virtual ~BSOStream();
    unsigned int Seek(int, BSResource::SeekMode);
};
