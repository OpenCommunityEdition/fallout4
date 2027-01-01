#include "f4_common.h"
#include <string>
#include <vector>

// @f4 0x1414a2400
// Json::valueToString   jsoncpp.cpp:4034
namespace f4m_1414a2410 {
void Json_valueToString(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 Json_valueToString_2(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Json_valueToString(auiArg0, (int)((unsigned int)auiArg1), auiArg2, auiArg3, 0);
	return auiArg0;
}
}   // namespace f4m_1414a2410

// @f4 0x1414a2430
// Json::valueToString   jsoncpp.cpp:4038
namespace f4m_1414a2440 {
struct Object1414a2440 {
    Object1414a2440* Json_valueToString_3(uint32_t value, void* c, void* d);
};
void Json_valueToString_4(Object1414a2440* object, uint64_t value, void* c, void* d, uint32_t e);

Object1414a2440* Object1414a2440::Json_valueToString_3(uint32_t value, void* c, void* d)
{
    Json_valueToString_4(this, value, c, d, 0);
    return this;
}
}   // namespace f4m_1414a2440

// @f4 0x1414a2730
// Json::valueToString   jsoncpp.cpp:4081
namespace f4m_1414a2740 {
// src: PC_PDB_2019 0x1414a2740
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (valueToString(bool))

namespace Json {
std::string valueToString(bool value) { return value ? "true" : "false"; }
}
}   // namespace f4m_1414a2740

// @f4 0x1414a2790
// Json::Exception::what   jsoncpp.cpp:2556
namespace f4m_1414a27a0 {
struct StandInStruct {
    uint8_t pad0[0x18];
    void* field18;
    uint8_t pad20[0x10];
    uint64_t field30;
};

void* Json_Exception_what(StandInStruct* obj)
{
    void* result = reinterpret_cast<void*>(&obj->field18);
    if (obj->field30 >= 0x10) {
        result = *reinterpret_cast<void**>(result);
    }
    return result;
}
}   // namespace f4m_1414a27a0

// @f4 0x1414a27a0
// Json::BuiltStyledStreamWriter::write   jsoncpp.cpp:4784
namespace f4m_1414a27b0 {
struct Object;

struct Member28_Object
{
	char data[0x38];
};

struct Memberb8_Object
{
	char data[0x20];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x18];
	Member28_Object k28;
	unsigned __int64 u60;
	char pad68[0x50];
	Memberb8_Object kb8;
	unsigned char ud8;
};

extern char DAT_142c4bb83[];
void std_basic_string_assign(void*, void*, unsigned int);
void Json_BuiltStyledStreamWriter_writeCommentBeforeValue(Object*, unsigned __int64);
unsigned __int64 std_op_shift_left(unsigned __int64, unsigned char);
void std_op_shift_left_2(unsigned __int64, void*);
void Json_BuiltStyledStreamWriter_writeValue(Object*, unsigned __int64);
void Json_BuiltStyledStreamWriter_writeCommentAfterValueOnSameLine(Object*, unsigned __int64);

unsigned int Json_BuiltStyledStreamWriter_write(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->ud8 = apThis->ud8 & 0xfe;
	apThis->ud8 = apThis->ud8 | 2;
	apThis->u8 = auiArg2;
	std_basic_string_assign(&apThis->k28, DAT_142c4bb83, 0);
	Json_BuiltStyledStreamWriter_writeCommentBeforeValue(apThis, auiArg1);
	if (!(apThis->ud8 & 2))
	{
	if (apThis->u60)
	{
	unsigned __int64 r2 = std_op_shift_left(apThis->u8, 0xa);
	std_op_shift_left_2(r2, &apThis->k28);
	}
	}
	apThis->ud8 = apThis->ud8 | 2;
	Json_BuiltStyledStreamWriter_writeValue(apThis, auiArg1);
	Json_BuiltStyledStreamWriter_writeCommentAfterValueOnSameLine(apThis, auiArg1);
	std_op_shift_left_2(apThis->u8, &apThis->kb8);
	apThis->u8 = 0;
	return 0;
}
}   // namespace f4m_1414a27b0

// @f4 0x1414a2860
// Json::FastWriter::write   jsoncpp.cpp:4240
namespace f4m_1414a2870 {
struct String_1414a2870
{
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_assign(String_1414a2870* self, const char* s, uint64_t n, uint64_t extra, int zero);
void std_basic_string_assign_2(String_1414a2870* self, const String_1414a2870* src, uint64_t pos, uint64_t n);
void std_basic_string_append(String_1414a2870* self, const char* s, int flag);

class FastWriter_1414a2870
{
public:
    virtual void v00();
    virtual String_1414a2870* Json_FastWriter_write(String_1414a2870* result, void* root, uint64_t extra);   // slot 1

    void Json_FastWriter_writeValue(void* root);

    String_1414a2870 document;      // 0x08
    char pad28[2];
    bool omitEndingLineFeed;        // 0x2a
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c55330[];

String_1414a2870* FastWriter_1414a2870::Json_FastWriter_write(String_1414a2870* result, void* root, uint64_t extra)
{
    std_basic_string_assign(&document, DAT_142c4bb83, 0, extra, 0);
    Json_FastWriter_writeValue(root);
    if (!omitEndingLineFeed)
        std_basic_string_append(&document, DAT_142c55330, 1);
    result->cap = 15;
    result->size = 0;
    result->buf[0] = 0;
    std_basic_string_assign_2(result, &document, 0, (uint64_t)-1);
    return result;
}
}   // namespace f4m_1414a2870

// @f4 0x1414a2900
// Json::StyledStreamWriter::write   jsoncpp.cpp:4517
namespace f4m_1414a2910 {
struct Object;

struct Member20_Object
{
	char data[0x48];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned char u68;
};

extern char DAT_142c4bb83[];
extern char DAT_142c55330[];
void std_basic_string_assign(void*, void*, unsigned int);
void Json_StyledStreamWriter_writeCommentBeforeValue(Object*, unsigned __int64);
unsigned __int64 std_op_shift_left(unsigned __int64, unsigned char);
void std_op_shift_left_2(unsigned __int64, void*);
void Json_StyledStreamWriter_writeValue(Object*, unsigned __int64);
void Json_StyledStreamWriter_writeCommentAfterValueOnSameLine(Object*, unsigned __int64);
unsigned __int64 std_op_shift_left_3(unsigned __int64, void*);

void Json_StyledStreamWriter_write(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u68 = apThis->u68 & 0xfe;
	apThis->u18 = auiArg1;
	std_basic_string_assign(&apThis->k20, DAT_142c4bb83, 0);
	apThis->u68 = apThis->u68 | 2;
	Json_StyledStreamWriter_writeCommentBeforeValue(apThis, auiArg2);
	if (!(apThis->u68 & 2))
	{
	unsigned __int64 r2 = std_op_shift_left(apThis->u18, 0xa);
	std_op_shift_left_2(r2, &apThis->k20);
	}
	apThis->u68 = apThis->u68 | 2;
	Json_StyledStreamWriter_writeValue(apThis, auiArg2);
	Json_StyledStreamWriter_writeCommentAfterValueOnSameLine(apThis, auiArg2);
	unsigned __int64 r6 = std_op_shift_left_3(apThis->u18, DAT_142c55330);
	unsigned __int64 v0 = r6;
	apThis->u18 = 0;
}
}   // namespace f4m_1414a2910

// @f4 0x1414a29a0
// Json::StyledWriter::write   jsoncpp.cpp:4302
namespace f4m_1414a29b0 {
// src: PC_PDB_2019 0x1414a29b0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::write)

namespace Json {
class Value {
private:
  char opaque_[0x28];
};
class Writer {
public:
  virtual ~Writer();
};
class StyledWriter : public Writer {
public:
  std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

std::string StyledWriter::write(const Value& root) {
  document_ = "";
  addChildValues_ = false;
  indentString_ = "";
  writeCommentBeforeValue(root);
  writeValue(root);
  writeCommentAfterValueOnSameLine(root);
  document_ += "\n";
  return document_;
}
}
}   // namespace f4m_1414a29b0
