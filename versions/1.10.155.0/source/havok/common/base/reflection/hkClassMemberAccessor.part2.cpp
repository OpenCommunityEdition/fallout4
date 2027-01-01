#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141938910
// hkClassMemberAccessor::hkClassMemberAccessor   hkclassmemberaccessor.cpp:40
namespace f4m_141938920 {
void hkClassMemberAccessor_connect(void*);

void* hkClassMemberAccessor_ctor(void* apArg1)
{
    hkClassMemberAccessor_connect(apArg1);
    return apArg1;
}
}   // namespace f4m_141938920

// @f4 0x141938930
// hkClassMemberAccessor::hkClassMemberAccessor   hkclassmemberaccessor.cpp:45
namespace f4m_141938940 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkClassMemberAccessor_connect_2(void*, void*, void*, void*);

void* hkClassMemberAccessor_ctor_2(void* apArg1, Object* apArg2, void* apArg3)
{
    hkClassMemberAccessor_connect_2(apArg1, apArg2->m0, apArg2->m8, apArg3);
    return apArg1;
}
}   // namespace f4m_141938940

// @f4 0x141938960
// hkClassMemberAccessor::hkClassMemberAccessor   hkclassmemberaccessor.cpp:50
namespace f4m_141938970 {
void hkClassMemberAccessor_connect_2(void*);

void* hkClassMemberAccessor_ctor_3(void* apArg1)
{
    hkClassMemberAccessor_connect_2(apArg1);
    return apArg1;
}
}   // namespace f4m_141938970

// @f4 0x141938980
// hkClassMemberAccessor::isOk   hkclassmemberaccessor.cpp:55
namespace f4m_141938990 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkClassMemberAccessor_isOk(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m0 != 0);
    return apArg2;
}
}   // namespace f4m_141938990

// @f4 0x1419389a0
// hkClassMemberAccessor::getClassMember   hkclassmemberaccessor.cpp:204
namespace f4m_1419389b0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkClassMemberAccessor_getClassMember();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkClassMemberAccessor_getClassMember()
{
    return form;
}
}   // namespace f4m_1419389b0

// @f4 0x1419389b0
// hkClassMemberAccessor::asRaw   hkclassmemberaccessor.cpp:60
namespace f4m_1419389c0 {
// src: PC_PDB_2019 0x1419389c0  void* hkClassMemberAccessor::getAddress() const
struct hkClassMemberAccessor_asRaw
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkClassMemberAccessor_asRaw::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1419389c0

// @f4 0x1419389c0
// hkClassMemberAccessor::getAddress   hkclassmemberaccessor.cpp:66
namespace f4m_1419389d0 {
// src: PC_PDB_2019 0x1419389d0  void* hkClassMemberAccessor::getAddress() const
struct hkClassMemberAccessor_getAddress
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkClassMemberAccessor_getAddress::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1419389d0

// @f4 0x1419389d0
// hkClassMemberAccessor::asPointer   hkclassmemberaccessor.cpp:72
namespace f4m_1419389e0 {
struct PointerArray_1419389e0 {
    void** data;
};

void** hkClassMemberAccessor_asPointer(const PointerArray_1419389e0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_1419389e0

// @f4 0x1419389f0
// hkClassMemberAccessor::asCstring   hkclassmemberaccessor.cpp:78
namespace f4m_141938a00 {
struct PointerArray_141938a00 {
    void** data;
};

void** hkClassMemberAccessor_asCstring(const PointerArray_141938a00* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938a00

// @f4 0x141938a10
// hkClassMemberAccessor::asStringPtr   hkclassmemberaccessor.cpp:84
namespace f4m_141938a20 {
struct PointerArray_141938a20 {
    void** data;
};

void** hkClassMemberAccessor_asStringPtr(const PointerArray_141938a20* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938a20

// @f4 0x141938a30
// hkClassMemberAccessor::asBool   hkclassmemberaccessor.cpp:90
namespace f4m_141938a40 {
class hkBool { public: unsigned char value; };
class hkClassMemberAccessor { public: hkBool* address; hkBool& asBool(int index) const; };
// src: PC_PDB_2019 0x141938a40
hkBool& hkClassMemberAccessor::asBool(int index) const { return address[index]; }
}   // namespace f4m_141938a40

// @f4 0x141938a40
// hkClassMemberAccessor::asReal   hkclassmemberaccessor.cpp:96
namespace f4m_141938a50 {
// An array of 32-bit elements: the block pointer comes first.
struct IntArray {
    int* m_data;   // +0x00
};

// src: no development-build name is bound to this address
int* hkClassMemberAccessor_asReal(const IntArray* self, int index)
{
    return self->m_data + index;
}
}   // namespace f4m_141938a50

// @f4 0x141938a60
// hkClassMemberAccessor::asHalf   hkclassmemberaccessor.cpp:102
namespace f4m_141938a70 {
// src: PC_PDB_2019 0x141938a70

// A 16-bit float as the engine's classes store it.
class hkHalf
{
public:
    unsigned short m_value;  // 0x00
};

class hkClassMemberAccessor
{
public:
    hkHalf& asHalf(int index) const;

    void* m_data;                  // 0x00: the member's storage
    unsigned char m_unk008[0x08];  // 0x08
};

hkHalf& hkClassMemberAccessor::asHalf(int index) const
{
    return static_cast<hkHalf*>(m_data)[index];
}
}   // namespace f4m_141938a70

// @f4 0x141938a80
// hkClassMemberAccessor::asInt32   hkclassmemberaccessor.cpp:108
namespace f4m_141938a90 {
// src: PC_PDB_2019 0x141938a90
// hkClassMemberAccessor::asUint32

class hkClassMember;

class hkClassMemberAccessor
{
public:
    unsigned int& asUint32(int index) const;

private:
    void* m_address;                    // 0x00
    const hkClassMember* m_member;      // 0x08
};

unsigned int& hkClassMemberAccessor::asUint32(int index) const
{
    return reinterpret_cast<unsigned int*>(m_address)[index];
}
}   // namespace f4m_141938a90

// @f4 0x141938aa0
// hkClassMemberAccessor::asUint32   hkclassmemberaccessor.cpp:114
namespace f4m_141938ab0 {
// src: PC_PDB_2019 0x141938ab0

class hkClassMember;

class hkClassMemberAccessor
{
public:
    unsigned int& hkClassMemberAccessor_asUint32(int index) const;

    void* m_address;
    const hkClassMember* m_member;
};

unsigned int& hkClassMemberAccessor::hkClassMemberAccessor_asUint32(int index) const
{
    return ((unsigned int*)m_address)[index];
}
}   // namespace f4m_141938ab0

// @f4 0x141938ac0
// hkClassMemberAccessor::asInt64   hkclassmemberaccessor.cpp:120
namespace f4m_141938ad0 {
struct PointerArray_141938ad0 {
    void** data;
};

void** hkClassMemberAccessor_asInt64(const PointerArray_141938ad0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938ad0

// @f4 0x141938ae0
// hkClassMemberAccessor::asUint64   hkclassmemberaccessor.cpp:126
namespace f4m_141938af0 {
struct PointerArray_141938af0 {
    void** data;
};

void** hkClassMemberAccessor_asUint64(const PointerArray_141938af0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938af0

// @f4 0x141938b00
// hkClassMemberAccessor::asUlong   hkclassmemberaccessor.cpp:132
namespace f4m_141938b10 {
struct PointerArray_141938b10 {
    void** data;
};

void** hkClassMemberAccessor_asUlong(const PointerArray_141938b10* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938b10

// @f4 0x141938b20
// hkClassMemberAccessor::asInt16   hkclassmemberaccessor.cpp:138
namespace f4m_141938b30 {
class hkClassMember;

// An accessor that reads one element of a reflected class member as a primitive.
class hkClassMemberAccessor {
public:
    short& asInt16(int index) const;

private:
    void* m_address;                  // +0x00
    const hkClassMember* m_member;    // +0x08
};

// src: PC_PDB_2019 0x141938b30
short& hkClassMemberAccessor::asInt16(int index) const
{
    return ((short*)m_address)[index];
}
}   // namespace f4m_141938b30

// @f4 0x141938b40
// hkClassMemberAccessor::asUint16   hkclassmemberaccessor.cpp:144
namespace f4m_141938b50 {
struct StrView16 {
    uint16_t* data;
};

uint16_t* hkClassMemberAccessor_asUint16(StrView16* self, int32_t index) {
    return self->data + index;
}
}   // namespace f4m_141938b50

// @f4 0x141938b60
// hkClassMemberAccessor::asInt8   hkclassmemberaccessor.cpp:150
namespace f4m_141938b70 {
// hkClassMemberAccessor_asInt8: hkClassMemberAccessor::asInt8(int index) const.
// m_address holds the base of the member data; index selects a signed byte in it.
// Returns a reference to that byte (base + index), without reading its value.
signed char& hkClassMemberAccessor_asInt8(void* self, int index)
{
    return ((signed char*)(*(void**)self))[index];
}
}   // namespace f4m_141938b70

// @f4 0x141938b70
// hkClassMemberAccessor::asUint8   hkclassmemberaccessor.cpp:156
namespace f4m_141938b80 {
// src: PC_PDB_2019 0x141938b80
// The first argument points at the accessor; its first field is the base
// address of the reflected member's storage. Index it as bytes.
unsigned char& hkClassMemberAccessor_asUint8(void* self, int index)
{
    return (*static_cast<unsigned char**>(self))[index];
}
}   // namespace f4m_141938b80

// @f4 0x141938b80
// hkClassMemberAccessor::asSimpleArray   hkclassmemberaccessor.cpp:186
namespace f4m_141938b90 {
struct Table_141938b90
{
    void* data;
};

void* hkClassMemberAccessor_asSimpleArray(Table_141938b90* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_141938b90

// @f4 0x141938ba0
// hkClassMemberAccessor::asHomogeneousArray   hkclassmemberaccessor.cpp:192
namespace f4m_141938bb0 {
struct Container_141938bb0 {
    void* data;
};

void* hkClassMemberAccessor_asHomogeneousArray(const Container_141938bb0* container, int index)
{
    return (char*)container->data + (int64_t)index * 3 * 8;
}
}   // namespace f4m_141938bb0

// @f4 0x141938bc0
// hkClassMemberAccessor::asVariant   hkclassmemberaccessor.cpp:198
namespace f4m_141938bd0 {
struct Table_141938bd0
{
    void* data;
};

void* hkClassMemberAccessor_asVariant(Table_141938bd0* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_141938bd0

// @f4 0x141938be0
// hkClassMemberAccessor::asVector4   hkclassmemberaccessor.cpp:162
namespace f4m_141938bf0 {
struct Table_141938bf0
{
    void* data;
};

void* hkClassMemberAccessor_asVector4(Table_141938bf0* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_141938bf0

// @f4 0x141938c00
// hkClassMemberAccessor::asMatrix3   hkclassmemberaccessor.cpp:168
namespace f4m_141938c10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Matrix3
{
    uint8_t unknown000[0x30];
};

struct hkClassMemberAccessor
{
    void* m_address;
    uint8_t unknown008[0x8];
};

Matrix3& hkClassMemberAccessor_asMatrix3(const hkClassMemberAccessor* object, int index)
{
    return ((Matrix3*)object->m_address)[index];
}
}   // namespace f4m_141938c10

// @f4 0x141938c20
// hkClassMemberAccessor::asTransform   hkclassmemberaccessor.cpp:174
namespace f4m_141938c30 {
// src: PC_PDB_2019 0x141938c30
//
// Returns the transform stored at the given index in the member's array.

class hkClassMemberAccessor {
public:
    struct Vector4 {
        float m_x, m_y, m_z, m_w;   // +0x00
    };

    struct Transform {
        Vector4 r[3];   // +0x00
        Vector4 t;      // +0x30
    };

    void* m_address;          // +0x00
    const void* m_member;     // +0x08

    Transform& asTransform(int index) const;
};

hkClassMemberAccessor::Transform& hkClassMemberAccessor::asTransform(int index) const
{
    return ((Transform*)m_address)[index];
}
}   // namespace f4m_141938c30

// @f4 0x141938c40
// hkClassMemberAccessor::asRotation   hkclassmemberaccessor.cpp:180
namespace f4m_141938c50 {
// src: PC_PDB_2019 0x141938c50

struct hkVector4
{
    float m_x;   // 0x00
    float m_y;   // 0x04
    float m_z;   // 0x08
    float m_w;   // 0x0c
};

class hkClassMember;

class hkClassMemberAccessor
{
public:
    struct Matrix3
    {
        hkVector4 v[3];   // 0x00
    };

    Matrix3 &asRotation(int index) const;

private:
    void *m_address;                // 0x00
    const hkClassMember *m_member;  // 0x08
};

hkClassMemberAccessor::Matrix3 &hkClassMemberAccessor::asRotation(int index) const
{
    return ((Matrix3 *)m_address)[index];
}
}   // namespace f4m_141938c50

// @f4 0x141938c60
// hkClassMemberAccessor::member   hkclassmemberaccessor.cpp:210
namespace f4m_141938c70 {
// addr: 0x141938c70
// src: FUN

struct ClassMemberAccessor_141938c70 {
    void* address;
    const void* member;
};

const void* hkClassMember_getStructClass(const void* member);
void hkClassMemberAccessor_ctor_3(ClassMemberAccessor_141938c70* out, void* address, const void* structClass, const char* name);

ClassMemberAccessor_141938c70* hkClassMemberAccessor_member(
    const ClassMemberAccessor_141938c70* self,
    ClassMemberAccessor_141938c70* out,
    const char* name)
{
    hkClassMemberAccessor_ctor_3(out, self->address, hkClassMember_getStructClass(self->member), name);
    return out;
}
}   // namespace f4m_141938c70

// @f4 0x141938cb0
// hkClassMemberAccessor::object   hkclassmemberaccessor.cpp:219
namespace f4m_141938cc0 {
struct SourceObject_141938cc0 {
    void* unk00;
    void* source;
};

void* hkClassMember_getStructClass(void* arg);

void hkClassAccessor_ctor(void* dest, void* first, void* second);

void* hkClassMemberAccessor_object(SourceObject_141938cc0* holder, void* dest)
{
    void* computed = hkClassMember_getStructClass(holder->source);
    hkClassAccessor_ctor(dest, holder->unk00, computed);
    return dest;
}
}   // namespace f4m_141938cc0

// @f4 0x141938cf0
// hkClassMemberAccessor::connect   hkclassmemberaccessor.cpp:14
namespace f4m_141938d00 {
struct Holder_141938d00
{
    void* data;      
    void* owner;     
};

struct Owner_141938d00
{
    uint8_t unk00[0x1e];
    uint16_t offset;   
};

void hkClassMemberAccessor_connect(Holder_141938d00* holder, uint64_t base, Owner_141938d00* owner)
{
    uint64_t offset = owner->offset;
    holder->owner = owner;
    holder->data = (void*)(base + offset);
}
}   // namespace f4m_141938d00

// @f4 0x141938d10
// hkClassMemberAccessor::connect   hkclassmemberaccessor.cpp:23
namespace f4m_141938d20 {
struct Result_141938d20
{
    void* data;           
    void* object;         
};

struct SourceObject_141938d20
{
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint32_t unk18;       
    uint16_t unk1c;       
    uint16_t offset;      
};

SourceObject_141938d20* hkClass_getMemberByName(void* arg3, void* arg4);

void hkClassMemberAccessor_connect_2(Result_141938d20* result, uint8_t* base, void* arg3, void* arg4)
{
    result->data = 0;
    SourceObject_141938d20* source = hkClass_getMemberByName(arg3, arg4);
    result->object = source;
    if (source != 0)
        result->data = base + source->offset;
}
}   // namespace f4m_141938d20

// @f4 0x141938d60
// hkClassAccessor::hkClassAccessor   hkclassmemberaccessor.cpp:226
namespace f4m_141938d70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* hkClassAccessor_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_141938d70

// @f4 0x141938d80
// hkClassAccessor::hkClassAccessor   hkclassmemberaccessor.cpp:235
namespace f4m_141938d90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* hkClassAccessor_ctor_2(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_141938d90
