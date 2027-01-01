#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Location; class Stream; }

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    struct BufferType;
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arpStream, bool abFullReadHint, bool abUseOwnBuffer);
    BSResourceNiBinaryStream(const char *apName, bool abWriteable, BSResource::Location *apOptionalStart, bool abFullReadHint);
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo &aInfo);
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &QResourceStream() const { return spStream; }
    unsigned int GetLine(char *apDest, unsigned int auiBufferSize, int aiDelim);
    unsigned int GetSize() const;
    BSResource::ErrorCode QLastError() const { return eLastError; }
private:
    virtual unsigned __int64 DoRead(void *apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 DoWrite(const void *apBuffer, unsigned __int64 auiBytes);
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BufferType *pBuffer;
    unsigned __int64 uiStreamPos;
    BSResource::ErrorCode eLastError;
};
