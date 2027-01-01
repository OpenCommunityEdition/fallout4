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

// @f4 0x14148bac0
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::operator*   deque:603
namespace f4m_14148bad0 {
// A table of buckets whose count is a power of two.
struct BucketTable {
    uint64_t unk00;
    void** buckets;
    size_t count;
};

// Refers to a table through its owner and carries the hash to look up.
struct BucketCursor {
    void* std_Deque_iterator_op_times() const throw();

    BucketTable** owner;
    uint64_t unk08;
    size_t hash;
};

// The bucket the hash falls into.
void* BucketCursor::std_Deque_iterator_op_times() const throw()
{
    BucketTable* table = !owner ? 0 : *owner;
    return table->buckets[(table->count - 1) & hash];
}
}   // namespace f4m_14148bad0

// @f4 0x14148bb00
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::operator*   deque:603
namespace f4m_14148bb10 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// A table of buckets whose count is a power of two.
struct BucketTable {
    uint64_t unk00;
    void** buckets;
    size_t count;
};

// Refers to a table through its owner and carries the hash to look up.
struct BucketCursor {
    void* std_Deque_iterator_op_times_2() const throw();

    BucketTable** owner;
    uint64_t unk08;
    size_t hash;
};

// The bucket the hash falls into.
void* BucketCursor::std_Deque_iterator_op_times_2() const throw()
{
    BucketTable* table = !owner ? 0 : *owner;
    return table->buckets[(table->count - 1) & hash];
}
}   // namespace f4m_14148bb10

// @f4 0x14148bb40
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >::operator*   xtree:231
namespace f4m_14148bb50 {
struct Target_14148bb50
{
    uint8_t unk00[0x20];
    uint8_t member; // 0x20
};

struct Object_14148bb50
{
    uint8_t* std_Tree_const_iterator_op_times() const;

    Target_14148bb50* target; // 0x00
};

// The address of the target's member at 0x20.
uint8_t* Object_14148bb50::std_Tree_const_iterator_op_times() const
{
    return &target->member;
}
}   // namespace f4m_14148bb50

// @f4 0x14148bb50
// std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >::operator*   xtree:401
namespace f4m_14148bb60 {
struct Target_14148bb60
{
    uint8_t unk00[0x20];
    uint8_t member; // 0x20
};

struct Object_14148bb60
{
    uint8_t* std_Tree_iterator_op_times() const;

    Target_14148bb60* target; // 0x00
};

// The address of the target's member at 0x20.
uint8_t* Object_14148bb60::std_Tree_iterator_op_times() const
{
    return &target->member;
}
}   // namespace f4m_14148bb60

// @f4 0x14148bb60
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > >,std::_Iterator_base0>::operator*   xtree:49
namespace f4m_14148bb70 {
struct Target_14148bb70
{
    uint8_t unk00[0x20];
    uint8_t member; // 0x20
};

struct Object_14148bb70
{
    uint8_t* std_Tree_unchecked_const_iterator_op_times() const;

    Target_14148bb70* target; // 0x00
};

// The address of the target's member at 0x20.
uint8_t* Object_14148bb70::std_Tree_unchecked_const_iterator_op_times() const
{
    return &target->member;
}
}   // namespace f4m_14148bb70

// @f4 0x14148bb70
// std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Json::PathArgument const *> > >::operator*   vector:65
namespace f4m_14148bb80 {
__int64 std_Vector_const_iterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14148bb80

// @f4 0x14148bb80
// std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::operator*   vector:65
namespace f4m_14148bb90 {
__int64 std_Vector_const_iterator_op_times_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14148bb90

// @f4 0x14148bb90
// std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Json::PathArgument> > >::operator*   vector:65
namespace f4m_14148bba0 {
__int64 std_Vector_const_iterator_op_times_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14148bba0

// @f4 0x14148bba0
// std::_Vector_iterator<std::_Vector_val<std::_Simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::operator*   vector:323
namespace f4m_14148bbb0 {
__int64 std_Vector_iterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14148bbb0

// @f4 0x14148bbb0
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::operator++   deque:354
namespace f4m_14148bbc0 {
struct Object_14148bbc0
{
    Object_14148bbc0& std_Deque_const_iterator_op_increment();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Increments the count and returns the object.
Object_14148bbc0& Object_14148bbc0::std_Deque_const_iterator_op_increment()
{
    ++count;
    return *this;
}
}   // namespace f4m_14148bbc0

// @f4 0x14148bbc0
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::operator++   deque:354
namespace f4m_14148bbd0 {
struct Object_14148bbd0
{
    Object_14148bbd0& std_Deque_const_iterator_op_increment_2();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Increments the count and returns the object.
Object_14148bbd0& Object_14148bbd0::std_Deque_const_iterator_op_increment_2()
{
    ++count;
    return *this;
}
}   // namespace f4m_14148bbd0

// @f4 0x14148bbd0
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::operator++   deque:613
namespace f4m_14148bbe0 {
struct Object_14148bbe0
{
    Object_14148bbe0& std_Deque_iterator_op_increment();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Increments the count and returns the object.
Object_14148bbe0& Object_14148bbe0::std_Deque_iterator_op_increment()
{
    ++count;
    return *this;
}
}   // namespace f4m_14148bbe0

// @f4 0x14148bbe0
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::operator++   deque:613
namespace f4m_14148bbf0 {
struct Object_14148bbf0
{
    Object_14148bbf0& std_Deque_iterator_op_increment_2();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Increments the count and returns the object.
Object_14148bbf0& Object_14148bbf0::std_Deque_iterator_op_increment_2()
{
    ++count;
    return *this;
}
}   // namespace f4m_14148bbf0

// @f4 0x14148bbf0
// std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > >::operator++   xstring:102
namespace f4m_14148bc00 {
// src: REASONED increments a 64-bit counter and returns its address.
uint64_t* IncrementAndReturnCounter(uint64_t* counter) {
    ++*counter;
    return counter;
}
}   // namespace f4m_14148bc00

// @f4 0x14148bc00
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >::operator++   xtree:276
namespace f4m_14148bc10 {
struct TreeNode
{
    TreeNode* Left;                         // +0x00
    TreeNode* Parent;                       // +0x08
    TreeNode* Right;                        // +0x10
    unsigned char Color;                    // +0x18
    unsigned char Isnil;                    // +0x19
};

class TreeConstIterator
{
public:
    ~TreeConstIterator() {}

    TreeConstIterator operator++(int)
    {
        TreeConstIterator result = *this;

        if (!Ptr->Isnil)
        {
            if (!Ptr->Right->Isnil)
            {
                TreeNode* pNode = Ptr->Right;
                while (!pNode->Left->Isnil)
                    pNode = pNode->Left;
                Ptr = pNode;
            }
            else
            {
                TreeNode* pParent = Ptr->Parent;
                while (!pParent->Isnil && Ptr == pParent->Right)
                {
                    Ptr = pParent;
                    pParent = pParent->Parent;
                }
                Ptr = pParent;
            }
        }

        return result;
    }

    TreeNode* Ptr;                          // +0x00
};

TreeConstIterator (TreeConstIterator::*g_pfnPostIncrement)(int) = &TreeConstIterator::operator++;
}   // namespace f4m_14148bc10

// @f4 0x14148bc60
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >::operator++   xtree:256
namespace f4m_14148bc70 {
// Red-black tree node as laid out by the standard library map/set.
struct TreeNode
{
    TreeNode* left;    // 00
    TreeNode* parent;  // 08
    TreeNode* right;   // 10
    char color;        // 18
    char isNil;        // 19
};

struct TreeIterator_14148bc70
{
    TreeNode* node;  // 00
};

// Advances a map/set iterator to the next node in order (operator++).
TreeIterator_14148bc70* std_Tree_const_iterator_op_increment(TreeIterator_14148bc70* it)
{
    if (it->node->isNil)
    {
    }
    else if (!it->node->right->isNil)
    {
        TreeNode* n = it->node->right;
        while (!n->left->isNil)
            n = n->left;
        it->node = n;
    }
    else
    {
        TreeNode* p;
        while (!(p = it->node->parent)->isNil && it->node == p->right)
            it->node = p;
        it->node = p;
    }
    return it;
}
}   // namespace f4m_14148bc70

// @f4 0x14148bcc0
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::operator++   xtree:276
namespace f4m_14148bcd0 {
typedef std::map<uint32_t, void*> HandleMap;

// Iterator of a std::map<uint32_t, void*>; the member below is its post-increment (VS2012 <xtree>).
struct HandleMapIterator : HandleMap::iterator
{
    HandleMap::iterator std_Tree_const_iterator_op_increment_2(int);
};

// operator++(int): returns the current position and moves to the in-order successor.
HandleMap::iterator HandleMapIterator::std_Tree_const_iterator_op_increment_2(int)
{
    HandleMap::iterator previous = *this;
    ++*this;
    return previous;
}
}   // namespace f4m_14148bcd0

// @f4 0x14148bd20
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::operator++   xtree:256
namespace f4m_14148bd30 {
// Red-black tree node as laid out by the standard library map/set.
struct TreeNode
{
    TreeNode* left;    // 00
    TreeNode* parent;  // 08
    TreeNode* right;   // 10
    char color;        // 18
    char isNil;        // 19
};

struct TreeIterator_14148bd30
{
    TreeNode* node;  // 00
};

// Advances a map/set iterator to the next node in order (operator++).
TreeIterator_14148bd30* std_Tree_const_iterator_op_increment_3(TreeIterator_14148bd30* it)
{
    if (it->node->isNil)
    {
    }
    else if (!it->node->right->isNil)
    {
        TreeNode* n = it->node->right;
        while (!n->left->isNil)
            n = n->left;
        it->node = n;
    }
    else
    {
        TreeNode* p;
        while (!(p = it->node->parent)->isNil && it->node == p->right)
            it->node = p;
        it->node = p;
    }
    return it;
}
}   // namespace f4m_14148bd30

// @f4 0x14148bd80
// std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >::operator++   xtree:411
namespace f4m_14148bd90 {
// Red-black tree iterator pre-increment (std::_Tree iterator layout)

struct TreeNode
{
    TreeNode* left;    // 00
    TreeNode* parent;  // 08
    TreeNode* right;   // 10
    uint8_t   color;   // 18
    uint8_t   isNil;   // 19
};

struct TreeIterator
{
    TreeNode* ptr;

    TreeIterator& std_Tree_iterator_op_increment();
};

TreeIterator& TreeIterator::std_Tree_iterator_op_increment()
{
    if (ptr->isNil)
    {
    }
    else if (!ptr->right->isNil)
    {
        TreeNode* node = ptr->right;
        while (!node->left->isNil)
            node = node->left;
        ptr = node;
    }
    else
    {
        TreeNode* parentNode;
        while (!(parentNode = ptr->parent)->isNil && ptr == parentNode->right)
            ptr = parentNode;
        ptr = parentNode;
    }
    return *this;
}
}   // namespace f4m_14148bd90

// @f4 0x14148bde0
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > >,std::_Iterator_base0>::operator++   xtree:59
namespace f4m_14148bdf0 {
struct TreeNode_14148bdf0
{
    TreeNode_14148bdf0* left;       // 0x00
    TreeNode_14148bdf0* parent;     // 0x08
    TreeNode_14148bdf0* right;      // 0x10
    char pad18;
    char isnil;                     // 0x19
};

static inline TreeNode_14148bdf0* Min(TreeNode_14148bdf0* node)
{
    while (!node->left->isnil)
        node = node->left;
    return node;
}

struct TreeIterator_14148bdf0
{
    TreeNode_14148bdf0* ptr;

    TreeIterator_14148bdf0* std_Tree_unchecked_const_iterator_op_increment();
};

TreeIterator_14148bdf0* TreeIterator_14148bdf0::std_Tree_unchecked_const_iterator_op_increment()
{
    if (!ptr->isnil)
    {
        if (!ptr->right->isnil)
        {
            ptr = Min(ptr->right);
        }
        else
        {
            TreeNode_14148bdf0* node;
            while (!(node = ptr->parent)->isnil && ptr == node->right)
                ptr = node;
            ptr = node;
        }
    }
    return this;
}
}   // namespace f4m_14148bdf0

// @f4 0x14148be40
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,std::_Iterator_base0>::operator++   xtree:59
namespace f4m_14148be50 {
// Stand-in tree node: three child links at 0x00/0x08/0x10 and a flag byte at 0x19.
struct RebalanceNode {
    RebalanceNode* child0;
    RebalanceNode* child1;
    RebalanceNode* child2;
    uint8_t unk18;
    uint8_t flag;
    uint8_t unk1A[6];
};

// src: reasoned name — relinks a node's child link after a tree rebalance.
RebalanceNode* std_Tree_unchecked_const_iterator_op_increment_2(RebalanceNode* self) {
    RebalanceNode* p = self->child0;
    if (p->flag == 0) {
        RebalanceNode* q = p->child2;
        if (q->flag == 0) {
            RebalanceNode* r = q->child0;
            RebalanceNode* prev = q;
            while (r->flag == 0) {
                prev = r;
                r = r->child0;
            }
            self->child0 = prev;
            return self;
        }
        RebalanceNode* n = p->child1;
        if (n->flag == 0) {
            do {
                if (self->child0 != n->child2) break;
                self->child0 = n;
                n = n->child1;
            } while (n->flag == 0);
        }
        self->child0 = n;
    }
    return self;
}
}   // namespace f4m_14148be50

// @f4 0x14148bea0
// std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::operator++   vector:95
namespace f4m_14148beb0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* std_Vector_const_iterator_op_increment(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace f4m_14148beb0

// @f4 0x14148beb0
// std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Json::PathArgument> > >::operator++   vector:95
namespace f4m_14148bec0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* std_Vector_const_iterator_op_increment_2(Obj* self) { self->m_value += 0x28; return self; }
}   // namespace f4m_14148bec0

// @f4 0x14148bec0
// std::_Vector_iterator<std::_Vector_val<std::_Simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::operator++   vector:333
namespace f4m_14148bed0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* std_Vector_iterator_op_increment(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace f4m_14148bed0

// @f4 0x14148bed0
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::operator--   deque:383
namespace f4m_14148bee0 {
struct Object_14148bee0
{
    Object_14148bee0& std_Deque_const_iterator_op_decrement();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Decrements the count and returns the object.
Object_14148bee0& Object_14148bee0::std_Deque_const_iterator_op_decrement()
{
    --count;
    return *this;
}
}   // namespace f4m_14148bee0

// @f4 0x14148bee0
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::operator--   deque:383
namespace f4m_14148bef0 {
struct Object_14148bef0
{
    Object_14148bef0& std_Deque_const_iterator_op_decrement_2();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Decrements the count and returns the object.
Object_14148bef0& Object_14148bef0::std_Deque_const_iterator_op_decrement_2()
{
    --count;
    return *this;
}
}   // namespace f4m_14148bef0

// @f4 0x14148bef0
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::operator--   deque:626
namespace f4m_14148bf00 {
struct Object_14148bf00
{
    Object_14148bf00& std_Deque_iterator_op_decrement();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Decrements the count and returns the object.
Object_14148bf00& Object_14148bf00::std_Deque_iterator_op_decrement()
{
    --count;
    return *this;
}
}   // namespace f4m_14148bf00

// @f4 0x14148bf00
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::operator--   deque:626
namespace f4m_14148bf10 {
struct Object_14148bf10
{
    Object_14148bf10& std_Deque_iterator_op_decrement_2();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Decrements the count and returns the object.
Object_14148bf10& Object_14148bf10::std_Deque_iterator_op_decrement_2()
{
    --count;
    return *this;
}
}   // namespace f4m_14148bf10

// @f4 0x14148bf10
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >::operator--   xtree:283
namespace f4m_14148bf20 {
void std_Tree_unchecked_const_iterator_op_decrement(void* apThis);

void* std_Tree_const_iterator_op_decrement(void* apThis)
{
	std_Tree_unchecked_const_iterator_op_decrement(apThis);
	return apThis;
}
}   // namespace f4m_14148bf20

// @f4 0x14148bf30
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >::operator--   xtree:283
namespace f4m_14148bf40 {
void std_Tree_unchecked_const_iterator_op_decrement_2(void* apThis);

void* std_Tree_const_iterator_op_decrement_2(void* apThis)
{
	std_Tree_unchecked_const_iterator_op_decrement_2(apThis);
	return apThis;
}
}   // namespace f4m_14148bf40

// @f4 0x14148bf50
// std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >::operator--   xtree:424
namespace f4m_14148bf60 {
void std_Tree_unchecked_const_iterator_op_decrement(void* apThis);

void* std_Tree_iterator_op_decrement(void* apThis)
{
	std_Tree_unchecked_const_iterator_op_decrement(apThis);
	return apThis;
}
}   // namespace f4m_14148bf60

// @f4 0x14148bf70
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > >,std::_Iterator_base0>::operator--   xtree:84
namespace f4m_14148bf80 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode_14148bf80 {
    TreeNode_14148bf80* left;
    TreeNode_14148bf80* parent;
    TreeNode_14148bf80* right;
    char color;
    char isNil;
};

struct TreeIterator_14148bf80 {
    TreeNode_14148bf80* ptr;

    TreeIterator_14148bf80& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator_14148bf80& TreeIterator_14148bf80::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode_14148bf80* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode_14148bf80* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace f4m_14148bf80
