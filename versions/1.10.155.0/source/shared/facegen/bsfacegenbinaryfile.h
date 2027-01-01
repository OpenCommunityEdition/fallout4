#pragma once
#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include "facegen/binaryfile.hpp"

class BSResourceFaceGenBinaryFile;
class BSResourceNiBinaryStream;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; }

class BSResourceFaceGenBinaryFile : public FutBinaryFileC {
    BSResourceFaceGenBinaryFile(const BSResourceFaceGenBinaryFile & aFileType);
    BSResourceFaceGenBinaryFile();
public:
    BSResourceFaceGenBinaryFile(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & aFileType);
    virtual ~BSResourceFaceGenBinaryFile();
    virtual bool openForRead(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & apFileName);
    bool openForRead(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & arpName, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream);
    virtual bool read(void * apData, unsigned int auiSize, unsigned int auiNum);
    virtual bool readHeader(void * apData, unsigned int auiSize, unsigned int auiNum);
    virtual bool seek(long offsetFromBeginning);
    virtual void close();
    virtual bool valid() const;
    unsigned int GetFileSize();
private:
    const BSResourceFaceGenBinaryFile & operator=(const BSResourceFaceGenBinaryFile &);
    BSResourceNiBinaryStream * pStream;  // 0x50
};
