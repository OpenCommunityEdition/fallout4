#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <stdint.h>
#include <string.h>

// @f4 0x1420f0700
// BSGFxObject::BSGFxObject   bsgfxobject.cpp:48
namespace f4m_1420f0710 {
struct FUN_1420f0710_Params {
    uint8_t base[8];
    void* second;
    uint32_t third;
};

struct FUN_1420f0710_Object {
    void* first;
    uint32_t count;
    uint8_t reserved[0x14];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void* BSFixedStringCS_QString(FUN_1420f0710_Params* params);
void GFx_Movie_CreateObject(void* owner, FUN_1420f0710_Object* object, void* name, void* second, uint32_t third);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Constructor: clears the header, builds the object from the parameters and initialises the trailing array.
FUN_1420f0710_Object* BSGFxObject_ctor(FUN_1420f0710_Object* object, void* owner, FUN_1420f0710_Params* params)
{
    object->first = 0;
    object->count = 0;
    GFx_Movie_CreateObject(owner, object, BSFixedStringCS_QString(params), params->second, params->third);
    BSTArrayHeapAllocator_ctor(&object->allocator);
    BSTArrayBase_ctor(&object->base);
    return object;
}
}   // namespace f4m_1420f0710

// @f4 0x1420f0770
// BSGFxObject::BSGFxObject   bsgfxobject.cpp:54
namespace f4m_1420f0780 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

namespace Scaleform { namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* value, void* object);
    };

    enum { VTC_ManagedBit = 0x40 };

    union ValueUnion
    {
        int NValue;
        unsigned int UNValue;
        double DNValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue())
            AcquireManagedValue(src);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

} }

class UsesBSGFXFunctionHandler
{
public:
    UsesBSGFXFunctionHandler() {}

    BSTArrayHeapAllocator_FUN_141b10fd0 allocator;
    BSTArrayBase_FUN_141b10d00 base;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    BSGFxObject(const Scaleform::GFx::Value& arValue);
};

// src: PC_PDB_2019 0x1420f0780
BSGFxObject::BSGFxObject(const Scaleform::GFx::Value& arValue)
    : Scaleform::GFx::Value(arValue)
{
}
}   // namespace f4m_1420f0780

// @f4 0x1420f0830
// BSGFxObject::BSGFxObject   bsgfxobject.cpp:66
namespace f4m_1420f0840 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion {
        const char* string;
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class UsesBSGFXFunctionHandler {
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    BSGFxObject(const Scaleform::GFx::Value& arFlashObject, const char* apRelativePathToMember);

protected:
    static Scaleform::GFx::Value AcquireFlashObjectByMemberName(const Scaleform::GFx::Value& arFlashObject,
                                                                const char* apRelativePathToMember);
};

// src: PC_PDB_2019 0x1420f0840
BSGFxObject::BSGFxObject(const Scaleform::GFx::Value& arFlashObject, const char* apRelativePathToMember)
    : Value(AcquireFlashObjectByMemberName(arFlashObject, apRelativePathToMember)) {}
}   // namespace f4m_1420f0840

// @f4 0x1420f0870
// BSGFxObject::BSGFxObject   bsgfxobject.cpp:72
namespace f4m_1420f0880 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    explicit Value(const char* text) : pObjectInterface(nullptr) {
        mValue.string = text;
        Type = VT_String;
    }
    ~Value();

private:
    enum ValueType { VT_String = 6 };
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion {
        const char* string;
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class UsesBSGFXFunctionHandler {
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};

class BSFixedStringCS {
public:
    const char* QString() const;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    explicit BSGFxObject(const BSFixedStringCS& text);
};

// src: PC_PDB_2019 0x1420f0880
BSGFxObject::BSGFxObject(const BSFixedStringCS& text) : Value(text.QString()) {}
}   // namespace f4m_1420f0880

// @f4 0x1420f0c70
// BSGFxObject::ClearElements   bsgfxobject.cpp:409
namespace f4m_1420f0c80 {
struct ScriptValue {
    void* context;
    uint32_t flags;
    void* object;
};

extern const char DAT_142d1af10[];
extern const char DAT_142d1ab60[];
int32_t BSGFxObject_GetArraySize(ScriptValue* value);
void Value_ObjectInterface_RemoveElements(void* context, void* object, uint32_t start, int32_t count);
uint32_t BSGFxObject_GetMemberUInt(ScriptValue* value, const char* name);
void BSGFxObject_InvokeT(ScriptValue* value, const char* name, uint32_t start, uint32_t count);

// Empties an array value: arrays are cleared directly, other objects get splice(0, length).
void BSGFxObject_ClearElements(ScriptValue* value) {
    uint32_t kind = value->flags & 0x8f;
    if (kind == 9) {
        if (BSGFxObject_GetArraySize(value)) {
            Value_ObjectInterface_RemoveElements(value->context, value->object, 0, -1);
        }
    } else if ((kind == 8 || kind == 9 || kind == 10 || kind == 11) && kind != 9) {
        BSGFxObject_InvokeT(value, DAT_142d1ab60, 0, BSGFxObject_GetMemberUInt(value, DAT_142d1af10));
    }
}
}   // namespace f4m_1420f0c80

// @f4 0x1420f0cf0
// BSGFxObject::PushBack   bsgfxobject.cpp:426
namespace f4m_1420f0d00 {
class Value;
class ObjectInterface;

void Value_ObjectInterface_PushBack(ObjectInterface* objects, void* data, const Value* value);
void Value_ObjectInterface_ObjectAddRef(ObjectInterface* objects, Value* value, void* data);

// What a value holds: a pointer to its data and one more word.
struct ValueData {
    void* data;
    uint64_t aux;
};

// A value passed between the game and the user-interface scripts.  src: Scaleform SDK naming
class Value {
public:
    enum {
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    Value(const Value& other) : objects(0), type(other.type)
    {
        value = other.value;
        if (other.IsManagedValue()) {
            AcquireManagedValue(other);
        }
    }

    uint32_t GetType() const { return type & VTC_TypeMask; }
    bool IsManagedValue() const { return (type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_DisplayObject || GetType() == VT_Closure;
    }

    void AcquireManagedValue(const Value& other)
    {
        objects = other.objects;
        Value_ObjectInterface_ObjectAddRef(objects, this, value.data);
    }

    void BSGFxObject_PushBack(const Value& item);

    ObjectInterface* objects;
    uint32_t type;
    ValueData value;
};

// Calls a script method of an object with one argument.
void BSGFxObject_InvokeT_2(Value* object, const char* method, Value argument);

// Appends an item: directly for an array, through the script method "push" for other objects.
void Value::BSGFxObject_PushBack(const Value& item)
{
    if (IsArray()) {
        Value_ObjectInterface_PushBack(objects, value.data, &item);
    } else if (IsObject()) {
        BSGFxObject_InvokeT_2(this, "push", item);
    }
}
}   // namespace f4m_1420f0d00

// @f4 0x1420f1200
// BSGFxObject::SetMemberUInt   bsgfxobject.cpp:205
namespace f4m_1420f1210 {
enum GFxValueType : unsigned int
{
    kUndefined = 0,
    kUInt = 4,
    kDisplayObject = 10,
    kManagedBit = 0x40,
    kTypeMask = 0x8F,
};

struct GFxValue
{
    void* pObjectInterface;  // 0x00
    unsigned int Type;       // 0x08
    unsigned int pad0C;      // 0x0C
    union
    {
        unsigned int UValue;
        void* pData;
    } mValue;                // 0x10
    size_t dataAux;          // 0x18
};

extern "C" void Value_ObjectInterface_SetMember(void* pObjectInterface, void* pData, const char* pName, const GFxValue* pValue, bool bIsDisplayObject);
extern "C" void Value_ObjectInterface_ObjectRelease(void* pObjectInterface, GFxValue* pValue, void* pData);

// BSGFxObject::SetMemberUInt  // src: PDB 1.10.155
void BSGFxObject_SetMemberUInt(GFxValue* thisPtr, const char* apMemberName, unsigned int aValue)
{
    GFxValue newValue;
    newValue.mValue.UValue = aValue;
    void* pData = thisPtr->mValue.pData;
    void* pObjectInterface = thisPtr->pObjectInterface;
    unsigned int type = thisPtr->Type;
    newValue.pObjectInterface = nullptr;
    newValue.Type = kUInt;
    Value_ObjectInterface_SetMember(pObjectInterface, pData, apMemberName, &newValue, (type & kTypeMask) == kDisplayObject);
    unsigned int newValueType = newValue.Type;
    if ((unsigned char)(newValueType >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(newValue.pObjectInterface, &newValue, newValue.mValue.pData);
}
}   // namespace f4m_1420f1210

// @f4 0x1420f1530
// BSGFxObject::AcquireFlashObjectByPath   bsgfxobject.cpp:363
namespace f4m_1420f1540 {
extern "C" {
    void GFx_Movie_GetVariable(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
};

TargetObject* BSGFxObject_AcquireFlashObjectByPath(TargetObject* self, void* param_rdx) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    GFx_Movie_GetVariable(param_rdx, self);
    return self;
}
}   // namespace f4m_1420f1540

// @f4 0x1420f15c0
// BSGFxObject::InvokeT<int,unsigned int>   bsgfxobject.h:170
namespace f4m_1420f15d0 {
struct ObjectInterface;
struct MovieValue;
void Value_ObjectInterface_ObjectRelease(ObjectInterface* interface, MovieValue* value, void* object);

struct MovieValue
{
    ObjectInterface* interface;
    uint32_t type;
    union
    {
        int32_t signedNumber;
        uint32_t unsignedNumber;
        void* object;
    } data;
    void* auxiliaryData;

    explicit MovieValue(int32_t number) : interface(0), type(3)
    {
        data.signedNumber = number;
    }

    explicit MovieValue(uint32_t number) : interface(0), type(4)
    {
        data.unsignedNumber = number;
    }

    bool IsManaged() const { return (type >> 6) & 1; }

    void Clear()
    {
        if (IsManaged())
        {
            Value_ObjectInterface_ObjectRelease(interface, this, data.object);
            interface = 0;
        }
        type = 0;
    }
};

bool Value_ObjectInterface_Invoke(ObjectInterface* interface, void* object,
    MovieValue* result, const char* name, const MovieValue* args,
    size_t count, bool displayObject);

void BSGFxObject_InvokeT(MovieValue* receiver, const char* name, int32_t first, uint32_t second)
{
    MovieValue args[] = {MovieValue(first), MovieValue(second)};
    Value_ObjectInterface_Invoke(receiver->interface, receiver->data.object, 0, name,
        args, 2, (receiver->type & 0x8f) == 10);

    MovieValue* cursor = args + 2;
    int32_t remaining = 1;
    do
    {
        (--cursor)->Clear();
    }
    while (--remaining >= 0);
}
}   // namespace f4m_1420f15d0

// @f4 0x142b15210
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b15220 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b15220()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142b15220
