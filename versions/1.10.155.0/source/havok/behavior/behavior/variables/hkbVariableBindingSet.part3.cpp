#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <windows.h>
#include "havok_base.h"

// @f4 0x1419b60d0
// hkbVariableBindingSet::copyVariablesToMembers   hkbvariablebindingset.cpp:38
namespace f4m_1419b60e0 {
class hkbBindable { public: char pad[0x29]; bool m_hasEnableChanged; };
struct hkbSyncVariableSetup { char pad[8]; };
struct hkbBehaviorGraph { char pad0[0xc8]; void* m_rootGenerator; char pad1[0x1ac - 0xd0]; bool m_hasChanged; bool m_changed2; };

struct hkbVariableBindingSet {
	struct Binding { char pad[0x10]; int m_memberOffset; char pad2[0x28 - 0x14]; };
	void* vptr; char pad[8];
	Binding* m_data; int m_size; int m_cap; int m_indexOfBindingToEnable;
	void copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, bool reverse, hkbBindable* bindable, hkbBehaviorGraph* rootBehavior) throw();
};
struct hkbVariableBindingSetUtils {
	static void copyVariablesToMembersInternal(hkbSyncVariableSetup& syncVariableSetup, const hkbVariableBindingSet::Binding& b, bool isBindingToEnable, hkbBindable* bindable, const bool reverse);
};

// src: PC_PDB_2019 0x1419b60e0
void hkbVariableBindingSet::copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, bool reverse, hkbBindable* __restrict bindable, hkbBehaviorGraph* rootBehavior)
{
	if (rootBehavior->m_rootGenerator != 0) {
		const int n = m_size;
		for (int i = 0; i < n; i++) {
			const Binding& b = *(m_data + i);
			if (0 < (&b.m_memberOffset)[0]) {
				hkbVariableBindingSetUtils::copyVariablesToMembersInternal(syncVariableSetup, b, i == m_indexOfBindingToEnable, bindable, reverse);
			}
		}
		bool c;
		auto t1 = rootBehavior->m_changed2;
		if (t1 || (&bindable->m_hasEnableChanged)[0]) c = true; else c = false;
		rootBehavior->m_changed2 = c;
		if ((&rootBehavior->m_hasChanged)[0] || c) c = true;
		rootBehavior->m_hasChanged = c;
	}
}
}   // namespace f4m_1419b60e0

// @f4 0x1419b61b0
// hkbVariableBindingSet::copyVariableToEnable   hkbvariablebindingset.cpp:78
namespace f4m_1419b61c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x8];
    int m20;
    unsigned char hkbVariableBindingSet_copyVariableToEnable(void* apArg2, Object3* apArg3, Object2* apArg4);
};

struct Object2
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac;
    unsigned char m1ad;
};

struct Object3
{
    uint8_t pad0[0x29];
    unsigned char m29;
};

void hkbVariableBindingSetUtils_copyVariablesToMembersInternal(void*, void*, unsigned char, void*, unsigned char);

unsigned char Object::hkbVariableBindingSet_copyVariableToEnable(void* apArg2, Object3* apArg3, Object2* apArg4)
{
    auto t1 = (uint8_t*)this->m10;
    hkbVariableBindingSetUtils_copyVariablesToMembersInternal(apArg2, t1 + (__int64)this->m20 * 40, 1, apArg3, 0);
    unsigned char value;
    if (apArg4->m1ad == 0 && apArg3->m29 == 0) {
        value = 0;
    } else {
        value = 1;
    }
    (&apArg4->m1ad)[0] = value;
    if ((&apArg4->m1ac)[0] == 0 && !value)
    {
        (&apArg4->m1ac)[0] = value;
        return value;
    }
    (&apArg4->m1ac)[0] = 1;
    return value;
}
}   // namespace f4m_1419b61c0

// @f4 0x1419b6240
// hkbVariableBindingSet::addBinding   hkbvariablebindingset.cpp:95
namespace f4m_1419b6250 {
// src: PC_PDB_2019 0x1419b6250
class hkMemoryAllocator;
struct hkArrayUtil { static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize) throw(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
namespace hkString { int strCmp(const char* a, const char* b) throw(); }
class hkStringPtr {
public:
    hkStringPtr(const char* s) throw();
    hkStringPtr(const hkStringPtr& o) throw();
    ~hkStringPtr() throw();
    const char* m_s;
};
struct Binding {
    hkStringPtr memberPath;
    void* memberClass;
    int offsetInObjectPlusOne;
    int offsetInArrayPlusOne;
    int rootVariableIndex;
    int variableIndex;
    char bitIndex;
    char bindingType;
    char memberType;
    char variableType;
    char flags;
    Binding(const char* p) throw() : memberPath(p) {}
    void* operator new(unsigned long long, void* p) throw() { return p; }
    void operator delete(void*, void*) throw() {}
};
struct BindingArray {
    Binding* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbVariableBindingSet {
public:
    char base[0x10];
    BindingArray m_bindings;
    int m_indexOfBindingToEnable;
    void addBinding(const char* memberPath, int variableIndex, int bindingType, int bitIndex);
};
void hkbVariableBindingSet::addBinding(const char* memberPath, int variableIndex, int bindingType, int bitIndex)
{
    if (hkString::strCmp(memberPath, "enable") == 0)
        m_indexOfBindingToEnable = m_bindings.m_size;
    Binding binding(memberPath);
    binding.memberClass = 0;
    binding.offsetInObjectPlusOne = 0;
    binding.offsetInArrayPlusOne = 0;
    binding.rootVariableIndex = -1;
    binding.variableIndex = variableIndex;
    binding.bitIndex = (char)bitIndex;
    binding.bindingType = (char)bindingType;
    binding.memberType = 0;
    binding.variableType = -1;
    binding.flags = 0;
    if (m_bindings.m_size == (m_bindings.m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &m_bindings, sizeof(Binding));
    Binding* dst = m_bindings.m_data + m_bindings.m_size;
    if (dst)
        new (dst) Binding(binding);
    ++m_bindings.m_size;
}
}   // namespace f4m_1419b6250

// @f4 0x1419b6380
// hkbVariableBindingSet::removeBinding   hkbvariablebindingset.cpp:112
namespace f4m_1419b6390 {
class hkbVariableBindingSet : public hkReferencedObject {
public:
    struct Binding {
        enum BindingType {
            BINDING_TYPE_VARIABLE,
            BINDING_TYPE_CHARACTER_PROPERTY
        };

        hkStringPtr m_memberPath;
        hkUint8 m_memberMetadata[0x14];
        int m_variableIndex;
        hkInt8 m_bitIndex;
        hkEnum<BindingType, hkInt8> m_bindingType;
        hkUint8 m_typeMetadata[6];
    };

    void removeBinding(const char* memberPath, int variableIndex, Binding::BindingType bindingType, int bitIndex);

private:
    hkArray<Binding> m_bindings;
    int m_indexOfBindingToEnable;
};

// src: PC_PDB_2019 0x1419b6390
void hkbVariableBindingSet::removeBinding(const char* memberPath, int variableIndex,
                                          Binding::BindingType bindingType, int bitIndex)
{
    for (int i = 0; i < m_bindings.getSize(); ++i) {
        const Binding& binding = m_bindings[i];
        if (hkString::strCmp(binding.m_memberPath.cString(), memberPath) == 0 &&
            binding.m_variableIndex == variableIndex && binding.m_bitIndex == bitIndex &&
            binding.m_bindingType == bindingType) {
            m_bindings.removeAt(i);
            if (i == m_indexOfBindingToEnable)
                m_indexOfBindingToEnable = -1;
            else if (m_indexOfBindingToEnable == m_bindings.getSize())
                m_indexOfBindingToEnable = i;
            break;
        }
    }
}
}   // namespace f4m_1419b6390

// @f4 0x1419b6490
// hkbVariableBindingSet::removeAllBindings   hkbvariablebindingset.cpp:129
namespace f4m_1419b64a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkStringPtr
{
    uint8_t unknown000[8];
    ~hkStringPtr();
};

struct Binding
{
    hkStringPtr unknown000;
    uint8_t unknown008[0x20];
};

struct hkbVariableBindingSet
{
    uint8_t unknown000[0x10];
    Binding* bindings;
    int count;
    uint8_t unknown01c[0x4];
    int unknown020;
};

void hkbVariableBindingSet_removeAllBindings(hkbVariableBindingSet* object)
{
    Binding* bindings = object->bindings;
    int count = object->count;
    for (int index = count - 1; index >= 0; --index)
        bindings[index].unknown000.~hkStringPtr();
    object->unknown020 = -1;
    object->count = 0;
}
}   // namespace f4m_1419b64a0

// @f4 0x1419b64f0
// hkbVariableBindingSet::removeBindingsByType   hkbvariablebindingset.cpp:136
namespace f4m_1419b6500 {
class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class hkReferencedObject
{
public:
    void* vftable;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        enum BindingType
        {
            BINDING_TYPE_VARIABLE = 0,
            BINDING_TYPE_CHARACTER_PROPERTY = 1
        };

        hkStringPtr m_memberPath;
        void* m_memberClass;
        int32_t m_offsetInObjectPlusOne;
        int32_t m_offsetInArrayPlusOne;
        int32_t m_rootVariableIndex;
        int32_t m_variableIndex;
        int8_t m_bitIndex;
        int8_t m_bindingType;
        uint8_t m_memberType;
        int8_t m_variableType;
        int8_t m_flags;
        uint8_t pad25[3];
    };

    struct BindingArray
    {
        Binding* m_data;
        int32_t m_size;
        int32_t m_capacityAndFlags;

        void removeAt(int32_t index)
        {
            m_data[index].~Binding();
            m_size--;
            if (m_size != index)
            {
                const uint64_t* src = reinterpret_cast<const uint64_t*>(&m_data[m_size]);
                uint64_t* dst = reinterpret_cast<uint64_t*>(&m_data[index]);
                int32_t k = 0;
                do
                {
                    dst[k] = src[k];
                    ++k;
                } while (k < 5);
            }
        }
    };

    BindingArray m_bindings;
    int32_t m_indexOfBindingToEnable;
    uint8_t m_hasOutputBinding;
    uint8_t m_initializedOffsets;

    void removeBindingsByType(Binding::BindingType bindingType);
};

// src: PC_PDB_2019 0x1419b6500
void hkbVariableBindingSet::removeBindingsByType(Binding::BindingType bindingType)
{
    for (int32_t i = 0; i < m_bindings.m_size; ++i)
    {
        if (m_bindings.m_data[i].m_bindingType == static_cast<int8_t>(bindingType) && i == m_indexOfBindingToEnable)
        {
            m_indexOfBindingToEnable = -1;
        }
    }

    for (int32_t i = 0; i < m_bindings.m_size; ++i)
    {
        if (m_bindings.m_data[i].m_bindingType == static_cast<int8_t>(bindingType))
        {
            m_bindings.removeAt(i);
        }
    }
}
}   // namespace f4m_1419b6500

// @f4 0x1419b65d0
// hkbVariableBindingSet::findBindingByMemberPath   hkbvariablebindingset.cpp:163
namespace f4m_1419b65e0 {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

uint64_t * hkbVariableBindingSet_findBindingByMemberPath(int64_t argument1,uint64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;
  uint64_t *value4;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value4 = (uint64_t *)(*(int64_t *)(argument1 + 0x10) + value3);
      value1 = (int)hkString_strCmp((uint64_t)(*value4 & 0xfffffffffffffffe), (uint64_t)(argument2));
      if (value1 == 0) {
        return value4;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x28;
    } while (value2 < *(int *)(argument1 + 0x18));
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_1419b65e0

// @f4 0x1419b6650
// hkbVariableBindingSet::initMemberOffsetsInternal   hkbvariablebindingset.cpp:178
namespace f4m_1419b6660 {
struct hkClass;
struct hkClassMember;
struct hkbBindable;

struct hkVariant
{
    const unsigned char* m_object; // src: PDB 1.10.155
    const hkClass* m_class;        // src: PDB 1.10.155
};

struct hkArrayChar
{
    char* m_data;  // src: PDB 1.10.155
    int m_size;    // src: PDB 1.10.155
    int m_capacity;// src: PDB 1.10.155
};

struct hkbVariableBindingSet
{
    struct Binding
    {
        const char* m_memberPath;              // src: PDB 1.10.155
        const hkClass* m_memberClass;          // src: PDB 1.10.155
        int m_offsetInObjectPlusOne;           // src: PDB 1.10.155
        int m_offsetInArrayPlusOne;            // src: PDB 1.10.155
        int m_rootVariableIndex;               // src: PDB 1.10.155
        int m_variableIndex;                   // src: PDB 1.10.155
        char m_bitIndex;                       // src: PDB 1.10.155
        char m_bindingType;                    // src: PDB 1.10.155
        unsigned char m_memberType;            // src: PDB 1.10.155
        char m_variableType;                   // src: PDB 1.10.155
        char m_flags;                          // src: PDB 1.10.155
    };

    char m_beforeHasOutput[0x24];
    char m_hasOutputBinding;   // src: PDB 1.10.155
    char m_initializedOffsets; // src: PDB 1.10.155

    void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable); // src: PC_PDB_2019 0x1419b6660
};

extern "C"
{
extern const char DAT_142dd0c50[]; // "hkb.RoleAttribute"
void* hkbUtils_findMemberByPath(hkbBindable* bindable, const char* path, unsigned char* type, const hkClass** memberClass, const hkClassMember** classMember, hkArrayChar** arrayPtr);
const hkVariant* hkClassMember_getAttribute(const hkClassMember* member, const char* attributeName);
}

void hkbVariableBindingSet::initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable)
{
    const char* memberPath = binding.m_memberPath;
    unsigned char type;
    const hkClassMember* classMember = nullptr;
    hkArrayChar* arrayPtr = nullptr;

    void* member = hkbUtils_findMemberByPath(
        bindable,
        (const char*)((uintptr_t)memberPath & ~(uintptr_t)1),
        &type,
        &binding.m_memberClass,
        &classMember,
        &arrayPtr);

    if (member == nullptr)
    {
        binding.m_offsetInObjectPlusOne = -1;
        return;
    }

    if (arrayPtr == nullptr)
    {
        binding.m_offsetInObjectPlusOne = (int)(uintptr_t)member - (int)(uintptr_t)bindable + 1;
    }
    else
    {
        binding.m_offsetInObjectPlusOne = (int)(uintptr_t)arrayPtr - (int)(uintptr_t)bindable + 1;
        binding.m_offsetInArrayPlusOne = (int)(uintptr_t)member - (int)(uintptr_t)arrayPtr->m_data + 1;
    }

    binding.m_memberType = type;
    binding.m_flags = 0;

    const hkVariant* attribute = hkClassMember_getAttribute(classMember, DAT_142dd0c50);
    if (attribute != nullptr && (attribute->m_object[2] & 0x10) != 0)
    {
        binding.m_flags = 1;
        this->m_hasOutputBinding = 1;
    }
}
}   // namespace f4m_1419b6660

// @f4 0x1419b68c0
// hkbVariableBindingSet::Binding::Binding   hkbvariablebindingset.inl:42
namespace f4m_1419b68d0 {
// src: PC_PDB_2019 0x1419b68d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkClass;

class hkStringPtr
{
public:
    hkStringPtr(char const*);
    ~hkStringPtr();

    uint8_t data[0x8];
};

struct hkEnum_enum_hkbVariableBindingSet_Binding_Bindin_40c9
{
    hkEnum_enum_hkbVariableBindingSet_Binding_Bindin_40c9(uint8_t aunk00) : unk00(aunk00) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkClassMember_Type_unsigned_char
{
    hkEnum_enum_hkClassMember_Type_unsigned_char() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkFlags_enum_hkbVariableBindingSet_Binding_Inter_478d
{
    hkFlags_enum_hkbVariableBindingSet_Binding_Inter_478d() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

namespace hkbVariableBindingSet {
class Binding
{
public:
    enum BindingType {};
    Binding(char const*, int, hkbVariableBindingSet::Binding::BindingType, signed char);

    hkStringPtr m_memberPath;   // 00
    const hkClass* m_memberClass;   // 08
    int m_offsetInObjectPlusOne;   // 10
    int m_offsetInArrayPlusOne;   // 14
    int m_rootVariableIndex;   // 18
    int m_variableIndex;   // 1C
    char m_bitIndex;   // 20
    hkEnum_enum_hkbVariableBindingSet_Binding_Bindin_40c9 m_bindingType;   // 21 hkEnum<enum hkbVariableBindingSet::Binding::BindingType,signed char>
    hkEnum_enum_hkClassMember_Type_unsigned_char m_memberType;   // 22 hkEnum<enum hkClassMember::Type,unsigned char>
    char m_variableType;   // 23
    hkFlags_enum_hkbVariableBindingSet_Binding_Inter_478d m_flags;   // 24 hkFlags<enum hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>
};
}


hkbVariableBindingSet::Binding::Binding(char const* memberPath, int variableIndex, hkbVariableBindingSet::Binding::BindingType bindingType, signed char bitIndex)
    : m_memberPath(memberPath), m_memberClass(0), m_offsetInObjectPlusOne(0), m_offsetInArrayPlusOne(0), m_rootVariableIndex((int)0xffffffff), m_variableIndex((int)variableIndex), m_bitIndex((char)bitIndex), m_bindingType((uint8_t)bindingType), m_memberType(), m_variableType((char)0xff), m_flags()
{
}
}   // namespace f4m_1419b68d0

// @f4 0x1419b6e70
// hkbVariableBindingSet::removeBinding   hkbvariablebindingset.inl:46
namespace f4m_1419b6e80 {
class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint64_t m_memSizeAndFlags;
};

namespace hkMemUtil
{
    template <unsigned int ELEMENT_SIZE, unsigned int ALIGNMENT>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        const uint64_t* s = static_cast<const uint64_t*>(src);
        uint64_t* d = static_cast<uint64_t*>(dst);
        int i = 0;
        do { d[i] = s[i]; ++i; } while (i < int(ELEMENT_SIZE / sizeof(uint64_t)));
    }
}

namespace hkArrayUtil
{
    template <typename T>
    inline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; i--)
            t[i].~T();
    }
}

template <class T>
class hkArray
{
public:
    void removeAt(int index)
    {
        hkArrayUtil::destruct<T>(m_data + index, 1);
        m_size--;
        if (m_size != index)
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        hkStringPtr m_memberPath;
        uint64_t rest[4];
    };

    void removeBinding(int index);

    hkArray<Binding> m_bindings;        // 0x10
    int m_indexOfBindingToEnable;       // 0x20
};

// src: PC_PDB_2019 0x1419b6e80
void hkbVariableBindingSet::removeBinding(int index)
{
    hkArrayUtil::destruct<Binding>(m_bindings.m_data + index, 1);
    m_bindings.m_size--;
    if (m_bindings.m_size != index)
        hkMemUtil::memCpyOneAligned<sizeof(Binding), 8>(m_bindings.m_data + index, m_bindings.m_data + m_bindings.m_size);
    if (index == m_indexOfBindingToEnable)
        m_indexOfBindingToEnable = -1;
    else if (m_indexOfBindingToEnable == m_bindings.m_size)
        m_indexOfBindingToEnable = index;
}
}   // namespace f4m_1419b6e80
