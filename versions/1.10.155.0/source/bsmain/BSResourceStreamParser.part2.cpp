#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142977180
// BSResourceStreamParser::Begin   bsresourcestreamparser.cpp:26
namespace f4m_142977190 {
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
    char pad[0x28];
    bool IsValid();
};

class BSStreamParserData {
public:
    virtual ~BSStreamParserData();
    virtual bool Begin() = 0;
};

class BSResourceStreamParser : public BSResourceNiBinaryStream, public BSStreamParserData {
public:
    virtual bool Begin();
};

// src: PC_PDB_2019 0x142977190
bool BSResourceStreamParser::Begin() {
    return BSResourceNiBinaryStream::IsValid();
}
}   // namespace f4m_142977190
