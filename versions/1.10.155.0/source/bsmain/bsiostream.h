#pragma once
#include "bsmain/bstiostream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSResource { class Location; }

struct BSIOStreamTraits {
    BSIOStreamTraits(const BSTSmartPointer<BSResource::Stream> &arspStream, bool abWriteable, bool abFullReadHint);
    BSIOStreamTraits(const char *apNameText, bool abWriteable, BSResource::Location *apOptionalStart, bool abFullReadHint);
    BSIOStreamTraits();
    bool QValid() const { return bValid; }
    unsigned int QTotalSize() const { return spStream ? spStream->QTotalSize() : 0; }
    const char *QFileName() const { return FileName.QString(); }
    void CloseStream() {
        if (spStream)
            spStream->Close();
    }
    unsigned int Read(void *apDest, unsigned int auiBytes);
    unsigned int Write(const void *apSource, unsigned int auiBytes);
    unsigned int Seek(int aiOffset, BSResource::SeekMode aeSeekMode);

    BSTSmartPointer<BSResource::Stream> spStream;
    bool bValid;
    BSFixedString FileName;
};

class BSIStream : public BSTIOStream::TIStream<BSIOStreamTraits> {
public:
    typedef BSTIOStream::TIStream<BSIOStreamTraits> BaseType;
    BSIStream(const BSTSmartPointer<BSResource::Stream> &arspSream, bool abFullReadHint);
    BSIStream(const char *apNameText, BSResource::Location *apOptionalStart, bool abFullReadHint);
    virtual ~BSIStream();
    unsigned int Seek(int aiOffset, BSResource::SeekMode aeSeekMode) { return BSIOStreamTraits::Seek(aiOffset, aeSeekMode); }
};

class BSOStream : public BSTIOStream::TOStream<BSIOStreamTraits> {
public:
    typedef BSTIOStream::TOStream<BSIOStreamTraits> BaseType;
    BSOStream(const BSTSmartPointer<BSResource::Stream> &arspSream);
    BSOStream(const char *apNameText, BSResource::Location *apOptionalStart);
    virtual ~BSOStream();
    unsigned int Seek(int, BSResource::SeekMode);
};
