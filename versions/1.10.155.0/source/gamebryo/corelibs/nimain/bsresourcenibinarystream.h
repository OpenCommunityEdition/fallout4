#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Location; class Stream; }
namespace BSResourceNiBinaryStreamPrivate { struct SBTraits; }

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    struct BufferType : public BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits> {
        BufferType(BSResource::Stream & arStream, void * apBuffer, unsigned int auiBufferSize, bool abWriteable);
    };
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream, bool abFullReadHint, bool abUseOwnBuffer);
    BSResourceNiBinaryStream(const char * apName, bool abWriteable, BSResource::Location * apOptionalStart, bool abFullReadHint);
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo & aInfo);
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & QResourceStream() const;
    unsigned int GetLine(char * apDest, unsigned int auiBufferSize, int aiDelim);
    unsigned int GetSize() const;
    BSResource::ErrorCode QLastError() const;
private:
    virtual unsigned __int64 DoRead(void * apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 DoWrite(const void * apBuffer, unsigned __int64 auiBytes);
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // 0x10
    BSResourceNiBinaryStream::BufferType * pBuffer;  // 0x18
    unsigned __int64 uiStreamPos;  // 0x20
    BSResource::ErrorCode eLastError;  // 0x28
};
