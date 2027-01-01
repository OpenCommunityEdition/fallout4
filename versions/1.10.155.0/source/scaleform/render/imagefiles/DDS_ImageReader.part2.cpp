#include "f4_common.h"


// @f4 0x142420c80
// Scaleform::Render::DDS::FileReader::MatchFormat   dds_imagereader.cpp:436
namespace f4m_142420c90 {
namespace Scaleform {

class File;

namespace Render {

class FileHeaderReaderImpl
{
public:
    FileHeaderReaderImpl(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize, unsigned char* buffer, unsigned char size);
    unsigned char* pHeader;
};

namespace DDS {

class FileReader
{
public:
    virtual bool MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const;
};

// src: PC_PDB_2019 0x142420c90
bool FileReader::MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const
{
    unsigned char buffer[8];
    FileHeaderReaderImpl header(file, headerArg, headerArgSize, buffer, 4);
    const unsigned char* p = header.pHeader;
    return p && p[0] == 'D' && p[1] == 'D' && p[2] == 'S' && p[3] == ' ';
}

}
}
}
}   // namespace f4m_142420c90

