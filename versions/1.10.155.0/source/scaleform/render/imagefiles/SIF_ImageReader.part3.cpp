#include "f4_common.h"


// @f4 0x142422cc0
// Scaleform::Render::SIF::FileReader::MatchFormat   sif_imagereader.cpp:136
namespace f4m_142422cd0 {
namespace Scaleform {
class File;

namespace Render {
class FileHeaderReaderImpl {
public:
    FileHeaderReaderImpl(File* file, unsigned char* header, size_t headerSize,
                         unsigned char* storage, unsigned char requiredSize);
    const unsigned char* pHeader;
};

template<unsigned char Size>
class FileHeaderReader : public FileHeaderReaderImpl {
    unsigned char Buffer[Size];
public:
    FileHeaderReader(File* file, unsigned char* header, size_t headerSize)
        : FileHeaderReaderImpl(file, header, headerSize, Buffer, Size) {}
};

namespace SIF {
class FileReader {
public:
    virtual bool MatchFormat(File* file, unsigned char* header, size_t headerSize) const;
};

// src: PC_PDB_2019 0x142422cd0
bool FileReader::MatchFormat(File* file, unsigned char* header, size_t headerSize) const
{
    FileHeaderReader<4> reader(file, header, headerSize);
    const unsigned char* signature = reader.pHeader;
    return signature && signature[0] == 'S' && signature[1] == 'I' &&
           signature[2] == 'F' && signature[3] == ' ';
}
}
}
}
}   // namespace f4m_142422cd0
