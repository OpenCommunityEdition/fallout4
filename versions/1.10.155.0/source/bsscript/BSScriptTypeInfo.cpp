#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1426fcb30
// BSScript::TypeInfo::TypeInfo   bsscripttypeinfo.cpp:22
namespace f4m_1426fcb40 {
// src: PC_PDB_2019 0x1426fcb40
// BSScript::TypeInfo::TypeInfo(const BSTSmartPointer<ObjectTypeInfo>&, bool): stores the object type
// pointer (tagged with the array bit) or, without a type, the raw object / object-array type code.

namespace BSScript
{
	class ObjectTypeInfo;

	template <class T>
	class BSTSmartPointer
	{
	public:
		T* get() const { return pPtr; }
		T* pPtr;
	};

	class TypeInfo
	{
	public:
		enum RawType
		{
			kObject = 1,
			kObjectArray = 11
		};

		union Data
		{
			RawType eRawType;
			ObjectTypeInfo* pComplexTypeInfo;
			uintptr_t uiRawValue;
		};

		TypeInfo* BSScript_TypeInfo_ctor(const BSTSmartPointer<ObjectTypeInfo>& arObjTypeInfo, bool abIsArray);

		Data kData;
	};

	TypeInfo* TypeInfo::BSScript_TypeInfo_ctor(const BSTSmartPointer<ObjectTypeInfo>& arObjTypeInfo, bool abIsArray)
	{
		if (arObjTypeInfo.get())
		{
			uintptr_t uiValue = reinterpret_cast<uintptr_t>(arObjTypeInfo.get());
			if (abIsArray)
				uiValue |= 1;
			kData.uiRawValue = uiValue;
		}
		else
		{
			Data kType;
			kType.eRawType = abIsArray ? kObjectArray : kObject;
			kData = kType;
		}
		return this;
	}
}
}   // namespace f4m_1426fcb40

// @f4 0x1426fcb70
// BSScript::TypeInfo::TypeInfo   bsscripttypeinfo.cpp:31
namespace f4m_1426fcb80 {
uint64_t BSScript_TypeInfo_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint8_t>(arg3) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1) = (arg2 | 1);
            return arg1;
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1) = (static_cast<uint8_t>(arg3) != 0) ? 11 : 1;
    return arg1;
}
}   // namespace f4m_1426fcb80

// @f4 0x1426fcbb0
// BSScript::TypeInfo::TypeInfo   bsscripttypeinfo.cpp:48
namespace f4m_1426fcbc0 {
// Sets a tag/handle: bit 0 of an existing non-zero handle is set when asked,
// otherwise a small default code is stored. Returns the destination.
uint64_t* BSScript_TypeInfo_ctor_3(uint64_t* out, uint64_t* handle, bool setBit)
{
    if (*handle) {
        uint64_t value = *handle;
        if (setBit) {
            value |= 1;
        }
        *out = value;
    } else {
        union {
            uint32_t code;
            uint64_t value;
        } temp;
        temp.code = setBit ? 0x11 : 7;
        *out = temp.value;
    }
    return out;
}
}   // namespace f4m_1426fcbc0

// @f4 0x1426fcbf0
// BSScript::TypeInfo::TypeInfo   bsscripttypeinfo.cpp:57
namespace f4m_1426fcc00 {
uint64_t BSScript_TypeInfo_ctor_4(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint8_t>(arg3) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1) = (arg2 | 1);
            return arg1;
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1) = (static_cast<uint8_t>(arg3) != 0) ? 0x11 : 7;
    return arg1;
}
}   // namespace f4m_1426fcc00

// @f4 0x1426fcc30
// BSScript::TypeInfo::GetObjectTypeInfo   bsscripttypeinfo.cpp:73
namespace f4m_1426fcc40 {
namespace BSScript
{
class ObjectTypeInfo;
class IComplexType;

class TypeInfo
{
public:
    enum RawType : unsigned int
    {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct,
        kObjectArray = 11,
        kStructArray = 17,
        kArrayEnd
    };

    ObjectTypeInfo* GetObjectTypeInfo() const;

private:
    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

    IComplexType* QComplexTypePtr() const;

    union
    {
        RawType rawType;
        uintptr_t bits;
        IComplexType* complexType;
    };
};

class IComplexType
{
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class ObjectTypeInfo : public IComplexType
{};

inline IComplexType* TypeInfo::QComplexTypePtr() const
{
    if (rawType < kArrayEnd)
        return nullptr;
    if (IsArray())
        return reinterpret_cast<IComplexType*>(bits & ~uintptr_t(1));
    return complexType;
}

// src: PC_PDB_2019 0x1426fcc40
ObjectTypeInfo* TypeInfo::GetObjectTypeInfo() const
{
    if (IsArray())
        return nullptr;
    IComplexType* type = QComplexTypePtr();
    if (type && type->GetRawType() == kObject)
        return static_cast<ObjectTypeInfo*>(type);
    return nullptr;
}
} // namespace BSScript
}   // namespace f4m_1426fcc40

// @f4 0x1426fcc90
// BSScript::TypeInfo::GetStructTypeInfo   bsscripttypeinfo.cpp:80
namespace f4m_1426fcca0 {
class IComplexType
{
public:
    virtual ~IComplexType();
    virtual uint32_t GetType() const;
};

class StructTypeInfo;

// Script type id: a raw type below 0x12, otherwise a complex type pointer whose low bit marks an array.
class TypeInfo
{
public:
    union
    {
        uint64_t raw;
        uint32_t rawType;
        IComplexType* complexType;
    };

    bool IsArrayRawType() const { return rawType - 11 <= 6; }
    bool IsArrayRawTypeRange() const { return rawType >= 11 && rawType <= 17; }
    bool IsComplex() const { return rawType >= 0x12; }

    StructTypeInfo* BSScript_TypeInfo_GetStructTypeInfo() const;
};

// Returns the struct type described by this type, or null when it is not a single struct.
StructTypeInfo* TypeInfo::BSScript_TypeInfo_GetStructTypeInfo() const
{
    if (!IsArrayRawType() && IsComplex())
    {
        uint64_t value = raw;
        if (!(raw & 1))
        {
            // Strip the array flag from the complex type pointer.
            if (IsArrayRawTypeRange() || (value & 1))
                value &= ~static_cast<uint64_t>(1);
            IComplexType* type = reinterpret_cast<IComplexType*>(value);
            if (type && type->GetType() == 7)
                return reinterpret_cast<StructTypeInfo*>(type);
        }
    }
    return 0;
}
}   // namespace f4m_1426fcca0

// @f4 0x1426fccf0
// BSScript::TypeInfo::GetArrayObjectTypeInfo   bsscripttypeinfo.cpp:87
namespace f4m_1426fcd00 {
struct Castable_1426fcd00
{
    virtual void unk00();
    virtual uint32_t unk08();
};

struct TaggedValue_1426fcd00
{
    uint64_t value;                      
};

Castable_1426fcd00* BSScript_TypeInfo_GetArrayObjectTypeInfo(TaggedValue_1426fcd00* obj)
{
    uint32_t type = (uint32_t)obj->value;

    if ((type >= 0xb && type <= 0x11) || (type >= 0x12 && (type & 1) != 0))
    {
        if (type >= 0x12)
        {
            uint64_t ptr;
            if ((type >= 0xb && type <= 0x11) || (obj->value & 1) != 0)
                ptr = obj->value & ~(uint64_t)1;
            else
                ptr = obj->value;

            if (ptr != 0)
            {
                if (((Castable_1426fcd00*)ptr)->unk08() == 1)
                    return (Castable_1426fcd00*)ptr;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1426fcd00

// @f4 0x1426fcd50
// BSScript::TypeInfo::GetArrayStructTypeInfo   bsscripttypeinfo.cpp:94
namespace f4m_1426fcd60 {
typedef int64_t code_t(...);

int64_t * BSScript_TypeInfo_GetArrayStructTypeInfo(uint64_t * __restrict a1)
{
  int64_t *pl3;
  int i2;
  uint32_t u1;

  u1 = (int32_t)*a1;
  if (((u1 - 0xb <= 6) || ((u1 >= 0x12 && ((u1 & 1) != 0)))) && (u1 >= 0x12)) {
    if (((unsigned int)((unsigned int)*a1) - 0xb <= 6) || (pl3 = (int64_t *)*a1, 0 != ((uint64_t)pl3 & 1))) {
      pl3 = (int64_t *)(*a1 & 0xfffffffffffffffe);
    }
    if ((int64_t *)0x0 != pl3) {
      i2 = (unsigned int)((**(code_t **)(*pl3 + 8))(pl3));
      if (i2 == 7) {
        return pl3;
      }
    }
  }
  return (int64_t *)0x0;
}
}   // namespace f4m_1426fcd60

// @f4 0x1426fcdb0
// BSScript::IComplexType::~IComplexType   bsscripttypeinfo.cpp:99
namespace f4m_1426fcdc0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a888[];
}

void BSScript_IComplexType_dtor(void* self)
{
    *(void**)self = DAT_14307a888;
}
}   // namespace f4m_1426fcdc0

// @f4 0x1426fcdc0
// BSSwap<BSScript::IComplexType *>   bscoreutils.h:112
namespace f4m_1426fcdd0 {
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeQwordFieldsAt0And0_1426fcdd0(uint64_t* a, uint64_t* b) {
    const uint64_t first = a[0];
    const uint64_t second = b[0];
    b[0] = first;
    a[0] = second;
}
}   // namespace f4m_1426fcdd0

// @f4 0x1426fcdd0
// std::move<BSScript::IComplexType * &>   type_traits:1790
namespace f4m_1426fcde0 {
// Returns the object it is handed unchanged.
void* std_move(void* object)
{
    return object;
}
}   // namespace f4m_1426fcde0

// @f4 0x1426fcde0
// BSScript::IComplexType::`scalar deleting destructor'
namespace f4m_1426fcdf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307a888[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSScript_IComplexType_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307a888;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fcdf0

// @f4 0x1426fce30
// BSScript::ObjectTypeInfo::AsThisType   bsscriptobjecttypeinfo.h:78
namespace f4m_1426fce40 {
class Value_1426fce40 {
public:
    virtual void Unk00();
    virtual int32_t GetType();  // slot 1
};

// The value when it has type 1, otherwise null.
Value_1426fce40* BSScript_ObjectTypeInfo_AsThisType(Value_1426fce40* value)
{
    if (value && value->GetType() == 1) {
        return value;
    }
    return 0;
}
}   // namespace f4m_1426fce40

// @f4 0x1426fce60
// BSScript::StructTypeInfo::AsThisType   bsscriptstructtypeinfo.h:61
namespace f4m_1426fce70 {
class Value_1426fce70 {
public:
    virtual void Unk00();
    virtual int32_t GetType();  // slot 1
};

// The value when it has type 7, otherwise null.
Value_1426fce70* BSScript_StructTypeInfo_AsThisType(Value_1426fce70* value)
{
    if (value && value->GetType() == 7) {
        return value;
    }
    return 0;
}
}   // namespace f4m_1426fce70

// @f4 0x142b478f0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b47900 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b47900

// @f4 0x142b47920
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b47930 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b47930

// @f4 0x142b47950
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b47960 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b47960

// @f4 0x142b47980
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b47990 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b47990

// @f4 0x142b479b0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b479c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b479c0

// @f4 0x142c073e0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c073f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c073f0

// @f4 0x142c073f0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07400

// @f4 0x142c07400
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07410

// @f4 0x142c07410
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07420

// @f4 0x142c07420
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07430
