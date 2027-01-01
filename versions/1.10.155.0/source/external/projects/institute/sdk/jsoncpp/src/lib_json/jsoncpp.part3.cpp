#include "f4_common.h"
#include <sstream>
#include <stdlib.h>
#include <assert.h>
#include <string>
#include <map>
#include <algorithm>
#include <string.h>
#include <stdint.h>

// @f4 0x14148b0e0
// Json::Value::operator!=   jsoncpp.cpp:2983
namespace f4m_14148b0f0 {
unsigned char Json_Value_op_equals();

bool Json_Value_op_differs()
{
    unsigned char result = Json_Value_op_equals();
    return result == 0;
}
}   // namespace f4m_14148b0f0

// @f4 0x14148b390
// Json::Value::operator[]   jsoncpp.cpp:3322
namespace f4m_14148b3a0 {
// Json::Value::operator[](int index)
// src: PC_PDB_2019 0x14148b3a0 (CRT/lib_json/jsoncpp.cpp); body as in jsoncpp (JSON_ASSERT_MESSAGE).

namespace Json
{
    typedef unsigned int ArrayIndex;

    // src: jsoncpp (Value, reduced)
    class Value
    {
    public:
        Value& operator[](ArrayIndex index);
        Value& operator[](int index);

        union ValueHolder
        {
            int64_t int_;
            double real_;
            char* string_;
        } value_;                      // 00
        uint32_t type_ : 8;            // 08
        uint32_t allocated_ : 1;
        void* comments_;               // 10
        size_t start_;                 // 18
        size_t limit_;                 // 20
    };

    // src: PC_PDB_2019 0x14148b3a0
    Value& Value::operator[](int index)
    {
        if (!(index >= 0))
        {
            std::ostringstream oss;
            oss << "in Json::Value::operator[](int index): index cannot be negative";
#line 3325 "src\\lib_json\\jsoncpp.cpp"
            assert(false && oss.str().c_str());
            abort();
        }
        return (*this)[ArrayIndex(index)];
    }
}
}   // namespace f4m_14148b3a0

// @f4 0x14148b460
// Json::Value::operator[]   jsoncpp.cpp:3306
namespace f4m_14148b470 {
// src: PC_PDB_2019 0x14148b470
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator[](ArrayIndex))

namespace Json { class Value; }
extern const Json::Value* Json_Value_nullRef;
extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db8db0[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
char* duplicateStringValue(const char* value, size_t length);
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
    CZString(unsigned int index) : cstr_(0), index_(index) {}
    CZString(const CZString& other)
        : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                    ? duplicateStringValue(other.cstr_, other.storage_.length_)
                    : other.cstr_) {
      storage_.policy_ = (other.cstr_
                     ? (other.storage_.policy_ == noDuplication
                         ? noDuplication : duplicate)
                     : other.storage_.policy_);
      storage_.length_ = other.storage_.length_;
    }
    ~CZString() {
      if (cstr_ && storage_.policy_ == duplicate)
        free(const_cast<char*>(cstr_));
    }
    bool operator<(const CZString& other) const {
      if (!cstr_) return index_ < other.index_;
      unsigned this_len = this->storage_.length_;
      unsigned other_len = other.storage_.length_;
      unsigned min_len = std::min(this_len, other_len);
      int comp = memcmp(this->cstr_, other.cstr_, min_len);
      if (comp < 0) return true;
      if (comp > 0) return false;
      return (this_len < other_len);
    }
    bool operator==(const CZString& other) const {
      if (!cstr_) return index_ == other.index_;
      unsigned this_len = this->storage_.length_;
      unsigned other_len = other.storage_.length_;
      if (this_len != other_len) return false;
      int comp = memcmp(this->cstr_, other.cstr_, this_len);
      return comp == 0;
    }
  private:
    struct StringStorage {
      DuplicationPolicy policy_ : 2;
      unsigned length_ : 30;
    };
    const char* cstr_;
    union {
      unsigned int index_;
      StringStorage storage_;
    };
  };
  typedef std::map<CZString, Value> ObjectValues;
  Value(ValueType type) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case intValue:
    case uintValue:
      value_.int_ = 0;
      break;
    case realValue:
      value_.real_ = 0.0;
      break;
    case stringValue:
      value_.string_ = 0;
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    case booleanValue:
      value_.bool_ = false;
      break;
    default:
      break;
    }
  }
  Value(const Value& other);
  ~Value();
  Value& operator=(Value other);
  Value& operator[](unsigned int index);
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

Value& Value::operator[](unsigned int index) {
  if (!(type_ == nullValue || type_ == arrayValue)) {
    std::ostringstream oss;
    oss << "in Json::Value::operator[](ArrayIndex): requires arrayValue";
    imp_wassert(DAT_142db8db0, DAT_142db8898, 3309);
    abort();
  }
  if (type_ == nullValue)
    *this = Value(arrayValue);
  CZString key(index);
  ObjectValues::iterator it = value_.map_->lower_bound(key);
  if (it != value_.map_->end() && (*it).first == key)
    return (*it).second;

  ObjectValues::value_type defaultValue(key, *Json_Value_nullRef);
  it = value_.map_->insert(it, defaultValue);
  return (*it).second;
}
}
}   // namespace f4m_14148b470

// @f4 0x14148b6c0
// Json::Value::operator[]   jsoncpp.cpp:3429
namespace f4m_14148b6d0 {
extern "C" unsigned long long strlen(const char* text);

void* Json_Value_resolveReference(void* object, const char* begin, const char* end);

// src: reasoned; passes a C string to Json_Value_resolveReference as a begin/end range (inlined strlen). Name unknown.
void* Json_Value_op_at(void* object, const char* text)
{
    return Json_Value_resolveReference(object, text, text + strlen(text));
}
}   // namespace f4m_14148b6d0

// @f4 0x14148b6e0
// Json::Value::operator[]   jsoncpp.cpp:3423
namespace f4m_14148b6f0 {
extern void* Json_Value_nullRef;

void* Json_Value_find(void* object, const char* begin, const char* end);

struct Buffer
{
    const char* data;
    uint8_t unknown008[0x8];
    uint64_t size;
    uint64_t capacity;
};

void* Json_Value_op_at_2(void* object, const Buffer* buffer)
{
    uint64_t capacity = buffer->capacity;
    const char* source;
    if (capacity >= 0x10)
        source = buffer->data;
    else
        source = (const char*)buffer;
    uint64_t size = buffer->size;
    const char* begin;
    if (capacity >= 0x10)
        begin = buffer->data;
    else
        begin = (const char*)buffer;
    const char* end = source + size;
    void* result = Json_Value_find(object, begin, end);
    if (result == nullptr)
        result = Json_Value_nullRef;
    return result;
}
}   // namespace f4m_14148b6f0

// @f4 0x14148b800
// Json::Value::operator[]   jsoncpp.cpp:3329
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace f4m_14148b810 {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2 with exceptions off (JSON_USE_EXCEPTION 0), amalgamated into jsoncpp.cpp.
#define JSON_FAIL_MESSAGE(message) { std::ostringstream oss; oss << message; assert(false && oss.str().c_str()); abort(); }
#define JSON_ASSERT_MESSAGE(condition, message) if (!(condition)) { JSON_FAIL_MESSAGE(message); }

namespace Json
{
    typedef unsigned int ArrayIndex;

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    static inline void releaseStringValue(char* value) { free(value); }

    class Value
    {
    public:
        class CZString
        {
        public:
            enum DuplicationPolicy
            {
                noDuplication = 0,
                duplicate,
                duplicateOnCopy
            };

            CZString(ArrayIndex index) : cstr_(0), index_(index) {}
            CZString(const CZString& other);
            ~CZString()
            {
                if (cstr_ && storage_.policy_ == duplicate)
                    releaseStringValue(const_cast<char*>(cstr_));
            }
            CZString& operator=(CZString other);

            bool operator<(const CZString& other) const
            {
                if (!cstr_)
                    return index_ < other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                unsigned min_len = std::min(this_len, other_len);
                int comp = memcmp(this->cstr_, other.cstr_, min_len);
                if (comp < 0)
                    return true;
                if (comp > 0)
                    return false;
                return (this_len < other_len);
            }

        private:
            struct StringStorage
            {
                DuplicationPolicy policy_ : 2;
                unsigned length_ : 30;
            };

            const char* cstr_;
            union
            {
                ArrayIndex index_;
                StringStorage storage_;
            };
        };

        typedef std::map<CZString, Value> ObjectValues;

        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        Value(ValueType type = nullValue);
        Value(const Value& other);
        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        const Value& operator[](ArrayIndex index) const;

    private:
        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}

// Value::nullRef
extern const Json::Value& Json_Value_nullRef;

namespace Json
{
    // src: PC_PDB_2019 0x14148b810
    // Line numbering of the amalgamated source, which the assertion records.
#line 3330 "src\\lib_json\\jsoncpp.cpp"
    const Value& Value::operator[](ArrayIndex index) const
    {
        JSON_ASSERT_MESSAGE(type_ == nullValue || type_ == arrayValue, "in Json::Value::operator[](ArrayIndex)const: requires arrayValue");
        if (type_ == nullValue)
            return Json_Value_nullRef;
        CZString key(index);
        ObjectValues::const_iterator it = value_.map_->find(key);
        if (it == value_.map_->end())
            return Json_Value_nullRef;
        return (*it).second;
    }
}
}   // namespace f4m_14148b810
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x14148b950
// Json::Value::operator[]   jsoncpp.cpp:3417
namespace f4m_14148b960 {
extern "C" unsigned long long strlen(const char* text);

extern void* Json_Value_nullRef;

void* Json_Value_find(void* object, const char* begin, const char* end);

// src: reasoned; looks the C string up (Json_Value_find over its range), falling back to the global default. Name unknown.
void* Json_Value_op_at_3(void* object, const char* text)
{
    void* found = Json_Value_find(object, text, text + strlen(text));
    if (!found) {
        found = Json_Value_nullRef;
    }
    return found;
}
}   // namespace f4m_14148b960
