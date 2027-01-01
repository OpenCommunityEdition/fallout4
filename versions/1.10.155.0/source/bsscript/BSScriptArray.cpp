#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <functional>
#include <new>
#include "MemoryManager.h"

// @f4 0x142718040
// BSScript::Array::~Array   bsscriptarray.cpp:30
namespace f4m_142718050 {
// One stored element; the array stores them 0x10 bytes apart.  src: reasoned name
struct StoredElement
{
    char pad0[0x10];
};

// The array of stored elements.  src: reasoned name
struct StoredArray
{
    BSTArrayHeapAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;                // +0x10
};

// The owner of the array.  src: reasoned name
struct ArrayOwner
{
    char pad0[0x18];
    StoredArray m_array;  // +0x18
};

// Destroys one stored element.  src: reasoned name
void BSScript_Variable_Cleanup(StoredElement* aElement);

// The array base's destructor.  src: reasoned name
void BSTArrayBase_dtor(BSTArrayBase* aBase);

// The allocator's destructor.  src: reasoned name
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* aAllocator);

// Destroys the array and its elements.  src: reasoned name
void BSScript_Array_dtor(ArrayOwner* self)
{
    StoredArray* array = &self->m_array;
    if (array->m_allocator.data)
    {
        if (array->m_base.size)
        {
            size_t count = array->m_base.size;
            StoredElement* element = (StoredElement*)array->m_allocator.data;
            do
            {
                BSScript_Variable_Cleanup(element);
                element = (StoredElement*)((char*)element + 0x10);
            } while (--count);
        }
        array->m_allocator.Deallocate();
        array->m_base.size = 0;
    }
    BSTArrayBase_dtor(&array->m_base);
    BSTArrayHeapAllocator_dtor(&array->m_allocator);
}
}   // namespace f4m_142718050

// @f4 0x142718280
// BSScript::Array::PreSave   bsscriptarray.cpp:111
namespace f4m_142718290 {
class SaveVisitor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* GetWriter();
};

void Internal_WritableStringTable_AddToStringTable(void* writer, void* data);

struct Child {
    void BSScript_Variable_PreSave(SaveVisitor* visitor);

    uint8_t unk00[0x10];
};

struct Item {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

struct Header {
    int32_t BSScript_TypeInfo_GetRawType();
    Item* BSScript_TypeInfo_GetObjectTypeInfo();
    Item* BSScript_TypeInfo_GetStructTypeInfo();
};

struct ChildIterator {
    __forceinline ChildIterator() : position(0) {}
    __forceinline bool operator!=(const ChildIterator& other) const {
        return position != other.position;
    }
    __forceinline ChildIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline Child& operator*() const {
        return *position;
    }

    Child* position;
};

struct Node {
    __forceinline ChildIterator begin() {
        ChildIterator it;
        if (childCount) {
            it.position = children;
        }
        return it;
    }
    __forceinline ChildIterator end() {
        ChildIterator it;
        if (childCount) {
            it.position = children + childCount;
        }
        return it;
    }

    void BSScript_Array_PreSave(SaveVisitor* visitor);

    uint64_t unk00;
    Header header;
    uint8_t pad09[0xf];
    Child* children;
    uint64_t childCapacity;
    uint32_t childCount;
};

// Saves the node and its children.
void Node::BSScript_Array_PreSave(SaveVisitor* visitor) {
    int32_t type = header.BSScript_TypeInfo_GetRawType();
    Item* item = 0;
    if (type == 1) {
        item = header.BSScript_TypeInfo_GetObjectTypeInfo();
    } else if (type == 7) {
        item = header.BSScript_TypeInfo_GetStructTypeInfo();
    }
    if (item) {
        Internal_WritableStringTable_AddToStringTable(visitor->GetWriter(), item->data);
    }
    for (Child& child : *this) {
        child.BSScript_Variable_PreSave(visitor);
    }
}
}   // namespace f4m_142718290

// @f4 0x142718330
// BSScript::Array::SaveArray   bsscriptarray.cpp:138
namespace f4m_142718340 {
typedef void (*Callback)(__int64, __int64, int);
extern unsigned char DAT_14307bec8[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
unsigned char BSScript_Variable_WriteVariable(__int64, __int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);

int BSScript_Array_SaveArray(__int64 obj, __int64 value, __int64 value2, __int64 obj2)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } locals;
    unsigned int value3;
    unsigned char flag;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    value3 = 0;
    flag = 1;
    locals.first = value3;
    again:
    if (value3 < (unsigned int)*(int*)((char*)obj + 0x28)) {
        if (flag != 0) {
            if (BSScript_Variable_WriteVariable(((__int64)value3 << 4) + *(__int64*)((char*)obj + 0x18), value, value2) != 0) {
                flag = 1;
                goto done;
            }
        }
        value4 = (__int64)&locals;
        value5 = (__int64)&locals.third;
        flag = 0;
        locals.sixth = value2;
        locals.seventh = obj;
        locals.eighth = value4;
        BSScript_ICachedErrorMessage_ctor(value5);
        value6 = (__int64)&locals.sixth;
        value7 = (__int64)&locals.fifth;
        locals.fourth = value6;
        locals.third = (__int64)DAT_14307bec8;
        BSFixedString_ctor(value7);
        ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x1e8))(obj2, (__int64)&locals.third, 2);
        BSFixedString_dtor((__int64)&locals.fifth);
        BSScript_ICachedErrorMessage_dtor((__int64)&locals.third);
        done:
        value3 = (unsigned int)locals.first + 1;
        locals.first = value3;
        if (flag != 0) goto again;
    }
    return (unsigned int)flag;
}
}   // namespace f4m_142718340

// @f4 0x142718430
// BSScript::Array::SaveEmptyArray   bsscriptarray.cpp:169
namespace f4m_142718440 {
// Always true (a trivial override).
bool BSScript_Array_SaveEmptyArray()
{
    return true;
}
}   // namespace f4m_142718440

// @f4 0x142718780
// BSScript::Array::ClearRefVariables   bsscriptarray.cpp:233
namespace f4m_142718790 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IComplexType: its raw type in vtable slot 1)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const;
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low bit
    // marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        enum
        {
            kArrayOffset = kArrayObject - kObject,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? uiData & ~(uintptr_t)1 : uiData);
        }

        RawType GetRawType() const
        {
            if (eRawType < kTypeCount)
                return eRawType;
            return (RawType)(GetComplexType()->GetRawType() + (IsArray() ? kArrayOffset : 0));
        }

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable: its type, then its value at 0x08)
    class Variable
    {
    public:
        // Whether the variable's value can hold references to other script data (objects, arrays, variants, structs).
        bool QHoldsReferences(TypeInfo::RawType aeRawType) const
        {
            return kVarType.IsArray() || aeRawType == TypeInfo::kObject || aeRawType == TypeInfo::kVar || aeRawType == TypeInfo::kStruct;
        }

    private:
        friend class Array;

        void ClearRefVariables();

    public:
        TypeInfo kVarType;   // 0x00
        void* pValue;        // 0x08
    };

    // src: PC_PDB_2019 (BSScript::Array, 48 bytes: the element type, its lock, the elements at 0x18)
    class Array
    {
    private:
        void ClearRefVariables();

        unsigned int uiRefCount;                 // 0x00
        TypeInfo ElementType;                    // 0x08
        BSSpinLock ElementsLock;                 // 0x10
        BSTArray<Variable> ElementsA;            // 0x18
    };

    // Clears the references the array's elements hold.
    // src: PC_PDB_2019 0x142718790
    void Array::ClearRefVariables()
    {
        for (BSTArray<Variable>::iterator it = ElementsA.begin(), itEnd = ElementsA.end(); it != itEnd; ++it)
        {
            Variable& rVariable = *it;
            const TypeInfo::RawType eRawType = rVariable.kVarType.GetRawType();
            if (eRawType != TypeInfo::kNone && (!rVariable.QHoldsReferences(eRawType) || rVariable.pValue))
                rVariable.ClearRefVariables();
        }
    }
}
}   // namespace f4m_142718790

// @f4 0x142718870
// BSScript::Array::ClearCircularRefsToSelf   bsscriptarray.cpp:244
namespace f4m_142718880 {
// src: PC_PDB_2019 0x142718880

namespace BSScript {

class Variable {
public:
    uint8_t value[16];   // 16-byte element
};

class TypeInfo {
public:
    uint8_t value[8];
};

class Array {
public:
    // Elements of ElementsA, laid out as the game's BSTArray<Variable>.
    struct ElementArray {
        Variable* data;           // +0x00
        uint8_t reserved[8];      // +0x08
        uint32_t count;           // +0x10

    };

private:
    void ClearCircularRefsToSelf();

    uint8_t refCount[8];         // +0x00 BSIntrusiveRefCounted
    TypeInfo ElementType;        // +0x08
    BSSpinLock ElementsLock;     // +0x10
    ElementArray ElementsA;      // +0x18
};

}   // namespace BSScript

extern "C" void BSScript_Variable_ClearIfRefTo(BSScript::Variable* variable, uint64_t self);

void BSScript::Array::ClearCircularRefsToSelf()
{
    Variable* last = nullptr;
    Variable* first = last;
    if (ElementsA.count) {
        first = ElementsA.data;
        last = first + ElementsA.count;
    }
    for (Variable* element = first; element != last; ++element)
        BSScript_Variable_ClearIfRefTo(element, reinterpret_cast<uint64_t>(this));
}
}   // namespace f4m_142718880

// @f4 0x1427188d0
// BSScript::Array::CountRefsToRef   bsscriptarray.cpp:254
namespace f4m_1427188e0 {
// src: PC_PDB_2019 0x1427188e0
// BSScript::Array::CountRefsToRef

template<class T> class BSTScrapSet {};
extern "C" {
    unsigned int BSScript_Variable_CountRefsToRef(void* self, unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) throw();
}
namespace BSScript {
struct Variable { char m_pad[16]; };
class Array {
private:
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) const;
    char m_pad00[8];
    char m_pad08[8];
    mutable BSSpinLock ElementsLock;
    void* m_data;
    char m_pad20[8];
    unsigned int m_size;
    unsigned int m_capacity;
};
}

unsigned int BSScript::Array::CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) const
{
    unsigned int result = 0;
    if (auiRecursionLeft) {
    BSAutoLock<BSSpinLock> lock(ElementsLock);
    Variable* begin = 0;
    Variable* end = 0;
    unsigned int count = m_size;
    if (count) { begin = static_cast<Variable*>(m_data); end = begin + count; }
    struct ItRef { Variable* p; } it = { begin };
    for (; it.p != end; ++it.p)
        result += BSScript_Variable_CountRefsToRef(it.p, auiRef, arCountedObjects, auiRecursionLeft - 1);
    }
    return result;
}
}   // namespace f4m_1427188e0

// @f4 0x142718b50
// <lambda_b13012d695ae3e201531fd05017c7718>::operator()   bsscriptarray.cpp:150
namespace f4m_142718b60 {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

// A string handle owned by the engine, assigned from a C string.
class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);

private:
    const char* text;
};

struct ElementSource;

// The virtual table shared by element sources. Only the entry used here is modelled;
// the rest keep its offsets.
struct ElementSourceVtbl {
    void* reserved[15];
    unsigned __int64 (*getElementId)(ElementSource* source, unsigned __int64 formId);
};

struct ElementSource {
    const ElementSourceVtbl* vtbl;
};

// One array held by the record being written to the save game.
struct ArrayRecord {
    ElementSource* source;
    unsigned __int64 formId;
    BSTArrayBase* array;
};

// Builds the message reported when one element of an array cannot be written to
// the save game: the element index on the array's address.
void lambda_b13012d6_op_call(ArrayRecord* record, BSFixedString* message)
{
    unsigned __int64 elementId = record->source->vtbl->getElementId(record->source, record->formId);
    char text[0x400];
    FormatTextBuffer(text, sizeof(text), "Failed to write element %u on array 0x%016llX to save game",
                     record->array->size, elementId);
    *message = text;
}
}   // namespace f4m_142718b60

// @f4 0x142718be0
// <lambda_abf18b61e9a88b34f8d4407b67f904e0>::operator()   bsscriptarray.cpp:216
namespace f4m_142718bf0 {
// The object a formatted message is built from.  src: reasoned name
class MessageSource {
public:
    virtual void Slot00();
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
    virtual const char* GetText(void* argument);  // vtable slot 0x78

    uint8_t m_pad08[8];
};

// The string class the result is assigned to.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    void* m_data;
};

// The owner of the source object and of the array that failed.  src: reasoned name
struct MessageOwner {
    MessageSource* m_source;  // +0x00
    void** m_argument;        // +0x08
    int32_t* m_index;         // +0x10
};

// The format of the failure message.  src: reasoned name
extern "C" char DAT_14307be70[];

// Writes a formatted message into the caller's buffer.  src: reasoned name
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
// Assigns the failure message to the caller's string.  src: reasoned name
extern "C" BSFixedString* BSFixedString_op_shift_left(BSFixedString* self, const char* text);

// Builds the "failed to read element data" message and stores it in the
// caller's string.  src: reasoned name
BSFixedString& FormatElementError(MessageOwner* self, BSFixedString* out)
{
    char buffer[0x400];

    BSsprintf(buffer, 0x400, DAT_14307be70, *self->m_index,
                  self->m_source->GetText(*self->m_argument));

    return *out = buffer;
}
}   // namespace f4m_142718bf0

// @f4 0x142718c70
// <lambda_2f5407eb96d0a1b6dc937f3276f48c32>::operator()   bsscriptarray.cpp:278
namespace f4m_142718c80 {
// Fixed-capacity string of BSStaticStringT<1024>: inline characters, then the
// length fields.  src: PDB 1.10.155
struct BSStringBuffer1024
{
    char memberString[1024];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// What the captured element supplies: its position, printed as "%u".
struct ArrayElementInfo  // src: reasoned
{
    unsigned int index;
};

// Capture of the element dumper: the element and the callback run per name.
struct ElementDumpCapture
{
    ArrayElementInfo* element;                  // +0
    std::function<void(BSFixedString&)>* sink;  // +8
};

void BSFixedString_ctor(BSFixedString* string);
void BSFixedString_dtor(BSFixedString* string);
void BSFixedString_op_shift_left(BSFixedString* string, const char* text);
const char* BSFixedString_QString(BSFixedString* string);
void BSStringT_SPrintF(BSStringBuffer1024* buffer, const char* format, const char* text, unsigned int index);

extern const unsigned char DAT_142c4bb83[];
extern const char DAT_14307beb8[];  // "%s[%u]"

// Formats one array element name as "<name>[<index>]" and hands it to the sink.
// src: PC_PDB_2019 0x142718c80
void lambda_2f5407eb_op_call(ElementDumpCapture* capture, BSFixedString* result)
{
    BSFixedString namePrefix;
    BSFixedString_ctor(&namePrefix);

    (*capture->sink)(namePrefix);

    BSStringBuffer1024 buffer;
    buffer.pString = nullptr;
    buffer.sLen = 0;
    buffer.sMaxLen = 0;

    const char* name = BSFixedString_QString(&namePrefix);
    BSStringT_SPrintF(&buffer, DAT_14307beb8, name, capture->element->index);

    const char* text = reinterpret_cast<const char*>(DAT_142c4bb83);
    if (buffer.pString != nullptr)
        text = buffer.pString;
    BSFixedString_op_shift_left(result, text);

    buffer.pString = nullptr;
    BSFixedString_dtor(&namePrefix);
}
}   // namespace f4m_142718c80

// @f4 0x142718fd0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_abf18b61e9a88b34f8d4407b67f904e0> >   bsscriptivirtualmachine.h:537
namespace f4m_142718fe0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bee0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bee0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142718fe0

// @f4 0x142719050
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_b13012d695ae3e201531fd05017c7718> >   bsscriptivirtualmachine.h:537
namespace f4m_142719060 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bec8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307bec8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142719060

// @f4 0x142719280
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::BSTArray<BSScript::Variable,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_142719290 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_142719290(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_142719290

// @f4 0x142719310
// BSScript::Internal::CachedErrorMessageImpl<<lambda_abf18b61e9a88b34f8d4407b67f904e0> >::CachedErrorMessageImpl<<lambda_abf18b61e9a88b34f8d4407b67f904e0> >   bsscripterrorlogger.h:159
namespace f4m_142719320 {
extern void* DAT_14307bee0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bee0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142719320

// @f4 0x142719350
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b13012d695ae3e201531fd05017c7718> >::CachedErrorMessageImpl<<lambda_b13012d695ae3e201531fd05017c7718> >   bsscripterrorlogger.h:159
namespace f4m_142719360 {
extern void* DAT_14307bec8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_2(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307bec8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_142719360

// @f4 0x1427193d0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::~BSTArray<BSScript::Variable,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1427193e0 {
extern void BSScript_Variable_Cleanup(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSScript_Variable_Cleanup(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1427193e0

// @f4 0x142719460
// BSScript::Internal::CachedErrorMessageImpl<<lambda_abf18b61e9a88b34f8d4407b67f904e0> >::~CachedErrorMessageImpl<<lambda_abf18b61e9a88b34f8d4407b67f904e0> >
namespace f4m_142719470 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142719470

// @f4 0x142719480
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b13012d695ae3e201531fd05017c7718> >::~CachedErrorMessageImpl<<lambda_b13012d695ae3e201531fd05017c7718> >
namespace f4m_142719490 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142719490

// @f4 0x1427194e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_abf18b61e9a88b34f8d4407b67f904e0> >::`scalar deleting destructor'
namespace f4m_1427194f0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_abf18b61 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_abf18b61* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_abf18b61* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_abf18b61* CachedErrorMessageImpl_abf18b61::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427194f0

// @f4 0x142719550
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b13012d695ae3e201531fd05017c7718> >::`scalar deleting destructor'
namespace f4m_142719560 {
struct MemoryManager;
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* text;
    FixedString cachedText;

    CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t flags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CachedErrorMessage* CachedErrorMessage::Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t flags)
{
    BSFixedString_dtor(&cachedText);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142719560

// @f4 0x1427195c0
// std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_1427195d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427195d0

// @f4 0x1427196a0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427196b0 {
struct BSScript_Variable;  // BSScript::Variable

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_VariableArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_1427196b0

// @f4 0x1427196e0
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427196f0 {
// Destructor run on one element of the array: releases whatever reference the
// element holds.  src: reasoned name (16-byte element, reference release)
void BSScript_Variable_Cleanup(void* item);

// One element of the array; only its size is known here.
struct ArrayItem {
    uint64_t unk00;
    uint64_t unk08;
};

// An owning dynamic array: the heap block from BSTArrayHeapAllocator, the
// element count from BSTArrayBase.  src: reasoned name (layout from RTTI)
class ArrayHolder : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_Clear(bool freeMemory);
};

// Destroys every element and, when asked, gives the block back to the heap.
void ArrayHolder::BSTArray_Clear(bool freeMemory)
{
    if (this->data != NULL) {
        if (this->size != 0) {
            ArrayItem* item = (ArrayItem*)this->data;
            uint64_t count = this->size;
            do {
                BSScript_Variable_Cleanup(item);
                ++item;
            } while (--count != 0);
        }
        if (freeMemory) {
            this->Deallocate();
        }
        this->size = 0;
    }
}
}   // namespace f4m_1427196f0

// @f4 0x142719750
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142719760 {
void BSScript_Variable_Cleanup(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSScript_Variable_Cleanup(entry);
        ++entry;
    }
}
}   // namespace f4m_142719760

// @f4 0x1427197a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_abf18b61e9a88b34f8d4407b67f904e0> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427197b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
    Object6* m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int, void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_shift_left(Object2*, void*);
void BSFixedString_op_assign(void*, Object2*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    Object2* sub = (Object2*)&apArg1->m10;
    void* value8 = apArg1;
    {
        unsigned char tmp[1024];
        if ((void*)sub->m0 == (void*)DAT_1458d4170)
        {
            Object3* value4 = apArg1->m8;
            void* result3 = apArg1->m8->m0->vf15(apArg1->m8->m8->m0);
            BSsprintf(tmp, 0x400, "Failed to read element data for element %u in array 0x%016llX from save", value4->m10->m0, result3);
            BSFixedString_op_shift_left(sub, tmp);
            value8 = value4;
        }
    }
    BSFixedString_op_assign(apArg2, sub);
}
}   // namespace f4m_1427197b0

// @f4 0x142719860
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b13012d695ae3e201531fd05017c7718> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142719870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
    Object5* m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object5
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int, void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_shift_left(Object2*, void*);
void BSFixedString_op_assign(void*, Object2*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_2(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    Object2* sub = (Object2*)&apArg1->m10;
    void* value8 = apArg1;
    {
        unsigned char tmp[1024];
        if ((void*)sub->m0 == (void*)DAT_1458d4170)
        {
            Object3* value4 = apArg1->m8;
            void* result3 = apArg1->m8->m0->vf15(apArg1->m8->m8);
            BSsprintf(tmp, 0x400, "Failed to write element %u on array 0x%016llX to save game", value4->m10->m0, result3);
            BSFixedString_op_shift_left(sub, tmp);
            value8 = value4;
        }
    }
    BSFixedString_op_assign(apArg2, sub);
}
}   // namespace f4m_142719870

// @f4 0x142719920
// BSTArray<BSScript::Variable,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142719930 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_142719930

// @f4 0x142719960
// std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_142719970 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307bef8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5407eb96d0a1b6dc937f3276f48c32>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5407eb_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_14307bef8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142719970

// @f4 0x1427199e0
// std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Del   functional:239
namespace f4m_1427199f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2f5407eb...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda2f5407ebFuncImpl
{
    virtual Lambda2f5407ebFuncImpl* _Copy(void* where) = 0;
    virtual Lambda2f5407ebFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2f5407ebFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2f5407ebFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1427199f0

// @f4 0x142719a40
// std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_   functional:239
namespace f4m_142719a50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_2f5407eb_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_2f5407eb_op_call(&apArg1->m8);
}
}   // namespace f4m_142719a50

// @f4 0x142719a50
// std::_Callable_base<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>::_Get   xrefwrap:326
namespace f4m_142719a60 {
// Returns the object it is handed unchanged.
void* std_Callable_base_Get(void* object)
{
    return object;
}
}   // namespace f4m_142719a60

// @f4 0x142719a60
// std::_Callable_base<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>::_Get   xrefwrap:321
namespace f4m_142719a70 {
struct Holder;

Holder* std_Callable_base_Get_2(Holder* self)
{
    return self;
}
}   // namespace f4m_142719a70

// @f4 0x142719a70
// std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Get   functional:239
namespace f4m_142719a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142719a80

// @f4 0x142719a80
// std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_142719a90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307bef8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5407eb96d0a1b6dc937f3276f48c32>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5407eb_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_14307bef8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142719a90

// @f4 0x142719b00
// std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tar   functional:239
namespace f4m_142719b10 {
// src: reasoned name

extern unsigned char DAT_1438bde00[];

void* std_Func_impl_Target_type()
{
    return DAT_1438bde00;
}
}   // namespace f4m_142719b10

// @f4 0x142719b10
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_142719b20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_142719b20

// @f4 0x142719ba0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2f5407eb96d0a1b6dc937f3276f48c32>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:114
namespace f4m_142719bb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_142719bb0

// @f4 0x142b485b0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b485c0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b485c0

// @f4 0x142b485e0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b485f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b485f0

// @f4 0x142b48610
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b48620 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b48620

// @f4 0x142b48640
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b48650 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b48650

// @f4 0x142b48670
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b48680 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b48680

// @f4 0x142c07830
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07840

// @f4 0x142c07840
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07850

// @f4 0x142c07850
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07860

// @f4 0x142c07860
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07870

// @f4 0x142c07870
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07880
