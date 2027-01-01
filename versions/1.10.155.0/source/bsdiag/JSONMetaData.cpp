#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x14296ece0
// BGSJSONUtil::CreateRangedType   jsonmetadata.cpp:128
namespace f4m_14296ecf0 {
extern "C" void* Json_Value_ctor(void* self, const char* str);
extern "C" void* Json_Value_op_at(void* self, const char* str);
extern "C" void* Json_Value_op_assign(void* self, void* token);
extern "C" void Json_Value_ctor_2(void* self, int a);
extern "C" void CreateRangeT_f(void* self, void* token, float f, int i);
extern "C" void Json_Value_dtor(void* self);
extern "C" void* DAT_1438cc6e8;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

struct Cls_14296ecf0 {
    uint8_t unk00[0x20];
};

extern "C" Cls_14296ecf0* BGSJSONUtil_CreateRangedType(Cls_14296ecf0* self, float f, int i)
{
    uint8_t token[0x30];
    void* t = Json_Value_ctor(token, static_cast<const char*>(DAT_1438cc6e8));
    void* a = Json_Value_op_at(self, static_cast<const char*>(BGSJSONUtil_TYPE_JSON_NAME));
    Json_Value_op_assign(a, t);
    Json_Value_ctor_2(token, 0);
    CreateRangeT_f(self, token, f, i);
    Json_Value_dtor(token);
    return self;
}
}   // namespace f4m_14296ecf0

// @f4 0x14296ed80
// BGSJSONUtil::CreateRangedType   jsonmetadata.cpp:134
namespace f4m_14296ed90 {
struct StringToken141489d30 {
    StringToken141489d30* InitFromString(const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern const char* DAT_1438cc6e8;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

struct ShaderNode;
struct ShaderParam;
ShaderParam* Json_Value_op_at(ShaderNode* node, const char* name);
void Json_Value_op_assign(ShaderParam* param, StringToken141489d30* token);
void Json_Value_ctor_2(StringToken141489d30* token, void* value);
void CreateRangeT_2(ShaderNode* node, StringToken141489d30* token, float a, float b, int32_t c);
void Json_Value_dtor(StringToken141489d30* token);

// Binds the default parameter token and forwards the values.
ShaderNode* BGSJSONUtil_CreateRangedType_2(ShaderNode* node, float a, float b, int32_t c) {
    StringToken141489d30 token;
    StringToken141489d30* initialized = token.InitFromString(DAT_1438cc6e8);
    Json_Value_op_assign(Json_Value_op_at(node, BGSJSONUtil_TYPE_JSON_NAME), initialized);
    Json_Value_ctor_2(&token, 0);
    CreateRangeT_2(node, &token, a, b, c);
    Json_Value_dtor(&token);
    return node;
}
}   // namespace f4m_14296ed90

// @f4 0x14296ee30
// BGSJSONUtil::CreateRangedByteType   jsonmetadata.cpp:140
namespace f4m_14296ee40 {
struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* text);

    char data[0x30];
};

struct Table_14296ee40;
struct Entry_14296ee40;

extern const char* DAT_1438cc6f8;
extern void* BGSJSONUtil_TYPE_JSON_NAME;

void Json_Value_ctor_2(StringToken141489d30* token, int flag);
void Json_Value_dtor(StringToken141489d30* token);
Entry_14296ee40* Json_Value_op_at(Table_14296ee40* table, void* key);
void* Json_Value_op_assign(Entry_14296ee40* entry, StringToken141489d30* token);
void CreateRangeT_3(Table_14296ee40* table, StringToken141489d30* token, uint32_t flag, uint32_t value);

Table_14296ee40* BGSJSONUtil_CreateRangedByteType(Table_14296ee40* table, uint8_t flag, uint32_t value)
{
    StringToken141489d30 token;
    StringToken141489d30* name = token.InitFromString(DAT_1438cc6f8);
    Json_Value_op_assign(Json_Value_op_at(table, BGSJSONUtil_TYPE_JSON_NAME), name);
    Json_Value_ctor_2(&token, 0);
    CreateRangeT_3(table, &token, flag, value);
    Json_Value_dtor(&token);
    return table;
}
}   // namespace f4m_14296ee40

// @f4 0x14296eed0
// BGSJSONUtil::CreateRangedByteType   jsonmetadata.cpp:146
namespace f4m_14296eee0 {
extern "C" void* Json_Value_ctor(void* self, const char* str);
extern "C" void* Json_Value_op_at(void* self, const char* str);
extern "C" void* Json_Value_op_assign(void* self, void* token);
extern "C" void Json_Value_ctor_2(void* self, int a);
extern "C" void CreateRangeT_4(void* self, void* token, uint32_t a, uint32_t b, uint32_t c);
extern "C" void Json_Value_dtor(void* self);
extern "C" const char* DAT_1438cc6f8;
extern "C" const char* BGSJSONUtil_TYPE_JSON_NAME;

struct Token_14296eee0 {
    uint8_t unk00[0x30];
};

extern "C" void* BGSJSONUtil_CreateRangedByteType_2(void* self, uint8_t b, uint8_t a, uint32_t c)
{
    Token_14296eee0 token;
    uint8_t edi = a;
    uint32_t ebp = c;
    uint8_t esi = b;
    void* rbx = Json_Value_ctor(&token, DAT_1438cc6f8);
    void* r = Json_Value_op_at(self, BGSJSONUtil_TYPE_JSON_NAME);
    void* r2 = Json_Value_op_assign(r, rbx);
    Json_Value_ctor_2(&token, 0);
    CreateRangeT_4(self, &token, (uint32_t)esi, (uint32_t)edi, ebp);
    Json_Value_dtor(&token);
    return self;
}
}   // namespace f4m_14296eee0

// @f4 0x14296ef80
// BGSJSONUtil::CreateRangedUnsignedType   jsonmetadata.cpp:152
namespace f4m_14296ef90 {
extern uint64_t DAT_1438cc710;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
uint64_t Json_Value_ctor(uint64_t, uint64_t);
uint64_t Json_Value_op_at(uint64_t, uint64_t);
void Json_Value_op_assign(uint64_t, uint64_t);
void Json_Value_ctor_2(uint64_t, uint64_t);
void CreateRangeT_3(uint64_t, uint64_t, uint64_t, uint64_t);
void Json_Value_dtor(uint64_t);

uint64_t BGSJSONUtil_CreateRangedUnsignedType(uint64_t argument1,uint32_t argument2,uint32_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = Json_Value_ctor((uint64_t)(value3),(uint64_t)(DAT_1438cc710));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  Json_Value_ctor_2((uint64_t)(value3),(uint64_t)(0));
  CreateRangeT_3((uint64_t)(argument1),(uint64_t)(value3),(uint64_t)(argument2),(uint64_t)(argument3));
  Json_Value_dtor((uint64_t)(value3));
  return argument1;
}
}   // namespace f4m_14296ef90

// @f4 0x14296f020
// BGSJSONUtil::CreateRangedUnsignedType   jsonmetadata.cpp:158
namespace f4m_14296f030 {
struct StringToken_14296f030 {
    uint8_t unk00[0x30];
};

extern const char* DAT_1438cc710;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

StringToken_14296f030* Json_Value_ctor(StringToken_14296f030* self, const char* str);
void* Json_Value_op_at(void* self, const char* str);
void Json_Value_op_assign(void* a, void* b);
void Json_Value_ctor_2(StringToken_14296f030* self, int mode);
void CreateRangeT_4(void* self, StringToken_14296f030* token, int a, int b, int c);
void Json_Value_dtor(StringToken_14296f030* self);

void* BGSJSONUtil_CreateRangedUnsignedType_2(void* self, int arg2, int arg3, int arg4)
{
    StringToken_14296f030 token;
    StringToken_14296f030* result = Json_Value_ctor(&token, DAT_1438cc710);
    void* a = Json_Value_op_at(self, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_op_assign(a, result);
    Json_Value_ctor_2(&token, 0);
    CreateRangeT_4(self, &token, arg2, arg3, arg4);
    Json_Value_dtor(&token);
    return self;
}
}   // namespace f4m_14296f030

// @f4 0x14296f0d0
// BGSJSONUtil::AttachHelpData   jsonmetadata.cpp:164
namespace f4m_14296f0e0 {
struct StringToken_14296f0e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct StringHolder_14296f0e0 {
    uint8_t unk00[0x100];
};

extern uint64_t DAT_1438cc728;
extern uint64_t DAT_1438cc730;

extern "C" StringToken_14296f0e0* Json_Value_ctor(StringToken_14296f0e0* token, const char* text);
extern "C" void* Json_Value_op_at(StringHolder_14296f0e0* holder, uint64_t key);
extern "C" void Json_Value_op_assign(void* object, StringToken_14296f0e0* token);

StringHolder_14296f0e0* BGSJSONUtil_AttachHelpData(StringHolder_14296f0e0* holder, const char* first, const char* second)
{
    if (first)
    {
        StringToken_14296f0e0 token;
        StringToken_14296f0e0* firstToken = Json_Value_ctor(&token, first);
        void* firstObject = Json_Value_op_at(holder, DAT_1438cc728);
        Json_Value_op_assign(firstObject, firstToken);
    }

    if (second)
    {
        StringToken_14296f0e0 token;
        StringToken_14296f0e0* secondToken = Json_Value_ctor(&token, second);
        void* secondObject = Json_Value_op_at(holder, DAT_1438cc730);
        Json_Value_op_assign(secondObject, secondToken);
    }

    return holder;
}
}   // namespace f4m_14296f0e0

// @f4 0x14296f160
// BGSJSONUtil::CreateBoolType   jsonmetadata.cpp:173
namespace f4m_14296f170 {
extern "C" void* Json_Value_ctor(void* self, const char* str);
extern "C" void* Json_Value_op_at(void* self, const char* str);
extern "C" void* Json_Value_op_assign(void* self, void* token);

extern "C" void* DAT_1438cc6f0;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateBoolType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor(token, (const char*)DAT_1438cc6f0);
    void* obj = Json_Value_op_at(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_op_assign(obj, result);
    return self;
}
}   // namespace f4m_14296f170

// @f4 0x14296f1b0
// BGSJSONUtil::CreateFloatType   jsonmetadata.cpp:179
namespace f4m_14296f1c0 {
// BGSJSONUtil_CreateFloatType: builds a token from the first registered string and adds it to the list
// selected by the second registered string.

struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* a_text);

    unsigned char data[0x30];
};

struct TokenList
{
    void Json_Value_op_assign(StringToken141489d30* a_token);
};

extern const char* DAT_1438cc6e8;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;

struct TokenRegistry
{
    TokenRegistry* BGSJSONUtil_CreateFloatType();
    TokenList* Json_Value_op_at(const char* a_name);
};

TokenRegistry* TokenRegistry::BGSJSONUtil_CreateFloatType()
{
    StringToken141489d30 token;
    StringToken141489d30* initialised = token.InitFromString(DAT_1438cc6e8);
    Json_Value_op_at(BGSJSONUtil_TYPE_JSON_NAME)->Json_Value_op_assign(initialised);
    return this;
}
}   // namespace f4m_14296f1c0

// @f4 0x14296f200
// BGSJSONUtil::CreateStringType   jsonmetadata.cpp:185
namespace f4m_14296f210 {
extern "C" void* Json_Value_ctor(void* self, const char* str);
extern "C" void* Json_Value_op_at(void* self, const char* str);
extern "C" void* Json_Value_op_assign(void* self, void* token);

extern "C" void* DAT_1438cc708;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateStringType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor(token, (const char*)DAT_1438cc708);
    void* obj = Json_Value_op_at(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_op_assign(obj, result);
    return self;
}
}   // namespace f4m_14296f210

// @f4 0x14296f250
// BGSJSONUtil::CreateSignedIntType   jsonmetadata.cpp:200
namespace f4m_14296f260 {
extern "C" void* Json_Value_ctor(void* self, const char* str);
extern "C" void* Json_Value_op_at(void* self, const char* str);
extern "C" void* Json_Value_op_assign(void* self, void* token);

extern "C" void* DAT_1438cc700;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateSignedIntType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor(token, (const char*)DAT_1438cc700);
    void* obj = Json_Value_op_at(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_op_assign(obj, result);
    return self;
}
}   // namespace f4m_14296f260

// @f4 0x14296f2a0
// BGSJSONUtil::CreateUnsignedIntType   jsonmetadata.cpp:206
namespace f4m_14296f2b0 {
extern "C" void* Json_Value_ctor(void* self, const char* str);
extern "C" void* Json_Value_op_at(void* self, const char* str);
extern "C" void* Json_Value_op_assign(void* self, void* token);

extern "C" void* DAT_1438cc710;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateUnsignedIntType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor(token, (const char*)DAT_1438cc710);
    void* obj = Json_Value_op_at(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_op_assign(obj, result);
    return self;
}
}   // namespace f4m_14296f2b0

// @f4 0x14296f2f0
// BGSJSONUtil::CreateColorType   jsonmetadata.cpp:212
namespace f4m_14296f300 {
extern "C" void* Json_Value_ctor(void* self, const char* str);
extern "C" void* Json_Value_op_at(void* self, const char* str);
extern "C" void* Json_Value_op_assign(void* self, void* token);

extern "C" void* DAT_1438cc718;
extern "C" void* BGSJSONUtil_TYPE_JSON_NAME;

extern "C" void* BGSJSONUtil_CreateColorType(void* self)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor(token, (const char*)DAT_1438cc718);
    void* obj = Json_Value_op_at(self, (const char*)BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_op_assign(obj, result);
    return self;
}
}   // namespace f4m_14296f300

// @f4 0x14296f340
// BGSJSONUtil::CreateFilenameType   jsonmetadata.cpp:191
namespace f4m_14296f350 {
extern uint64_t DAT_1438cc780;
extern uint64_t DAT_1438cc788;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
uint64_t Json_Value_ctor(uint64_t, uint64_t);
uint64_t Json_Value_op_at(uint64_t, uint64_t);
void Json_Value_op_assign(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateFilenameType(uint64_t argument1,int64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = Json_Value_ctor((uint64_t)(value3),(uint64_t)(DAT_1438cc780));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  if (argument2 != 0) {
    value1 = Json_Value_ctor((uint64_t)(value3),(uint64_t)(argument2));
    value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(DAT_1438cc788));
    Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  }
  return argument1;
}
}   // namespace f4m_14296f350

// @f4 0x14296f3d0
// BGSJSONUtil::AddToEnumeratedType   jsonmetadata.cpp:218
namespace f4m_14296f3e0 {
struct StringToken_14296f030;

struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* text);
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
};

extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* BGSJSONUtil_ENUMERATION_JSON_NAME;
extern const char* BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE;

void* Json_Value_op_at(void* object, const char* name);
void Json_Value_append(void* target, StringToken141489d30* token);
void Json_Value_dtor(StringToken_14296f030*);
void Json_Value_op_assign(void*, void*);

void* BGSJSONUtil_AddToEnumeratedType(void* object, const char* text)
{
    StringToken141489d30 token;
    token.InitFromString(text);
    void* first = Json_Value_op_at(object, BGSJSONUtil_ENUMERATION_JSON_NAME);
    Json_Value_append(first, &token);
    Json_Value_dtor(reinterpret_cast<StringToken_14296f030*>(&token));
    StringToken141489d30* parsed = token.InitFromString(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE);
    void* second = Json_Value_op_at(object, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_op_assign(second, parsed);
    return object;
}
}   // namespace f4m_14296f3e0

// @f4 0x14296f450
// BGSJSONUtil::Deprecate   jsonmetadata.cpp:225
namespace f4m_14296f460 {
// A string token: an interned string with a type tag.  src: reasoned name
struct StringToken
{
    uint8_t m_auData[0x28];
};

// Initialises a token of the given kind.  src: reasoned name
extern "C" StringToken* Json_Value_ctor_3(StringToken* pToken, char cKind);

// Finds or adds the entry for a string key.  src: reasoned name
extern "C" StringToken* Json_Value_op_at(void* pTable, const char* pKey);

// Assigns one token to another.  src: reasoned name
extern "C" StringToken* Json_Value_op_assign(StringToken* pDst, const StringToken* pSrc);

// Re-initialises a token from a string.  src: reasoned name
extern "C" StringToken* Json_Value_ctor(StringToken* pToken, const char* pString);

// The two global key strings and the literal.  src: reasoned name
extern "C" const char* DAT_1438cc738;
extern "C" const char* DAT_1438cc730;
extern "C" char DAT_1430a2e50[];  // "Deprecated."

// Registers the deprecation token in two string tables.  src: reasoned name
void* BGSJSONUtil_Deprecate(void* pTable)
{
    StringToken kToken;
    StringToken* pToken = Json_Value_ctor_3(&kToken, 1);

    StringToken* pFirst = Json_Value_op_at(pTable, DAT_1438cc738);
    Json_Value_op_assign(pFirst, pToken);

    pToken = Json_Value_ctor(&kToken, DAT_1430a2e50);

    StringToken* pSecond = Json_Value_op_at(pTable, DAT_1438cc730);
    Json_Value_op_assign(pSecond, pToken);

    return pTable;
}
}   // namespace f4m_14296f460

// @f4 0x14296f4d0
// BGSJSONUtil::DisplayOnly   jsonmetadata.cpp:232
namespace f4m_14296f4e0 {
extern "C" void* Json_Value_ctor_3(void* self, uint8_t flag);
extern "C" void* Json_Value_op_at(void* self, void* arg);
extern "C" void* Json_Value_op_assign(void* self, void* arg);
extern "C" void* DAT_1438cc740;

extern "C" void* BGSJSONUtil_DisplayOnly(void* self)
{
    uint8_t buf[0x28];
    void* tmp = Json_Value_ctor_3(buf, 1);
    void* a = Json_Value_op_at(self, DAT_1438cc740);
    Json_Value_op_assign(a, tmp);
    return self;
}
}   // namespace f4m_14296f4e0

// @f4 0x14296f520
// BGSJSONUtil::DisplayInHex   jsonmetadata.cpp:238
namespace f4m_14296f530 {
extern "C" void* Json_Value_ctor_3(void* self, uint8_t flag);
extern "C" void* Json_Value_op_at(void* self, void* arg);
extern "C" void* Json_Value_op_assign(void* self, void* arg);
extern "C" void* DAT_1438cc748;

extern "C" void* BGSJSONUtil_DisplayInHex(void* self)
{
    uint8_t buf[0x28];
    void* tmp = Json_Value_ctor_3(buf, 1);
    void* a = Json_Value_op_at(self, DAT_1438cc748);
    Json_Value_op_assign(a, tmp);
    return self;
}
}   // namespace f4m_14296f530

// @f4 0x14296f570
// BGSJSONUtil::AddGroup   jsonmetadata.cpp:252
namespace f4m_14296f580 {
extern "C" void* Json_Value_ctor(void* self, const char* str);
extern "C" void* Json_Value_op_at(void* self, void* param);
extern "C" void* Json_Value_op_assign(void* self, void* param);
extern "C" void* DAT_1438cc768;

extern "C" void* BGSJSONUtil_AddGroup(void* self, const char* str)
{
    uint8_t token[0x30];
    void* result = Json_Value_ctor(token, str);
    void* a = Json_Value_op_at(self, DAT_1438cc768);
    Json_Value_op_assign(a, result);
    return self;
}
}   // namespace f4m_14296f580

// @f4 0x14296f5c0
// BGSJSONUtil::AddDependency   jsonmetadata.cpp:244
namespace f4m_14296f5d0 {
extern uint64_t DAT_1438cc770;
extern uint64_t DAT_1438cc778;
uint64_t Json_Value_ctor(uint64_t);
uint64_t Json_Value_op_at(uint64_t, uint64_t);
void Json_Value_op_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_3(uint64_t, uint8_t);

uint64_t BGSJSONUtil_AddDependency(uint64_t argument1,uint64_t argument2,char argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = Json_Value_ctor((uint64_t)(value3));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(DAT_1438cc770));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  if (argument3 != '\0') {
    value1 = Json_Value_ctor_3((uint64_t)(value3),(uint8_t)(1));
    value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(DAT_1438cc778));
    Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  }
  return argument1;
}
}   // namespace f4m_14296f5d0

// @f4 0x14296f650
// BGSJSONUtil::CreateFloatArrayType   jsonmetadata.cpp:258
namespace f4m_14296f660 {
extern uint64_t DAT_1438cc6e8;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
uint64_t Json_Value_ctor(uint64_t, uint64_t);
uint64_t Json_Value_op_at(uint64_t, uint64_t);
void Json_Value_op_assign(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateFloatArrayType(uint64_t argument1)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = Json_Value_ctor((uint64_t)(value3),(uint64_t)(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor((uint64_t)(value3),(uint64_t)(DAT_1438cc6e8));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace f4m_14296f660

// @f4 0x14296f6d0
// BGSJSONUtil::CreateStringArrayType   jsonmetadata.cpp:265
namespace f4m_14296f6e0 {
// src: decorated symbol name in the executable
struct StringToken141489d30 {
public:
    StringToken141489d30* InitFromString(const char* text);

    char storage[48];
};

extern "C" const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern "C" const char* BGSJSONUtil_TYPE_JSON_NAME;
extern "C" const char* DAT_1438cc708;
extern "C" const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;

extern "C" void* Json_Value_op_at(void* owner, const char* text);
extern "C" void Json_Value_op_assign(void* target, StringToken141489d30* token);

void* BGSJSONUtil_CreateStringArrayType(void* owner) {
    StringToken141489d30 token;

    StringToken141489d30* first = token.InitFromString(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE);
    void* firstTarget = Json_Value_op_at(owner, BGSJSONUtil_TYPE_JSON_NAME);
    Json_Value_op_assign(firstTarget, first);

    StringToken141489d30* second = token.InitFromString(DAT_1438cc708);
    void* secondTarget = Json_Value_op_at(owner, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE);
    Json_Value_op_assign(secondTarget, second);

    return owner;
}
}   // namespace f4m_14296f6e0

// @f4 0x14296f750
// BGSJSONUtil::CreateUnsignedIntArrayType   jsonmetadata.cpp:272
namespace f4m_14296f760 {
struct Value
{
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* DAT_1438cc710;
extern const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;

Value* Json_Value_ctor(Value* output, const char* text);
Value* Json_Value_op_at(Value* object, const char* key);
void Json_Value_op_assign(Value* target, Value* replacement);

Value* BGSJSONUtil_CreateUnsignedIntArrayType(Value* object)
{
    Value temporary;
    Value* text = Json_Value_ctor(&temporary, BGSJSONUtil_TYPE_ARRAY_JSON_VALUE);
    Json_Value_op_assign(Json_Value_op_at(object, BGSJSONUtil_TYPE_JSON_NAME), text);

    text = Json_Value_ctor(&temporary, DAT_1438cc710);
    Json_Value_op_assign(Json_Value_op_at(object, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE), text);
    return object;
}
}   // namespace f4m_14296f760

// @f4 0x14296f7d0
// BGSJSONUtil::CreateTupleArrayType   jsonmetadata.cpp:279
namespace f4m_14296f7e0 {
extern uint64_t DAT_1438cc720;
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern uint64_t BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
extern uint64_t BGSJSONUtil_TUPLE_FIRST_JSON_NAME;
extern uint64_t BGSJSONUtil_TUPLE_SECOND_JSON_NAME;
uint64_t Json_Value_ctor(uint64_t, uint64_t);
uint64_t Json_Value_op_at(uint64_t, uint64_t);
void Json_Value_op_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_4(uint64_t, uint64_t);

uint64_t BGSJSONUtil_CreateTupleArrayType(uint64_t argument1,uint64_t argument2,uint64_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = Json_Value_ctor((uint64_t)(value3),(uint64_t)(BGSJSONUtil_TYPE_ARRAY_JSON_VALUE));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor((uint64_t)(value3),(uint64_t)(DAT_1438cc720));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_4((uint64_t)(value3),(uint64_t)(argument2));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TUPLE_FIRST_JSON_NAME));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_4((uint64_t)(value3),(uint64_t)(argument3));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TUPLE_SECOND_JSON_NAME));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace f4m_14296f7e0

// @f4 0x14296f8c0
// BGSJSONUtil::GetIsTupleArrayType   jsonmetadata.cpp:288
namespace f4m_14296f8d0 {
namespace Json
{
    class Value;
}

extern const char* BGSJSONUtil_TYPE_JSON_NAME;
extern const char* BGSJSONUtil_TYPE_ARRAY_JSON_VALUE;
extern const char* BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE;
extern const char* DAT_1438cc720;

bool Json_Value_isMember(const Json::Value* self, const char* key);
Json::Value& Json_Value_op_at(Json::Value* self, const char* key);
const char* Json_Value_asCString(const Json::Value* self);

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);

class BGSJSONUtil
{
public:
    static bool GetIsTupleArrayType(Json::Value& arHelpData);
};

// src: PC_PDB_2019 0x14296f8d0
bool BGSJSONUtil::GetIsTupleArrayType(Json::Value& arHelpData)
{
    bool isTuple = false;
    if (Json_Value_isMember(&arHelpData, BGSJSONUtil_TYPE_JSON_NAME))
    {
        const char* type = Json_Value_asCString(&Json_Value_op_at(&arHelpData, BGSJSONUtil_TYPE_JSON_NAME));
        if (type)
        {
            isTuple = _stricmp(type, BGSJSONUtil_TYPE_ARRAY_JSON_VALUE) == 0;
            if (isTuple)
            {
                if (Json_Value_isMember(&arHelpData, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE))
                {
                    type = Json_Value_asCString(&Json_Value_op_at(&arHelpData, BGSJSONUtil_TYPE_ARRAYTYPE_JSON_VALUE));
                }
                if (type)
                {
                    isTuple = _stricmp(type, DAT_1438cc720) == 0;
                }
            }
        }
    }
    return isTuple;
}
}   // namespace f4m_14296f8d0

// @f4 0x14296f9f0
// BGSJSONUtil::GetEnumerationCount   jsonmetadata.cpp:324
namespace f4m_14296fa00 {
extern void* BGSJSONUtil_ENUMERATION_JSON_NAME;
void* Json_Value_op_at_2(void* object, void* key);
void Json_Value_size(void* entry);

// Looks the global key at 0x1438cc798 up for the object and passes the result to Json_Value_size.
void BGSJSONUtil_GetEnumerationCount(void* object)
{
    Json_Value_size(Json_Value_op_at_2(object, BGSJSONUtil_ENUMERATION_JSON_NAME));
}
}   // namespace f4m_14296fa00

// @f4 0x14296fa20
// BGSJSONUtil::GetEnumeratedValue   jsonmetadata.cpp:334
namespace f4m_14296fa30 {
extern void* BGSJSONUtil_ENUMERATION_JSON_NAME;
void* Json_Value_op_at_2(void* object, void* key);
void* Json_Value_op_at_3(void* entry, uint32_t index);
void Json_Value_asCString(void* entry);

// Looks up the global key, then entry index of it, and passes that to Json_Value_asCString.
void BGSJSONUtil_GetEnumeratedValue(void* object, uint32_t index)
{
    Json_Value_asCString(Json_Value_op_at_3(Json_Value_op_at_2(object, BGSJSONUtil_ENUMERATION_JSON_NAME), index));
}
}   // namespace f4m_14296fa30

// @f4 0x14296fa60
// BGSJSONUtil::AddSpinnerData   jsonmetadata.cpp:340
namespace f4m_14296fa70 {
extern void* DAT_1438cc6b8;
extern void* DAT_1438cc6c0;
extern void* DAT_1438cc6c8;
extern void* DAT_1438cc750;
extern void* DAT_1438cc760;
void* Json_Value_ctor_4(void*, void*);
void* Json_Value_ctor_5(void*, int);
void* Json_Value_ctor_6(void*, double);
void* Json_Value_ctor_2(void*, int);
void* Json_Value_dtor(void*);
void* Json_Value_op_assign(void*, void*);
void* Json_Value_op_at(void*, void*);

struct JsonValue
{
    unsigned char data[40];
};

struct JsonTemp
{
    unsigned char data[40];
};

void* BGSJSONUtil_AddSpinnerData(void* apArg1, float apArg2, float apArg3, float apArg4, int apArg5)
{
    JsonValue root;
    JsonTemp temp;
    Json_Value_ctor_2(&root, 0);
    void* result2 = Json_Value_ctor_6(&temp, (double)apArg2);
    void* result3 = Json_Value_op_at(&root, DAT_1438cc6b8);
    Json_Value_op_assign(result3, result2);
    void* result5 = Json_Value_ctor_6(&temp, (double)apArg3);
    void* result6 = Json_Value_op_at(&root, DAT_1438cc6c0);
    Json_Value_op_assign(result6, result5);
    void* result8 = Json_Value_ctor_6(&temp, (double)apArg4);
    void* result9 = Json_Value_op_at(&root, DAT_1438cc6c8);
    Json_Value_op_assign(result9, result8);
    void* result11 = Json_Value_ctor_5(&temp, apArg5);
    void* result12 = Json_Value_op_at(&root, DAT_1438cc760);
    Json_Value_op_assign(result12, result11);
    void* result14 = Json_Value_ctor_4(&temp, &root);
    void* result15 = Json_Value_op_at(apArg1, DAT_1438cc750);
    Json_Value_op_assign(result15, result14);
    Json_Value_dtor(&root);
    return apArg1;
}
}   // namespace f4m_14296fa70

// @f4 0x14296fce0
// BGSJSONUtil::CreateEnumeratedType   jsonmetadata.cpp:115
namespace f4m_14296fcf0 {
extern uint64_t BGSJSONUtil_TYPE_JSON_NAME;
extern uint64_t BGSJSONUtil_ENUMERATION_JSON_NAME;
extern uint64_t BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE;
uint64_t Json_Value_ctor(uint64_t, uint64_t);
uint64_t Json_Value_op_at(uint64_t, uint64_t);
void Json_Value_op_assign(uint64_t, uint64_t);
void Json_Value_ctor_2(uint64_t, uint64_t);
void Json_Value_resize(uint64_t, uint64_t);
uint64_t Json_Value_op_at_4(uint64_t, uint64_t);
uint64_t Json_Value_ctor_4(uint64_t, uint64_t);
void Json_Value_dtor(uint64_t);

uint64_t BGSJSONUtil_CreateEnumeratedType(uint64_t argument1,uint64_t *argument2,uint32_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint32_t value3;
  uint8_t value4 [40];
  uint8_t value5 [40];
  
  value1 = Json_Value_ctor((uint64_t)(value5),(uint64_t)(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_TYPE_JSON_NAME));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  Json_Value_ctor_2((uint64_t)(value4),(uint64_t)(6));
  Json_Value_resize((uint64_t)(value4),(uint64_t)(argument3));
  value3 = 0;
  if (argument3 != 0) {
    do {
      value1 = Json_Value_ctor((uint64_t)(value5),(uint64_t)(*argument2));
      value2 = Json_Value_op_at_4((uint64_t)(value4),(uint64_t)(value3));
      Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
      value3 = value3 + 1;
      argument2 = argument2 + 1;
    } while (value3 < argument3);
  }
  value1 = Json_Value_ctor_4((uint64_t)(value5),(uint64_t)(value4));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(BGSJSONUtil_ENUMERATION_JSON_NAME));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  Json_Value_dtor((uint64_t)(value4));
  return argument1;
}
}   // namespace f4m_14296fcf0

// @f4 0x14296fdf0
// BGSJSONUtil::GetGroupName   jsonmetadata.cpp:363
namespace f4m_14296fe00 {
extern void* DAT_1438cc768;

bool Json_Value_isMember(void* object, void* data);
void* Json_Value_op_at(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetGroupName(void* object)
{
    if (Json_Value_isMember(object, DAT_1438cc768))
    {
        void* result = Json_Value_op_at(object, DAT_1438cc768);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace f4m_14296fe00

// @f4 0x14296fe40
// BGSJSONUtil::GetDependencyName   jsonmetadata.cpp:373
namespace f4m_14296fe50 {
// `anonymous namespace'::DEPENDENCY_JSON_NAME, the JSON key "dependencyName". // src: PDB 1.10.155
extern const char* DAT_1438cc770;

// Json::Value::isMember(Json::Value* self, const char* key) -> bool // src: PDB 1.10.155
extern bool Json_Value_isMember(void* self, const char* key);
// Json::Value::operator[](Json::Value* self, const char* key) -> Json::Value* // src: PDB 1.10.155
extern void* Json_Value_op_at(void* self, const char* key);
// Json::Value::asCString(Json::Value* self) -> const char* // src: PDB 1.10.155
extern const char* Json_Value_asCString(void* self);

// BGSJSONUtil::GetDependencyName // src: PDB 1.10.155
const char* BGSJSONUtil_GetDependencyName(void* arGroup)
{
    if (Json_Value_isMember(arGroup, DAT_1438cc770))
        return Json_Value_asCString(Json_Value_op_at(arGroup, DAT_1438cc770));
    return nullptr;
}
}   // namespace f4m_14296fe50

// @f4 0x14296feb0
// BGSJSONUtil::GetNameFromHelpData   jsonmetadata.cpp:390
namespace f4m_14296fec0 {
extern void* DAT_1438cc728;

bool Json_Value_isMember(void* object, void* data);
void* Json_Value_op_at(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetNameFromHelpData(void* object)
{
    if (Json_Value_isMember(object, DAT_1438cc728))
    {
        void* result = Json_Value_op_at(object, DAT_1438cc728);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace f4m_14296fec0

// @f4 0x14296ff00
// BGSJSONUtil::GetDescriptionFromHelpData   jsonmetadata.cpp:400
namespace f4m_14296ff10 {
extern void* DAT_1438cc730;

bool Json_Value_isMember(void* object, void* data);
void* Json_Value_op_at(void* object, void* data);
void* Json_Value_asCString(void* result);

void* BGSJSONUtil_GetDescriptionFromHelpData(void* object)
{
    if (Json_Value_isMember(object, DAT_1438cc730))
    {
        void* result = Json_Value_op_at(object, DAT_1438cc730);
        return Json_Value_asCString(result);
    }
    return NULL;
}
}   // namespace f4m_14296ff10

// @f4 0x14296ff50
// BGSJSONUtil::GetTypeFromHelpData   jsonmetadata.cpp:410
#pragma push_macro("P")
namespace f4m_14296ff60 {
extern "C"
{
extern unsigned char BGSJSONUtil_TYPE_JSON_NAME[];
extern unsigned char DAT_1438cc6f0[];
extern unsigned char DAT_1438cc6e8[];
extern unsigned char DAT_1438cc708[];
extern unsigned char DAT_1438cc700[];
extern unsigned char DAT_1438cc710[];
extern unsigned char DAT_1438cc718[];
extern unsigned char DAT_1438cc780[];
extern unsigned char BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE[];
}

#define P(p) (*(char const* const*)(p))

namespace Json
{
class Value
{
public:
	bool isMember(char const*) const;
	Value& operator[](char const*);
	char const* asCString() const;
};
}

enum DataType
{
	TYPE_NONE = 0
};

// src: PC_PDB_2019 0x14296ff60
DataType BGSJSONUtil_GetTypeFromHelpData(Json::Value& help)
{
	int result = 0;
	if (help.isMember(P(BGSJSONUtil_TYPE_JSON_NAME)))
	{
		char const* s = help[P(BGSJSONUtil_TYPE_JSON_NAME)].asCString();
		if (s)
		{
			if (!_stricmp(s, P(DAT_1438cc6f0))) result = 1;
			else if (!_stricmp(s, P(DAT_1438cc6e8))) result = 2;
			else if (!_stricmp(s, P(DAT_1438cc708))) result = 3;
			else if (!_stricmp(s, P(DAT_1438cc700))) result = 4;
			else if (!_stricmp(s, P(DAT_1438cc710))) result = 5;
			else if (!_stricmp(s, P(DAT_1438cc718))) result = 6;
			else if (!_stricmp(s, P(DAT_1438cc780))) result = 7;
			else if (!_stricmp(s, P(BGSJSONUtil_TYPE_ENUMERATION_JSON_VALUE))) result = 8;
		}
	}
	return (DataType)result;
}
}   // namespace f4m_14296ff60
#pragma pop_macro("P")

// @f4 0x1429700d0
// BGSJSONUtil::GetPropertyEnabled   jsonmetadata.cpp:489
namespace f4m_1429700e0 {
struct ScrapHeap;

// A scratch buffer that draws a block from the thread scrap heap and frees it
// again when it goes out of scope.  src: reasoned name
struct ScratchBuffer {
    ScrapHeap* heap;    // +0x00
    uint32_t reserved;  // +0x08
    uint32_t count;     // +0x0c
    void* storage;      // +0x10
    void* extra;        // +0x18
};

// The block allocated for the scratch buffer: an element array at +0x30 with
// its count at +0x68.  src: reasoned name
struct ScratchBlock {
    char pad00[0x30];
    void* first;       // +0x30
    char pad38[0x30];
    uint32_t count;    // +0x68
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(ScratchBuffer* buffer);
extern "C" ScratchBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchBuffer* buffer, uint32_t size);
extern "C" bool GetPropertyEnabledHelper_f(void* self, void* arg2, void* arg3, ScratchBuffer* buffer);
extern "C" void BSTBTreePolicy_dtor(ScratchBuffer* buffer);

// Runs a query against a scratch block and releases the block afterwards.
// src: reasoned name
extern "C" bool BGSJSONUtil_GetPropertyEnabled(void* self, void* arg2, void* arg3)
{
    ScratchBuffer buffer;
    BSTObjectArenaScrapAllocBase_ctor(&buffer);

    buffer.count = 6;
    buffer.reserved = 0;
    buffer.storage = NULL;
    buffer.extra = NULL;

    ScratchBlock* block = BSTObjectArenaScrapAlloc_Allocate(&buffer, 0x80);
    block->count = 0;
    block->first = NULL;
    buffer.storage = block;

    bool result = GetPropertyEnabledHelper_f(self, arg2, arg3, &buffer);
    BSTBTreePolicy_dtor(&buffer);
    return result;
}
}   // namespace f4m_1429700e0

// @f4 0x142970170
// BGSJSONUtil::Add64BitValue   jsonmetadata.cpp:521
namespace f4m_142970180 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* text);

    char data[0x20];
};

struct Table_142970180;
struct Entry_142970180;

Entry_142970180* Json_Value_op_at(Table_142970180* table, void* key);
void* Json_Value_op_assign(Entry_142970180* entry, StringToken141489d30* token);

void* BGSJSONUtil_Add64BitValue(Table_142970180* table, void* key, uint64_t id)
{
    StringToken141489d30 token;
    char text[0x15];
    FormatTextBuffer(text, sizeof(text), "%llu", id);
    StringToken141489d30* name = token.InitFromString(text);
    return Json_Value_op_assign(Json_Value_op_at(table, key), name);
}
}   // namespace f4m_142970180

// @f4 0x1429701e0
// `anonymous namespace'::GetPropertyEnabledHelper   jsonmetadata.cpp:449
namespace f4m_1429701f0 {
namespace Json {
class Value {
public:
  Value &operator[](const char *key);
  bool isMember(const char *key) const;
  const char *asCString() const;
  bool asBool() const;
  unsigned int asUInt() const;
};
} // namespace Json
namespace BGSJSONUtil {
enum DataType { kBool = 1, kString = 3, kForm = 7 };
DataType GetTypeFromHelpData(Json::Value &arHelpData);
} // namespace BGSJSONUtil

template <class T> class BSTScrapSet;
// SetAtImpl receives the set through its B-tree policy base at offset zero.
extern bool BSTBTreePolicy_SetAtImpl(BSTScrapSet<Json::Value *> *self, Json::Value *const &arKey,
                          Json::Value *const &arValue);
template <class T> class BSTScrapSet {
public:
  struct Node {
    T keys[6];
    Node *children[7];
    unsigned int size;
  };
  void *allocator[2];
  Node *root;
  bool Contains(const T &key) const {
    for (const Node *node = root; node;) {
      unsigned int size = node->size;
      unsigned int lo = 0, hi = size;
      while (lo < hi) {
        unsigned int mid = (lo + hi) >> 1;
        if (key <= node->keys[mid])
          hi = mid;
        else
          lo = mid + 1;
      }
      if (hi < size && node->keys[hi] == key)
        return true;
      node = node->children[hi];
    }
    return false;
  }
  bool Insert(const T &key) {
    if (Contains(key))
      return false;
    BSTBTreePolicy_SetAtImpl(this, key, key);
    return true;
  }
};
extern const char *DAT_1438cc770;
extern const char *DAT_1438cc778;

namespace {

// src: PC_PDB_2019 0x1429701f0
bool GetPropertyEnabledHelper(const char *apPropertyName, Json::Value &arMetadata, Json::Value &arProperties,
                              BSTScrapSet<Json::Value *> &arVisitedMetadata) {
  bool bResult = true;
  Json::Value *rproperty = &arMetadata[apPropertyName];
  if (arVisitedMetadata.Insert(rproperty)) {
    Json::Value *const pProperty = rproperty;
    if (pProperty->isMember(DAT_1438cc770)) {
      const char *pEnabledBy = (*pProperty)[DAT_1438cc770].asCString();
      if (pEnabledBy) {
        const bool bInvert = rproperty->isMember(DAT_1438cc778);
        bResult =
            bInvert != GetPropertyEnabledHelper(pEnabledBy, arMetadata, arProperties, arVisitedMetadata);
        if (bResult) {
          Json::Value &rValue = arProperties[pEnabledBy];
          switch (BGSJSONUtil::GetTypeFromHelpData(arMetadata[pEnabledBy])) {
          case BGSJSONUtil::kBool:
            rValue.asBool();
            // Fall through to the unsigned test.
          default:
            bResult = bInvert == (rValue.asUInt() == 0);
            break;
          case BGSJSONUtil::kString:
          case BGSJSONUtil::kForm: {
            const char *pValue = rValue.asCString();
            const int empty = !pValue || !*pValue;
            bResult = static_cast<unsigned char>(bInvert) == static_cast<unsigned char>(empty);
            break;
          }
          }
        }
      }
    }
  }
  return bResult;
}
}
}   // namespace f4m_1429701f0

// @f4 0x142970390
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry   bstbtree.h:359
namespace f4m_1429703a0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1429703a0

// @f4 0x1429703f0
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BST   bstbtree.h:1145
namespace f4m_142970400 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_142970400

// @f4 0x1429704d0
// `anonymous namespace'::CreateRangeT<unsigned int>   jsonmetadata.cpp:70
namespace f4m_1429704e0 {
// Builds a JSON range object and attaches it to the output object.
namespace Json {

class Value {
public:
    Value(unsigned int value);
    Value(bool value);
    Value(const Value& other);
    Value& operator=(Value other);
    Value& operator[](const char* key);

private:
    union ValueHolder {
        bool boolValue;
        int intValue;
        unsigned int uintValue;
        double realValue;
        void* pointerValue;
        unsigned char bytes[40];
    } holder;
    unsigned int type;
};

} // namespace Json

extern const char* DAT_1438cc6b8;
extern const char* DAT_1438cc6d0;
extern const char* DAT_1438cc6e0;

Json::Value& CreateRangeT_3(Json::Value& out, Json::Value& range, unsigned int value, unsigned int flag)
{
    range[DAT_1438cc6b8] = value;
    bool enabled = flag & 1;
    range[DAT_1438cc6d0] = enabled;
    out[DAT_1438cc6e0] = range;
    return out;
}
}   // namespace f4m_1429704e0

// @f4 0x142970590
// `anonymous namespace'::CreateRangeT<unsigned int>   jsonmetadata.cpp:79
namespace f4m_1429705a0 {
extern uint64_t DAT_1438cc6b8;
extern uint64_t DAT_1438cc6c0;
extern uint64_t DAT_1438cc6d0;
extern uint64_t DAT_1438cc6d8;
extern uint64_t DAT_1438cc6e0;
uint64_t Json_Value_ctor_3(uint64_t, uint8_t);
uint64_t Json_Value_op_at(uint64_t, uint64_t);
void Json_Value_op_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_5(uint64_t, uint32_t);
uint64_t Json_Value_ctor_4(uint64_t, uint64_t);

uint64_t
CreateRangeT_4(uint64_t argument1,uint64_t argument2,uint32_t argument3,uint32_t argument4,
             uint32_t argument5)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = Json_Value_ctor_3((uint64_t)(value3),(uint8_t)((uint8_t)argument5 & 1));
  value2 = Json_Value_op_at((uint64_t)(argument2),(uint64_t)(DAT_1438cc6d0));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_5((uint64_t)(value3),(uint32_t)(argument3));
  value2 = Json_Value_op_at((uint64_t)(argument2),(uint64_t)(DAT_1438cc6b8));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_3((uint64_t)(value3),(uint8_t)((uint8_t)(argument5 >> 1) & 1));
  value2 = Json_Value_op_at((uint64_t)(argument2),(uint64_t)(DAT_1438cc6d8));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_5((uint64_t)(value3),(uint32_t)(argument4));
  value2 = Json_Value_op_at((uint64_t)(argument2),(uint64_t)(DAT_1438cc6c0));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  value1 = Json_Value_ctor_4((uint64_t)(value3),(uint64_t)(argument2));
  value2 = Json_Value_op_at((uint64_t)(argument1),(uint64_t)(DAT_1438cc6e0));
  Json_Value_op_assign((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace f4m_1429705a0

// @f4 0x1429706c0
// `anonymous namespace'::CreateRangeT<float>   jsonmetadata.cpp:70
namespace f4m_1429706d0 {
struct Local_1429706d0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
};

struct Context_1429706d0;
struct Value_1429706d0;
struct Text_1429706d0;

extern uint64_t DAT_1438cc6b8;
extern uint64_t DAT_1438cc6d0;
extern uint64_t DAT_1438cc6e0;

Value_1429706d0* Json_Value_ctor_6(Local_1429706d0* local, double value);
Value_1429706d0* Json_Value_ctor_3(Local_1429706d0* local, bool value);
Value_1429706d0* Json_Value_ctor_4(Local_1429706d0* local, void* value);
Text_1429706d0* Json_Value_op_at(Context_1429706d0* context, uint64_t key);
Text_1429706d0* Json_Value_op_assign(Text_1429706d0* text, Value_1429706d0* value);

Context_1429706d0* CreateRangeT_f(Context_1429706d0* arg1, Context_1429706d0* arg2, float value, uint32_t flag)
{
    Local_1429706d0 local;
    Value_1429706d0* boxed = Json_Value_ctor_6(&local, (double)value);
    Json_Value_op_assign(Json_Value_op_at(arg2, DAT_1438cc6b8), boxed);
    boxed = Json_Value_ctor_3(&local, (bool)(flag & 1));
    Json_Value_op_assign(Json_Value_op_at(arg2, DAT_1438cc6d0), boxed);
    boxed = Json_Value_ctor_4(&local, arg2);
    Json_Value_op_assign(Json_Value_op_at(arg1, DAT_1438cc6e0), boxed);
    return arg1;
}
}   // namespace f4m_1429706d0

// @f4 0x142970780
// `anonymous namespace'::CreateRangeT<float>   jsonmetadata.cpp:79
namespace f4m_142970790 {
extern void* DAT_1438cc6b8;
extern void* DAT_1438cc6c0;
extern void* DAT_1438cc6d0;
extern void* DAT_1438cc6d8;
extern void* DAT_1438cc6e0;
void* Json_Value_ctor_4(void*, void*);
void* Json_Value_ctor_6(void*, double);
void* Json_Value_ctor_3(void*, uint8_t);
void* Json_Value_op_assign(void*, void*);
void* Json_Value_op_at(void*, void*);

void* CreateRangeT_2(void* apArg1, void* apArg2, float apArg3, float apArg4, uint32_t apArg5)
{
    unsigned char tmp[40];
    void* result = Json_Value_ctor_3(tmp, (uint8_t)(apArg5 & 1));
    void* result2 = Json_Value_op_at(apArg2, DAT_1438cc6d0);
    Json_Value_op_assign(result2, result);
    void* result4 = Json_Value_ctor_6(tmp, (double)apArg3);
    void* result5 = Json_Value_op_at(apArg2, DAT_1438cc6b8);
    Json_Value_op_assign(result5, result4);
    void* result7 = Json_Value_ctor_3(tmp, (uint8_t)((apArg5 >> 1) & 1));
    void* result8 = Json_Value_op_at(apArg2, DAT_1438cc6d8);
    Json_Value_op_assign(result8, result7);
    void* result10 = Json_Value_ctor_6(tmp, (double)apArg4);
    void* result11 = Json_Value_op_at(apArg2, DAT_1438cc6c0);
    Json_Value_op_assign(result11, result10);
    void* result13 = Json_Value_ctor_4(tmp, apArg2);
    void* result14 = Json_Value_op_at(apArg1, DAT_1438cc6e0);
    Json_Value_op_assign(result14, result13);
    return apArg1;
}
}   // namespace f4m_142970790

// @f4 0x1429708c0
// `anonymous namespace'::CreateRangedTypeT<unsigned int>   jsonmetadata.cpp:90
namespace f4m_1429708d0 {
struct Local_1429708d0 {
    char data[0x30];
};
void Json_Value_ctor_2(Local_1429708d0* local, void* source);
void CreateRangeT_3(void* object, Local_1429708d0* local, uint32_t a, uint32_t b);
void Json_Value_dtor(Local_1429708d0* local);

// Runs CreateRangeT_3 with a fresh local object (built by Json_Value_ctor_2, destroyed by Json_Value_dtor).
void* CreateRangedTypeT_f(void* object, uint32_t a, uint32_t b)
{
    Local_1429708d0 local;
    Json_Value_ctor_2(&local, 0);
    CreateRangeT_3(object, &local, a, b);
    Json_Value_dtor(&local);
    return object;
}
}   // namespace f4m_1429708d0

// @f4 0x142970920
// `anonymous namespace'::CreateRangedTypeT<unsigned int>   jsonmetadata.cpp:97
namespace f4m_142970930 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

void Json_Value_ctor_2(void*, unsigned int);
void CreateRangeT_4(unsigned __int64, void*, unsigned int, unsigned int, unsigned int);
void Json_Value_dtor(void*);

unsigned __int64 CreateRangedTypeT_2(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	Localm38 kLocalm38;
	Json_Value_ctor_2(&kLocalm38, 0);
	CreateRangeT_4(auiArg0, &kLocalm38, (unsigned int)auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3);
	Json_Value_dtor(&kLocalm38);
	return auiArg0;
}
}   // namespace f4m_142970930

// @f4 0x142970990
// `anonymous namespace'::CreateRangedTypeT<float>   jsonmetadata.cpp:90
namespace f4m_1429709a0 {
struct Localm48;

struct Localm48
{
	char pad00[0x30];
};

void Json_Value_ctor_2(void*, unsigned int);
void CreateRangeT_f(unsigned __int64, void*, float, unsigned int);
void Json_Value_dtor(void*);

unsigned __int64 CreateRangedTypeT_3(unsigned __int64 auiArg0, float afArg1, unsigned int auiArg2)
{
	Localm48 kLocalm48;
	Json_Value_ctor_2(&kLocalm48, 0);
	CreateRangeT_f(auiArg0, &kLocalm48, afArg1, (unsigned int)auiArg2);
	Json_Value_dtor(&kLocalm48);
	return auiArg0;
}
}   // namespace f4m_1429709a0

// @f4 0x1429709f0
// `anonymous namespace'::CreateRangedTypeT<float>   jsonmetadata.cpp:97
namespace f4m_142970a00 {
struct Temp_142970a00
{
    char data[0x30];
};

struct Result_142970a00;

Temp_142970a00* Json_Value_ctor_2(Temp_142970a00* self, void* arg) throw();
void Json_Value_dtor(Temp_142970a00* self) throw();
void CreateRangeT_2(Result_142970a00* self, Temp_142970a00* temp, float a, float b, uint32_t c) throw();

Result_142970a00* CreateRangedTypeT_4(Result_142970a00* self, float a, float b, uint32_t c)
{
    Temp_142970a00 temp;
    Json_Value_ctor_2(&temp, 0);
    CreateRangeT_2(self, &temp, a, b, c);
    Json_Value_dtor(&temp);
    return self;
}
}   // namespace f4m_142970a00

// @f4 0x142970a60
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,B   bstbtree.h:531
namespace f4m_142970a70 {
namespace Json {
class Value;
}
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<Json::Value *, Json::Value *,
                       BSTScrapSet<Json::Value *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    JsonValueScrapTree;

template <>
class BSTBTreePolicy<Json::Value *, Json::Value *,
                     BSTScrapSet<Json::Value *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef Json::Value *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the Json::Value * scrap set.
template <>
bool JsonValueScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_142970a70

// @f4 0x142970d40
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,B   bstbtree.h:461
namespace f4m_142970d50 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node142970d50 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node142970d50* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls142970d50 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node142970d50* f18;   // +0x18
};

struct A142970d50 {
    void* f0;
    void* f8;
};

struct S142970d50 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls142970d50*, Node142970d50*, int*, A142970d50*, void*, void*, S142970d50*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls142970d50*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls142970d50* self, Node142970d50** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node142970d50* cur = *pp;
    A142970d50 a;
    a.f8 = 0;
    int status = 0;
    S142970d50 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node142970d50* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node142970d50*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_142970d50

// @f4 0x142970e20
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::E   bstbtree.h:507
namespace f4m_142970e30 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_142970e30

// @f4 0x142970ec0
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObj   bstbtree.h:966
namespace f4m_142970ed0 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_142970ed0

// @f4 0x142970f40
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BST   bstbtree.h:251
namespace f4m_142970f50 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_142970f50

// @f4 0x142970f60
// BSTBTree<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,   bstbtree.h:1212
namespace f4m_142970f70 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142970f70

// @f4 0x142970fb0
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectAren   bstbtree.h:212
namespace f4m_142970fc0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142970fc0

// @f4 0x142971000
// BSTHashMapBase<BSTHashMapTraits<Json::Value *,Json::Value *,BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapT   bsthashmap.h:151
namespace f4m_142971010 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142971010

// @f4 0x142971050
// BSTScrapSet<Json::Value *>::BSTScrapSet<Json::Value *>   bstscrapset.h:48
namespace f4m_142971060 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142971060

// @f4 0x1429710f0
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectAre   bstbtree.h:237
namespace f4m_142971100 {
// addr: 0x140065150
// src: public symbol PC_PDB_2019 0x140065150

struct Node140065150 {
    char pad[0x30];
    Node140065150* next;
};

struct Block140065150 {
    char pad[0x30];
    Node140065150* slots[8];
    char pad2[0x68 - 0x70 + 0x40];
    unsigned int count;
};

struct Policy140065150 {
    void* arena;
    unsigned int size;
    int used;
    Block140065150* root;
    Node140065150* nodes;
};

struct NoOp140065150 {
};

extern "C" void BSTBTreePolicy_ClearNode(Policy140065150* self, Node140065150** node, NoOp140065150& functor, bool freeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const Policy140065150* self, void* p);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Policy140065150* self);

void BSTBTreePolicy_dtor(Policy140065150* self)
{
    Block140065150* block = self->root;
    if (block) {
        NoOp140065150 functor;
        unsigned int n = *(unsigned int*)((char*)block + 0x68);
        if (n) {
            Node140065150** p = (Node140065150**)((char*)block + 0x30);
            do {
                BSTBTreePolicy_ClearNode(self, p, functor, true);
                ++p;
                --n;
            } while (n);
            BSTBTreePolicy_ClearNode(self, p, functor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(self, block);
        self->used += -6;
    }
    Node140065150** pp = (Node140065150**)&self->root;
    *pp = 0;
    Node140065150* node = self->nodes;
    while (node) {
        Node140065150* cur = node;
        node = node->next;
        BSTObjectArenaScrapAlloc_Deallocate(self, cur);
    }
    self->size = 0;
    BSTObjectArenaScrapAllocBase_dtor(self);
}
}   // namespace f4m_142971100

// @f4 0x142971260
// BSTScrapSet<Json::Value *>::Entry::`scalar deleting destructor'
namespace f4m_142971270 {
// BSTScrapSet_Entry_scalar_deleting_destructor: deleting destructor of a pooled object with nothing to tear down: returns
// the block to the small-block pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct TrivialPooled
{
    TrivialPooled* BSTScrapSet_Entry_scalar_deleting_destructor(unsigned int a_flags);
};

TrivialPooled* TrivialPooled::BSTScrapSet_Entry_scalar_deleting_destructor(unsigned int a_flags)
{
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_142971270

// @f4 0x1429712c0
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1429712d0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1429712d0

// @f4 0x142971310
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_142971320 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142971320

// @f4 0x142971370
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_142971380 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_142971380

// @f4 0x1429713c0
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1429713d0 {
// Copies count entries between two paired tables: the second table follows the first seven entries.
void BSTBTreePolicy_MoveToNode(uint64_t* dest, uint32_t destIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        size_t bytes = count * sizeof(uint64_t);
        memcpy_s(dest + destIndex, bytes, source + sourceIndex, bytes);
        memcpy_s(dest + destIndex + 7, bytes, source + sourceIndex + 7, bytes);
    }
}
}   // namespace f4m_1429713d0

// @f4 0x142971440
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_142971450 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_142971450

// @f4 0x1429714a0
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::QContainsKeyImpl   bstbtree.h:347
namespace f4m_1429714b0 {
struct BTreeNode_1429714b0
{
    uint64_t keys[6];
    BTreeNode_1429714b0* children[7];
    uint32_t count;
};

struct BTreeSet_1429714b0
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode_1429714b0* root;
};
bool BSTBTreePolicy_QContainsKeyImpl(BTreeSet_1429714b0* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode_1429714b0* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == key)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1429714b0

// @f4 0x142971590
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_1429715a0 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_1429715a0

// @f4 0x142971700
// BSTBTreePolicy<Json::Value *,Json::Value *,BSTScrapSet<Json::Value *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_142971710 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_142971710
