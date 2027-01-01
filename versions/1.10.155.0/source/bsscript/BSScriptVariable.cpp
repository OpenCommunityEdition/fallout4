#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <functional>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1426eee30
// BSScript::Variable::SetToNone   bsscriptvariable.cpp:47
namespace f4m_1426eee40 {
// src: PC_PDB_2019 0x1426eee40 (BSScript::Variable::SetToNone, BSScript/BSScriptVariable.cpp)

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    void* pData;
};

namespace BSScript
{
    class Object;
    class Struct;
    class Array;

    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kNoneArray = 11,
            kVarArray = 17,
            kArraysEnd = 18
        };

        TypeInfo() : uiRawType(0) { eRawType = kNone; }

        RawType GetRawType() const;

        bool IsArray() const
        {
            unsigned int type = (unsigned int)uiRawType;
            if (type >= kNoneArray && type <= kVarArray)
                return true;
            return type >= kArraysEnd && (type & 1);
        }

        union
        {
            RawType eRawType;            // 00
            unsigned __int64 uiRawType;  // 00
        };
    };

    // src: PC_PDB_2019
    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        ~Variable() { Cleanup(); }

        void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObject);
        void FromStruct(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& arStruct);
        void FromString(const BSFixedString& arString);
        void FromVar(const Variable& arVar);
        void SetToNone() throw();

        void SetInt(int aiValue)
        {
            if (VarType.GetRawType() == TypeInfo::kInt)
                uiValue = aiValue;
        }

        void SetFloat(float afValue)
        {
            if (VarType.GetRawType() == TypeInfo::kFloat)
                uiValue = *(unsigned int*)&afValue;
        }

        void SetBool(bool abValue)
        {
            if (VarType.GetRawType() == TypeInfo::kBool)
                uiValue = abValue;
        }

        void ClearArray()
        {
            if (VarType.IsArray())
            {
                MemoryContextScope scope(0x12);
                Cleanup();
                new (&uiValue) BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>();
            }
        }

        TypeInfo VarType;            // 00
        unsigned __int64 uiValue;    // 08

    private:
        void Cleanup() throw();
    };

    void Variable::SetToNone() throw()
    {
        if (VarType.IsArray())
        {
            ClearArray();
            return;
        }

        switch (VarType.GetRawType())
        {
        case TypeInfo::kObject:
            {
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> spObject;
                FromObject(spObject);
            }
            break;
        case TypeInfo::kStruct:
            {
                BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> spStruct;
                FromStruct(spStruct);
            }
            break;
        case TypeInfo::kString:
            FromString(BSFixedString::QEmptyString());
            break;
        case TypeInfo::kInt:
            SetInt(0);
            break;
        case TypeInfo::kFloat:
            SetFloat(0.0f);
            break;
        case TypeInfo::kBool:
            SetBool(false);
            break;
        case TypeInfo::kVar:
            FromVar(Variable());
            break;
        }
    }
}
}   // namespace f4m_1426eee40

// @f4 0x1426eeff0
// BSScript::Variable::AsStringPointer   bsscriptvariable.cpp:92
namespace f4m_1426ef000 {
int32_t BSScript_TypeInfo_GetRawType(void* value);

// The payload at +8 when the value's type is 2, otherwise null.
void* BSScript_Variable_AsStringPointer(char* value)
{
    if (BSScript_TypeInfo_GetRawType(value) == 2) {
        return value + 8;
    }
    return 0;
}
}   // namespace f4m_1426ef000

// @f4 0x1426ef020
// BSScript::Variable::AsStringReference   bsscriptvariable.cpp:103
namespace f4m_1426ef030 {
extern char sInvalidStringValueC_f[];
int32_t BSScript_TypeInfo_GetRawType(void* value);

// The payload at +8 when the value has type 2 and a non-null payload, otherwise the shared empty value.
void* BSScript_Variable_AsStringReference(char* value)
{
    if (BSScript_TypeInfo_GetRawType(value) == 2 && *reinterpret_cast<void**>(value + 8)) {
        return value + 8;
    }
    return sInvalidStringValueC_f;
}
}   // namespace f4m_1426ef030

// @f4 0x1426ef0e0
// BSScript::Variable::AsObjectReference   bsscriptvariable.cpp:127
namespace f4m_1426ef0f0 {
uint64_t BSScript_TypeInfo_GetRawType();

extern unsigned char pInvalidObjValueC_f[];

uint64_t BSScript_Variable_AsObjectReference(uint64_t arg1)
{
    const uint64_t callResult1 = BSScript_TypeInfo_GetRawType();
    if (static_cast<uint32_t>(callResult1) == 1) {
        return arg1 + 0x8;
    }
    return reinterpret_cast<uintptr_t>(pInvalidObjValueC_f);
}
}   // namespace f4m_1426ef0f0

// @f4 0x1426ef110
// BSScript::Variable::FromObject   bsscriptvariable.cpp:138
namespace f4m_1426ef120 {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct Object_1426ef120;

void BSScript_Object_IncRef(Object_1426ef120* object) throw(); // takes a reference

// A script variable.
struct Variable_1426ef120
{
    void BSScript_Variable_FromObject(Object_1426ef120* const& object);

    uint32_t BSScript_TypeInfo_GetRawType() throw(); // the stored type's kind
    void     BSScript_Variable_Cleanup() throw(); // clears the value

    uint64_t          type;   // 0x00
    Object_1426ef120* object; // 0x08
};

// Stores the object when the variable holds an object type, taking a reference to it.
void Variable_1426ef120::BSScript_Variable_FromObject(Object_1426ef120* const& value)
{
    if (BSScript_TypeInfo_GetRawType() == 1)
    {
        MemoryContextScope scope(0x12);
        BSScript_Variable_Cleanup();
        Object_1426ef120** slot = &object;
        if (slot)
        {
            *slot = value;
            if (value)
            {
                BSScript_Object_IncRef(value);
            }
        }
    }
}
}   // namespace f4m_1426ef120

// @f4 0x1426ef240
// BSScript::Variable::AsStructReference   bsscriptvariable.cpp:163
namespace f4m_1426ef250 {
uint64_t BSScript_TypeInfo_GetRawType();

extern unsigned char pInvalidStructValueC_f[];

uint64_t BSScript_Variable_AsStructReference(uint64_t arg1)
{
    const uint64_t callResult1 = BSScript_TypeInfo_GetRawType();
    if (static_cast<uint32_t>(callResult1) == 7) {
        return arg1 + 0x8;
    }
    return reinterpret_cast<uintptr_t>(pInvalidStructValueC_f);
}
}   // namespace f4m_1426ef250

// @f4 0x1426ef270
// BSScript::Variable::FromStruct   bsscriptvariable.cpp:174
namespace f4m_1426ef280 {
// src: PC_PDB_2019 0x1426ef280
// BSScript::Variable::FromStruct

struct TypeInfo_1426ef280 {
    unsigned char reserved[8];
};

struct ScriptStruct {
    volatile long refCount;
};

struct StructPtr {
    ScriptStruct* pPtr;
};

struct Variable_1426ef280 {
    TypeInfo_1426ef280 VarType;
    uint64_t uiValue;
};

extern __declspec(thread) int etMemContextS[1];

extern "C" int BSScript_TypeInfo_GetRawType(const TypeInfo_1426ef280* self);
extern "C" void BSScript_Variable_Cleanup(Variable_1426ef280* self);

struct GuardHolder { int saved; };

void BSScript_Variable_FromStruct(Variable_1426ef280* self, const StructPtr* apValue)
{
    if (BSScript_TypeInfo_GetRawType(&self->VarType) == 7) {
        GuardHolder holder;
        holder.saved = etMemContextS[0];
        etMemContextS[0] = 0x12;
        BSScript_Variable_Cleanup(self);
        if (&self->uiValue) {
            self->uiValue = reinterpret_cast<uint64_t>(apValue->pPtr);
            ScriptStruct* value = apValue->pPtr;
            if (value)
                _InterlockedIncrement(&value->refCount);
        }
        etMemContextS[0] = holder.saved;
    }
}
}   // namespace f4m_1426ef280

// @f4 0x1426ef300
// BSScript::Variable::AsVar   bsscriptvariable.cpp:187
namespace f4m_1426ef310 {
int BSScript_TypeInfo_GetRawType(void* arg, void* result);
void BSScript_Variable_Assign(void* result, const char* text);

extern const char InvalidVarValueC_f[];

struct SourceInfo {
    uint64_t reserved;
    const char* label;
};

struct ResultInfo {
    union {
        uint64_t whole;
        uint32_t part;
    };
    uint64_t second;
};

ResultInfo* BSScript_Variable_AsVar(SourceInfo* source, ResultInfo* result) {
    int code = BSScript_TypeInfo_GetRawType(source, result);
    const char* text;
    if (code == 6 && source->label != nullptr)
        text = source->label;
    else
        text = InvalidVarValueC_f;
    result->whole = 0;
    result->part = 0;
    result->second = 0;
    BSScript_Variable_Assign(result, text);
    return result;
}
}   // namespace f4m_1426ef310

// @f4 0x1426ef460
// BSScript::Variable::AsArrayReference   bsscriptvariable.cpp:217
namespace f4m_1426ef470 {
extern unsigned char pInvalidArrayValueC_f[];

uint64_t BSScript_Variable_AsArrayReference(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value1) - 0xb) <= 6)) {
        if (!(value1 < 0x12)) {
            if (!((static_cast<uint8_t>(value1) & 1) != 0)) {
                return reinterpret_cast<uintptr_t>(pInvalidArrayValueC_f);
            }
            return arg1 + 0x8;
        }
        return reinterpret_cast<uintptr_t>(pInvalidArrayValueC_f);
    }
    return arg1 + 0x8;
}
}   // namespace f4m_1426ef470

// @f4 0x1426ef490
// BSScript::Variable::FromArray   bsscriptvariable.cpp:228
namespace f4m_1426ef4a0 {
// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count is the object's first word)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(apObject)); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (arRhs.pPtr)
            RefManager::Acquire(arRhs.pPtr);
    }

    T* pPtr;
};

namespace BSScript
{
    class Array;

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low
    // bit marks an array of it)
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

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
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
        void FromArray(const BSTSmartPointer<Array>& apValue);

    private:
        void Cleanup() throw();

        TypeInfo kVarType;    // 0x00
        void* pValue;         // 0x08
    };
}

// Makes an array variable hold the given array (other variables are left alone).
// src: PC_PDB_2019 0x1426ef4a0
void BSScript::Variable::FromArray(const BSTSmartPointer<Array>& apValue)
{
    if (kVarType.IsArray())
    {
        ScopedMemoryContext kContext(0x12);
        Cleanup();
        new (&pValue) BSTSmartPointer<Array>(apValue);
    }
}
}   // namespace f4m_1426ef4a0

// @f4 0x1426f0730
// BSScript::Variable::DumpToLogIfObjIs   bsscriptvariable.cpp:684
namespace f4m_1426f0740 {
namespace BSScript {
class Object;
class Struct;
class Array;

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t kind;
    };

    TypeInfo(uint32_t rawType) : raw(0) { kind = rawType; }

    bool IsArray() const
    {
        uint32_t type = kind;
        return type - 11 <= 6 || (type >= 18 && (type & 1));
    }
};

class Variable;
}

extern BSScript::Object* pInvalidObjValueC_f;
extern BSScript::Struct* pInvalidStructValueC_f;
extern BSScript::Array* pInvalidArrayValueC_f;
extern BSScript::Variable InvalidVarValueC_f;

namespace BSScript {
class Variable {
public:
    TypeInfo type;
    union {
        Object* object;
        Struct* structure;
        Array* array;
        Variable* variable;
        uint64_t raw;
    } value;

    Variable() : type(0) { value.raw = 0; }

    uint32_t BSScript_TypeInfo_GetRawType() const;
    Variable& BSScript_Variable_Assign(const Variable& other);
    void BSScript_Variable_Cleanup();

    Object* const& GetObject() const { return BSScript_TypeInfo_GetRawType() == 1 ? value.object : pInvalidObjValueC_f; }
    Struct* const& GetStruct() const { return BSScript_TypeInfo_GetRawType() == 7 ? value.structure : pInvalidStructValueC_f; }
    Array* const& GetArray() const { return type.IsArray() ? value.array : pInvalidArrayValueC_f; }
    const Variable& GetVariable() const
    {
        return BSScript_TypeInfo_GetRawType() == 6 && value.variable ? *value.variable : InvalidVarValueC_f;
    }
};
}

struct ObjectCollection;
struct CollectContext;

typedef std::function<bool(const BSScript::Object&)> ObjectFilter;

void BSScript_ErrorLogger_PostError(ObjectCollection* collection, CollectContext* context, uint32_t flags);
void BSScript_Struct_DumpToLogIfObjIs(BSScript::Struct* structure, ObjectCollection* collection, const ObjectFilter& filter, CollectContext* context);
void BSScript_Array_DumpToLogIfObjIs(BSScript::Array* array, ObjectCollection* collection, const ObjectFilter& filter, CollectContext* context);

void BSScript_Variable_DumpToLogIfObjIs(const BSScript::Variable* variable, ObjectCollection* collection, const ObjectFilter& filter, CollectContext* context)
{
    uint32_t type = variable->BSScript_TypeInfo_GetRawType();
    if (type == 1) {
        BSScript::Object* const& object = variable->GetObject();
        if (object && filter(*object))
            BSScript_ErrorLogger_PostError(collection, context, 0);
    } else if (type == 7) {
        BSScript::Struct* const& structure = variable->GetStruct();
        if (structure)
            BSScript_Struct_DumpToLogIfObjIs(structure, collection, filter, context);
    } else if (type == 6) {
        const BSScript::Variable& inner = variable->GetVariable();
        BSScript::Variable copy;
        copy.BSScript_Variable_Assign(inner);
        BSScript_Variable_DumpToLogIfObjIs(&copy, collection, filter, context);
        copy.BSScript_Variable_Cleanup();
    } else if (variable->type.IsArray()) {
        BSScript::Array* const& array = variable->GetArray();
        if (array)
            BSScript_Array_DumpToLogIfObjIs(array, collection, filter, context);
    }
}
}   // namespace f4m_1426f0740

// @f4 0x1426f08b0
// BSScript::Variable::ClearRefVariables   bsscriptvariable.cpp:723
namespace f4m_1426f08c0 {
// The type code the first check runs against.  src: reasoned name
struct Descriptor {
    uint32_t type;   // 0x00
    uint32_t pad004;
    void* pointer;   // 0x08
};

// Resolves the descriptor's kind.  src: reasoned name
extern "C" int32_t BSScript_TypeInfo_GetRawType(Descriptor* self);
// Fills the temporary descriptor from the selected source.  src: reasoned name
extern "C" void BSScript_Variable_Assign(Descriptor* local, void* selected);
// Releases a descriptor.  src: reasoned name
extern "C" void BSScript_Variable_Cleanup(Descriptor* self);

// The fallback source block.  src: reasoned name
extern "C" char InvalidVarValueC_f[];

// A temporary descriptor: the kind (overlaid on a qword) and the pointer.  src: reasoned name
union TempValue {
    uint64_t qword;
    uint32_t type;
};

struct TempDescriptor {
    TempValue value;    // 0x00
    void* pointer;      // 0x08
};

// Processes the descriptor's kind and, for the six-kind case, resolves the source block
// through a temporary descriptor.  src: reasoned name
void BSScript_Variable_ClearRefVariables(Descriptor* self)
{
    int32_t kind = BSScript_TypeInfo_GetRawType(self);
    uint32_t type = self->type;

    if ((uint32_t)(type - 0xb) <= 6)
        goto cleanup;
    if (type >= 0x12 && (type & 1) != 0)
        goto cleanup;

    if (kind == 1 || kind == 7)
        goto cleanup;
    if (kind != 6)
        return;

    {
        void* selected;
        if (BSScript_TypeInfo_GetRawType(self) == 6 && self->pointer != NULL)
            selected = self->pointer;
        else
            selected = InvalidVarValueC_f;

        TempDescriptor local;
        local.value.qword = 0;
        local.value.type = 0;
        local.pointer = NULL;

        BSScript_Variable_Assign((Descriptor*)&local, selected);
        BSScript_Variable_ClearRefVariables((Descriptor*)&local);
        BSScript_Variable_Cleanup((Descriptor*)&local);
    }
    return;

cleanup:
    BSScript_Variable_Cleanup(self);
}
}   // namespace f4m_1426f08c0

// @f4 0x1426f0cb0
// BSScript::Variable::CountRefsToRef   bsscriptvariable.cpp:787
namespace f4m_1426f0cc0 {
struct ComplexType {
  virtual ~ComplexType();
  virtual unsigned rawType() const = 0;
};
struct ScriptType {
  union {
    unsigned code;
    uintptr_t bits;
  };
  bool isArray() const {
    return (code >= 11 && code <= 17) || (code >= 18 && (bits & 1));
  }
  unsigned rawType() const {
    if (code < 18)
      return code;
    const ComplexType *type = reinterpret_cast<const ComplexType *>(
        isArray() ? bits & ~uintptr_t(1) : bits);
    unsigned array = isArray();
    unsigned raw = type->rawType();
    return raw + (array ? 10 : 0);
  }
};
struct VisitedSet {
  struct Node {
    uintptr_t keys[6];
    Node *children[7];
    unsigned count;
  };
  char allocatorState[16];
  Node *root;
  Node *lookup(const uintptr_t &key) const {
    Node *node = root;
    while (node) {
      const unsigned size = node->count;
      unsigned low = 0, high = size;
      if (low < high) {
        do {
          const unsigned mid = (high + low) / 2;
          if (key <= node->keys[mid])
            high = mid;
          else
            low = mid + 1;
        } while (low < high);
        if (high < size && node->keys[high] == key)
          break;
      }
      node = node->children[high];
    }
    return node;
  }
  void BSTBTreePolicy_SetAtImpl(const uintptr_t &, const uintptr_t &);
};
struct ScriptObject {
  unsigned BSScript_Object_CountRefsToRef(const void *, VisitedSet &, unsigned) const;
};
struct ScriptStruct {
  unsigned BSScript_Struct_CountRefsToRef(const void *, VisitedSet &, unsigned) const;
};
struct ScriptArray {
  unsigned BSScript_Array_CountRefsToRef(const void *, VisitedSet &, unsigned) const;
};
extern ScriptObject *pInvalidObjValueC_f;
extern ScriptStruct *pInvalidStructValueC_f;
extern ScriptArray *pInvalidArrayValueC_f;
struct Variable {
  ScriptType type;
  union {
    const void *data;
    ScriptObject *object;
    ScriptStruct *record;
    ScriptArray *array;
  };
  unsigned BSScript_TypeInfo_GetRawType() const;
  bool isNone() const {
    unsigned raw = BSScript_TypeInfo_GetRawType();
    return !raw ||
           ((type.isArray() || raw == 1 || raw == 6 || raw == 7) && !data);
  }
};
// src: Script variable reference traversal through objects, structures and
// arrays.
unsigned BSScript_Variable_CountRefsToRef(const Variable *input, const void *target,
                       VisitedSet &visited, unsigned depth) {
  const Variable &value = *input;
  unsigned count = 0;
  if (!value.isNone()) {
    unsigned raw = value.type.rawType();
    if (!value.type.isArray()) {
      if (raw == 1) {
        ScriptObject *const &entry =
            value.BSScript_TypeInfo_GetRawType() == 1 ? value.object : pInvalidObjValueC_f;
        uintptr_t key = reinterpret_cast<uintptr_t>(entry);
        if (entry == target)
          count = 1;
        if (!visited.lookup(key)) {
          visited.BSTBTreePolicy_SetAtImpl(key, key);
          count += entry->BSScript_Object_CountRefsToRef(target, visited, depth);
        }
      } else if (raw == 7) {
        ScriptStruct *const &entry =
            value.BSScript_TypeInfo_GetRawType() == 7 ? value.record : pInvalidStructValueC_f;
        uintptr_t key = reinterpret_cast<uintptr_t>(entry);
        if (entry == target)
          count = 1;
        if (!visited.lookup(key)) {
          visited.BSTBTreePolicy_SetAtImpl(key, key);
          count += entry->BSScript_Struct_CountRefsToRef(target, visited, depth);
        }
      }
    } else {
      ScriptArray *const &entry =
          value.type.isArray() ? value.array : pInvalidArrayValueC_f;
      uintptr_t key = reinterpret_cast<uintptr_t>(entry);
      if (entry == target)
        count = 1;
      if (!visited.lookup(key)) {
        visited.BSTBTreePolicy_SetAtImpl(key, key);
        count += entry->BSScript_Array_CountRefsToRef(target, visited, depth);
      }
    }
  }
  return count;
}
}   // namespace f4m_1426f0cc0

// @f4 0x1426f1280
// <lambda_e0c11438ffc28765d30a3c3302c1bbf2>::operator()   bsscriptvariable.cpp:407
namespace f4m_1426f1290 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_143079bc8[];
const char* BSFixedString_QString(void* name);
int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_e0c11438_op_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf(buffer, sizeof(buffer), DAT_143079bc8, BSFixedString_QString(handle->name));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_1426f1290

// @f4 0x1426f12e0
// <lambda_4db643e393934408a68d5c4f18914d62>::operator()   bsscriptvariable.cpp:428
namespace f4m_1426f12f0 {
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_143079c08[];

struct FUN_1426f12f0_Struct
{
    void* unk00;
};

extern "C" void* lambda_4db643e3_op_call(FUN_1426f12f0_Struct* self, void* param_rdx)
{
    char buffer[0x400];
    void* name = BSFixedString_QString(self->unk00);
    BSsprintf(buffer, 0x400, DAT_143079c08, name);
    return BSFixedString_op_shift_left(param_rdx, buffer);
}
}   // namespace f4m_1426f12f0

// @f4 0x1426f1340
// <lambda_312354d41c9d53b3e3cca87bbffefe1f>::operator()   bsscriptvariable.cpp:458
namespace f4m_1426f1350 {
extern char DAT_143079c50[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_312354d4_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143079c50, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_1426f1350

// @f4 0x1426f13a0
// <lambda_37f85511682b6eea3f9aa523eb769f40>::operator()   bsscriptvariable.cpp:499
namespace f4m_1426f13b0 {
extern char DAT_143079cb0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_37f85511_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143079cb0, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_1426f13b0

// @f4 0x1426f1400
// <lambda_659ba9f00f15e9e5bf969b0686b6d7f5>::operator()   bsscriptvariable.cpp:529
namespace f4m_1426f1410 {
extern char DAT_143079d10[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_659ba9f0_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143079d10, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_1426f1410

// @f4 0x1426f1440
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsign   bstbtree.h:359
namespace f4m_1426f1450 {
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
}   // namespace f4m_1426f1450

// @f4 0x1426f14a0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned _   bstbtree.h:1145
namespace f4m_1426f14b0 {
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
}   // namespace f4m_1426f14b0

// @f4 0x1426f1580
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned   bstbtree.h:531
namespace f4m_1426f1590 {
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

typedef BSTBTreePolicy<unsigned __int64, unsigned __int64,
                       BSTScrapSet<unsigned __int64>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    UInt64ScrapTree;

template <>
class BSTBTreePolicy<unsigned __int64, unsigned __int64,
                     BSTScrapSet<unsigned __int64>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef unsigned __int64 Key;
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

// src: PDB, BSTBTreePolicy::InsertEntry for the unsigned __int64 scrap set.
template <>
bool UInt64ScrapTree::InsertEntry(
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
}   // namespace f4m_1426f1590

// @f4 0x1426f1860
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned   bstbtree.h:461
namespace f4m_1426f1870 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1426f1870 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1426f1870* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1426f1870 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1426f1870* f18;   // +0x18
};

struct A1426f1870 {
    void* f0;
    void* f8;
};

struct S1426f1870 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls1426f1870*, Node1426f1870*, int*, A1426f1870*, void*, void*, S1426f1870*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls1426f1870*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls1426f1870* self, Node1426f1870** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1426f1870* cur = *pp;
    A1426f1870 a;
    a.f8 = 0;
    int status = 0;
    S1426f1870 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1426f1870* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1426f1870*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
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
}   // namespace f4m_1426f1870

// @f4 0x1426f1940
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<un   bstbtree.h:507
namespace f4m_1426f1950 {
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
}   // namespace f4m_1426f1950

// @f4 0x1426f19e0
// BSScript::ErrorLogger::PostError<std::function<void __cdecl(BSFixedString &)> >   bsscripterrorlogger.h:236
namespace f4m_1426f19f0 {
extern char DAT_143079df0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143079df0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1426f19f0

// @f4 0x1426f1a60
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_312354d41c9d53b3e3cca87bbffefe1f> >   bsscriptivirtualmachine.h:537
namespace f4m_1426f1a70 {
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

extern char DAT_143079da8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143079da8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1426f1a70

// @f4 0x1426f1ae0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_37f85511682b6eea3f9aa523eb769f40> >   bsscriptivirtualmachine.h:537
namespace f4m_1426f1af0 {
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

extern char DAT_143079dc0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143079dc0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1426f1af0

// @f4 0x1426f1b60
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_4db643e393934408a68d5c4f18914d62> >   bsscriptivirtualmachine.h:537
namespace f4m_1426f1b70 {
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

extern char DAT_143079d90;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143079d90;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1426f1b70

// @f4 0x1426f1be0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_659ba9f00f15e9e5bf969b0686b6d7f5> >   bsscriptivirtualmachine.h:537
namespace f4m_1426f1bf0 {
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

extern char DAT_143079dd8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143079dd8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1426f1bf0

// @f4 0x1426f1c60
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_e0c11438ffc28765d30a3c3302c1bbf2> >   bsscriptivirtualmachine.h:537
namespace f4m_1426f1c70 {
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

extern char DAT_143079d78;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_5(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143079d78;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1426f1c70

// @f4 0x1426f1ce0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __in   bstbtree.h:966
namespace f4m_1426f1cf0 {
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
}   // namespace f4m_1426f1cf0

// @f4 0x1426f1d60
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned _   bstbtree.h:251
namespace f4m_1426f1d70 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_1426f1d70

// @f4 0x1426f1d80
// BSTBTree<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObje   bstbtree.h:1212
namespace f4m_1426f1d90 {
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
}   // namespace f4m_1426f1d90

// @f4 0x1426f1dd0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::E   bstbtree.h:212
namespace f4m_1426f1de0 {
// One block handed out by the allocator.
struct PooledBlock1426f1de0 {
    uint8_t unk00[0x30];
    void* next;     // 30
    uint8_t unk38[0x30];
    uint32_t count; // 68
};

// An allocator that keeps a current block.
struct BlockAllocator1426f1de0 {
    uint64_t lock;                 // 00
    uint32_t used;                 // 08
    uint32_t state;                // 0c
    PooledBlock1426f1de0* current; // 10
    void* freeList;                // 18
};

void BSTObjectArenaScrapAllocBase_ctor(BlockAllocator1426f1de0* allocator);
PooledBlock1426f1de0* BSTObjectArenaScrapAlloc_Allocate(BlockAllocator1426f1de0* allocator, uint32_t size);

// Constructor: initializes the allocator and takes its first block; its name is not known yet.
BlockAllocator1426f1de0* BSTBTreePolicy_ctor(BlockAllocator1426f1de0* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->state = 6;
    allocator->used = 0;
    allocator->current = 0;
    allocator->freeList = 0;
    PooledBlock1426f1de0* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->count = 0;
    block->next = 0;
    allocator->current = block;
    return allocator;
}
}   // namespace f4m_1426f1de0

// @f4 0x1426f1e20
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,unsigned __int64,BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapB   bsthashmap.h:151
namespace f4m_1426f1e30 {
struct BTreeNode;

// A node pool for a six-slot search tree.
struct BTree {
    void* memory;             // 0x00
    uint32_t count;           // 0x08
    uint32_t slots;           // 0x0C
    BTreeNode* root;          // 0x10
    BTreeNode* freeList;      // 0x18
};

// One tree node: six keys, six child links, its parent and its count.
struct BTreeNode {
    uint64_t keys[6];         // 0x00
    BTreeNode* children[6];   // 0x30
    BTreeNode* parent;        // 0x60
    uint32_t count;           // 0x68
    uint32_t flags;           // 0x6C
    uint64_t unk70;           // 0x70
    uint64_t unk78;           // 0x78
};

void BSTObjectArenaScrapAllocBase_ctor(BTree* self);
void* BSTObjectArenaScrapAlloc_Allocate(BTree* self, uint32_t bytes);

BTree* BSTHashMapBase_ctor(BTree* self)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->slots = 6;
    self->count = 0;
    self->root = 0;
    self->freeList = 0;
    BTreeNode* node = (BTreeNode*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    node->count = 0;
    node->children[0] = 0;
    self->root = node;
    return self;
}
}   // namespace f4m_1426f1e30

// @f4 0x1426f1e70
// BSTScrapSet<unsigned __int64>::BSTScrapSet<unsigned __int64>   bstscrapset.h:48
namespace f4m_1426f1e80 {
struct ScratchHeap;
struct WorkBlock
{
    void*& Next()
    {
        const size_t nextOffset = 0x30;
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + nextOffset);
    }

    uint32_t& Used()
    {
        const size_t usedOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + usedOffset);
    }
};

struct WorkPool
{
    ScratchHeap* heap;
    uint32_t size;
    uint32_t blockCapacity;
    WorkBlock* first;
    WorkBlock* last;
};

WorkPool* BSTObjectArenaScrapAllocBase_ctor(WorkPool* pool);
WorkBlock* BSTObjectArenaScrapAlloc_Allocate(WorkPool* pool, uint32_t bytes);

WorkPool* BSTScrapSet_ctor(WorkPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->blockCapacity = 6;
    pool->size = 0;
    pool->first = 0;
    pool->last = 0;
    WorkBlock* first = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    first->Used() = 0;
    first->Next() = 0;
    pool->first = first;
    return pool;
}
}   // namespace f4m_1426f1e80

// @f4 0x1426f1f00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_312354d41c9d53b3e3cca87bbffefe1f> >::CachedErrorMessageImpl<<lambda_312354d41c9d53b3e3cca87bbffefe1f> >   bsscripterrorlogger.h:159
namespace f4m_1426f1f10 {
extern char DAT_143079da8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_143079da8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1426f1f10

// @f4 0x1426f1f40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37f85511682b6eea3f9aa523eb769f40> >::CachedErrorMessageImpl<<lambda_37f85511682b6eea3f9aa523eb769f40> >   bsscripterrorlogger.h:159
namespace f4m_1426f1f50 {
extern char DAT_143079dc0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_143079dc0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1426f1f50

// @f4 0x1426f1f80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4db643e393934408a68d5c4f18914d62> >::CachedErrorMessageImpl<<lambda_4db643e393934408a68d5c4f18914d62> >   bsscripterrorlogger.h:159
namespace f4m_1426f1f90 {
// vftable of BSScript::Internal::CachedErrorMessageImpl<lambda>.  src: RTTI
extern const void* const DAT_143079d90[];

struct FixedString1426f1f90 {
    const char* data;
};
// BSFixedString default constructor.
void BSFixedString_ctor(FixedString1426f1f90* string);

// BSScript::Internal::CachedErrorMessageImpl<lambda>: base, the lambda's capture, the cached string.
struct ErrorMessage1426f1f90 {
    const void* const* vftable;   // 00
    void* capture;                // 08
    FixedString1426f1f90 cached;  // 10

    ErrorMessage1426f1f90* Internal_CachedErrorMessageImpl_ctor_3(void* lambdaCapture);
};
// ICachedErrorMessage constructor.
void BSScript_ICachedErrorMessage_ctor(ErrorMessage1426f1f90* message);

// src: RTTI - CachedErrorMessageImpl<lambda> constructor.
ErrorMessage1426f1f90* ErrorMessage1426f1f90::Internal_CachedErrorMessageImpl_ctor_3(void* lambdaCapture)
{
    BSScript_ICachedErrorMessage_ctor(this);
    capture = lambdaCapture;
    vftable = DAT_143079d90;
    BSFixedString_ctor(&cached);
    return this;
}
}   // namespace f4m_1426f1f90

// @f4 0x1426f1fc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_659ba9f00f15e9e5bf969b0686b6d7f5> >::CachedErrorMessageImpl<<lambda_659ba9f00f15e9e5bf969b0686b6d7f5> >   bsscripterrorlogger.h:159
namespace f4m_1426f1fd0 {
extern void* DAT_143079dd8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_4(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143079dd8;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1426f1fd0

// @f4 0x1426f2000
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e0c11438ffc28765d30a3c3302c1bbf2> >::CachedErrorMessageImpl<<lambda_e0c11438ffc28765d30a3c3302c1bbf2> >   bsscripterrorlogger.h:159
namespace f4m_1426f2010 {
extern void* DAT_143079d78[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_5(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143079d78;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1426f2010

// @f4 0x1426f2040
// BSScript::Internal::CachedErrorMessageImpl<std::function<void __cdecl(BSFixedString &)> >::CachedErrorMessageImpl<std::function<void __cdecl(BSFixedString &)> >   bsscripterrorlogger.h:159
namespace f4m_1426f2050 {
extern void* DAT_143079df0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_6(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143079df0;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_1426f2050

// @f4 0x1426f20d0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::   bstbtree.h:237
namespace f4m_1426f20e0 {
struct Node_1426f20e0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1426f20e0* next;
    };
    uint32_t count;
};

struct Tree_1426f20e0;
extern "C" void BSTBTreePolicy_ClearNode(Tree_1426f20e0* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1426f20e0* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_1426f20e0* self);

struct Tree_1426f20e0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1426f20e0* root;
    Node_1426f20e0* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_1426f20e0::BSTBTreePolicy_dtor() {
    Node_1426f20e0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1426f20e0* cur = freeList; cur != nullptr; ) {
        Node_1426f20e0* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1426f20e0

// @f4 0x1426f21b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_312354d41c9d53b3e3cca87bbffefe1f> >::~CachedErrorMessageImpl<<lambda_312354d41c9d53b3e3cca87bbffefe1f> >
namespace f4m_1426f21c0 {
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
}   // namespace f4m_1426f21c0

// @f4 0x1426f21d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37f85511682b6eea3f9aa523eb769f40> >::~CachedErrorMessageImpl<<lambda_37f85511682b6eea3f9aa523eb769f40> >
namespace f4m_1426f21e0 {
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
}   // namespace f4m_1426f21e0

// @f4 0x1426f21f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4db643e393934408a68d5c4f18914d62> >::~CachedErrorMessageImpl<<lambda_4db643e393934408a68d5c4f18914d62> >
namespace f4m_1426f2200 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1426f2200

// @f4 0x1426f2210
// BSScript::Internal::CachedErrorMessageImpl<<lambda_659ba9f00f15e9e5bf969b0686b6d7f5> >::~CachedErrorMessageImpl<<lambda_659ba9f00f15e9e5bf969b0686b6d7f5> >
namespace f4m_1426f2220 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1426f2220

// @f4 0x1426f2230
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e0c11438ffc28765d30a3c3302c1bbf2> >::~CachedErrorMessageImpl<<lambda_e0c11438ffc28765d30a3c3302c1bbf2> >
namespace f4m_1426f2240 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1426f2240

// @f4 0x1426f2250
// BSScript::Internal::CachedErrorMessageImpl<std::function<void __cdecl(BSFixedString &)> >::~CachedErrorMessageImpl<std::function<void __cdecl(BSFixedString &)> >
namespace f4m_1426f2260 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1426f2260

// @f4 0x1426f2340
// std::_Func_class<bool,BSScript::Object const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_1426f2350 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1426f2350

// @f4 0x1426f2380
// BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1426f2390 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BSScript_Array_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_destructor(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_destructor(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            BSScript_Array_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1426f2390

// @f4 0x1426f2420
// BSTSmartPointer<BSScript::Struct,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1426f2430 {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BSScript_Struct_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_destructor_2(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_destructor_2(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            BSScript_Struct_dtor(object);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1426f2430

// @f4 0x1426f24c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_312354d41c9d53b3e3cca87bbffefe1f> >::`scalar deleting destructor'
namespace f4m_1426f24d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_312354d4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_312354d4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_312354d4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_312354d4* CachedErrorMessageImpl_312354d4::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1426f24d0

// @f4 0x1426f2530
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37f85511682b6eea3f9aa523eb769f40> >::`scalar deleting destructor'
namespace f4m_1426f2540 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_37f85511 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_37f85511* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_37f85511* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_37f85511* CachedErrorMessageImpl_37f85511::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1426f2540

// @f4 0x1426f25a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4db643e393934408a68d5c4f18914d62> >::`scalar deleting destructor'
namespace f4m_1426f25b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4db643e3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4db643e3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4db643e3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4db643e3* CachedErrorMessageImpl_4db643e3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1426f25b0

// @f4 0x1426f2610
// BSScript::Internal::CachedErrorMessageImpl<<lambda_659ba9f00f15e9e5bf969b0686b6d7f5> >::`scalar deleting destructor'
namespace f4m_1426f2620 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_659ba9f0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_659ba9f0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_659ba9f0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_659ba9f0* CachedErrorMessageImpl_659ba9f0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1426f2620

// @f4 0x1426f2680
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e0c11438ffc28765d30a3c3302c1bbf2> >::`scalar deleting destructor'
namespace f4m_1426f2690 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_e0c11438 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_e0c11438* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_e0c11438* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_e0c11438* CachedErrorMessageImpl_e0c11438::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1426f2690

// @f4 0x1426f26f0
// BSScript::Internal::CachedErrorMessageImpl<std::function<void __cdecl(BSFixedString &)> >::`scalar deleting destructor'
namespace f4m_1426f2700 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_StdFunction {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_StdFunction* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_StdFunction* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<std::function<void(BSFixedString&)>>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_StdFunction* CachedErrorMessageImpl_StdFunction::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1426f2700

// @f4 0x1426f2760
// BSTScrapSet<unsigned __int64>::Entry::`scalar deleting destructor'
namespace f4m_1426f2770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426f2770

// @f4 0x1426f27d0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1426f27e0 {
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
}   // namespace f4m_1426f27e0

// @f4 0x1426f2820
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1426f2830 {
struct PooledTreeNode {
    uint64_t keys[6];
    PooledTreeNode* children[7];
    uint32_t keyCount;
};

struct PooledSearchTree {
    void* allocatorState;
    uint32_t size;
    uint32_t capacity;
    PooledTreeNode* root;
    PooledTreeNode* freeNodes;

    void Clear(bool releaseCachedNodes);
};

extern void BSTBTreePolicy_ClearNode(PooledSearchTree* tree, PooledTreeNode** root,
                         uint32_t* scratch, bool releaseNodes);
extern void BSTObjectArenaScrapAlloc_Deallocate(PooledSearchTree* tree, PooledTreeNode* node);

// src: reasoned name from recursive tree clearing and cached-node release.
void PooledSearchTree::Clear(bool releaseCachedNodes) {
    uint32_t scratch;
    BSTBTreePolicy_ClearNode(this, &root, &scratch, releaseCachedNodes);
    if (releaseCachedNodes) {
        PooledTreeNode* node = freeNodes;
        while (node) {
            PooledTreeNode* removed = node;
            node = node->children[0];
            BSTObjectArenaScrapAlloc_Deallocate(this, removed);
        }
    }
    size = 0;
}
}   // namespace f4m_1426f2830

// @f4 0x1426f2880
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_1426f2890 {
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
}   // namespace f4m_1426f2890

// @f4 0x1426f28c0
// BSScript::TypeInfo::GetArrayRawType   bsscripttypeinfo.h:137
namespace f4m_1426f28d0 {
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

        static RawType GetElementType(RawType aeType)
        {
            return (unsigned int)(aeType - kArrayObject) <= kArrayStruct - kArrayObject ? (RawType)(aeType - kArrayOffset) : aeType;
        }

        RawType GetArrayRawType() const;

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // The raw type of the elements of an array type (kNone when it is not an array).
    // src: PC_PDB_2019 0x1426f28d0
    TypeInfo::RawType TypeInfo::GetArrayRawType() const
    {
        return IsArray() ? GetElementType(GetRawType()) : kNone;
    }
}
}   // namespace f4m_1426f28d0

// @f4 0x1426f2950
// BSScript::Internal::CachedErrorMessageImpl<<lambda_312354d41c9d53b3e3cca87bbffefe1f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1426f2960 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_143079c50[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_312354d41c9d53b3e3cca87bbffefe1f>
class CachedErrorMessage_1426f2960 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_312354d4...>; format "Array handle 0x%016I64X is missing from the array table -...")
void CachedErrorMessage_1426f2960::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_143079c50, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_1426f2960

// @f4 0x1426f2a00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_37f85511682b6eea3f9aa523eb769f40> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1426f2a10 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_143079cb0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_37f85511682b6eea3f9aa523eb769f40>
class CachedErrorMessage_1426f2a10 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_37f85511...>; format "Object handle 0x%016I64X is missing from the object table...")
void CachedErrorMessage_1426f2a10::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_143079cb0, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_1426f2a10

// @f4 0x1426f2b60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_659ba9f00f15e9e5bf969b0686b6d7f5> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1426f2b70 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_143079d10[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_659ba9f00f15e9e5bf969b0686b6d7f5>
class CachedErrorMessage_1426f2b70 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_659ba9f0...>; format "Struct handle 0x%016I64X is missing from the struct table...")
void CachedErrorMessage_1426f2b70::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_143079d10, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_1426f2b70

// @f4 0x1426f2cc0
// BSScript::Internal::CachedErrorMessageImpl<std::function<void __cdecl(BSFixedString &)> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1426f2cd0 {
struct BSFixedString_1426f2cd0 {
    const char* data;
    bool operator==(const BSFixedString_1426f2cd0& rhs) const { return data == rhs.data; }
};

struct Provider_1426f2cd0 {
    void (**vtbl)(...);
    void GetMsg(BSFixedString_1426f2cd0* dst) {
        reinterpret_cast<void (*)(Provider_1426f2cd0*, BSFixedString_1426f2cd0*)>(vtbl[2])(this, dst);
    }
};

struct Holder_1426f2cd0 {
    uint8_t pad0[0x18];
    Provider_1426f2cd0* provider;
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1426f2cd0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern void (__cdecl *DAT_142c178d0)();
    void QEmptyString_2_destroy_empty();
    int atexit(void (*fn)());
    BSFixedString_1426f2cd0* BSFixedString_ctor_2(BSFixedString_1426f2cd0* self, const char* s);
    BSFixedString_1426f2cd0* BSFixedString_op_assign(BSFixedString_1426f2cd0* self, const BSFixedString_1426f2cd0& rhs);
}

__declspec(noreturn) static inline void NoreturnCall_1426f2cd0() {
    DAT_142c178d0();
}

struct CachedErrorMessageImpl_1426f2cd0 {
    void* vtbl;
    Holder_1426f2cd0* holder;
    BSFixedString_1426f2cd0 cachedMsg;
    void GetErrorMsg(BSFixedString_1426f2cd0* arMessage) const;
};

// Formats and caches the error message string from the provider on first query.
// src: PC_PDB_2019 0x1426f2cd0
void CachedErrorMessageImpl_1426f2cd0::GetErrorMsg(BSFixedString_1426f2cd0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    if (cachedMsg == DAT_1458d4170) {
        Provider_1426f2cd0* p = holder->provider;
        if (!p) {
            NoreturnCall_1426f2cd0();
        }
        p->GetMsg(const_cast<BSFixedString_1426f2cd0*>(&cachedMsg));
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_1426f2cd0

// @f4 0x1426f2d80
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1426f2d90 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1426f2d90

// @f4 0x1426f2e00
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1426f2e10 {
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
}   // namespace f4m_1426f2e10

// @f4 0x1426f2e60
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::QContainsKeyImpl   bstbtree.h:347
namespace f4m_1426f2e70 {
struct BTreeNode_1426f2e70
{
    uint64_t keys[6];
    BTreeNode_1426f2e70* children[7];
    uint32_t count;
};

struct BTreeSet_1426f2e70
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode_1426f2e70* root;
};
bool BSTBTreePolicy_QContainsKeyImpl(BTreeSet_1426f2e70* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode_1426f2e70* node = set->root;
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
}   // namespace f4m_1426f2e70

// @f4 0x1426f2f50
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_1426f2f60 {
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
}   // namespace f4m_1426f2f60

// @f4 0x1426f30c0
// BSTBTreePolicy<unsigned __int64,unsigned __int64,BSTScrapSet<unsigned __int64>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1426f30d0 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1426f30d0

// @f4 0x142b47680
// BSScript::`anonymous namespace'::`dynamic initializer for 'pInvalidArrayValueC''   bsscriptvariable.cpp:32
namespace f4m_142b47690 {
void atexit_f(void (*)());
void BSScript_destroy_pInvalidArrayValueC();

void BSScript_init_pInvalidArrayValueC()
{
    atexit_f(BSScript_destroy_pInvalidArrayValueC);
}
}   // namespace f4m_142b47690

// @f4 0x142b47690
// BSScript::`anonymous namespace'::`dynamic initializer for 'pInvalidObjValueC''   bsscriptvariable.cpp:30
namespace f4m_142b476a0 {
void atexit_f(void (*)());
void BSScript_destroy_pInvalidObjValueC();

void BSScript_init_pInvalidObjValueC()
{
    atexit_f(BSScript_destroy_pInvalidObjValueC);
}
}   // namespace f4m_142b476a0

// @f4 0x142b476a0
// BSScript::`anonymous namespace'::`dynamic initializer for 'pInvalidStructValueC''   bsscriptvariable.cpp:31
namespace f4m_142b476b0 {
void atexit_f(void (*)());
void BSScript_destroy_pInvalidStructValueC();

void BSScript_init_pInvalidStructValueC()
{
    atexit_f(BSScript_destroy_pInvalidStructValueC);
}
}   // namespace f4m_142b476b0

// @f4 0x142b476b0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b476c0 {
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
}   // namespace f4m_142b476c0

// @f4 0x142b476e0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b476f0 {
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
}   // namespace f4m_142b476f0

// @f4 0x142b47710
// BSScript::`anonymous namespace'::`dynamic initializer for 'sInvalidStringValueC''   bsscriptvariable.cpp:29
namespace f4m_142b47720 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned char sInvalidStringValueC_f[];
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty();
void BSScript_destroy_sInvalidStringValueC();

void BSScript_init_sInvalidStringValueC()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_ctor_3(sInvalidStringValueC_f, DAT_1458d4170);
    atexit_f(BSScript_destroy_sInvalidStringValueC);
}
}   // namespace f4m_142b47720

// @f4 0x142b47770
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b47780 {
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
}   // namespace f4m_142b47780

// @f4 0x142b477a0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b477b0 {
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
}   // namespace f4m_142b477b0

// @f4 0x142b477d0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b477e0 {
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
}   // namespace f4m_142b477e0

// @f4 0x142c07200
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'InvalidVarValueC''
namespace f4m_142c07210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InvalidVarValueC_f;
void BSScript_Variable_Cleanup(void *object);

void BSScript_destroy_InvalidVarValueC() { BSScript_Variable_Cleanup(&InvalidVarValueC_f); }
}   // namespace f4m_142c07210

// @f4 0x142c07210
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'pInvalidArrayValueC''
namespace f4m_142c07220 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Shared_FUN_142718050
{
public:
    ~Shared_FUN_142718050() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;     // 0x00
};

extern Shared_FUN_142718050* pInvalidArrayValueC_f;

void BSScript_destroy_pInvalidArrayValueC()
{
    Shared_FUN_142718050* p = pInvalidArrayValueC_f;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete p;
}
}   // namespace f4m_142c07220

// @f4 0x142c07270
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'pInvalidObjValueC''
namespace f4m_142c07280 {
struct ScriptObject;
struct MemoryManager;

extern ScriptObject* pInvalidObjValueC_f;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

uint32_t BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

void BSScript_destroy_pInvalidObjValueC()
{
    ScriptObject* object = pInvalidObjValueC_f;
    if (object && BSScript_Object_DecRef(object) == 0)
    {
        BSScript_Object_dtor(object);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
}
}   // namespace f4m_142c07280

// @f4 0x142c072d0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'pInvalidStructValueC''
namespace f4m_142c072e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
struct Shared_142c072e0 {
    long references;  // 00
};
extern Shared_142c072e0* pInvalidStructValueC_f;
void BSScript_Struct_dtor(Shared_142c072e0* object);

// Drops the reference held at 0x14671e5e8; on the last one destroys the object (BSScript_Struct_dtor) and frees it on the engine heap.
void BSScript_destroy_pInvalidStructValueC()
{
    Shared_142c072e0* object = pInvalidStructValueC_f;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BSScript_Struct_dtor(object);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_142c072e0

// @f4 0x142c07330
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07340

// @f4 0x142c07340
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07350

// @f4 0x142c07350
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sInvalidStringValueC''
namespace f4m_142c07360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sInvalidStringValueC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sInvalidStringValueC() { BSFixedString_dtor(&sInvalidStringValueC_f); }
}   // namespace f4m_142c07360

// @f4 0x142c07360
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07370

// @f4 0x142c07370
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07380

// @f4 0x142c07380
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07390
