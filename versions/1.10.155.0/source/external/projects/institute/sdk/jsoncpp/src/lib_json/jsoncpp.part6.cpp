#include "f4_common.h"
#include <string.h>
#include <string>
#include <map>
#include <algorithm>
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include <exception>
#include <new>

// @f4 0x14148c2d0
// Json::Value::CZString::operator<   jsoncpp.cpp:2658
namespace f4m_14148c2e0 {
struct StringKey_14148c2e0
{
    const char* data;       // 0x00
    uint32_t pad08;
    uint32_t lengthAndFlags;
};

struct StringKey2_14148c2e0
{
    const char* data;       // 0x00
    uint32_t lengthAndFlags;    // 0x08
};

template <class T>
static const T& Min_14148c2e0(const T& a, const T& b)
{
    return b < a ? b : a;
}

bool Value_CZString_op_less(const StringKey2_14148c2e0* lhs, const StringKey2_14148c2e0* rhs)
{
    if (!lhs->data)
        return lhs->lengthAndFlags < rhs->lengthAndFlags;
    uint32_t a = lhs->lengthAndFlags >> 2;
    uint32_t b = rhs->lengthAndFlags >> 2;
    int cmp = memcmp(lhs->data, rhs->data, Min_14148c2e0(a, b));
    if (cmp < 0)
        return true;
    if (cmp > 0)
        return false;
    return a < b;
}
}   // namespace f4m_14148c2e0

// @f4 0x14148c370
// Json::Value::operator<   jsoncpp.cpp:2887
namespace f4m_14148c380 {
// src: PC_PDB_2019 0x14148c380
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator<)

extern wchar_t DAT_142db8898[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
    bool operator==(const CZString& other) const;
    unsigned int index() const { return index_; }
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  unsigned int size() const;
  bool operator==(const Value& other) const;
  bool operator<(const Value& other) const;
private:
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
extern wchar_t DAT_142db8ee8[];
inline static void decodePrefixedString(bool isPrefixed, char const* prefixed, unsigned* length, char const** value) {
  if (!isPrefixed) {
    *length = unsigned(strlen(prefixed));
    *value = prefixed;
  } else {
    *length = *reinterpret_cast<unsigned const*>(prefixed);
    *value = prefixed + sizeof(unsigned);
  }
}
bool Value::operator<(const Value& other) const {
  int typeDelta = type_ - other.type_;
  if (typeDelta)
    return typeDelta < 0 ? true : false;
  switch (type_) {
  case nullValue:
    return false;
  case intValue:
    return value_.int_ < other.value_.int_;
  case uintValue:
    return value_.uint_ < other.value_.uint_;
  case realValue:
    return value_.real_ < other.value_.real_;
  case booleanValue:
    return value_.bool_ < other.value_.bool_;
  case stringValue:
  {
    if ((value_.string_ == 0) || (other.value_.string_ == 0)) {
      if (other.value_.string_) return true;
      else return false;
    }
    unsigned this_len;
    unsigned other_len;
    char const* this_str;
    char const* other_str;
    decodePrefixedString(this->allocated_, this->value_.string_, &this_len, &this_str);
    decodePrefixedString(other.allocated_, other.value_.string_, &other_len, &other_str);
    unsigned min_len = std::min(this_len, other_len);
    int comp = memcmp(this_str, other_str, min_len);
    if (comp < 0) return true;
    if (comp > 0) return false;
    return (this_len < other_len);
  }
  case arrayValue:
  case objectValue: {
    int delta = int(value_.map_->size() - other.value_.map_->size());
    if (delta)
      return delta < 0;
    return (*value_.map_) < (*other.value_.map_);
  }
  default:
    if (!(false)) imp_wassert(DAT_142db8ee8, DAT_142db8898, 2928);
  }
  return false;
}
}
}   // namespace f4m_14148c380

// @f4 0x14148c540
// Json::Value::operator<=   jsoncpp.cpp:2933
namespace f4m_14148c550 {
uint8_t Json_Value_op_less(void*, void*);

bool Json_Value_op_at_most(void* object, void* object2)
{
    return Json_Value_op_less(object2, object) == 0;
}
}   // namespace f4m_14148c550

// @f4 0x14148c570
// Json::Value::operator>=   jsoncpp.cpp:2935
namespace f4m_14148c580 {
unsigned char Json_Value_op_less();

bool Json_Value_op_at_least()
{
    unsigned char result = Json_Value_op_less();
    return result == 0;
}
}   // namespace f4m_14148c580

// @f4 0x14148c6c4
// ??_E?$basic_ostringstream@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@$4PPPPPPPM@A@EAAPEAXI@Z
namespace f4m_14148c6d4 {
void std_basic_ostringstream_scalar_deleting_destructor(void* p);

void FUN_14148c6c4(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    std_basic_ostringstream_scalar_deleting_destructor((uint8_t*)p - offset);
}
}   // namespace f4m_14148c6d4

// @f4 0x14148c6d0
// Json::Value::CommentInfo::`vector deleting destructor'
namespace f4m_14148c6e0 {
// src: reasoned name from the owned buffer released during destruction
struct AlignedBuffer {
    void* data;
};

// src: reasoned name from the element count before an array allocation
struct ArrayAllocationHeader {
    size_t elementCount;
};

void FreeDefaultAlignedAllocation(void* allocation);
void op_delete_array(void* allocation);
void Value_CommentInfo_dtor(AlignedBuffer* buffer);
void eh_vector_destructor_iterator(AlignedBuffer* buffers, size_t stride, unsigned int count,
                  void (*destroy)(AlignedBuffer*));

// src: reasoned name from the scalar and array deletion flags
void* DeleteAlignedBuffer(AlignedBuffer* buffer, unsigned int flags)
{
    const unsigned int freeStorage = 1;
    const unsigned int destroyArray = 2;

    if (flags & destroyArray) {
        ArrayAllocationHeader* header = reinterpret_cast<ArrayAllocationHeader*>(buffer) - 1;
        eh_vector_destructor_iterator(buffer, sizeof(*buffer), static_cast<unsigned int>(header->elementCount),
                      Value_CommentInfo_dtor);
        if (flags & freeStorage) {
            op_delete_array(header);
        }
        return header;
    }

    if (buffer->data) {
        free(buffer->data);
    }
    if (flags & freeStorage) {
        FreeDefaultAlignedAllocation(buffer);
    }
    return buffer;
}
}   // namespace f4m_14148c6e0

// @f4 0x14148c7e0
// std::map<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> > >::`scalar deleting destructor'
namespace f4m_14148c7f0 {
void std_Tree_erase(uint64_t, uint64_t, uint64_t, uint64_t);
void op_delete(uint64_t);

uint64_t * std_map_scalar_deleting_destructor(uint64_t *argument1,uint32_t argument2)



{

  uint8_t auStackX_8 [8];

  

  std_Tree_erase((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(*(uint64_t *)*argument1),(uint64_t)((uint64_t *)*argument1));

  op_delete((uint64_t)(*argument1));

  if ((argument2 & 1) != 0) {

    op_delete((uint64_t)(argument1));

  }

  return argument1;

}
}   // namespace f4m_14148c7f0

// @f4 0x14148c830
// std::pair<Json::Value::CZString const ,Json::Value>::`scalar deleting destructor'
namespace f4m_14148c840 {
extern "C" __declspec(dllimport) void __cdecl free(void*);
void FreeDefaultAlignedAllocation(void*);

namespace Json
{
class Value
{
public:
    ~Value() throw(...);
    class CZString
    {
    public:
        char const* cstr_;
        unsigned int index_;
        ~CZString() throw(...)
        {
            if (cstr_ != 0 && (index_ & 3) == 1)
                free(const_cast<char*>(cstr_));
        }
    };
};
}

struct PairObject
{
    Json::Value::CZString first_;
    Json::Value second_;
};

void* std_pair_scalar_deleting_destructor(PairObject* self, unsigned int flags)
{
    self->~PairObject();
    if ((flags & 1) != 0)
        FreeDefaultAlignedAllocation(self);
    return self;
}
}   // namespace f4m_14148c840

// @f4 0x14148c890
// Json::BuiltStyledStreamWriter::`scalar deleting destructor'
namespace f4m_14148c8a0 {
void Json_BuiltStyledStreamWriter_dtor(void* object, uint32_t flags);
void FreeDefaultAlignedAllocation(void* block);

void* Json_BuiltStyledStreamWriter_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Json_BuiltStyledStreamWriter_dtor(object, flags);
    if (flags & 1)
        FreeDefaultAlignedAllocation(object);
    return object;
}
}   // namespace f4m_14148c8a0

// @f4 0x14148c8c0
// Json::CharReader::`scalar deleting destructor'
namespace f4m_14148c8d0 {
// Json::CharReader's scalar deleting destructor re-installs the vftable and,
// when the deleting flag is set, releases the object through the game's
// aligned allocator.
// src: RTTI

void op_delete(void* p);

namespace Json {

class CharReader {
public:
    virtual ~CharReader() {}

    static void operator delete(void* p) { op_delete(p); }
};

}  // namespace Json

Json::CharReader g_reader;
}   // namespace f4m_14148c8d0

// @f4 0x14148c9a0
// Json::Exception::`scalar deleting destructor'
namespace f4m_14148c9b0 {
void op_delete(void* allocation) throw();

template <class T>
struct GameAllocator : std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef GameAllocator<U> other;
    };

    void deallocate(T* allocation, size_t) throw()
    {
        op_delete(allocation);
    }
};

namespace Json
{
    class Exception : public std::exception
    {
    public:
        virtual ~Exception() throw() {}
        Exception* Json_Exception_scalar_deleting_destructor(uint32_t flags);

    private:
        std::basic_string<char, std::char_traits<char>, GameAllocator<char> > message;
    };

    Exception* Exception::Json_Exception_scalar_deleting_destructor(uint32_t flags)
    {
        this->Exception::~Exception();
        if ((flags & 1) != 0)
            op_delete(this);
        return this;
    }
}
}   // namespace f4m_14148c9b0

// @f4 0x14148ca10
// Json::CharReader::Factory::`scalar deleting destructor'
namespace f4m_14148ca20 {
extern const void* const DAT_142db8738[];
void op_delete(void* storage);

// src: RTTI JsonCharReaderFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonCharReaderFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142db8738;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14148ca20

// @f4 0x14148ca40
// Json::StreamWriter::Factory::`scalar deleting destructor'
namespace f4m_14148ca50 {
extern const void* const DAT_142db8780[];
void op_delete(void* storage);

// src: RTTI JsonStreamWriterFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonStreamWriterFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142db8780;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14148ca50

// @f4 0x14148cae0
// Json::OurCharReader::`scalar deleting destructor'
namespace f4m_14148caf0 {
extern "C" void Json_OurReader_dtor(void* self);
extern "C" void op_delete(void* ptr);
extern "C" void* DAT_142db8750;

struct Json_CharReader_14148caf0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Json_CharReader_14148caf0* Json_OurCharReader_scalar_deleting_destructor(Json_CharReader_14148caf0* self, uint32_t flags)
{
    Json_OurReader_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    self->vtable = &DAT_142db8750;
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_14148caf0

// @f4 0x14148cb70
// Json::RuntimeError::`scalar deleting destructor'
namespace f4m_14148cb80 {
void op_delete(void* memory) throw();

template <class Character>
struct MessageAllocator : std::allocator<Character>
{
    template <class Other>
    struct rebind { typedef MessageAllocator<Other> other; };

    void deallocate(Character* memory, size_t) throw()
    {
        op_delete(memory);
    }
};

namespace Json
{
class Exception : public std::exception
{
public:
    ~Exception() throw();
    Exception* Json_RuntimeError_scalar_deleting_destructor(uint32_t flags);

private:
    std::basic_string<char, std::char_traits<char>, MessageAllocator<char> > message;
};

__forceinline Exception::~Exception() throw()
{

}

Exception* Exception::Json_RuntimeError_scalar_deleting_destructor(uint32_t flags)
{
    this->Exception::~Exception();
    if (flags & 1)
        op_delete(this);
    return this;
}
}
}   // namespace f4m_14148cb80

// @f4 0x14148cbe0
// Json::StreamWriter::`scalar deleting destructor'
namespace f4m_14148cbf0 {
extern const void* const DAT_142db8798[];
void op_delete(void* storage);

// src: RTTI JsonStreamWriter; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonStreamWriter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142db8798;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14148cbf0

// @f4 0x14148cd10
// Json::StyledWriter::`scalar deleting destructor'
namespace f4m_14148cd20 {
void Json_StyledWriter_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Json_StyledWriter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Json_StyledWriter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14148cd20

// @f4 0x14148cd40
// Json::Writer::`scalar deleting destructor'
namespace f4m_14148cd50 {
extern const void* const DAT_142db87c8[];
void op_delete(void* storage);

// src: RTTI JsonWriter; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonWriter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142db87c8;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14148cd50

// @f4 0x14148cd70
// Json::IsIntegral   jsoncpp.cpp:3599
namespace f4m_14148cd80 {
extern "C" __declspec(dllimport) double __cdecl modf(double value, double* integer);

// src: CRT import (modf); true when the value has no fractional part. Name unknown.
bool Json_IsIntegral(double value)
{
    double integer;
    return modf(value, &integer) == 0.0;
}
}   // namespace f4m_14148cd80
