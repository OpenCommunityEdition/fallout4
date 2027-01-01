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

// @f4 0x1429771a0
// BSResourceStreamParser::GetStream   bsresourcestreamparser.cpp:29
namespace f4m_1429771b0 {
void *BSResourceStreamParser_GetStream(void *object) { return static_cast<char *>(object) - 0x30; }
}   // namespace f4m_1429771b0
