#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <stdint.h>
#include <functional>
#include <cstdlib>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413dea90
// BSAutoLock<BSScript::Array,BSAutoLockDefaultPolicy>::BSAutoLock<BSScript::Array,BSAutoLockDefaultPolicy>   bsautolock.h:99
namespace f4m_1413deaa0 {
void BSSpinLock_Lock(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSAutoLock_ctor(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = p1;
    BSSpinLock_Lock((p1 + 0x10), 0);
    return p0;
}
}   // namespace f4m_1413deaa0

// @f4 0x1413e3720
// BSScript::Variable::IsNone   bsscriptvariable.h:80
namespace f4m_1413e3730 {
namespace BSScript
{
class IComplexType;
class Object;
class Struct;
class Array;

class TypeInfo
{
public:
    enum RawType : unsigned int {
        kNone, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kObjectArray = 11, kStructArray = 17, kArrayEnd
    };

    RawType GetRawType() const;
    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

private:
    union {
        RawType rawType;
        uintptr_t bits;
        IComplexType* complexType;
    };
};

class Variable
{
public:
    bool IsNone() const;

private:
    TypeInfo type;
    union {
        void* pointer;
        Object* object;
        Struct* structure;
        Variable* variable;
        Array* array;
    } value;
};

// src: PC_PDB_2019 0x1413e3730
bool Variable::IsNone() const
{
    const TypeInfo::RawType rawType = type.GetRawType();
    return rawType == TypeInfo::kNone ||
           ((type.IsArray() || rawType == TypeInfo::kObject ||
             rawType == TypeInfo::kVar || rawType == TypeInfo::kStruct) && !value.pointer);
}
}
}   // namespace f4m_1413e3730
