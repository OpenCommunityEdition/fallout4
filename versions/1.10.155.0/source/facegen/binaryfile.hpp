#pragma once
#include <iosfwd>
#include <stdio.h>
#include <xmemory0>
#include <xstring>

class FutBinaryFileC;

class FutBinaryFileC {
public:
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & a_fname);
    virtual bool openForOverwrite(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & a_fname);
    virtual bool openForUpdate(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & fname);
    virtual bool openForAppend(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & fname);
    virtual bool writeHeader(const void * data, unsigned int size, unsigned int num);
    virtual bool readHeader(void * data, unsigned int size, unsigned int num);
    virtual bool write(const void * data, unsigned int size, unsigned int num);
    virtual bool read(void * data, unsigned int size, unsigned int num);
    virtual bool seek(long offsetFromBeginning);
    virtual void close();
    virtual bool valid() const { return fptr != 0; }
protected:
    FutBinaryFileC(FutBinaryFileC & a_fileId);
public:
    FutBinaryFileC(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & a_fileId);
    void changeFileId(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & newFileId);
    bool isCorrectFileId(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & fname);
    bool operator!() const;
    const std::basic_string<char, std::char_traits<char>, std::allocator<char> > & getFileName() const { return m_fname; }
protected:
    FutBinaryFileC & operator=(FutBinaryFileC &);
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_fname;  // 0x8
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > fileId;  // 0x28
    _iobuf * fptr;  // 0x48
};
