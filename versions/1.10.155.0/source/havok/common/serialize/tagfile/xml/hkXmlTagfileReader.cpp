#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1417ecda0
// hkXmlTagfileReader::load   hkxmltagfilereader.cpp:1289
namespace f4m_1417ecdb0 {
void Reader_ctor(__int64, __int64, __int64);
void Reader_dtor(__int64);
void Reader_parseRoot(__int64, __int64, __int64);

struct RefObject {
    virtual void s0(int);
    uint16_t sizeAndFlags;
    uint16_t other;
    volatile int32_t refs;
};

__int64 hkXmlTagfileReader_load(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1036;
    unsigned int v1037;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1054;
    __int64 v1068;
    __int64 v_l328[39];

    v1002 = a2;
    v1003 = a1;
    v1004 = (__int64)v_l328;
    v1005 = v1002;
    v1006 = a3;
    Reader_ctor(v1004, v1005, v1006);
    v1020 = (__int64)(&lframe);
    v1021 = (__int64)((char*)&lframe + 8);
    v1022 = (__int64)v_l328;
    *(__int64*)((char*)&lframe) = 0;
    Reader_parseRoot(v1022, v1021, v1020);
    v1036 = *(__int64*)((char*)&lframe);
    if (*(int*)((char*)&lframe + 8) != 0) {
        *(__int64*)(v1003) = 0;
        if (v1036 == 0) goto L;
        v1037 = 65535;
        *(unsigned short*)(v1036 + 8) += (unsigned short)v1037;
        if (--(*(int*)(v1036 + 12)) != 0) goto L;
    } else {
        *(__int64*)(v1003) = v1036;
        if (v1036 == 0) goto L;
        int c = ((RefObject*)v1036)->refs;
        ((RefObject*)v1036)->refs = c;
        if (c != 0) goto L;
    }
    v1039 = *(__int64*)(v1036);
    v1040 = 1;
    ((RefObject*)(v1036))->s0((int)v1040);
L:
    v1054 = (__int64)v_l328;
    Reader_dtor(v1054);
    v1068 = v1003;
    return v1068;
}
}   // namespace f4m_1417ecdb0

// @f4 0x1417ece40
// hkXmlTagfileReader::readHeader   hkxmltagfilereader.cpp:1303
namespace f4m_1417ece50 {
extern void Reader_ctor(uint64_t, uint64_t, uint64_t);
extern void Reader_dtor(uint64_t);
extern void Reader_readHeader(uint64_t, uint64_t, uint64_t);

uint64_t hkXmlTagfileReader_readHeader(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t buffer148 [320];

  Reader_ctor((uint64_t)(buffer148), (uint64_t)(argument3), (uint64_t)(0));
  Reader_readHeader((uint64_t)(buffer148), (uint64_t)(argument2), (uint64_t)(argument4));
  Reader_dtor((uint64_t)(buffer148));
  return argument2;
}
}   // namespace f4m_1417ece50

// @f4 0x1417ecea0
// `anonymous namespace'::Reader::Reader   hkxmltagfilereader.cpp:131
namespace f4m_1417eceb0 {
class hkStreamReader;
class hkDataWorld;

extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142dc9d04[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);
int hkString_strLen(const char* text);
struct hkStringMapOperations
{
};
void hkCachedHashMap_ctor(void* map, hkStringMapOperations operations);

struct hkSubString
{
    const char* m_start;
    const char* m_end;
};
const char* Reader_getString(void* reader, const hkSubString* text);
void hkXmlStreamParser_ctor(void* parser, hkStreamReader* reader);

class hkXmlStreamParser
{
public:
    explicit hkXmlStreamParser(hkStreamReader* reader)
    {
        hkXmlStreamParser_ctor(this, reader);
    }

private:
    char m_parserStorage[0xb8];
};

struct ReaderArray
{
    const void** m_data;
    int m_size;
    int m_capacityAndFlags;

    ReaderArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}

    void pushBack(const void* value)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 8);
        }
        m_data[m_size++] = value;
    }
};

struct ReaderStringMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkStringMapOperations m_ops;

    ReaderStringMap()
    {
        hkCachedHashMap_ctor(this, hkStringMapOperations());
    }
};

namespace
{
    class Reader
    {
    public:
        Reader(hkStreamReader* sr, hkDataWorld* cont);

    private:
        hkXmlStreamParser m_parser;
        hkDataWorld* m_dataWorld;
        ReaderArray m_scopeStack;
        ReaderArray m_parseStack;
        int m_depth;
        ReaderStringMap m_nameMap;
        ReaderArray m_values;
        ReaderStringMap m_dataMap;
        ReaderArray m_stringStack;
        const char* m_currentString;
    };

    // src: PC_PDB_2019 0x1417eceb0
    Reader::Reader(hkStreamReader* sr, hkDataWorld* cont)
        : m_parser(sr),
          m_dataWorld(cont),
          m_scopeStack(),
          m_parseStack(),
          m_depth(0),
          m_nameMap(),
          m_values(),
          m_dataMap(),
          m_stringStack()
    {
        m_scopeStack.pushBack(nullptr);
        m_parseStack.pushBack(DAT_142c4bb83);
        m_parseStack.pushBack(nullptr);
        m_depth = 2;

        hkSubString text;
        const char* start = DAT_142dc9d04;
        text.m_start = start;
        text.m_end = start + hkString_strLen(start);
        m_currentString = Reader_getString(this, &text);
    }
}
}   // namespace f4m_1417eceb0

// @f4 0x1417ed7f0
// `anonymous namespace'::Reader::_pushBlock   hkxmltagfilereader.cpp:284
namespace f4m_1417ed800 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object2*, int);
void* Reader_getString(void*, void*);
void* hkXmlStreamParser_getBlockName(void*, void*);

void* Reader_pushBlock(Object* apArg1)
{
    unsigned char tmp[16];
    void* result = hkXmlStreamParser_getBlockName(apArg1, tmp);
    void* result2 = Reader_getString(apArg1, result);
    Object2* sub = (Object2*)&apArg1->m100;
    if (sub->m8 == (sub->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, sub, 8);
    }
    void* value5 = sub->m0;
    ((void**)sub->m0)[(__int64)sub->m8] = result2;
    ++sub->m8;
    return value5;
}
}   // namespace f4m_1417ed800

// @f4 0x1417ed860
// `anonymous namespace'::Reader::_popBlock   hkxmltagfilereader.cpp:290
namespace f4m_1417ed870 {
struct SubString_1417ed870
{
    uint64_t unk00;              
    uint64_t unk08;              
};

struct Parser_1417ed870
{
    int status;                  
    uint8_t unk04[0xfc];         
    uint64_t* blocks;            
    int blockCount;              
};

int Reader_skipWhiteSpace(Parser_1417ed870* parser);
SubString_1417ed870* hkXmlStreamParser_getBlockName(Parser_1417ed870* parser, SubString_1417ed870* out);
uint64_t Reader_getString(Parser_1417ed870* parser, const SubString_1417ed870* name);
int hkXmlStreamParser_advance(Parser_1417ed870* parser);

Parser_1417ed870* Reader_popBlock(Parser_1417ed870* parser, Parser_1417ed870* result)
{
    Reader_skipWhiteSpace(parser);

    SubString_1417ed870 name;
    SubString_1417ed870* blockName = hkXmlStreamParser_getBlockName(parser, &name);
    uint64_t value = Reader_getString(parser, blockName);

    int* __restrict countPtr = &parser->blockCount;
    if (*countPtr <= 0)
    {
        result->status = 1;
        return result;
    }

    if (value != parser->blocks[parser->blockCount - 1])
    {
        result->status = 1;
        return result;
    }

    hkXmlStreamParser_advance(parser);
    --parser->blockCount;
    result->status = 0;
    return result;
}
}   // namespace f4m_1417ed870

// @f4 0x1417eda60
// `anonymous namespace'::Reader::_getAttribute   hkxmltagfilereader.cpp:918
namespace f4m_1417eda70 {
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkSubString {
    hkSubString() : m_start(0), m_end(0) {}
    int length() const { return int(m_end - m_start); }
    const char* m_start;
    const char* m_end;
};
class hkXmlStreamParser {
public:
    hkResult getValue(const char* key, hkSubString& valueOut) const;
};
struct Reader { hkXmlStreamParser m_parser; };
const char* Reader_getString(Reader* apReader, const hkSubString& arString);   // (anonymous namespace)::Reader::_getString

// (anonymous namespace)::Reader::_getAttribute(const char* key)
const char* Reader_getAttribute(Reader* apReader, const char* key) {
    hkSubString value;
    if (apReader->m_parser.getValue(key, value).m_enum == 0) {
        if (value.length() >= 2 && value.m_start[0] == '"' && value.m_end[-1] == '"') {
            value.m_start++;
            value.m_end--;
            return Reader_getString(apReader, value);
        }
    }
    return 0;
}
}   // namespace f4m_1417eda70

// @f4 0x1417edae0
// `anonymous namespace'::Reader::_skipWhiteSpace   hkxmltagfilereader.cpp:958
namespace f4m_1417edaf0 {
class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_INVALID = 0,
        TOKEN_OPEN = 1,
        TOKEN_CLOSE = 2,
        TOKEN_NAME = 3,
        TOKEN_VALUE = 4,
        TOKEN_WHITESPACE = 5,
        TOKEN_END = 6
    };

    Token advance();
    Token _skipWhiteSpace();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8;
    Token m_token;
};

// src: PC_PDB_2019 0x1417edaf0
hkXmlStreamParser::Token hkXmlStreamParser::_skipWhiteSpace()
{
    Token token = m_token;
    while (token == TOKEN_WHITESPACE)
        token = advance();
    return token;
}
}   // namespace f4m_1417edaf0

// @f4 0x1417edb10
// `anonymous namespace'::Reader::_getBoolAttribute   hkxmltagfilereader.cpp:937
namespace f4m_1417edb20 {
struct hkSubString {
public:
 const char* m_start;const char* m_end;
 hkSubString():m_start(0),m_end(0){}
 hkBool operator==(const char*)const;
};
class hkXmlStreamParser {public:hkResult getValue(const char*,hkSubString&)const;};
class Reader {
 hkXmlStreamParser m_parser;
protected:hkBool _getBoolAttribute(const char*,hkBool);
};
// src: PC_PDB_2019 0x1417edb20
hkBool Reader::_getBoolAttribute(const char* key,hkBool defaultValue) {
 hkSubString value;
 if(m_parser.getValue(key,value)==HK_SUCCESS){
  if(value=="\"true\"")return true;
  if(value=="\"false\"")return false;
 }
 return defaultValue;
}
}   // namespace f4m_1417edb20

// @f4 0x1417ede80
// `anonymous namespace'::Reader::_getType   hkxmltagfilereader.cpp:213
namespace f4m_1417ede90 {
namespace hkString
{
    int strCmp(const char* a, const char* b);  // src: PC_PDB_2019 0x141654840
    int strNcmp(const char* a, const char* b, int count);  // src: PC_PDB_2019 0x141654870
    int atoi(const char* text, int base);  // src: PC_PDB_2019 0x141654a60
}

// src: PC_PDB_2019 0x141936050
class hkTypeManager
{
public:
    // src: PC_PDB_2019 hkTypeManager::Type
    struct Type;

    Type* addClass(const char* className);  // src: PC_PDB_2019 0x141936050
    Type* makePointer(Type* type);  // src: PC_PDB_2019 0x1419368c0
    Type* makeTuple(Type* type, int count);  // src: PC_PDB_2019 0x141936920

    char pad0[0x18];
    Type* m_builtInTypes[10];
};

class Registry_1417ede90
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual hkTypeManager* unk60();
};

inline bool isNumber_1417ede90(const char* text)
{
    while (*text)
    {
        if (*text < '0' || *text > '9')
        {
            break;
        }
        ++text;
    }
    return *text == 0;
}

namespace
{
// src: PC_PDB_2019 0x1417ede90
class Reader
{
protected:
    hkTypeManager::Type* _getType(const char* name, const char* className);

public:
    char pad0[0xb8];
    Registry_1417ede90* unkB8;
};

// src: PC_PDB_2019 0x1417ede90
hkTypeManager::Type* Reader::_getType(const char* name, const char* className)
{
    hkTypeManager* manager = unkB8->unk60();
    switch (name[0])
    {
    case 'b':
        if (hkString::strCmp(name, "byte") == 0)
        {
            return manager->m_builtInTypes[2];
        }
        break;
    case 'i':
        if (hkString::strCmp(name, "int") == 0)
        {
            return manager->m_builtInTypes[4];
        }
        break;
    case 'r':
        if (hkString::strCmp(name, "real") == 0)
        {
            return manager->m_builtInTypes[3];
        }
        if (hkString::strCmp(name, "ref") == 0)
        {
            return manager->makePointer(manager->addClass(className));
        }
        break;
    case 's':
        if (hkString::strCmp(name, "string") == 0)
        {
            return manager->m_builtInTypes[5];
        }
        if (hkString::strCmp(name, "struct") == 0)
        {
            return manager->addClass(className);
        }
        break;
    case 'v':
        if (hkString::strCmp(name, "void") == 0)
        {
            return manager->m_builtInTypes[1];
        }
        if (hkString::strNcmp(name, "vec", 3) == 0)
        {
            if (isNumber_1417ede90(name + 3))
            {
                return manager->makeTuple(manager->m_builtInTypes[3], hkString::atoi(name + 3, 0));
            }
        }
        break;
    }
    return 0;
}
}
}   // namespace f4m_1417ede90

// @f4 0x1417ee5d0
// `anonymous namespace'::Reader::_parseInt   hkxmltagfilereader.cpp:410
namespace f4m_1417ee5e0 {
struct Reader;
struct Object2;
struct Object3;

struct Reader
{
    uint8_t pad0[0xb0];
    int mb0;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    int m0;
};

extern "C" void* hkXmlStreamParser_getBlockName(Reader*, void*) throw();
extern "C" Object2* hkSubString_op_equals(void*, void*, void*) throw();
extern "C" void* Reader_pushBlock(Reader*) throw();
extern "C" void* hkXmlStreamParser_advance(Reader*) throw();
extern "C" int Reader_skipWhiteSpace(Reader*) throw();
extern "C" void* hkXmlStreamParser_getLexeme(Reader*, void*) throw();
extern "C" void* hkXmlStreamParser_parseInt(void*, void*, void*) throw();
extern "C" void* Reader_popBlock(Reader*, Object3*) throw();

void* Reader_parseInt(Reader* apThis, Object3* blockName, void* valueOut, void* apArg1)
{
    unsigned char tmp[24];
    char tmp2;
    int res;
    if (apThis->mb0 == 1)
    {
        void* result = hkXmlStreamParser_getBlockName(apThis, tmp);
        Object2* result2 = hkSubString_op_equals(result, &tmp2, valueOut);
        if (result2->m0 != 0)
        {
            Reader_pushBlock(apThis);
            hkXmlStreamParser_advance(apThis);
            int result5 = Reader_skipWhiteSpace(apThis);
            if (result5 == 4)
            {
                void* result6 = hkXmlStreamParser_getLexeme(apThis, tmp);
                hkXmlStreamParser_parseInt(&res, result6, apArg1);
                if (res != 0)
                {
                    blockName->m0 = res;
                    return blockName;
                }
                hkXmlStreamParser_advance(apThis);
                Reader_popBlock(apThis, blockName);
                return blockName;
            }
        }
    }
    blockName->m0 = 1;
    return blockName;
}
}   // namespace f4m_1417ee5e0

// @f4 0x1417ee6a0
// `anonymous namespace'::Reader::_parseReal   hkxmltagfilereader.cpp:437
namespace f4m_1417ee6b0 {
struct hkSubString
{
    const char* m_start;
    const char* m_end;
    class hkBool operator==(const char* s) const;
};

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkResult
{
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Enum e) : m_enum(e) {}
    bool operator==(Enum e) const { return m_enum == e; }
    bool operator!=(Enum e) const { return m_enum != e; }
    Enum m_enum;
};

class hkXmlStreamParser
{
public:
    enum Token { TOKEN_NONE = 0, TOKEN_BLOCK_START = 1, TOKEN_TEXT = 4 };
    Token advance();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    static hkResult parseReal(const hkSubString& s, float& out);

    char pad00[0xb0];
    Token m_token;              // 0xb0
};

namespace {

class Reader : public hkXmlStreamParser
{
public:
    hkResult _parseReal(const char* blockName, float& valueOut);
    void Reader_pushBlock();                       // _pushBlock
    hkResult Reader_popBlock();                   // _popBlock
    Token Reader_skipWhiteSpace();                      // _skipWhiteSpace
};

// src: PC_PDB_2019 0x1417ee6b0
hkResult Reader::_parseReal(const char* blockName, float& valueOut)
{
    if (m_token != TOKEN_BLOCK_START || !(getBlockName() == blockName))
        return hkResult::HK_FAILURE;
    Reader_pushBlock();
    advance();
    if (Reader_skipWhiteSpace() != TOKEN_TEXT)
        return hkResult::HK_FAILURE;
    hkResult res = parseReal(getLexeme(), valueOut);
    if (res != hkResult::HK_SUCCESS)
        return res;
    advance();
    return Reader_popBlock();
}

}
}   // namespace f4m_1417ee6b0

// @f4 0x1417eeb30
// `anonymous namespace'::Reader::_parseRealVector   hkxmltagfilereader.cpp:488
namespace f4m_1417eeb40 {
struct Scratch_1417eeb40
{
    uint64_t unk00;             
    uint64_t unk08;             
};

void Reader_pushBlock(void* object);
void hkXmlStreamParser_advance(void* object);
int Reader_skipWhiteSpace(void* object);
void hkXmlStreamParser_getLexeme(void* object, uint64_t* value);
void hkXmlStreamParser_parseReal(int* result, uint64_t* value, uint64_t* input);
void Reader_popBlock(void* object, int* result);

int* Reader_parseRealVector(void* object, int* result, int* values, int count)
{
    Reader_pushBlock(object);
    hkXmlStreamParser_advance(object);

    for (int index = 0; index < count; ++index)
    {
        if (Reader_skipWhiteSpace(object) != 4)
        {
            *result = 1;
            return result;
        }

        Scratch_1417eeb40 scratch;
        hkXmlStreamParser_getLexeme(object, (uint64_t*)&scratch);

        int status;
        hkXmlStreamParser_parseReal(&status, (uint64_t*)&scratch, (uint64_t*)&values[index]);
        if (status != 0)
        {
            *result = status;
            return result;
        }

        hkXmlStreamParser_advance(object);
    }

    Reader_popBlock(object, result);
    return result;
}
}   // namespace f4m_1417eeb40

// @f4 0x1417eeed0
// `anonymous namespace'::Reader::_parseAndCreateObject   hkxmltagfilereader.cpp:999
namespace f4m_1417eeee0 {
// src: reasoned names for the two reference counts and their operations
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw();

    void addReference() const
    {
        ++m_refCount;
    }

    void removeReference() const throw()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    void addExternalReference() const
    {
        ++m_externalCount;
        addReference();
    }

    void removeExternalReference() const throw()
    {
        --m_externalCount;
        removeReference();
    }

private:
    mutable uint16_t m_externalCount;
    mutable int m_refCount;
};

// src: PC_PDB_2019 0x1417eeee0
class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: reasoned name for the class implementation handle
class hkDataClass
{
public:
    explicit hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}

private:
    const hkDataClassImpl* m_impl;
};

// src: PC_PDB_2019 0x1417eeee0
class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl) {}

    hkDataObjectImpl* m_impl;
};

// src: reasoned name for the local external reference held while parsing
class ScopedObjectReference
{
public:
    explicit ScopedObjectReference(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }

    ~ScopedObjectReference() throw()
    {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }

private:
    hkDataObjectImpl* m_impl;
};

class hkTypeManager;

// src: reasoned declarations from the data world virtual interface
class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual int getType() const;
    virtual hkTypeManager& getTypeManager();
    virtual hkDataObject getContents() const;
    virtual hkDataClassImpl* newClass(const hkDataClass& klass);
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const;
    virtual void newArray();
    virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& world);
    virtual void findObject();
    virtual void findAllClasses();
    virtual hkDataClassImpl* findClass(const char* name) const;
};

extern const char DAT_142d13058[]; // src: STRING "type"
extern const char DAT_142d124d8[];
extern "C" const char* Reader_getAttribute(void* reader, const char* name);
extern "C" hkResult* Reader_parseObject(void* reader, hkResult* result, const hkDataObject& obj);
extern "C" hkResult* Reader_setReferencedObject(void* reader, hkResult* result, const char* id, const hkDataObject& obj);

namespace
{
class Reader
{
public:
    hkResult _parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut);

private:
    // src: reasoned layout for the data world member
    uintptr_t m_unk00;
    uintptr_t m_unk08;
    uintptr_t m_unk10;
    uintptr_t m_unk18;
    uintptr_t m_unk20;
    uintptr_t m_unk28;
    uintptr_t m_unk30;
    uintptr_t m_unk38;
    uintptr_t m_unk40;
    uintptr_t m_unk48;
    uintptr_t m_unk50;
    uintptr_t m_unk58;
    uintptr_t m_unk60;
    uintptr_t m_unk68;
    uintptr_t m_unk70;
    uintptr_t m_unk78;
    uintptr_t m_unk80;
    uintptr_t m_unk88;
    uintptr_t m_unk90;
    uintptr_t m_unk98;
    uintptr_t m_unka0;
    uintptr_t m_unka8;
    uintptr_t m_unkb0;
    hkDataWorld* m_world;
};

// src: PC_PDB_2019 0x1417eeee0
hkResult Reader::_parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut)
{
    if (!klassImpl) {
        const char* type = Reader_getAttribute(this, DAT_142d13058);
        if (!type) {
            return HK_FAILURE;
        }
        klassImpl = m_world->findClass(type);
        if (!klassImpl) {
            return HK_FAILURE;
        }
    }

    const char* id = Reader_getAttribute(this, DAT_142d124d8);
    hkDataClass klass(klassImpl);
    hkDataObjectImpl* impl = m_world->newObject(klass, false);
    const hkDataObject obj(impl);
    ScopedObjectReference reference(impl);

    hkResult res;
    Reader_parseObject(this, &res, obj);
    hkResult result = res;
    if (result != HK_SUCCESS) {
        return result;
    }
    if (id) {
        result = *Reader_setReferencedObject(this, &res, id, obj);
        if (result != HK_SUCCESS) {
            return result;
        }
    }

    if (impl) {
        impl->addExternalReference();
    }
    if (objOut.m_impl) {
        objOut.m_impl->removeExternalReference();
    }
    objOut.m_impl = impl;
    return HK_SUCCESS;
}
}
}   // namespace f4m_1417eeee0

// @f4 0x1417ef160
// `anonymous namespace'::Reader::_parseIntArray   hkxmltagfilereader.cpp:576
namespace f4m_1417ef170 {
struct Context_1417ef170
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint32_t mode;  
};

struct Target_1417ef170
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0(int index, void* value);
};

struct TempValue_1417ef170
{
    uint64_t unk00; 
    uint64_t unk08; 
};
int Reader_skipWhiteSpace(void*);
void Reader_parseInt(Context_1417ef170* self, int* status, void* tag, void** value);
void hkXmlStreamParser_getLexeme(void*,uint64_t*);
void hkXmlStreamParser_parseInt(int* status, TempValue_1417ef170* tmp, void** value);
void hkXmlStreamParser_advance(void*);

int* Reader_parseIntArray(Context_1417ef170* self, int* result, void* tag, Target_1417ef170** target)
{
    int count = (*target)->unk28();
    int status;
    int status2;
    void* out;
    void* out2;
    TempValue_1417ef170 tmp;

    for (int index = 0; index < count; ++index)
    {
        Reader_skipWhiteSpace((void*)self);
        if (self->mode == 1)
        {
            Reader_parseInt(self, &status, tag, &out);
            if (status != 0)
            {
                *result = status;
                return result;
            }
            (*target)->unka0(index, out);
        }
        else if (self->mode == 4)
        {
            hkXmlStreamParser_getLexeme((void*)self, (uint64_t*)&tmp);
            hkXmlStreamParser_parseInt(&status2, &tmp, &out2);
            if (status2 != 0)
            {
                *result = status2;
                return result;
            }
            (*target)->unka0(index, out2);
            hkXmlStreamParser_advance((void*)self);
        }
        else
        {
            *result = 1;
            return result;
        }
    }

    *result = 0;
    return result;
}
}   // namespace f4m_1417ef170

// @f4 0x1417ef280
// `anonymous namespace'::Reader::_parseRealArray   hkxmltagfilereader.cpp:618
namespace f4m_1417ef290 {
// Havok result code. The copy constructor keeps the type out of registers, as in the tagfile reader.
struct hkResult {
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Enum m_enum;
    hkResult(Enum value = HK_FAILURE) : m_enum(value) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

struct hkSubString {
    const char* m_text;
    int m_length;
    hkSubString() : m_text(0), m_length(0) {}
    hkSubString(const hkSubString& other) : m_text(other.m_text), m_length(other.m_length) {}
};

struct hkXmlStreamParser {
    enum Token { TOKEN_END = 0, TOKEN_REAL = 1, TOKEN_STRING = 4 };
    Token _skipWhiteSpace();
    Token advance();
    hkSubString getLexeme() const;
    static hkResult parseReal(const hkSubString& text, float& value);

    char m_state[0xb0];
    Token m_token;
};

struct hkDataArrayImpl {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual int getSize() const = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void reserved9() = 0;
    virtual void reserved10() = 0;
    virtual void reserved11() = 0;
    virtual void reserved12() = 0;
    virtual void reserved13() = 0;
    virtual void reserved14() = 0;
    virtual void reserved15() = 0;
    virtual void setReal(int index, float value) = 0;
};

struct hkDataArray {
    hkDataArrayImpl* m_impl;
};

namespace {

class Reader : public hkXmlStreamParser {
public:
    hkResult _parseRealArray(const char* blockName, hkDataArray& arr);
    hkResult Reader_parseReal(const char* blockName, float& value);
};

// src: PC_PDB_2019 0x1417ef290
hkResult Reader::_parseRealArray(const char* blockName, hkDataArray& arr) {
    const int count = arr.m_impl->getSize();
    for (int i = 0; i < count; ++i) {
        _skipWhiteSpace();
        if (m_token == TOKEN_REAL) {
            float value;
            hkResult res = Reader_parseReal(blockName, value);
            if (res.m_enum != hkResult::HK_SUCCESS)
                return res;
            arr.m_impl->setReal(i, value);
        } else if (m_token == TOKEN_STRING) {
            float value;
            hkResult res = hkXmlStreamParser::parseReal(getLexeme(), value);
            if (res.m_enum != hkResult::HK_SUCCESS)
                return res;
            arr.m_impl->setReal(i, value);
            advance();
        } else {
            return hkResult(hkResult::HK_FAILURE);
        }
    }
    return hkResult(hkResult::HK_SUCCESS);
}

}  // namespace
}   // namespace f4m_1417ef290

// @f4 0x1417ef3b0
// `anonymous namespace'::Reader::_setReferencedObject   hkxmltagfilereader.cpp:986
namespace f4m_1417ef3c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

Object* Reader_requireReferenceInfo(void*, void*, void*, void*);

void* Reader_setReferencedObject(void* apArg1, Object2* apArg2, void* apArg3, Object3* apArg4)
{
    Object* result = Reader_requireReferenceInfo(apArg1, apArg3, apArg3, apArg4);
    if (result->m0 != 0)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    void* value2 = apArg4->m0;
    apArg2->m0 = 0;
    result->m0 = value2;
    return apArg2;
}
}   // namespace f4m_1417ef3c0

// @f4 0x1417ef410
// `anonymous namespace'::Reader::_requireReferenceInfo   hkxmltagfilereader.cpp:973
namespace f4m_1417ef420 {
struct A0xfc38c227__ReferenceInfo
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint64_t field18;
    uint32_t field20;
    uint32_t field24;
};

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
    uint8_t pad0[0x110];
};

struct hkContainerHeapAllocatorVTable
{
    uint8_t pad0[8];
    void* allocate;
};

struct hkContainerHeapAllocatorHolder
{
    hkContainerHeapAllocatorVTable* vtable;
};

struct ThreadHeap
{
    uint8_t pad0[0x58];
    hkContainerHeapAllocatorHolder* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

extern "C" uint64_t hkCachedHashMap_getWithDefault(const hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, uint64_t key, uint64_t defaultValue);
extern "C" void hkCachedHashMap_insert(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, uint64_t key, A0xfc38c227__ReferenceInfo* value);

namespace
{
struct Reader
{
    A0xfc38c227__ReferenceInfo* _requireReferenceInfo(const char* key);
};
}

// src: PC_PDB_2019 0x1417ef420
A0xfc38c227__ReferenceInfo* Reader::_requireReferenceInfo(const char* key)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map = (hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator*)((uint8_t*)this + 0x110);
    uint64_t hashedKey = (uint64_t)key;
    A0xfc38c227__ReferenceInfo* info = (A0xfc38c227__ReferenceInfo*)hkCachedHashMap_getWithDefault(map, hashedKey, 0);
    if (info != 0)
        return info;

    ThreadHeap* heap = (ThreadHeap*)((void* (__stdcall*)(unsigned long))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    info = (A0xfc38c227__ReferenceInfo*)((void* (__stdcall*)(void*, size_t))heap->allocator->vtable->allocate)(heap->allocator, 0x28);
    if (info != 0)
    {
        info->field00 = 0;
        (&info->field08)[0] = 0;
        info->field10 = 0;
        info->field14 = 0x80000000;
        info->field18 = 0;
        info->field20 = 0;
        info->field24 = 0x80000000;
    }
    else
    {
        info = 0;
    }
    hkCachedHashMap_insert(map, hashedKey, info);
    return info;
}
}   // namespace f4m_1417ef420

// @f4 0x1417ef600
// `anonymous namespace'::Reader::_parseObjectReferenceImpl<hkDataArray_Value>   hkxmltagfilereader.cpp:153
namespace f4m_1417ef610 {
// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkXmlStreamParser)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_ERROR,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT
    };

    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    Token getToken() const { return *(const Token*)((const char*)this + 0xb0); }
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void setObject(int index, void* obj);
};

// src: PC_PDB_2019 (hkDataArray_Value)
struct hkDataArray_Value
{
    hkDataArrayImpl* m_impl;
    int m_index;

    void setNull() { m_impl->setObject(m_index, 0); }
};

struct ReferenceInfo
{
    void* m_object;
    hkArray<hkDataArray_Value> m_arrayRefs;
};

extern const char DAT_142ca3804[16];
extern const char DAT_142db9538[16];

// The tagfile XML reader.  src: PC_PDB_2019 (`anonymous namespace'::Reader)
class Reader
{
public:
    hkResult _parseObjectReferenceImpl(hkDataArray_Value& valueOut);

    void Reader_pushBlock();
    hkResult Reader_popBlock();
    const char* Reader_getString(const hkSubString& str);
    ReferenceInfo& Reader_requireReferenceInfo(const char* id);
    const char* GetNullId() const { return *(const char* const*)((const char*)this + 0x138); }

    hkXmlStreamParser m_parser;
};

// src: PC_PDB_2019 0x1417ef610
hkResult Reader::_parseObjectReferenceImpl(hkDataArray_Value& valueOut)
{
    m_parser._skipWhiteSpace();
    hkXmlStreamParser::Token tok = m_parser.getToken();
    if (tok == hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        if (m_parser.getBlockName() == DAT_142ca3804 + 0x10)
        {
            Reader_pushBlock();
            m_parser.advance();
            if (m_parser._skipWhiteSpace() == hkXmlStreamParser::TOKEN_TEXT)
            {
                const char* id = Reader_getString(m_parser.getLexeme());
                if (id == GetNullId())
                    valueOut.setNull();
                else
                {
                    ReferenceInfo& info = Reader_requireReferenceInfo(id);
                    union { hkDataArray_Value v; __m128 m; } copy;
                    copy.v = valueOut;
                    info.m_arrayRefs.pushBack(copy.v);
                }
                m_parser.advance();
                m_parser._skipWhiteSpace();
                return Reader_popBlock();
            }
        }
    }
    else if (tok == hkXmlStreamParser::TOKEN_BLOCK_START_END)
    {
        if (m_parser.getBlockName() == DAT_142db9538 + 0x10)
        {
            valueOut.setNull();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace f4m_1417ef610

// @f4 0x1417ef7a0
// `anonymous namespace'::Reader::_parseObjectReferenceImpl<hkDataObject_Value>   hkxmltagfilereader.cpp:153
namespace f4m_1417ef7b0 {
// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkXmlStreamParser)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_ERROR,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT
    };

    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    Token getToken() const { return *(const Token*)((const char*)this + 0xb0); }
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void setHandle(const void* handle, void* obj);
};

// src: PC_PDB_2019 (hkDataObject_Value)
struct hkDataObject_Value
{
    hkDataArrayImpl* m_impl;
    const void* m_handle;

    void setNull() { m_impl->setHandle(m_handle, 0); }
};

struct ReferenceInfo
{
    char m_padding[0x18];
    hkArray<hkDataObject_Value> m_arrayRefs;
};

extern const char DAT_142ca3804[16];
extern const char DAT_142db9538[16];

// The tagfile XML reader.  src: PC_PDB_2019 (`anonymous namespace'::Reader)
class Reader
{
public:
    hkResult _parseObjectReferenceImpl(hkDataObject_Value& valueOut);

    void Reader_pushBlock();
    hkResult Reader_popBlock();
    const char* Reader_getString(const hkSubString& str);
    ReferenceInfo& Reader_requireReferenceInfo(const char* id);
    const char* GetNullId() const { return *(const char* const*)((const char*)this + 0x138); }

    hkXmlStreamParser m_parser;
};

// src: PC_PDB_2019 0x1417ef7b0
hkResult Reader::_parseObjectReferenceImpl(hkDataObject_Value& valueOut)
{
    m_parser._skipWhiteSpace();
    hkXmlStreamParser::Token tok = m_parser.getToken();
    if (tok == hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        if (m_parser.getBlockName() == DAT_142ca3804 + 0x10)
        {
            Reader_pushBlock();
            m_parser.advance();
            if (m_parser._skipWhiteSpace() == hkXmlStreamParser::TOKEN_TEXT)
            {
                const char* id = Reader_getString(m_parser.getLexeme());
                if (id == GetNullId())
                    valueOut.setNull();
                else
                {
                    ReferenceInfo& info = Reader_requireReferenceInfo(id);
                    union { hkDataObject_Value v; __m128 m; } copy;
                    copy.v = valueOut;
                    info.m_arrayRefs.pushBack(copy.v);
                }
                m_parser.advance();
                m_parser._skipWhiteSpace();
                return Reader_popBlock();
            }
        }
    }
    else if (tok == hkXmlStreamParser::TOKEN_BLOCK_START_END)
    {
        if (m_parser.getBlockName() == DAT_142db9538 + 0x10)
        {
            valueOut.setNull();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace f4m_1417ef7b0

// @f4 0x1417ef980
// hkArrayUtil::destruct<hkDataObject>   hkarrayutil.inl:66
namespace f4m_1417ef990 {
struct RefCounted_1417ef990
{
    virtual void unk00(int flags) = 0;

    uint16_t counter;         
    int32_t refCount;         
};

void hkArrayUtil_destruct(RefCounted_1417ef990** items, uint32_t count)
{
    int64_t index = (int64_t)((int32_t)count - 1);
    if (index >= 0) {
        for (;;) {
            RefCounted_1417ef990* item = items[index];
            if (item != 0) {
                item->counter = (uint16_t)(item->counter - 1);
                int32_t remaining = item->refCount - 1;
                item->refCount = remaining;
                if (remaining == 0)
                    item->unk00(1);
            }
            --index;
            if (index < 0)
                break;
        }
    }
}
}   // namespace f4m_1417ef990

// @f4 0x1417ef9e0
// hkXmlStreamParser::getIntListAttribute<unsigned short>   hkxmlstreamparser.inl:11
namespace f4m_1417ef9f0 {
struct hkSubString {
    const char* m_start;
    const char* m_end;
};

class hkXmlStreamParser {
public:
    hkResult getValue(const char* name, hkSubString& out) const;
    static hkResult parseInt(const hkSubString& s, hkInt64& out);

    hkResult hkXmlStreamParser_getIntListAttribute(const char* name, hkArray<hkUint16>& out) const;
};

hkResult hkXmlStreamParser::hkXmlStreamParser_getIntListAttribute(const char* name, hkArray<hkUint16>& out) const {
    hkSubString sub;
    sub.m_start = 0;
    sub.m_end = 0;
    if (getValue(name, sub) != HK_SUCCESS) {
        return HK_FAILURE;
    }
    if (*sub.m_start != '"' || *(sub.m_end - 1) != '"') {
        return HK_FAILURE;
    }
    sub.m_start++;
    sub.m_end--;
    const char* cur = sub.m_start;
    while (cur < sub.m_end) {
        const char* end = cur;
        while (end != sub.m_end && *end != ',') {
            ++end;
        }
        hkSubString tok;
        tok.m_start = cur;
        tok.m_end = end;
        hkInt64 val;
        if (parseInt(tok, val) == HK_FAILURE) {
            return HK_FAILURE;
        }
        out.pushBack((hkUint16)val);
        cur = end + 1;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417ef9f0

// @f4 0x1417efbc0
// hkStorageStringMap<int,hkContainerHeapAllocator>::hkStorageStringMap<int,hkContainerHeapAllocator>
namespace f4m_1417efbd0 {
// src: REASONED - default constructor of hkStringMap<ReferenceInfo*, hkContainerHeapAllocator>,
// whose element type lives in an anonymous namespace and therefore has no shareable name.

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkReferenceInfo
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkReferenceInfo *, hkContainerHeapAllocator>;
}   // namespace f4m_1417efbd0

// @f4 0x1417efbe0
// hkStringMap<`anonymous namespace'::ReferenceInfo *,hkContainerHeapAllocator>::hkStringMap<`anonymous namespace'::ReferenceInfo *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_1417efbf0 {
class hkStringMapOperations
{
};

void hkCachedHashMap_ctor(void* pThis, hkStringMapOperations operations);

void* hkStringMap_ctor(void* pThis)
{
    hkCachedHashMap_ctor(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace f4m_1417efbf0

// @f4 0x1417efc50
// hkSubString::hkSubString   hksubstring.inl:11
namespace f4m_1417efc60 {
struct Range_1417efc60 {
    const uint8_t* begin;
    const uint8_t* end;
};

int hkString_strLen(const uint8_t* data);

Range_1417efc60* hkSubString_ctor(Range_1417efc60* range, const uint8_t* data)
{
    range->begin = data;
    int length = hkString_strLen(data);
    range->end = data + length;
    return range;
}
}   // namespace f4m_1417efc60

// @f4 0x1417efcc0
// hkArray<char const *,hkContainerHeapAllocator>::~hkArray<char const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417efcd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efcd0)

struct hkMemoryAllocator_1417efcd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417efcd0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417efcd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417efcd0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417efcd0<Elem_1417efcd0>;
}   // namespace f4m_1417efcd0

// @f4 0x1417efd20
// hkArray<hkXmlStreamParser::SubString,hkContainerHeapAllocator>::~hkArray<hkXmlStreamParser::SubString,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417efd30 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efd30)

struct hkMemoryAllocator_1417efd30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417efd30 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417efd30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417efd30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417efd30<Elem_1417efd30>;
}   // namespace f4m_1417efd30

// @f4 0x1417efd80
// hkArray<hkDataObject,hkContainerHeapAllocator>::~hkArray<hkDataObject,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417efd90 {
// src: PC_PDB_2019 0x1417efd90
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class DataObject
{
public:
	virtual void DeleteThis(int aFlags);

	unsigned short m_refCount;
	unsigned short m_refPad;
	int m_uiCount;
};

class RefPtr_1417efd90
{
public:
	DataObject* m_p;

	~RefPtr_1417efd90()
	{
		DataObject* p = m_p;
		if (p != 0)
		{
			--p->m_refCount;
			if (--p->m_uiCount == 0)
				p->DeleteThis(1);
		}
	}
};

template <typename T, typename A>
class hkArrayOut_1417efd90
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_1417efd90();
};

// src: PC_PDB_2019 0x1417efd90
template <typename T, typename A>
hkArrayOut_1417efd90<T, A>::~hkArrayOut_1417efd90()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_1417efd90<RefPtr_1417efd90, hkContainerHeapAllocator>::~hkArrayOut_1417efd90();
}   // namespace f4m_1417efd90

// @f4 0x1417efe40
// hkInplaceArray<char,128,hkContainerHeapAllocator>::~hkInplaceArray<char,128,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1417efe50 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkInplaceArray_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417efe50

// @f4 0x1417efea0
// hkInplaceArray<float,16,hkContainerHeapAllocator>::~hkInplaceArray<float,16,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1417efeb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efeb0)

struct hkMemoryAllocator_1417efeb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417efeb0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1417efeb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417efeb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417efeb0<Elem_1417efeb0>;
}   // namespace f4m_1417efeb0

// @f4 0x1417eff00
// hkStorageStringMap<int,hkContainerHeapAllocator>::~hkStorageStringMap<int,hkContainerHeapAllocator>   hkstoragestringmap.h:25
namespace f4m_1417eff10 {
void hkCachedHashMap_dtor(void*);
void hkStorageStringMap_clear(void*);

void hkStorageStringMap_dtor(void* apArg1)
{
    hkStorageStringMap_clear(apArg1);
    hkCachedHashMap_dtor(apArg1);
}
}   // namespace f4m_1417eff10

// @f4 0x1417eff30
// `anonymous namespace'::ReferenceInfo::~ReferenceInfo
namespace f4m_1417eff40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void ReferenceInfo_dtor(Object* apArg1)
{
    int value = apArg1->m24;
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    int value2 = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value2 & 0x3fffffff) * 0x10);
    }
    (&apArg1->m14)[0] = 0x80000000;
    apArg1->m8 = 0;
}
}   // namespace f4m_1417eff40

// @f4 0x1417effc0
// hkXmlLexAnalyzer::~hkXmlLexAnalyzer
namespace f4m_1417effd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void hkParserBuffer_dtor(void*);

void* hkXmlLexAnalyzer_dtor(Object* apArg1)
{
    hkParserBuffer_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1417effd0

// @f4 0x1417efff0
// hkXmlStreamParser::~hkXmlStreamParser
namespace f4m_1417f0000 {
// Havok memory allocator interface.  src: Havok SDK (vtable order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok SDK (hkArray layout and flags)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: Havok SDK
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok SDK
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;  // 08
    short          m_referenceCount;   // 0A
};

class hkStreamReader;

// src: PC_PDB_2019 (hkParserBuffer::~hkParserBuffer is virtual)
class hkParserBuffer : public hkReferencedObject
{
public:
    virtual ~hkParserBuffer() throw();

    hkArray<char>   m_buffer;       // 10
    hkStreamReader* m_reader;       // 20
    int             m_pos;          // 28
    int             m_lexemeStart;  // 2C
    int             m_row;          // 30
    int             m_col;          // 34
    int             m_lexemeRow;    // 38
    int             m_lexemeCol;    // 3C
    int             m_bufferSize;   // 40
};

// src: Havok SDK
class hkXmlLexAnalyzer : public hkReferencedObject
{
public:
    hkParserBuffer m_buffer;  // 10
};

// src: Havok SDK
struct hkStringMapOperations
{
};

// src: PC_PDB_2019 (callee name)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    ~hkCachedHashMap() throw();

    void* m_elem;     // 00
    int   m_numElems; // 08
    int   m_hashMod;  // 0C
    bool  m_ownsElems; // 10
};

// src: Havok SDK
template <class V, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 (layout)
class __declspec(novtable) hkXmlStreamParser : public hkReferencedObject
{
public:
    struct SubString
    {
        int m_start;
        int m_end;
    };

    enum Token
    {
        TOKEN_ERROR
    };

    virtual ~hkXmlStreamParser() throw();

    hkStringMap<int, hkContainerHeapAllocator>               m_attribMap;   // 10
    hkArray<const char*, hkContainerHeapAllocator>           m_keys;        // 28
    hkArray<char, hkContainerHeapAllocator>                  m_keyStorage;  // 38
    hkXmlLexAnalyzer                                         m_lex;         // 48
    hkArray<SubString, hkContainerHeapAllocator>             m_lexemes;     // A0
    Token                                                    m_token;       // B0
};

// src: PC_PDB_2019 0x1417f0000
hkXmlStreamParser::~hkXmlStreamParser() throw()
{
}
}   // namespace f4m_1417f0000

// @f4 0x1417f00f0
// `anonymous namespace'::ReferenceInfo::operator new   hkxmltagfilereader.cpp:20
namespace f4m_1417f0100 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void ReferenceInfo_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_1417f0100

// @f4 0x1417f0120
// `anonymous namespace'::ReferenceInfo::operator delete   hkxmltagfilereader.cpp:20
namespace f4m_1417f0130 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_1417f0130
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1417f0130
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void ReferenceInfo_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_1417f0130* threadData = (ThreadData_1417f0130*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1417f0130*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1417f0130

// @f4 0x1417f0180
// hkDataObject::operator=   hkdataobject.inl:104
namespace f4m_1417f0190 {
struct RefCounted_1417f0190
{
    virtual void unk00(int flags) = 0;

    uint16_t weakCount;        
    uint32_t strongCount;      
};

struct Handle_1417f0190
{
    RefCounted_1417f0190* ptr;
};

void hkDataObject_op_assign(Handle_1417f0190* dest, Handle_1417f0190* source)
{
    RefCounted_1417f0190* incoming = source->ptr;
    if (incoming != 0)
    {
        ++incoming->weakCount;
        ++incoming->strongCount;
    }

    RefCounted_1417f0190* previous = dest->ptr;
    if (previous != 0)
    {
        previous->weakCount += (uint16_t)0xffff;
        if (--previous->strongCount == 0)
            previous->unk00(1);
    }

    dest->ptr = source->ptr;
}
}   // namespace f4m_1417f0190

// @f4 0x1417f01f0
// hkSubString::operator!=   hksubstring.h:67
namespace f4m_1417f0200 {
// src: PC_PDB_2019 0x1417f0200
// hkSubString::operator!=

class hkBool
{
public:
    hkBool()
        : m_bool(0)
    {
    }

    hkBool(bool value)
        : m_bool(value ? 1 : 0)
    {
    }

    operator bool() const
    {
        return m_bool != 0;
    }

private:
    char m_bool;    // 0x00
};

class hkSubString
{
public:
    hkBool operator==(const char* rhs) const;
    hkBool operator!=(const char* rhs) const;

private:
    const char* m_start;    // 0x00
    const char* m_end;      // 0x08
};

hkBool hkSubString::operator!=(const char* rhs) const
{
    return !(*this == rhs);
}
}   // namespace f4m_1417f0200

// @f4 0x1417f0220
// hkDataObject::operator[]   hkdataobject.inl:149
namespace f4m_1417f0230 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
};


void* hkDataObject_op_at(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf3(apArg2);
    return apArg2;
}
}   // namespace f4m_1417f0230

// @f4 0x1417f0240
// `anonymous namespace'::ReferenceInfo::`scalar deleting destructor'
namespace f4m_1417f0250 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void ReferenceInfo_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1417f0250(void* self, uint32_t flags) {
    ReferenceInfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_1417f0250

// @f4 0x1417f0290
// hkArrayBase<hkXmlStreamParser::SubString>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417f02a0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f02a0

// @f4 0x1417f02f0
// hkArrayBase<hkDataObject>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417f0300 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1417f0300
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

typedef unsigned short hkUint16;
typedef int hkInt32;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void removeExternalReference() const
    {
        m_externalCount--;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

template void hkArrayBase<hkDataObject>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1417f0300

// @f4 0x1417f0390
// hkArrayBase<hkDataClass::Cinfo::Member>::_expandOne   hkarray.inl:361
namespace f4m_1417f03a0 {
// src: PC_PDB_2019 0x1417f03a0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkDataClass
{
	namespace Cinfo
	{
		struct Member
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f03a0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkDataClass::Cinfo::Member>;
}   // namespace f4m_1417f03a0

// @f4 0x1417f03e0
// `anonymous namespace'::Reader::_parseObjectReference   hkxmltagfilereader.cpp:88
namespace f4m_1417f03f0 {
void Reader_parseObjectReferenceImpl(void*, void*);

void* Reader_parseObjectReference(void* apArg1, void* apArg2)
{
    Reader_parseObjectReferenceImpl(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417f03f0

// @f4 0x1417f0400
// `anonymous namespace'::Reader::_parseObjectReference   hkxmltagfilereader.cpp:89
namespace f4m_1417f0410 {
void Reader_parseObjectReferenceImpl_2(void*, void*);

void* Reader_parseObjectReference_2(void* apArg1, void* apArg2)
{
    Reader_parseObjectReferenceImpl_2(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417f0410

// @f4 0x1417f0420
// hkArrayBase<hkDataObject>::_pushBack   hkarray.inl:274
namespace f4m_1417f0430 {
struct QwordArray_1417f92d0;

struct RefCounted_1417f0430 {
    uint64_t unk00;      
    uint16_t refCount16; 
    uint32_t refCount32; 
};

struct PtrArray_1417f0430 {
    RefCounted_1417f0430** items; 
    int32_t size;                 
    uint32_t capacityBits;        
};
void hkArrayUtil_reserveMore(void*,QwordArray_1417f92d0*,uint32_t);

void hkArrayBase_pushBack(PtrArray_1417f0430* array, void* lock, RefCounted_1417f0430** source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (QwordArray_1417f92d0*)array, 8);

    RefCounted_1417f0430** slot = &array->items[array->size];
    if (slot != 0)
    {
        RefCounted_1417f0430* value = *source;
        *slot = value;
        if (value != 0)
        {
            ++value->refCount16;
            ++value->refCount32;
        }
    }
    ++array->size;
}
}   // namespace f4m_1417f0430

// @f4 0x1417f0490
// `anonymous namespace'::ReferenceInfo::assign   hkxmltagfilereader.cpp:33
namespace f4m_1417f04a0 {
struct RefCounted_1417f04a0 {
    virtual void unk00(int flags) = 0;
    uint16_t refCount16;    
    uint16_t unk0a;
    long refCount;          
};

struct Object_1417f04a0 {
    void* obj;              
    uint32_t unk08;         
    uint32_t unk0c;
};

struct Entry2_1417f04a0 {
    void* obj;              
    uint64_t unk08;
};

struct Owner_1417f04a0 {
    RefCounted_1417f04a0* shared;   
    Object_1417f04a0* entries;       
    int32_t entryCount;             
    uint32_t unk14;
    Entry2_1417f04a0* entries2;     
    int32_t entry2Count;            
};

void ReferenceInfo_assign(Owner_1417f04a0* owner)
{
    int i = 0;
    for (; i < owner->entryCount; i++) {
        RefCounted_1417f04a0* shared = owner->shared;
        if (shared) {
            ++shared->refCount16;
            ++shared->refCount;
        }
        Object_1417f04a0* entry = &owner->entries[i];
        void* obj = entry->obj;
        void** vtable = *(void***)obj;
        ((void(__fastcall*)(void*, uint32_t, RefCounted_1417f04a0*))vtable[0xb0 / 8])(obj, entry->unk08, shared);
        if (shared) {
            --shared->refCount16;
            if (--shared->refCount == 0)
                shared->unk00(1);
        }
    }

    for (int j = 0; j < owner->entry2Count; j++) {
        Entry2_1417f04a0* entry = &owner->entries2[j];
        void* obj = entry->obj;
        void** vtable = *(void***)obj;
        ((void(__fastcall*)(void*, uint64_t, RefCounted_1417f04a0*))vtable[0xb8 / 8])(obj, entry->unk08, owner->shared);
    }
}
}   // namespace f4m_1417f04a0

// @f4 0x1417f0580
// hkArrayBase<hkDataObject>::clear   hkarray.inl:90
namespace f4m_1417f0590 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1417f0590
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

typedef unsigned short hkUint16;
typedef int hkInt32;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void removeExternalReference() const
    {
        m_externalCount--;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

template void hkArrayBase<hkDataObject>::clear();
}   // namespace f4m_1417f0590

// @f4 0x1417f0610
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear   hkstoragestringmap.h:85
namespace f4m_1417f0620 {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<int, hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace f4m_1417f0620

// @f4 0x1417f06b0
// hkArray<char const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417f06c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1417f06c0
template <>
void hkArray<const char*, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1417f06c0

// @f4 0x1417f0710
// hkArray<hkXmlStreamParser::SubString,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417f0720 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f0720)

struct hkMemoryAllocator_1417f0720 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417f0720 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f0720 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f0720*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f0720<Elem_1417f0720>;
}   // namespace f4m_1417f0720

// @f4 0x1417f0770
// hkArray<hkDataObject,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417f0780 {
// src: PC_PDB_2019 0x1417f0780
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class DataObject
{
public:
	virtual void DeleteThis(int aFlags);

	unsigned short m_refCount;
	unsigned short m_refPad;
	int m_uiCount;
};

class RefPtr_1417f0780
{
public:
	DataObject* m_p;

	~RefPtr_1417f0780()
	{
		DataObject* p = m_p;
		if (p != 0)
		{
			--p->m_refCount;
			if (--p->m_uiCount == 0)
				p->DeleteThis(1);
		}
	}
};

template <typename T, typename A>
class hkArrayOut_1417f0780
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_1417f0780();
};

// src: PC_PDB_2019 0x1417f0780
template <typename T, typename A>
hkArrayOut_1417f0780<T, A>::~hkArrayOut_1417f0780()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_1417f0780<RefPtr_1417f0780, hkContainerHeapAllocator>::~hkArrayOut_1417f0780();
}   // namespace f4m_1417f0780

// @f4 0x1417f0810
// hkArray<hkDataClass::Cinfo::Member,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1417f0820 {
class hkTypeManager
{
public:
    class Type;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char* name;
            hkTypeManager::Type* type;
            const void* valuePtr;
        };
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1417f0820
template <>
hkDataClass::Cinfo::Member& hkArray<hkDataClass::Cinfo::Member, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkDataClass::Cinfo::Member));
    return m_data[m_size++];
}
}   // namespace f4m_1417f0820

// @f4 0x1417f08e0
// hkStorageStringMap<int,hkContainerHeapAllocator>::insert   hkstoragestringmap.h:33
namespace f4m_1417f08f0 {
extern char hkContainerHeapAllocator_s_alloc;

void* hkCachedHashMap_findKey(void* context);
void hkCachedHashMap_isValid(void* context, bool* flag, void* value);
void* hkString_strDup(void* source, uint8_t* data);
void hkCachedHashMap_insert(void* context, void* value, int64_t index);
void* hkCachedHashMap_getKey(void* context, void* value);
void hkCachedHashMap_setValue(void* context, void* value, int64_t index);

void* hkStorageStringMap_insert(void* context, void* source, int index)
{
    bool flag;
    void* ctx = context;
    void* src = source;
    void* result;
    void* value = hkCachedHashMap_findKey(ctx);
    hkCachedHashMap_isValid(ctx, &flag, value);
    if (!flag)
    {
        result = hkString_strDup(src, reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        hkCachedHashMap_insert(ctx, result, index);
    }
    else
    {
        result = hkCachedHashMap_getKey(ctx, value);
        hkCachedHashMap_setValue(ctx, value, index);
    }
    return result;
}
}   // namespace f4m_1417f08f0

// @f4 0x1417f0990
// hkStringMap<`anonymous namespace'::ReferenceInfo *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_1417f09a0 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417f09a0

// @f4 0x1417f09c0
// hkArray<hkDataObject,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417f09d0 {
struct QwordArray_1417f92d0;

struct RefCounted_1417f09d0 {
    uint64_t unk00;      
    uint16_t refCount16; 
    uint32_t refCount32; 
};

struct RefArray_1417f09d0 {
    RefCounted_1417f09d0** items; 
    int32_t size;                 
    uint32_t sizeAndFlags;        
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_1417f92d0*,uint32_t);

void hkArray_pushBack(RefArray_1417f09d0* array, RefCounted_1417f09d0** source)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_1417f92d0*)array, 8);

    RefCounted_1417f09d0** slot = &array->items[array->size];
    if (slot != 0)
    {
        RefCounted_1417f09d0* object = *source;
        *slot = object;
        if (object != 0)
        {
            ++object->refCount16;
            ++object->refCount32;
        }
    }
    ++array->size;
}
}   // namespace f4m_1417f09d0

// @f4 0x1417f0a30
// `anonymous namespace'::ReferenceInfo::remember   hkxmltagfilereader.cpp:29
namespace f4m_1417f0a40 {
struct QwordArray_1417f92d0;

struct PairEntry_1417f0a40
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray_1417f0a40
{
    PairEntry_1417f0a40* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner_1417f0a40
{
    uint32_t unk00;
    uint32_t unk04;
    PairArray_1417f0a40 array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_1417f92d0*,uint32_t);

void ReferenceInfo_remember(PairArrayOwner_1417f0a40* owner, const PairEntry_1417f0a40* entry)
{
    PairArray_1417f0a40* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_1417f92d0*)array, 0x10);

    PairEntry_1417f0a40* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417f0a40

// @f4 0x1417f0a90
// `anonymous namespace'::ReferenceInfo::remember   hkxmltagfilereader.cpp:25
namespace f4m_1417f0aa0 {
struct QwordArray_1417f92d0;

struct PairEntry_1417f0aa0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray_1417f0aa0
{
    PairEntry_1417f0aa0* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner_1417f0aa0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PairArray_1417f0aa0 array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_1417f92d0*,uint32_t);

void ReferenceInfo_remember_2(PairArrayOwner_1417f0aa0* owner, const PairEntry_1417f0aa0* entry)
{
    PairArray_1417f0aa0* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_1417f92d0*)array, 0x10);

    PairEntry_1417f0aa0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417f0aa0

// @f4 0x1417f0b30
// hkArray<float,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1417f0b40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1417f0b40 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1417f0b40 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417f0b40
template <>
void hkArray<Elem_1417f0b40, Alloc_1417f0b40>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417f0b40::get(), this, newCap, static_cast<int>(sizeof(Elem_1417f0b40)));
    }
    m_size = n;
}
}   // namespace f4m_1417f0b40
