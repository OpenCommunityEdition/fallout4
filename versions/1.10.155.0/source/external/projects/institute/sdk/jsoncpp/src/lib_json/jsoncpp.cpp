#include "f4_common.h"
#include <string>
#include <stdlib.h>
#include <exception>
#include <algorithm>
#include <cstdlib>
#include <map>
#include <utility>
#include <xutility>
#include <string.h>

// @f4 0x141482880
// std::operator+<char,std::char_traits<char>,std::allocator<char> >   string:148
namespace f4m_141482890 {
// src: PC_PDB_2019 0x141482890
template std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::operator+<char, std::char_traits<char>, std::allocator<char> >(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&&, char const*);
}   // namespace f4m_141482890

// @f4 0x1414828d0
// std::operator+<char,std::char_traits<char>,std::allocator<char> >   string:128
namespace f4m_1414828e0 {
// src: PC_PDB_2019 0x1414828e0
template std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::operator+<char, std::char_traits<char>, std::allocator<char> >(char const*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&&);
}   // namespace f4m_1414828e0

// @f4 0x14148a010
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::~_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >
namespace f4m_14148a020 {
// Does nothing (an empty override or callback).
void std_Deque_const_iterator_dtor()
{
}
}   // namespace f4m_14148a020

// @f4 0x14148a020
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::~_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >
namespace f4m_14148a030 {
// Does nothing (an empty override or callback).
void std_Deque_const_iterator_dtor_2()
{
}
}   // namespace f4m_14148a030

// @f4 0x14148a030
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >::~_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >
namespace f4m_14148a040 {
// Does nothing (an empty override or callback).
void std_Deque_iterator_dtor()
{
}
}   // namespace f4m_14148a040

// @f4 0x14148a040
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::~_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >
namespace f4m_14148a050 {
// Does nothing (an empty override or callback).
void std_Deque_iterator_dtor_2()
{
}
}   // namespace f4m_14148a050

// @f4 0x14148a050
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::~_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >
namespace f4m_14148a060 {
// Does nothing (an empty override or callback).
void std_Deque_iterator_dtor_3()
{
}
}   // namespace f4m_14148a060

// @f4 0x14148a060
// std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> >::~_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> >
namespace f4m_14148a070 {
// Does nothing (an empty override or callback).
void std_Deque_val_dtor()
{
}
}   // namespace f4m_14148a070

// @f4 0x14148a070
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::~_Tree<std::_Tmap_traits<Json   xtree:1188
namespace f4m_14148a080 {
void FreeDefaultAlignedAllocation(void* block); // the engine's default free

// src: reasoned (a list node: next first)
struct Node_14148a080
{
    Node_14148a080* next;
};

// src: reasoned (a list iterator)
struct Iterator_14148a080
{
    Iterator_14148a080() {}
    Node_14148a080* node;
};

// src: reasoned (VS2012 std::list layout on the engine allocator: the head node first)
struct List_14148a080
{
    void               std_Tree_dtor();
    Iterator_14148a080 std_Tree_erase(Node_14148a080* first, Node_14148a080* last); // erase

    Node_14148a080* head; // 0x00
};

// Destructor: erases every node, then frees the head node.
void List_14148a080::std_Tree_dtor()
{
    std_Tree_erase(head->next, head);
    FreeDefaultAlignedAllocation(head);
}
}   // namespace f4m_14148a080

// @f4 0x14148a0a0
// std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::b   xtree:1188
namespace f4m_14148a0b0 {
void op_delete(void* memory);  // operator delete

// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edf0 {
    Node_14148edf0* next;  // 00
};

struct List_14148edf0 {
    Node_14148edf0* head;  // 00
};

void std_Tree_erase_2(List_14148edf0* list, void** result, Node_14148edf0* first, Node_14148edf0* last);

// src: reasoned (std::list destructor): erases [head->next, head), then frees the head node. Name unknown.
void std_Tree_dtor_2(List_14148edf0* list)
{
    {
        void* result;
        std_Tree_erase_2(list, &result, list->head->next, list->head);
    }
    op_delete(list->head);
}
}   // namespace f4m_14148a0b0

// @f4 0x14148a110
// std::_Tree_comp<0,std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::~_Tree_comp<0,std::_Tm
namespace f4m_14148a120 {
void op_delete(void*);

void std_Tree_comp_dtor(void* apArg1)
{
    op_delete(*(void**)apArg1);
}
}   // namespace f4m_14148a120

// @f4 0x14148a120
// std::_Tree_comp<0,std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator
namespace f4m_14148a130 {
void op_delete(void*);

void std_Tree_comp_dtor_2(void* apArg1)
{
    op_delete(*(void**)apArg1);
}
}   // namespace f4m_14148a130

// @f4 0x14148a130
// std::auto_ptr<Json::CharReader>::~auto_ptr<Json::CharReader>   xmemory:928
namespace f4m_14148a140 {
struct FUN_14148a140_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_14148a140_VirtualMethod(void* rdx, int32_t edx);

extern "C" void std_auto_ptr_dtor(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        FUN_14148a140_VirtualTable* vtable = *(FUN_14148a140_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace f4m_14148a140

// @f4 0x14148a150
// std::auto_ptr<Json::StreamWriter>::~auto_ptr<Json::StreamWriter>   xmemory:928
namespace f4m_14148a160 {
struct RefCounted {
  virtual ~RefCounted();
};

struct Holder {
  RefCounted *object;
};

void std_auto_ptr_dtor_2(Holder *holder) {
  RefCounted *object = holder->object;
  if (object) {
    delete object;
  }
}
}   // namespace f4m_14148a160

// @f4 0x14148a170
// std::basic_ostringstream<char,std::char_traits<char>,std::allocator<char> >::~basic_ostringstream<char,std::char_traits<char>,std::allocator<char> >   sstream:543
namespace f4m_14148a180 {
extern "C" void* DAT_142db8cc0;
extern "C" void std_basic_stringbuf_dtor(void* self);
extern "C" void* DAT_142c17680;

extern "C" void std_basic_ostringstream_dtor(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    void* vtable = *reinterpret_cast<void**>(p - 0x88);
    int offset = *reinterpret_cast<int*>(static_cast<uint8_t*>(vtable) + 4);
    *reinterpret_cast<void**>(static_cast<uint8_t*>(self) - 0x80 + offset - 8) = &DAT_142db8cc0;
    void* vtable2 = *reinterpret_cast<void**>(p - 0x88);
    int offset2 = *reinterpret_cast<int*>(static_cast<uint8_t*>(vtable2) + 4);
    *reinterpret_cast<int*>(static_cast<uint8_t*>(self) - 0x80 + offset2 - 0xc) = offset2 - 0x88;
    std_basic_stringbuf_dtor(static_cast<uint8_t*>(self) - 0x80);
    reinterpret_cast<void(*)(void*)>(DAT_142c17680)(static_cast<uint8_t*>(self) - 0x78);
}
}   // namespace f4m_14148a180

// @f4 0x14148a1c0
// std::deque<Json::OurReader::ErrorInfo,std::allocator<Json::OurReader::ErrorInfo> >::~deque<Json::OurReader::ErrorInfo,std::allocator<Json::OurReader::ErrorInfo> >   deque:1221
namespace f4m_14148a1d0 {
void std_deque_Tidy(void* container);
void op_delete(void* memory);  // operator delete

struct Container_14148a1d0 {
    void* storage;  // 00
};

// src: reasoned; clears the container (std_deque_Tidy), frees its storage and nulls it. Name unknown.
void std_deque_dtor(Container_14148a1d0* container)
{
    std_deque_Tidy(container);
    op_delete(container->storage);
    container->storage = 0;
}
}   // namespace f4m_14148a1d0

// @f4 0x14148a1f0
// std::map<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> > >::~map<Json::Value::CZString,Json::Value,std::less<Jso
namespace f4m_14148a200 {
void op_delete(void* memory);  // operator delete

// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edd0 {
    Node_14148edd0* next;  // 00
};

struct List_14148edd0 {
    Node_14148edd0* head;  // 00
};

void std_Tree_erase(List_14148edd0* list, void** result, Node_14148edd0* first, Node_14148edd0* last);

// src: reasoned (std::list destructor, a second element type): erases [head->next, head), then frees the head. Name unknown.
void std_map_dtor(List_14148edd0* list)
{
    {
        void* result;
        std_Tree_erase(list, &result, list->head->next, list->head);
    }
    op_delete(list->head);
}
}   // namespace f4m_14148a200

// @f4 0x14148a220
// std::pair<Json::Value::CZString const ,Json::Value>::~pair<Json::Value::CZString const ,Json::Value>
namespace f4m_14148a230 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


namespace Json
{
    class Value
    {
    public:
        ~Value();
    };

    class CZString
    {
    public:
        ~CZString()
        {
            if (pointer != NULL && index == 1)
                free(pointer);
        }
        void* pointer;
        uint32_t index : 2;
        uint32_t length : 30;
    };
}

struct Pair
{
    const Json::CZString first;
    Json::Value second;
};

void std_pair_dtor(Pair* object)
{
    object->~Pair();
}
}   // namespace f4m_14148a230

// @f4 0x14148a270
// std::pair<Json::Value::CZString,Json::Value>::~pair<Json::Value::CZString,Json::Value>
namespace f4m_14148a280 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


namespace Json
{
    class Value
    {
    public:
        ~Value();
    };

    class CZString
    {
    public:
        ~CZString()
        {
            if (pointer != NULL && index == 1)
                free(pointer);
        }
        void* pointer;
        uint32_t index : 2;
        uint32_t length : 30;
    };
}

struct Pair
{
    const Json::CZString first;
    Json::Value second;
};

void std_pair_dtor_2(Pair* object)
{
    object->~Pair();
}
}   // namespace f4m_14148a280

// @f4 0x14148a2c0
// std::set<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::basic_string<char,std
namespace f4m_14148a2d0 {
// addr: 0x14148a2d0
// src: reasoned name — tears down the held object and frees its storage.

struct HeldObject_14148a2d0
{
    void* m_pField00;  // +0x00
};

void std_Tree_erase_2(void** aHolder, void* aScratch, void* aField00, void* aObject);
void FreeDefaultAlignedAllocation(void* aBlock);

void std_set_dtor(HeldObject_14148a2d0** aHolder)
{
    {
        HeldObject_14148a2d0* object = *aHolder;
        void* scratch;
        std_Tree_erase_2((void**)aHolder, &scratch, object->m_pField00, object);
    }
    FreeDefaultAlignedAllocation(*aHolder);
}
}   // namespace f4m_14148a2d0

// @f4 0x14148a2f0
// std::vector<Json::PathArgument const *,std::allocator<Json::PathArgument const *> >::~vector<Json::PathArgument const *,std::allocator<Json::PathArgument const *> >   vector:899
namespace f4m_14148a300 {
extern "C" {
    void op_delete(void* param);
}

struct TargetStruct {
    void* ptr_0;
    void* ptr_8;
    void* ptr_10;
};

void std_vector_dtor(TargetStruct* self) {
    void* sub_ptr = self->ptr_0;
    if (sub_ptr != nullptr) {
        op_delete(sub_ptr);
        self->ptr_0 = nullptr;
        self->ptr_8 = nullptr;
        self->ptr_10 = nullptr;
    }
}
}   // namespace f4m_14148a300

// @f4 0x14148a320
// std::vector<Json::OurReader::StructuredError,std::allocator<Json::OurReader::StructuredError> >::~vector<Json::OurReader::StructuredError,std::allocator<Json::OurReader::StructuredError> >   vector:899
namespace f4m_14148a330 {
void std_vector_Tidy();

void std_vector_dtor_2(void)
{
    std_vector_Tidy();
    return;
}
}   // namespace f4m_14148a330

// @f4 0x14148a330
// std::vector<Json::Reader::StructuredError,std::allocator<Json::Reader::StructuredError> >::~vector<Json::Reader::StructuredError,std::allocator<Json::Reader::StructuredError> >   vector:899
namespace f4m_14148a340 {
void std_vector_Tidy_2();

void std_vector_dtor_3(void)
{
    std_vector_Tidy_2();
    return;
}
}   // namespace f4m_14148a340

// @f4 0x14148a340
// std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::~vector<std::basic_string<char   vector:899
namespace f4m_14148a350 {
void std_vector_Tidy_3();

void std_vector_dtor_4(void)
{
    std_vector_Tidy_3();
    return;
}
}   // namespace f4m_14148a350

// @f4 0x14148a350
// std::vector<Json::PathArgument,std::allocator<Json::PathArgument> >::~vector<Json::PathArgument,std::allocator<Json::PathArgument> >   vector:899
namespace f4m_14148a360 {
void std_vector_Tidy_4();

void std_vector_dtor_5(void)
{
    std_vector_Tidy_4();
    return;
}
}   // namespace f4m_14148a360

// @f4 0x14148a460
// Json::Value::CZString::~CZString   jsoncpp.cpp:2643
namespace f4m_14148a470 {
extern "C" __declspec(dllimport) void free(void* memory);

// src: reasoned layout: an owned buffer and its mode bits
struct Buffer_14148a470 {
    void* data;           // 00
    unsigned int mode : 2;  // 08
};

// src: CRT import (free); frees the buffer when it is set and its low two mode bits say 1 (owned). Name unknown.
void Value_CZString_dtor(Buffer_14148a470* buffer)
{
    if (buffer->data && buffer->mode == 1) {
        free(buffer->data);
    }
}
}   // namespace f4m_14148a470

// @f4 0x14148a480
// Json::CharReader::~CharReader   json.h:1442
namespace f4m_14148a490 {
// The destructor of Json::CharReader: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class CharReader {
public:
    virtual ~CharReader();
};
}

Json::CharReader::~CharReader()
{
}
}   // namespace f4m_14148a490

// @f4 0x14148a490
// Json::CharReaderBuilder::~CharReaderBuilder   jsoncpp.cpp:2079
namespace f4m_14148a4a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Json {

class Value
{
public:
    ~Value();
};

class CharReader
{
public:
    class Factory
    {
    public:
        virtual ~Factory() {}
    };
};

class CharReaderBuilder : public CharReader::Factory
{
public:
    virtual ~CharReaderBuilder() {}
    Value settings;
};

}

void Json_CharReaderBuilder_dtor(Json::CharReaderBuilder* object)
{
    object->CharReaderBuilder::~CharReaderBuilder();
}
}   // namespace f4m_14148a4a0

// @f4 0x14148a4d0
// Json::Value::CommentInfo::~CommentInfo   jsoncpp.cpp:2592
namespace f4m_14148a4e0 {
namespace Json {

class Value
{
public:
    struct CommentInfo
    {
        ~CommentInfo();
        char* comment_;
    };
};

Value::CommentInfo::~CommentInfo()
{
    if (comment_)
        free(comment_);
}

}
}   // namespace f4m_14148a4e0

// @f4 0x14148a4f0
// Json::OurReader::ErrorInfo::~ErrorInfo
namespace f4m_14148a500 {
void op_delete(void* memory);  // operator delete

// src: reasoned (std::string at +0x18 of the object)
struct Object_14148a500 {
    char unk00[0x18];
    union {
        char buffer[16];
        char* pointer;
    };                           // 18
    unsigned long long size;     // 28
    unsigned long long reserve;  // 30
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void OurReader_ErrorInfo_dtor(Object_14148a500* object)
{
    if (object->reserve >= 16) {
        op_delete(object->pointer);
    }
    object->reserve = 15;
    object->size = 0;
    object->buffer[0] = 0;
}
}   // namespace f4m_14148a500

// @f4 0x14148a530
// Json::Exception::~Exception   jsoncpp.cpp:2554
namespace f4m_14148a540 {
void FreeDefaultAlignedAllocation(void* block); // the engine's default free

// src: reasoned (std::string on the engine allocator: inline buffer of 16, size at +0x10, capacity at +0x18)
struct String_14148a540
{
    ~String_14148a540()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(buffer.pointer);
        capacity = 15;
        size = 0;
        buffer.local[0] = 0;
    }

    union
    {
        char  local[16];
        char* pointer;
    } buffer;
    size_t size;
    size_t capacity;
};

namespace Json
{
// src: RTTI (jsoncpp)
class Exception : public std::exception
{
public:
    virtual ~Exception() throw();

    String_14148a540 message; // 0x18
};
}

// Destructor: frees the message, then the std::exception part.
Json::Exception::~Exception() throw()
{
}
}   // namespace f4m_14148a540

// @f4 0x14148a580
// Json::CharReader::Factory::~Factory   json.h:1466
namespace f4m_14148a590 {
// The destructor of Json::CharReader::Factory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
namespace CharReader {
// src: RTTI
class Factory {
public:
    virtual ~Factory();
};
}
}

Json::CharReader::Factory::~Factory()
{
}
}   // namespace f4m_14148a590

// @f4 0x14148a590
// Json::StreamWriter::Factory::~Factory   jsoncpp.cpp:5012
namespace f4m_14148a5a0 {
// The destructor of Json::StreamWriter::Factory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
namespace StreamWriter {
// src: RTTI
class Factory {
public:
    virtual ~Factory();
};
}
}

Json::StreamWriter::Factory::~Factory()
{
}
}   // namespace f4m_14148a5a0

// @f4 0x14148a5a0
// Json::LogicError::~LogicError
namespace f4m_14148a5b0 {
// src: PC_PDB_2019 0x14148a5b0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (LogicError, implicit destructor)

namespace Json {
class Exception : public std::exception {
public:
  Exception(std::string const& msg) : msg_(msg) {}
  virtual ~Exception() {}
  virtual char const* what() const { return msg_.c_str(); }
protected:
  std::string const msg_;
};
class RuntimeError : public Exception {
public:
  RuntimeError(std::string const& msg);
  virtual ~RuntimeError();
};
class LogicError : public Exception {
public:
  LogicError(std::string const& msg);
  virtual ~LogicError();
};


LogicError::~LogicError() {}
}
}   // namespace f4m_14148a5b0

// @f4 0x14148a5f0
// Json::OurCharReader::~OurCharReader
namespace f4m_14148a600 {
extern void* DAT_142db8750[];
void Json_OurReader_dtor(void* apThis);

void Json_OurCharReader_dtor(void** apThis)
{
	Json_OurReader_dtor(apThis + 2);
	*apThis = DAT_142db8750;
}
}   // namespace f4m_14148a600

// @f4 0x14148a620
// Json::OurReader::~OurReader
namespace f4m_14148a630 {
// A string with a 16-byte small buffer, a size and a capacity.  src: reasoned name
struct SmallString {
    char buffer[0x10];  // +0x00 (a heap pointer once capacity exceeds 15)
    size_t size;        // +0x10
    size_t capacity;    // +0x18
};

// The object being torn down.  src: reasoned name
struct LargeObject {
    void* block00;        // +0x00
    char pad08[0x20];
    void* block28;        // +0x28
    char pad30[0x20];
    SmallString first;    // +0x50
    char pad70[0x28];
    SmallString second;   // +0x98
};

// Releases one default-aligned block.  src: reasoned name
extern "C" void op_delete(void* block);

// Releases the sub-object at +0x28.  src: reasoned name
extern "C" void std_deque_Tidy(void* member);

// Releases the nested object.  src: reasoned name
extern "C" void std_deque_Tidy_2(LargeObject* self);

// Releases the strings, the +0x28 sub-object and the two blocks.
// src: reasoned name
void Json_OurReader_dtor(LargeObject* self)
{
    if (self->second.capacity >= 0x10)
        op_delete(*reinterpret_cast<void**>(self->second.buffer));
    self->second.capacity = 0xF;
    self->second.size = 0;
    self->second.buffer[0] = 0;

    if (self->first.capacity >= 0x10)
        op_delete(*reinterpret_cast<void**>(self->first.buffer));
    self->first.capacity = 0xF;
    self->first.size = 0;
    self->first.buffer[0] = 0;

    std_deque_Tidy(&self->block28);
    op_delete(self->block28);
    self->block28 = NULL;

    std_deque_Tidy_2(self);

    op_delete(self->block00);
    self->block00 = NULL;
}
}   // namespace f4m_14148a630

// @f4 0x14148a6c0
// Json::PathArgument::~PathArgument
namespace f4m_14148a6d0 {
void op_delete(void* memory);  // operator delete

// src: reasoned (std::string layout)
struct String_14148a6d0 {
    union {
        char buffer[16];
        char* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void Json_PathArgument_dtor(String_14148a6d0* text)
{
    if (text->reserve >= 16) {
        op_delete(text->pointer);
    }
    text->reserve = 15;
    text->size = 0;
    text->buffer[0] = 0;
}
}   // namespace f4m_14148a6d0

// @f4 0x14148a700
// Json::RuntimeError::~RuntimeError
namespace f4m_14148a710 {
// src: PC_PDB_2019 0x14148a710
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (RuntimeError, implicit destructor)

namespace Json {
class Exception : public std::exception {
public:
  Exception(std::string const& msg) : msg_(msg) {}
  virtual ~Exception() {}
  virtual char const* what() const { return msg_.c_str(); }
protected:
  std::string const msg_;
};
class RuntimeError : public Exception {
public:
  RuntimeError(std::string const& msg);
  virtual ~RuntimeError();
};
class LogicError : public Exception {
public:
  LogicError(std::string const& msg);
  virtual ~LogicError();
};


RuntimeError::~RuntimeError() {}
}
}   // namespace f4m_14148a710

// @f4 0x14148a750
// Json::StreamWriter::~StreamWriter   jsoncpp.cpp:5009
namespace f4m_14148a760 {
// The destructor of Json::StreamWriter: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class StreamWriter {
public:
    virtual ~StreamWriter();
};
}

Json::StreamWriter::~StreamWriter()
{
}
}   // namespace f4m_14148a760

// @f4 0x14148a7a0
// Json::OurReader::StructuredError::~StructuredError
namespace f4m_14148a7b0 {
void op_delete(void* memory);  // operator delete

// src: reasoned (std::string at +0x10 of the object)
struct Object_14148a7b0 {
    void* unk00;                 // 00
    void* unk08;                 // 08
    union {
        char buffer[16];
        char* pointer;
    };                           // 10
    unsigned long long size;     // 20
    unsigned long long reserve;  // 28
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void OurReader_StructuredError_dtor(Object_14148a7b0* object)
{
    if (object->reserve >= 16) {
        op_delete(object->pointer);
    }
    object->reserve = 15;
    object->size = 0;
    object->buffer[0] = 0;
}
}   // namespace f4m_14148a7b0

// @f4 0x14148a7e0
// Json::Reader::StructuredError::~StructuredError
namespace f4m_14148a7f0 {
// A 32-byte in-place string: a 16-byte buffer that doubles as the heap pointer,
// the size at 0x20 and the capacity at 0x28.  src: reasoned name
struct InlineString {
    uint8_t pad000[0x10];
    union {
        char buffer[0x10];  // 0x10
        char* heap;         // 0x10
    };
    size_t size;      // 0x20
    size_t capacity;  // 0x28
};

// Releases the heap buffer, if any, and returns the string to its empty inline form.
extern "C" void op_delete(void* block);

// src: reasoned name
void Reader_StructuredError_dtor(InlineString* self)
{
    if (self->capacity >= 0x10)
        op_delete(self->heap);
    self->capacity = 0xf;
    self->size = 0;
    self->buffer[0] = 0;
}
}   // namespace f4m_14148a7f0

// @f4 0x14148a820
// Json::StyledWriter::~StyledWriter   json.h:1817
namespace f4m_14148a830 {
void FreeDefaultAlignedAllocation(void* p);

struct String_14148a830
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;          // 0x10
    uint64_t capacity;      // 0x18

    ~String_14148a830() throw()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(ptr);
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

struct ChildValues_FUN_14148f020
{
    ~ChildValues_FUN_14148f020() throw();
    void* first;
    void* last;
    void* end;
};

namespace Json
{
class Writer
{
public:
    virtual ~Writer() throw() {}
    virtual void write() = 0;
};

class StyledWriter : public Writer // src: RTTI Json::StyledWriter : Json::Writer
{
public:
    virtual ~StyledWriter() throw();
    virtual void write();

private:
    ChildValues_FUN_14148f020 childValues;  // 0x08
    String_14148a830 document;              // 0x20
    String_14148a830 indentString;          // 0x40
};

StyledWriter::~StyledWriter() throw()
{
}
}
}   // namespace f4m_14148a830

// @f4 0x14148a8a0
// Json::Value::~Value   jsoncpp.cpp:2831
namespace f4m_14148a8b0 {
extern "C" __declspec(dllimport) void free(void*);
extern "C" __declspec(dllimport) void _wassert(const wchar_t* expression, const wchar_t* file, unsigned line);

struct AllocationHeader_14148a8b0
{
    uint32_t size;                          
    uint32_t unk04;                         
};

struct Variant_14148a8b0
{
    void* data;                             
    union
    {
        uint32_t kind;                      
        int8_t type;                        
    };
    uint32_t unk0c;                         
    AllocationHeader_14148a8b0* owned;      
};

extern const wchar_t DAT_142db8ee8[];
extern const wchar_t DAT_142db8898[];
extern void Value_CommentInfo_dtor(void*);

extern "C" void std_Tree_erase(void* data, uint32_t* local, void* second, void* first);
extern "C" void op_delete(void* block);
void eh_vector_destructor_iterator(void* object, uint32_t alignment, uint32_t count, void (*callback)(void*));
void op_delete_array(void* block);

void Json_Value_dtor(Variant_14148a8b0* value)
{
    switch (value->type)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        if (value->kind & 0x100)
            free(value->data);
        break;
    case 5:
        break;
    case 6:
    case 7:
    {
        void* ptr = value->data;
        if (ptr)
        {
            void* first = *(void**)ptr;
            uint32_t local;
            std_Tree_erase(ptr, &local, *(void**)first, first);
            op_delete(*(void**)ptr);
            op_delete(ptr);
        }
        break;
    }
    default:
        _wassert(DAT_142db8ee8, DAT_142db8898, 0xb20);
        break;
    }

    if (value->owned)
    {
        uint32_t count = value->owned[-1].size;
        AllocationHeader_14148a8b0* block = value->owned - 1;
        eh_vector_destructor_iterator(value->owned, 8, count, Value_CommentInfo_dtor);
        op_delete_array(block);
    }
}
}   // namespace f4m_14148a8b0

// @f4 0x14148a990
// Json::Writer::~Writer   jsoncpp.cpp:4225
namespace f4m_14148a9a0 {
// The destructor of Json::Writer: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class Writer {
public:
    virtual ~Writer();
};
}

Json::Writer::~Writer()
{
}
}   // namespace f4m_14148a9a0

// @f4 0x14148a9a0
// std::_Iterator_base12::~_Iterator_base12   xutility:137
namespace f4m_14148a9b0 {
// Does nothing (an empty override or callback).
void std_Iterator_base12_dtor()
{
}
}   // namespace f4m_14148a9b0

// @f4 0x14148a9b0
// operator delete   new:64
namespace f4m_14148a9c0 {
// Does nothing (an empty override or callback).
void op_delete_2()
{
}
}   // namespace f4m_14148a9c0

// @f4 0x14148a9c0
// Json::Value::CZString::operator=   jsoncpp.cpp:2653
namespace f4m_14148a9d0 {
struct CZStringSwap {
    char* cstr_;
    unsigned int storage_;
};

CZStringSwap* Value_CZString_op_assign(CZStringSwap* self, CZStringSwap* other)
{
    std::swap(self->cstr_, other->cstr_);
    std::swap(self->storage_, other->storage_);

    if (other->cstr_ && (other->storage_ & 3u) == 1u)
        free(other->cstr_);

    return self;
}
}   // namespace f4m_14148a9d0

// @f4 0x14148aa10
// Json::OurReader::ErrorInfo::operator=
namespace f4m_14148aa20 {
extern "C" void std_basic_string_assign(void* dst, void* src, uint64_t count, uint64_t index);

struct Data
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x20];
    uint64_t unknown038;
};

Data* OurReader_ErrorInfo_op_assign(Data* object, Data* source)
{
    object->unknown000 = source->unknown000;
    object->unknown008 = source->unknown008;
    object->unknown010 = source->unknown010;
    if (object->unknown018 != source->unknown018)
        std_basic_string_assign(object->unknown018, source->unknown018, 0, -1);
    object->unknown038 = source->unknown038;
    return object;
}
}   // namespace f4m_14148aa20

// @f4 0x14148aa70
// Json::Reader::ErrorInfo::operator=
namespace f4m_14148aa80 {
extern "C" void std_basic_string_assign(void* dst, void* src, uint64_t count, uint64_t index);

struct Data
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x20];
    uint64_t unknown038;
};

Data* Reader_ErrorInfo_op_assign(Data* object, Data* source)
{
    object->unknown000 = source->unknown000;
    object->unknown008 = source->unknown008;
    object->unknown010 = source->unknown010;
    if (object->unknown018 != source->unknown018)
        std_basic_string_assign(object->unknown018, source->unknown018, 0, -1);
    object->unknown038 = source->unknown038;
    return object;
}
}   // namespace f4m_14148aa80

// @f4 0x14148aad0
// Json::Value::operator=   jsoncpp.cpp:2855
namespace f4m_14148aae0 {
// src: PC_PDB_2019 0x14148aae0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator=)

extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db8ee8[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  Value& operator=(Value other);
  ~Value();
  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2;
  }
  void swap(Value& other) {
    swapPayload(other);
    std::swap(comments_, other.comments_);
    std::swap(start_, other.start_);
    std::swap(limit_, other.limit_);
  }
private:
  class CommentInfo {
  public:
    ~CommentInfo();
    char* comment_;
  };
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
  CommentInfo* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
Value& Value::operator=(Value other) {
  swap(other);
  return *this;
}
}
}   // namespace f4m_14148aae0

// @f4 0x14148abb0
// std::_Iterator_base12::operator=   xutility:123
namespace f4m_14148abc0 {
// std::_Iterator_base12::operator= — the debug-iterator assignment, built with
// the level-0 body (the game's build had the proxy fields but no iterator-chain
// update).  src: PC_PDB_2019 0x14148abc0
std::_Iterator_base12& std_Iterator_base12_op_assign(std::_Iterator_base12& l, const std::_Iterator_base12& r)
{
    if (l._Myproxy != r._Myproxy)
    {
        if (r._Myproxy != 0 && r._Myproxy->_Mycont != 0)
            l._Myproxy = r._Myproxy->_Mycont->_Myproxy;
        else
        {
            std::_Lockit lock(3);
        }
    }

    return l;
}
}   // namespace f4m_14148abc0

// @f4 0x14148ae90
// Json::Value::CZString::operator==   jsoncpp.cpp:2671
namespace f4m_14148aea0 {
// Value_CZString_op_equals: compares two packed buffers: without data only the packed lengths are
// compared; otherwise the lengths (low 2 bits ignored) must agree and the bytes must match.

struct PackedBuffer
{
    bool Value_CZString_op_equals(const PackedBuffer& a_other) const;

    const void* data;
    unsigned int packedLength;
};

bool PackedBuffer::Value_CZString_op_equals(const PackedBuffer& a_other) const
{
    if (!data) {
        return packedLength == a_other.packedLength;
    }
    unsigned int length = packedLength >> 2;
    if (length != a_other.packedLength >> 2) {
        return false;
    }
    return memcmp(data, a_other.data, length) == 0;
}
}   // namespace f4m_14148aea0

// @f4 0x14148aee0
// Json::Value::operator==   jsoncpp.cpp:2939
namespace f4m_14148aef0 {
// src: PC_PDB_2019 0x14148aef0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator==)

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
bool Value::operator==(const Value& other) const {
  int temp = other.type_;
  if (type_ != temp)
    return false;
  switch (type_) {
  case nullValue:
    return true;
  case intValue:
    return value_.int_ == other.value_.int_;
  case uintValue:
    return value_.uint_ == other.value_.uint_;
  case realValue:
    return value_.real_ == other.value_.real_;
  case booleanValue:
    return value_.bool_ == other.value_.bool_;
  case stringValue:
  {
    if ((value_.string_ == 0) || (other.value_.string_ == 0)) {
      return (value_.string_ == other.value_.string_);
    }
    unsigned this_len;
    unsigned other_len;
    char const* this_str;
    char const* other_str;
    decodePrefixedString(this->allocated_, this->value_.string_, &this_len, &this_str);
    decodePrefixedString(other.allocated_, other.value_.string_, &other_len, &other_str);
    if (this_len != other_len) return false;
    int comp = memcmp(this_str, other_str, this_len);
    return comp == 0;
  }
  case arrayValue:
  case objectValue:
    return value_.map_->size() == other.value_.map_->size() &&
           (*value_.map_) == (*other.value_.map_);
  default:
    if (!(false)) imp_wassert(DAT_142db8ee8, DAT_142db8898, 2978);
  }
  return false;
}
}
}   // namespace f4m_14148aef0

// @f4 0x141492bf0
// Json::OurReader::decodeNumber   jsoncpp.cpp:1698
namespace f4m_141492c00 {
// src: PC_PDB_2019 0x141492c00
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::decodeNumber)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  Value(long long value) { initBasic(intValue); value_.int_ = value; }
  Value(unsigned long long value) { initBasic(uintValue); value_.uint_ = value; }
  Value(const Value& other);
  Value& operator=(Value other);
  ~Value();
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
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  class Token {
  public:
    int type_;
    Location start_;
    Location end_;
  };
  bool decodeNumber(Token& token, Value& decoded);
private:
  bool decodeDouble(Token& token, Value& decoded);
};

bool OurReader::decodeNumber(Token& token, Value& decoded) {
  Location current = token.start_;
  bool isNegative = *current == '-';
  unsigned long long maxIntegerValue;
  if (isNegative) {
    ++current;
    maxIntegerValue = 0x8000000000000000ULL;
  } else
    maxIntegerValue = 0xffffffffffffffffULL;
  unsigned long long threshold = maxIntegerValue / 10;
  unsigned long long value = 0;
  while (current < token.end_) {
    Char c = *current++;
    if (c < '0' || c > '9')
      return decodeDouble(token, decoded);
    unsigned int digit(c - '0');
    if (value >= threshold) {
      if (value > threshold || current != token.end_ || digit > maxIntegerValue % 10) {
        return decodeDouble(token, decoded);
      }
    }
    value = value * 10 + digit;
  }
  if (isNegative)
    decoded = -(long long)(value);
  else if (value <= (unsigned long long)(0x7fffffff))
    decoded = (long long)(value);
  else
    decoded = value;
  return true;
}
}
}   // namespace f4m_141492c00

// @f4 0x141492f00
// Json::Reader::decodeNumber   jsoncpp.cpp:735
namespace f4m_141492f10 {
// src: PC_PDB_2019 0x141492f10
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::decodeNumber)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  Value(long long value) { initBasic(intValue); value_.int_ = value; }
  Value(unsigned long long value) { initBasic(uintValue); value_.uint_ = value; }
  Value(const Value& other);
  Value& operator=(Value other);
  ~Value();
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
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  class Token {
  public:
    int type_;
    Location start_;
    Location end_;
  };
  bool decodeNumber(Token& token, Value& decoded);
private:
  bool decodeDouble(Token& token, Value& decoded);
};

bool Reader::decodeNumber(Token& token, Value& decoded) {
  Location current = token.start_;
  bool isNegative = *current == '-';
  unsigned long long maxIntegerValue;
  if (isNegative) {
    ++current;
    maxIntegerValue = 0x8000000000000000ULL;
  } else
    maxIntegerValue = 0xffffffffffffffffULL;
  unsigned long long threshold = maxIntegerValue / 10;
  unsigned long long value = 0;
  while (current < token.end_) {
    Char c = *current++;
    if (c < '0' || c > '9')
      return decodeDouble(token, decoded);
    unsigned int digit(c - '0');
    if (value >= threshold) {
      if (value > threshold || current != token.end_ || digit > maxIntegerValue % 10) {
        return decodeDouble(token, decoded);
      }
    }
    value = value * 10 + digit;
  }
  if (isNegative)
    decoded = -(long long)(value);
  else if (value <= (unsigned long long)(0x7fffffff))
    decoded = (long long)(value);
  else
    decoded = value;
  return true;
}
}
}   // namespace f4m_141492f10

// @f4 0x141494d60
// Json::Value::empty   jsoncpp.cpp:3263
namespace f4m_141494d70 {
unsigned int Json_Value_size(void* object);

// src: modding community (jsoncpp Json::Value layout: the type byte at +8)
struct Value_141494d70 {
    void* value;         // 00
    unsigned char type;  // 08
};

// src: modding community (Json::Value::empty shape): null, arrays and objects are empty when they have no members. Name unknown.
bool Json_Value_empty(Value_141494d70* value)
{
    unsigned char type = value->type;
    if (type == 0 || (unsigned char)(type - 6) <= 1) {
        return Json_Value_size(value) == 0;
    }
    return false;
}
}   // namespace f4m_141494d70

// @f4 0x141494ea0
// std::vector<Json::PathArgument const *,std::allocator<Json::PathArgument const *> >::end   vector:996
namespace f4m_141494eb0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_141494eb0

// @f4 0x141494eb0
// std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::end   vector:991
namespace f4m_141494ec0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end_2(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_141494ec0

// @f4 0x141494ec0
// std::vector<Json::PathArgument,std::allocator<Json::PathArgument> >::end   vector:996
namespace f4m_141494ed0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end_3(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_141494ed0

// @f4 0x141494ed0
// Json::Value::end   jsoncpp.cpp:3776
namespace f4m_141494ee0 {
struct Self
{
    void** m_pField0;   // 0x00
    int8_t m_iField8;   // 0x08
};

struct Result
{
    void*   m_pField0;  // 0x00
    uint8_t m_uField8;  // 0x08
};

Result* Json_Value_end(Self* self, Result* out)
{
    int v = self->m_iField8;
    if (v == 6 || v == 7)
    {
        void** p = self->m_pField0;
        if (p)
        {
            out->m_pField0 = *p;
            out->m_uField8 = 0;
            return out;
        }
    }
    out->m_pField0 = NULL;
    uint8_t* slot = &out->m_uField8;
    *slot = 1;
    return out;
}
}   // namespace f4m_141494ee0

// @f4 0x141494f10
// Json::Value::end   jsoncpp.cpp:3750
namespace f4m_141494f20 {
// The result object: a pointer plus a status byte.  src: reasoned name
struct Result {
    void* m_pField00;    // +0x00
    uint8_t m_ucField08; // +0x08
};

// The source object.  src: reasoned name
struct Self {
    void* m_pField00;   // +0x00
    int8_t m_cField08;  // +0x08
};

// Fills the result from the source, or marks it as failed.
// src: reasoned name
//
// The two-equality spelling makes cl emit `add eax,-6; cmp eax,1; ja`, and
// the byte-store pointer is what schedules the return pointer between the two
// fail stores.
Result* Json_Value_end_2(Self* self, Result* pResult)
{
    int iValue = self->m_cField08;

    if (iValue == 6 || iValue == 7) {
        void* pValue = self->m_pField00;
        if (!pValue)
            goto fail;

        pResult->m_pField00 = *(void**)pValue;
        pResult->m_ucField08 = 0;
        return pResult;
    }

fail:
    pResult->m_pField00 = 0;
    uint8_t* pSlot = &pResult->m_ucField08;
    *pSlot = 1;
    return pResult;
}
}   // namespace f4m_141494f20

// @f4 0x141494f50
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::equal_range   xtree:1591
namespace f4m_141494f60 {
// The pair that is copied out.
struct Pair
{
    void* first;
    void* second;
};

extern "C" Pair* std_Tree_Eqrange(void* key, void* temporary, void* extra);

// Looks the pair up and copies it to the output.
extern "C" Pair* std_Tree_equal_range(void* key, Pair* out, void* extra)
{
    unsigned char temporary[16];
    Pair* found = std_Tree_Eqrange(key, temporary, extra);
    void* first = found->first;
    void* second = found->second;
    out->second = second;
    out->first = first;
    return out;
}
}   // namespace f4m_141494f60

// @f4 0x141494f80
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::erase   xtree:1508
namespace f4m_141494f90 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase(TreeNode* node);
    TreeIterator std_Tree_erase_3(TreeIterator position);
    TreeIterator std_Tree_erase(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        std_Tree_Erase(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        std_Tree_erase_3(first++);
    return first;
}
}   // namespace f4m_141494f90

// @f4 0x14149bb60
// Json::OurReader::readComment   jsoncpp.cpp:1482
namespace f4m_14149bb70 {
// src: PC_PDB_2019 0x14149bb70
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readComment)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter };
class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  bool readComment();
private:
  Char getNextChar() {
    if (current_ == end_) return 0;
    return *current_++;
  }
  bool readCStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == '*' && *current_ == '/')
        break;
    }
    return getNextChar() == '/';
  }
  bool readCppStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == 10)
        break;
      if (c == 13) {
        if (current_ != end_ && *current_ == 10)
          getNextChar();
        break;
      }
    }
    return true;
  }
  void addComment(Location begin, Location end, CommentPlacement placement);
  char unused_[0x70];
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  char unused2_[0x38];
  bool collectComments_;
};

static bool containsNewLine(OurReader::Location begin, OurReader::Location end) {
  for (; begin < end; ++begin)
    if (*begin == 10 || *begin == 13)
      return true;
  return false;
}

bool OurReader::readComment() {
  Location commentBegin = current_ - 1;
  Char c = getNextChar();
  bool successful = false;
  if (c == '*')
    successful = readCStyleComment();
  else if (c == '/')
    successful = readCppStyleComment();
  if (!successful)
    return false;

  if (collectComments_) {
    CommentPlacement placement = commentBefore;
    if (lastValueEnd_ && !containsNewLine(lastValueEnd_, commentBegin)) {
      if (c != '*' || !containsNewLine(commentBegin, current_))
        placement = commentAfterOnSameLine;
    }

    addComment(commentBegin, current_, placement);
  }
  return true;
}
}
}   // namespace f4m_14149bb70

// @f4 0x14149bca0
// Json::Reader::readComment   jsoncpp.cpp:518
namespace f4m_14149bcb0 {
// src: PC_PDB_2019 0x14149bcb0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readComment)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter };
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  bool readComment();
private:
  Char getNextChar() {
    if (current_ == end_) return 0;
    return *current_++;
  }
  bool readCStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == '*' && *current_ == '/')
        break;
    }
    return getNextChar() == '/';
  }
  bool readCppStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == 10)
        break;
      if (c == 13) {
        if (current_ != end_ && *current_ == 10)
          getNextChar();
        break;
      }
    }
    return true;
  }
  void addComment(Location begin, Location end, CommentPlacement placement);
  char unused_[0x70];
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  char unused2_[0x2c];
  bool collectComments_;
};

static bool containsNewLine(Reader::Location begin, Reader::Location end) {
  for (; begin < end; ++begin)
    if (*begin == 10 || *begin == 13)
      return true;
  return false;
}

bool Reader::readComment() {
  Location commentBegin = current_ - 1;
  Char c = getNextChar();
  bool successful = false;
  if (c == '*')
    successful = readCStyleComment();
  else if (c == '/')
    successful = readCppStyleComment();
  if (!successful)
    return false;

  if (collectComments_) {
    CommentPlacement placement = commentBefore;
    if (lastValueEnd_ && !containsNewLine(lastValueEnd_, commentBegin)) {
      if (c != '*' || !containsNewLine(commentBegin, current_))
        placement = commentAfterOnSameLine;
    }

    addComment(commentBegin, current_, placement);
  }
  return true;
}
}
}   // namespace f4m_14149bcb0

// @f4 0x14149be80
// Json::OurReader::readNumber   jsoncpp.cpp:1542
namespace f4m_14149be90 {
// src: PC_PDB_2019 0x14149be90
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readNumber)

namespace Json {
class OurReader {
public:
  void readNumber();
private:
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
};

void OurReader::readNumber() {
  const char *p = current_;
  char c = '0';
  while (c >= '0' && c <= '9')
    c = (current_ = p) < end_ ? *p++ : 0;
  if (c == '.') {
    c = (current_ = p) < end_ ? *p++ : 0;
    while (c >= '0' && c <= '9')
      c = (current_ = p) < end_ ? *p++ : 0;
  }
  if (c == 'e' || c == 'E') {
    c = (current_ = p) < end_ ? *p++ : 0;
    if (c == '+' || c == '-')
      c = (current_ = p) < end_ ? *p++ : 0;
    while (c >= '0' && c <= '9')
      c = (current_ = p) < end_ ? *p++ : 0;
  }
}
}
}   // namespace f4m_14149be90

// @f4 0x14149bf50
// Json::Reader::readNumber   jsoncpp.cpp:597
namespace f4m_14149bf60 {
// Json::Reader::readNumber  // src: PDB 1.10.155
struct JsonReaderNumber
{
	char pad0[0x78];
	const char* end_;
	const char* current_;
};

void Json_Reader_readNumber(JsonReaderNumber* self)
{
	const char* current = self->current_;
	const char* end;
	char i;

	for (i = '0'; i >= '0'; i = *current++)
	{
		if (i > '9')
			break;
		self->current_ = current;
		if (current >= self->end_)
			return;
	}

	if (i == '.')
	{
		self->current_ = current;
		end = self->end_;
		if (current >= end)
			return;
		for (i = *current++; i >= '0'; i = *current++)
		{
			if (i > '9')
				break;
			self->current_ = current;
			if (current >= end)
				return;
		}
	}

	if (((unsigned char)(i - 'E') & 0xdf) == 0)
	{
		end = self->end_;
		self->current_ = current;
		if (current >= end)
			return;
		i = *current++;
		if ((i == '+') || (i == '-'))
		{
			self->current_ = current;
			if (current >= end)
				return;
			i = *current++;
		}
		if (i < '0')
			return;
		for (; i >= '0'; i = *current++)
		{
			if (i > '9')
				return;
			self->current_ = current;
			if (current >= end)
				return;
		}
	}
}
}   // namespace f4m_14149bf60

// @f4 0x14149d0e0
// Json::OurReader::readString   jsoncpp.cpp:1563
namespace f4m_14149d0f0 {
// src: PC_PDB_2019 0x14149d0f0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readString)

namespace Json {
class OurReader {
public:
  typedef char Char;
  bool readString();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

OurReader::Char OurReader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool OurReader::readString() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == '"')
      break;
  }
  return c == '"';
}
}
}   // namespace f4m_14149d0f0

// @f4 0x14149d130
// Json::Reader::readString   jsoncpp.cpp:619
namespace f4m_14149d140 {
// src: PC_PDB_2019 0x14149d140
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readString)

namespace Json {
class Reader {
public:
  typedef char Char;
  bool readString();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

Reader::Char Reader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool Reader::readString() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == '"')
      break;
  }
  return c == '"';
}
}
}   // namespace f4m_14149d140

// @f4 0x14149d180
// Json::OurReader::readStringSingleQuote   jsoncpp.cpp:1576
namespace f4m_14149d190 {
// src: PC_PDB_2019 0x14149d190
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readStringSingleQuote)

namespace Json {
class OurReader {
public:
  typedef char Char;
  bool readStringSingleQuote();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

OurReader::Char OurReader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool OurReader::readStringSingleQuote() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == 0x27)
      break;
  }
  return c == 0x27;
}
}
}   // namespace f4m_14149d190

// @f4 0x14149d1d0
// Json::OurReader::readToken   jsoncpp.cpp:1384
namespace f4m_14149d1e0 {
// Json::OurReader::readToken  // src: PDB 1.10.155

struct OurFeatures  // src: PDB 1.10.155
{
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;
    bool allowSingleQuotes_;
    bool failIfExtra_;
    bool rejectDupKeys_;
    int stackLimit_;
};

struct Token  // src: PDB 1.10.155
{
    enum TokenType  // src: PDB 1.10.155
    {
        tokenEndOfStream = 0,
        tokenObjectBegin,
        tokenObjectEnd,
        tokenArrayBegin,
        tokenArrayEnd,
        tokenString,
        tokenNumber,
        tokenTrue,
        tokenFalse,
        tokenNull,
        tokenArraySeparator,
        tokenMemberSeparator,
        tokenComment,
        tokenError
    };

    TokenType type_;
    const char* start_;
    const char* end_;
};

struct OurReader  // src: PDB 1.10.155
{
    char nodesPad[0x78];
    const char* end_;
    const char* current_;
    const char* lastValueEnd_;
    void* lastValue_;
    char commentsBeforePad[0x24];
    OurFeatures features_;
    bool collectComments_;

    void skipSpaces();
    char getNextChar();

    // The keyword literals sit one byte after a NUL marker in the image, so the
    // comparison reads the characters that follow pattern[0].
    bool match(const char* pattern, int patternLength)
    {
        if (end_ - current_ < patternLength)
            return false;
        int index = patternLength;
        while (index--)
            if (current_[index] != pattern[index + 1])
                return false;
        current_ += patternLength;
        return true;
    }
};

extern "C" const char DAT_142c4c193[];  // NUL marker, then "rue"
extern "C" const char DAT_142c4c197[];  // NUL marker, then "alse"
extern "C" const char DAT_142db888f[];  // NUL marker, then "ull"

bool Json_OurReader_readComment(OurReader*);   // readComment
void Json_OurReader_readNumber(OurReader*);   // readNumber
bool Json_OurReader_readString(OurReader*);   // readString
bool Json_OurReader_readStringSingleQuote(OurReader*);   // readStringSingleQuote

void OurReader::skipSpaces()
{
    while (current_ != end_)
    {
        char c = *current_;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            ++current_;
        else
            break;
    }
}

char OurReader::getNextChar()
{
    if (current_ == end_)
        return 0;
    return *current_++;
}

char Json_OurReader_readToken(OurReader* reader, Token* token)
{
    reader->skipSpaces();
    token->start_ = reader->current_;
    char c = reader->getNextChar();
    bool ok = true;

    switch (c)
    {
    case '{':
        token->type_ = Token::tokenObjectBegin;
        break;
    case '}':
        token->type_ = Token::tokenObjectEnd;
        break;
    case '[':
        token->type_ = Token::tokenArrayBegin;
        break;
    case ']':
        token->type_ = Token::tokenArrayEnd;
        break;
    case '"':
        token->type_ = Token::tokenString;
        ok = Json_OurReader_readString(reader);
        break;
    case '\'':
        if (reader->features_.allowSingleQuotes_)
        {
            token->type_ = Token::tokenString;
            ok = Json_OurReader_readStringSingleQuote(reader);
            break;
        }
        // fall through
    case '/':
        token->type_ = Token::tokenComment;
        ok = Json_OurReader_readComment(reader);
        break;
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    case '-':
        token->type_ = Token::tokenNumber;
        Json_OurReader_readNumber(reader);
        break;
    case 't':
        token->type_ = Token::tokenTrue;
        ok = reader->match(DAT_142c4c193, 3);
        break;
    case 'f':
        token->type_ = Token::tokenFalse;
        ok = reader->match(DAT_142c4c197, 4);
        break;
    case 'n':
        token->type_ = Token::tokenNull;
        ok = reader->match(DAT_142db888f, 3);
        break;
    case ',':
        token->type_ = Token::tokenArraySeparator;
        break;
    case ':':
        token->type_ = Token::tokenMemberSeparator;
        break;
    case 0:
        token->type_ = Token::tokenEndOfStream;
        break;
    default:
        ok = false;
        break;
    }

    if (!ok)
        token->type_ = Token::tokenError;
    token->end_ = reader->current_;
    return 1;
}
}   // namespace f4m_14149d1e0

// @f4 0x14149d4d0
// Json::Reader::readToken   jsoncpp.cpp:426
namespace f4m_14149d4e0 {
// src: PC_PDB_2019 0x14149d4e0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readToken)

extern const char DAT_142c4c193[];
extern const char DAT_142c4c197[];
extern const char DAT_142db888f[];

namespace Json {
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType {
    tokenEndOfStream = 0, tokenObjectBegin, tokenObjectEnd, tokenArrayBegin, tokenArrayEnd, tokenString,
    tokenNumber, tokenTrue, tokenFalse, tokenNull, tokenArraySeparator, tokenMemberSeparator, tokenComment, tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  bool readToken(Token& token);
private:
  bool readComment();
  void readNumber();
  bool readString();
  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }
  bool match(Location pattern, int patternLength) {
    if (end_ - current_ < patternLength)
      return false;
    int index = patternLength;
    while (index--)
      if (current_[index] != pattern[index + 1])
        return false;
    current_ += patternLength;
    return true;
  }
  Char getNextChar() {
    if (current_ == end_)
      return 0;
    return *current_++;
  }
  char unused_[0x78];
  Location end_;
  Location current_;
};

bool Reader::readToken(Token& token) {
  skipSpaces();
  token.start_ = current_;
  Char c = getNextChar();
  bool ok = true;
  switch (c) {
  case '{':
    token.type_ = tokenObjectBegin;
    break;
  case '}':
    token.type_ = tokenObjectEnd;
    break;
  case '[':
    token.type_ = tokenArrayBegin;
    break;
  case ']':
    token.type_ = tokenArrayEnd;
    break;
  case '"':
    token.type_ = tokenString;
    ok = readString();
    break;
  case '/':
    token.type_ = tokenComment;
    ok = readComment();
    break;
  case '0':
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
  case '-':
    token.type_ = tokenNumber;
    readNumber();
    break;
  case 't':
    token.type_ = tokenTrue;
    ok = match(DAT_142c4c193, 3);
    break;
  case 'f':
    token.type_ = tokenFalse;
    ok = match(DAT_142c4c197, 4);
    break;
  case 'n':
    token.type_ = tokenNull;
    ok = match(DAT_142db888f, 3);
    break;
  case ',':
    token.type_ = tokenArraySeparator;
    break;
  case ':':
    token.type_ = tokenMemberSeparator;
    break;
  case 0:
    token.type_ = tokenEndOfStream;
    break;
  default:
    ok = false;
    break;
  }
  if (!ok)
    token.type_ = tokenError;
  token.end_ = current_;
  return true;
}
}
}   // namespace f4m_14149d4e0
