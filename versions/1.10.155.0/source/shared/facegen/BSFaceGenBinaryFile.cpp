#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "facegen/binaryfile.hpp"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "shared/facegen/bsfacegenbinaryfile.h"

BSResourceFaceGenBinaryFile::BSResourceFaceGenBinaryFile(const std::basic_string<char, std::char_traits<char>,
                                                         std::allocator<char> > &aFileType) : FutBinaryFileC(aFileType), pStream(0) {}

bool BSResourceFaceGenBinaryFile::seek(long offsetFromBeginning) {
    if (pStream) {
        pStream->Seek(offsetFromBeginning);
        return true;
    }
    return false;
}

void BSResourceFaceGenBinaryFile::close() {
    delete pStream;
    pStream = 0;
}

bool BSResourceFaceGenBinaryFile::valid() const {
    return pStream != 0;
}

unsigned int BSResourceFaceGenBinaryFile::GetFileSize() {
    if (pStream && pStream->QResourceStream())
        return pStream->QResourceStream()->QTotalSize();
    return 0;
}
