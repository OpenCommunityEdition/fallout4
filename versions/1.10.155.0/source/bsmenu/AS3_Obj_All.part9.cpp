#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <intrin.h>
#include <stdarg.h>
#include <atomic>
#include <windows.h>
#include <cmath>
#include <stdint.h>

// @f4 0x1421565d0
// Scaleform::GFx::AS3::InstanceTraits::fl::int_::toLocaleStringProto   as3_obj_int.cpp:179
namespace f4m_1421565e0 {
void fl_int_toStringProto();

void fl_int_toLocaleStringProto(void)
{
    fl_int_toStringProto();
    return;
}
}   // namespace f4m_1421565e0

// @f4 0x142159580
// Scaleform::GFx::AS3::InstanceTraits::fl::uint::toLocaleStringProto   as3_obj_uint.cpp:179
namespace f4m_142159590 {
void fl_uint_toStringProto();

void fl_uint_toLocaleStringProto(void)
{
    fl_uint_toStringProto();
    return;
}
}   // namespace f4m_142159590

// @f4 0x142159960
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::toLocaleStringProto   as3_obj_number.cpp:207
namespace f4m_142159970 {
void fl_Number_toStringProto();

void fl_Number_toLocaleStringProto(void)
{
    fl_Number_toStringProto();
    return;
}
}   // namespace f4m_142159970

// @f4 0x142159c90
// Scaleform::GFx::AS3::Instances::fl::Object::hasOwnPropertyProto   as3_obj_object.cpp:189
namespace f4m_142159ca0 {
void fl_Object_AS3hasOwnProperty();

void fl_Object_hasOwnPropertyProto(void)
{
    fl_Object_AS3hasOwnProperty();
    return;
}
}   // namespace f4m_142159ca0

// @f4 0x142159ef0
// Scaleform::GFx::AS3::Instances::fl::Object::propertyIsEnumerableProto   as3_obj_object.cpp:196
namespace f4m_142159f00 {
void fl_Object_AS3propertyIsEnumerable();

void fl_Object_propertyIsEnumerableProto(void)
{
    fl_Object_AS3propertyIsEnumerable();
    return;
}
}   // namespace f4m_142159f00

// @f4 0x14215a370
// Scaleform::GFx::AS3::Instances::fl::Object::isPrototypeOfProto   as3_obj_object.cpp:253
namespace f4m_14215a380 {
void fl_Object_AS3isPrototypeOf();

void fl_Object_isPrototypeOfProto(void)
{
    fl_Object_AS3isPrototypeOf();
    return;
}
}   // namespace f4m_14215a380

// @f4 0x14215a590
// Scaleform::GFx::AS3::Instances::fl::Object::toLocaleStringProto   as3_obj_object.cpp:338
namespace f4m_14215a5a0 {
void fl_Object_toStringProto();

void fl_Object_toLocaleStringProto(void)
{
    fl_Object_toStringProto();
    return;
}
}   // namespace f4m_14215a5a0

// @f4 0x14215a5a0
// Scaleform::GFx::AS3::Instances::fl::Object::valueOfProto   as3_obj_object.cpp:345
namespace f4m_14215a5b0 {
void AS3_Value_Assign_2(void* a, void* b);

void fl_Object_valueOfProto(void* unused1, void* unused2, void* arg3, void* arg4)
{
    AS3_Value_Assign_2(arg4, arg3);
}
}   // namespace f4m_14215a5b0

// @f4 0x14215c140
// Scaleform::GFx::AS3::InstanceTraits::fl::Namespace::valueOfProto   as3_obj_namespace.cpp:480
namespace f4m_14215c150 {
void fl_Namespace_toStringProto();

void fl_Namespace_valueOfProto(void)
{
    fl_Namespace_toStringProto();
    return;
}
}   // namespace f4m_14215c150

// @f4 0x142164e70
// Scaleform::GFx::AS3::Classes::fl::Array::Array   as3_obj_array.cpp:2119
namespace f4m_142164e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
};

extern unsigned char DAT_142ebfa70[];
void AS3_Class_ctor(void*);

void* fl_Array_ctor_3(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ebfa70;
    apArg1->m50 = 1;
    apArg1->m54 = 2;
    apArg1->m58 = 4;
    apArg1->m5c = 8;
    apArg1->m60 = 0x10;
    return apArg1;
}
}   // namespace f4m_142164e80

// @f4 0x142164ff0
// Scaleform::GFx::AS3::Classes::fl::Boolean::Boolean   as3_obj_boolean.cpp:125
namespace f4m_142165000 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec05e0[];
void AS3_Class_ctor(void*);

void* fl_Boolean_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec05e0;
    return apArg1;
}
}   // namespace f4m_142165000

// @f4 0x1421650c0
// Scaleform::GFx::AS3::Classes::fl::Catch::Catch   as3_obj_catch.cpp:112
namespace f4m_1421650d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebfcc0[];
void AS3_Class_ctor(void*);

void* fl_Catch_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ebfcc0;
    return apArg1;
}
}   // namespace f4m_1421650d0

// @f4 0x142165290
// Scaleform::GFx::AS3::Instances::fl::Catch::Catch   as3_obj_catch.cpp:37
namespace f4m_1421652a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebfb40[];
void AS3_Instance_ctor(void*);

void* fl_Catch_ctor_4(Object* apArg1)
{
    AS3_Instance_ctor(apArg1);
    apArg1->m0 = DAT_142ebfb40;
    return apArg1;
}
}   // namespace f4m_1421652a0

// @f4 0x142165450
// Scaleform::GFx::AS3::Classes::ClassClass::ClassClass   as3_obj_classclass.cpp:27
namespace f4m_142165460 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf770[];
void AS3_Class_ctor(void*);

void* Classes_ClassClass_ctor(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ebf770;
    return apArg1;
}
}   // namespace f4m_142165460

// @f4 0x142165540
// Scaleform::GFx::AS3::Classes::fl::Date::Date   as3_obj_date.cpp:1677
namespace f4m_142165550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1360[];
void AS3_Class_ctor(void*);

void* fl_Date_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec1360;
    return apArg1;
}
}   // namespace f4m_142165550

// @f4 0x1421655a0
// Scaleform::GFx::AS3::Instances::fl::Date::Date   as3_obj_date.cpp:214
namespace f4m_1421655b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    int m40; // +0x40
    unsigned char m44; // +0x44
    uint8_t pad45[0x3];
    void* m48; // +0x48
};

extern unsigned char DAT_142ec11e0[];
void AS3_Instance_ctor(void*);

void* fl_Date_ctor_4(Object* apArg1)
{
    AS3_Instance_ctor(apArg1);
    apArg1->m0 = DAT_142ec11e0;
    apArg1->m40 = 0;
    apArg1->m44 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_1421655b0

// @f4 0x142165770
// Scaleform::GFx::AS3::Classes::fl::Domain::Domain   as3_obj_domain.cpp:234
namespace f4m_142165780 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2bf0[];
void AS3_Class_ctor(void*);

void* fl_Domain_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec2bf0;
    return apArg1;
}
}   // namespace f4m_142165780

// @f4 0x1421657a0
// Scaleform::GFx::AS3::InstanceTraits::fl::Domain::Domain   as3_obj_domain.cpp:214
namespace f4m_1421657b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2b10[];
void InstanceTraits_CTraits_ctor(void*);

void* fl_Domain_ctor_3(Object* apArg1)
{
    InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = DAT_142ec2b10;
    return apArg1;
}
}   // namespace f4m_1421657b0

// @f4 0x142165880
// Scaleform::GFx::AS3::Classes::fl::Error::Error   as3_obj_error.cpp:178
namespace f4m_142165890 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0cf0[];
void AS3_Class_ctor(void*);

void* fl_Error_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec0cf0;
    return apArg1;
}
}   // namespace f4m_142165890

// @f4 0x1421658b0
// Scaleform::GFx::AS3::InstanceTraits::fl::Error::Error   as3_obj_error.cpp:148
namespace f4m_1421658c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0c10[];
void InstanceTraits_CTraits_ctor(void*);

void* fl_Error_ctor_3(Object* apArg1)
{
    InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = DAT_142ec0c10;
    return apArg1;
}
}   // namespace f4m_1421658c0

// @f4 0x142166330
// Scaleform::GFx::AS3::Instances::fl::GlobalObject::GlobalObject   as3_obj_global.cpp:114
namespace f4m_142166340 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2ce0[];
void AS3_Instance_ctor(void*);

void* fl_GlobalObject_ctor_2(Object* apArg1)
{
    AS3_Instance_ctor(apArg1);
    apArg1->m0 = DAT_142ec2ce0;
    return apArg1;
}
}   // namespace f4m_142166340

// @f4 0x1421668f0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript::GlobalObjectScript   as3_obj_global.cpp:144
namespace f4m_142166900 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142ec2d90[];
void AS3_Instance_ctor(void*);

void* fl_GlobalObjectScript_ctor_2(Object* apArg1)
{
    AS3_Instance_ctor(apArg1);
    apArg1->m0 = DAT_142ec2d90;
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace f4m_142166900

// @f4 0x142166b20
// Scaleform::GFx::AS3::Classes::fl::Namespace::Namespace   as3_obj_namespace.cpp:549
namespace f4m_142166b30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf620[];
void AS3_Class_ctor(void*);

void* fl_Namespace_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ebf620;
    return apArg1;
}
}   // namespace f4m_142166b30

// @f4 0x142166e70
// Scaleform::GFx::AS3::ClassTraits::fl::Object::Object   as3_obj_object.cpp:494
namespace f4m_142166e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebeb80[];
void ClassTraits_Traits_ctor(void*);

void* fl_Object_ctor(Object* apArg1)
{
    ClassTraits_Traits_ctor(apArg1);
    apArg1->m0 = DAT_142ebeb80;
    return apArg1;
}
}   // namespace f4m_142166e80

// @f4 0x142166ea0
// Scaleform::GFx::AS3::Classes::fl::Object::Object   as3_obj_object.cpp:424
namespace f4m_142166eb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebebe0[];
void AS3_Class_ctor(void*);

void* fl_Object_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ebebe0;
    return apArg1;
}
}   // namespace f4m_142166eb0

// @f4 0x142166ed0
// Scaleform::GFx::AS3::InstanceTraits::fl::Object::Object   as3_obj_object.cpp:379
namespace f4m_142166ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebeb00[];
void InstanceTraits_CTraits_ctor(void*);

void* fl_Object_ctor_3(Object* apArg1)
{
    InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = DAT_142ebeb00;
    return apArg1;
}
}   // namespace f4m_142166ee0

// @f4 0x142166f30
// Scaleform::GFx::AS3::Instances::fl::Object::Object   as3_obj_object.cpp:58
namespace f4m_142166f40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebea60[];
void AS3_Instance_ctor(void*);

void* fl_Object_ctor_5(Object* apArg1)
{
    AS3_Instance_ctor(apArg1);
    apArg1->m0 = DAT_142ebea60;
    return apArg1;
}
}   // namespace f4m_142166f40

// @f4 0x142167530
// Scaleform::GFx::AS3::Classes::fl::QName::QName   as3_obj_qname.cpp:391
namespace f4m_142167540 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebff10[];
void AS3_Class_ctor(void*);

void* fl_QName_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ebff10;
    return apArg1;
}
}   // namespace f4m_142167540

// @f4 0x1421676d0
// Scaleform::GFx::AS3::ClassTraits::fl::RegExp::RegExp   as3_obj_regexp.cpp:480
namespace f4m_1421676e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0980[];
void ClassTraits_Traits_ctor(void*);

void* fl_RegExp_ctor(Object* apArg1)
{
    ClassTraits_Traits_ctor(apArg1);
    apArg1->m0 = DAT_142ec0980;
    return apArg1;
}
}   // namespace f4m_1421676e0

// @f4 0x142167700
// Scaleform::GFx::AS3::Classes::fl::RegExp::RegExp   as3_obj_regexp.cpp:427
namespace f4m_142167710 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec09e0[];
void AS3_Class_ctor(void*);

void* fl_RegExp_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec09e0;
    return apArg1;
}
}   // namespace f4m_142167710

// @f4 0x142167730
// Scaleform::GFx::AS3::InstanceTraits::fl::RegExp::RegExp   as3_obj_regexp.cpp:407
namespace f4m_142167740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0900[];
void InstanceTraits_CTraits_ctor(void*);

void* fl_RegExp_ctor_3(Object* apArg1)
{
    InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = DAT_142ec0900;
    return apArg1;
}
}   // namespace f4m_142167740

// @f4 0x142167760
// Scaleform::GFx::AS3::Instances::fl::RegExp::RegExp   as3_obj_regexp.cpp:70
namespace f4m_142167770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

extern unsigned char DAT_142ec0860[];
void AS3_Instance_ctor(void*);
void Scaleform_String_ctor(void*);

void* fl_RegExp_ctor_4(Object* apArg1)
{
    AS3_Instance_ctor(apArg1);
    apArg1->m40 = 0;
    apArg1->m48 = 0xffffffff;
    apArg1->m0 = DAT_142ec0860;
    apArg1->m4c = 0;
    Scaleform_String_ctor(&apArg1->m50);
    apArg1->m58 = 0;
    apArg1->m5c = 0;
    apArg1->m60 = 0x800;
    apArg1->m64 = 0;
    return apArg1;
}
}   // namespace f4m_142167770

// @f4 0x142167850
// Scaleform::GFx::AS3::Classes::fl::String::String   as3_obj_string.cpp:1134
namespace f4m_142167860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0790[];
void AS3_Class_ctor(void*);

void* fl_String_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec0790;
    return apArg1;
}
}   // namespace f4m_142167860

// @f4 0x142168000
// Scaleform::GFx::AS3::Classes::fl::XML::XML   as3_obj_xml.cpp:4805
namespace f4m_142168010 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
};

extern unsigned char DAT_142ec1bf0[];
void AS3_Class_ctor(void*);

void* fl_XML_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec1bf0;
    apArg1->m50 = 0x1010101;
    apArg1->m54 = 2;
    return apArg1;
}
}   // namespace f4m_142168010

// @f4 0x1421683a0
// Scaleform::GFx::AS3::Classes::fl::XMLList::XMLList   as3_obj_xmllist.cpp:1946
namespace f4m_1421683b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2720[];
void AS3_Class_ctor(void*);

void* fl_XMLList_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec2720;
    return apArg1;
}
}   // namespace f4m_1421683b0

// @f4 0x142168400
// Scaleform::GFx::AS3::Instances::fl::XMLList::XMLList   as3_obj_xmllist.cpp:123
namespace f4m_142168410 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char DAT_142ec25a0[];
void AS3_Instance_ctor(void*);

void* fl_XMLList_ctor_4(Object* apArg1)
{
    AS3_Instance_ctor(apArg1);
    apArg1->m0 = DAT_142ec25a0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_142168410

// @f4 0x1421686a0
// Scaleform::GFx::AS3::Classes::fl::int_::int_   as3_obj_int.cpp:277
namespace f4m_1421686b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned int m50; // +0x50
    int m54; // +0x54
};

extern unsigned char DAT_142ec0280[];
void AS3_Class_ctor(void*);

void* fl_int_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec0280;
    apArg1->m50 = 0x80000000;
    apArg1->m54 = 0x7fffffff;
    return apArg1;
}
}   // namespace f4m_1421686b0

// @f4 0x142168730
// Scaleform::GFx::AS3::Classes::fl::uint::uint   as3_obj_uint.cpp:277
namespace f4m_142168740 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    unsigned int m54; // +0x54
};

extern unsigned char DAT_142ec0430[];
void AS3_Class_ctor(void*);

void* fl_uint_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142ec0430;
    apArg1->m50 = 0;
    apArg1->m54 = 0xffffffff;
    return apArg1;
}
}   // namespace f4m_142168740

// @f4 0x14216a370
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>
namespace f4m_14216a380 {
// src: PC_PDB_2019 0x14216a380
// Scaleform AS3 UnboxArgV2<bool, Scaleform::GFx::AS3::Value const&, Scaleform::GFx::AS3::Value const&>'s destructor: unless the VM is handling an exception, stores the returned bool into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<bool, Scaleform::GFx::AS3::Value const&, Scaleform::GFx::AS3::Value const&>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_14216a380

// @f4 0x14216a520
// Scaleform::GFx::AS3::Instances::fl::AttrGetFirst::~AttrGetFirst   as3_obj_xml.cpp:817
namespace f4m_14216a530 {
extern char DAT_142ec27f8;
extern char DAT_142ec1e78;

void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14216a530 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Object_14216a530 {
    void* vtable;
    char unk08[8];
    void* ref;
};

void fl_AttrGetFirst_dtor(Object_14216a530* self)
{
    self->vtable = &DAT_142ec27f8;

    void* ref = self->ref;
    if (ref != 0)
    {
        if (((uintptr_t)ref & 1) != 0)
        {
            self->ref = (void*)((uintptr_t)ref - 1);
        }
        else
        {
            RefCounted_14216a530* obj = (RefCounted_14216a530*)ref;
            uint32_t flags = obj->flags;
            if ((flags & 0x3fffff) != 0)
            {
                obj->flags = flags - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }

    self->vtable = &DAT_142ec1e78;
}
}   // namespace f4m_14216a530

// @f4 0x14216a720
// Scaleform::GFx::AS3::Instances::fl::ChildGetFirst::~ChildGetFirst   as3_obj_xml.cpp:843
namespace f4m_14216a730 {
extern char DAT_142ec2808;
extern char DAT_142ec1e78;

void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14216a730 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Object_14216a730 {
    void* vtable;
    char unk08[8];
    void* ref;
};

void fl_ChildGetFirst_dtor(Object_14216a730* self)
{
    self->vtable = &DAT_142ec2808;

    void* ref = self->ref;
    if (ref != 0)
    {
        if (((uintptr_t)ref & 1) != 0)
        {
            self->ref = (void*)((uintptr_t)ref - 1);
        }
        else
        {
            RefCounted_14216a730* obj = (RefCounted_14216a730*)ref;
            uint32_t flags = obj->flags;
            if ((flags & 0x3fffff) != 0)
            {
                obj->flags = flags - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }

    self->vtable = &DAT_142ec1e78;
}
}   // namespace f4m_14216a730

// @f4 0x14216ad30
// Scaleform::GFx::AS3::Instances::Function::~Function   as3_obj_function.cpp:385
namespace f4m_14216ad40 {
// Scaleform::GFx::AS3::Instances::Function::~Function
// src: PC_PDB_2019 0x14216ad40

struct FunctionPrototype {
    void* pObject;  // 0x00
};

struct ArrayDH_Value {
    void* Data;     // 0x00
};

struct GASRefCountBase {
    void* vftable;            // 0x00
    unsigned char pad0[0x18]; // 0x08
    unsigned int RefCount;    // 0x20
};

struct Function {
    void* vftable;                  // 0x00
    unsigned char pad0[0x38];       // 0x08
    FunctionPrototype Prototype;    // 0x40
    ArrayDH_Value StoredScopeStack; // 0x48
};

extern "C" const unsigned char DAT_142ebeeb0[];
extern "C" const unsigned char DAT_142ebed30[];

extern "C" {
extern void Scaleform_ArrayDataBase_dtor_2(ArrayDH_Value* pArrayData);
extern void AS3_Instance_dtor(Function* pInstance);
extern void AS3_RefCountBaseGC_ReleaseInternal(GASRefCountBase* pObject);
}

void __fastcall Instances_Function_dtor(Function* self) {
    void** pVftable = &self->vftable;
    *pVftable = (void*)DAT_142ebeeb0;
    Scaleform_ArrayDataBase_dtor_2(&self->StoredScopeStack);
    *pVftable = (void*)DAT_142ebed30;
    void* pObject = self->Prototype.pObject;
    if (pObject != nullptr) {
        if ((reinterpret_cast<unsigned __int64>(pObject) & 1) != 0) {
            self->Prototype.pObject = (char*)pObject - 1;
        } else {
            unsigned int refCount = ((GASRefCountBase*)pObject)->RefCount;
            if ((refCount & 0x3FFFFF) != 0) {
                ((GASRefCountBase*)pObject)->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal((GASRefCountBase*)pObject);
            }
        }
    }
    AS3_Instance_dtor(self);
}
}   // namespace f4m_14216ad40

// @f4 0x14216ae00
// Scaleform::GFx::AS3::Instances::FunctionBase::~FunctionBase   as3_obj_function.cpp:137
namespace f4m_14216ae10 {
struct Owner_14216b560;

extern void* DAT_142ebed30;
void AS3_Instance_dtor(Owner_14216b560*);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14216ae10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;      
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Object_14216ae10
{
    void* vtable;                   
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;                 
};

void Instances_FunctionBase_dtor(Object_14216ae10* object)
{
    object->vtable = &DAT_142ebed30;

    uint64_t handle = object->unk40;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk40 = handle - 1;
            AS3_Instance_dtor((Owner_14216b560*)object);
            return;
        }

        RefCounted_14216ae10* ref = (RefCounted_14216ae10*)handle;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0)
        {
            ref->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(ref);
        }
    }

    AS3_Instance_dtor((Owner_14216b560*)object);
}
}   // namespace f4m_14216ae10

// @f4 0x14216ae80
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::~GlobalObjectCPP   as3_obj_global.cpp:495
namespace f4m_14216ae90 {
// src: PC_PDB_2019 0x14216ae90

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

class Value;
void AS3_Value_ReleaseInternal(Value* value) throw();  // Value::ReleaseInternal

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9)
class Value
{
public:
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                AS3_Value_ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    void AS3_Value_ReleaseWeakRef() throw();  // ReleaseWeakRef

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    void* proxy;    // 08
    void* value;    // 10
    void* value2;   // 18
};

void Scaleform_ArrayDataBase_dtor_3(void* values) throw();   // ArrayDataBase<Value>::~ArrayDataBase
void Scaleform_ArrayDataBase_dtor_4(void* traits) throw();   // ArrayDataBase<SPtr<ClassTraits::Traits>>::~ArrayDataBase

// src: Scaleform SDK (ArrayLH: data, size, capacity)
template <class T, int SID>
struct ArrayLH
{
    T* Data;
    size_t Size;
    size_t Policy;
};

class ValueArray : public ArrayLH<Value, 2>
{
public:
    ~ValueArray() throw() { Scaleform_ArrayDataBase_dtor_3(this); }
};

class TraitsArray : public ArrayLH<void*, 2>
{
public:
    ~TraitsArray() throw() { Scaleform_ArrayDataBase_dtor_4(this); }
};

// src: Scaleform SDK (HashSetBase table: entry count, size mask, then the entries)
struct ClassInfo;
struct ConstStringHashEntry
{
    size_t NextInChain;          // 00 (-2 marks an empty slot)
    size_t HashValue;            // 08
    const char* Key;             // 10
    const ClassInfo* Value;      // 18
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
    void Clear() { NextInChain = (size_t)-2; }
};

struct ConstStringHashTable
{
    size_t EntryCount;
    size_t SizeMask;
    ConstStringHashEntry Entries[1];
};

// src: PC_PDB_2019 (Instances::fl::ConstStringHash<ClassInfo const*>)
class ConstStringHash
{
public:
    ~ConstStringHash() throw()
    {
        if (pTable)
        {
            size_t sizeMask = pTable->SizeMask;
            for (size_t i = 0; i <= sizeMask; ++i)
            {
                ConstStringHashEntry* e = &pTable->Entries[i];
                if (!e->IsEmpty())
                    e->Clear();
            }
            if (pTable)
                Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }

    ConstStringHashTable* pTable;
};

namespace Instances { namespace fl {

// src: PC_PDB_2019 (Instances::fl::Object, base of GlobalObject)
class __declspec(novtable) Object
{
public:
    virtual ~Object() {}
    void SetVTable(const void* vtable) { *reinterpret_cast<const void**>(this) = vtable; }
    char objectData[0x38];
};

extern const void* DAT_142ec2ce0;   // GlobalObject vftable
extern const void* DAT_142ec2e40;   // GlobalObjectCPP vftable
void AS3_Instance_dtor(Object* object) throw();   // Instances::fl::Object::~Object

class __declspec(novtable) GlobalObject : public Object
{
public:
    virtual ~GlobalObject()
    {
        SetVTable(&DAT_142ec2ce0);
        AS3_Instance_dtor(this);
    }
};

class __declspec(novtable) GlobalObjectCPP : public GlobalObject
{
public:
    virtual ~GlobalObjectCPP();

    ConstStringHash CIRegistrationHash;    // 40
    double PositiveInfinity;               // 48
    double NegativeInfinity;               // 50
    double NaN;                            // 58
    Value undefinedValue;                      // 60
    unsigned long flagConstants[12];       // 80
    ValueArray Values;                     // B0
    TraitsArray CTraits;                   // C8
};

// src: PC_PDB_2019 0x14216ae90
GlobalObjectCPP::~GlobalObjectCPP()
{
    SetVTable(&DAT_142ec2e40);
}

}}}}}
}   // namespace f4m_14216ae90

// @f4 0x14216b1a0
// Scaleform::GFx::AS3::NamespaceInstanceFactory::~NamespaceInstanceFactory   as3_obj_namespace.cpp:112
namespace f4m_14216b1b0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    uint8_t* unknown000;
    uint64_t unknown008;
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern uint8_t DAT_142ebffe8[];

void Scaleform_RefCountImplCore_dtor(Object* object);

void AS3_NamespaceInstanceFactory_dtor(Object* object)
{
    object->unknown000 = DAT_142ebffe8;
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace f4m_14216b1b0

// @f4 0x14216b900
// Scaleform::GFx::AS3::ClassTraits::UserDefined::~UserDefined   as3_obj_userdefined.cpp:131
namespace f4m_14216b910 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    Object3* mc8; // +0xc8
    Object2* md0; // +0xd0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142ec3070[];
void AS3_Traits_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);

void ClassTraits_UserDefined_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3070;
    if (apArg1->md0 != 0)
    {
        if ((((unsigned __int64)apArg1->md0) & 1) != 0)
        {
            apArg1->md0 = (Object2*)((uint8_t*)apArg1->md0 - 1);
        }
        else
        {
            if ((apArg1->md0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->md0;
                apArg1->md0->m20 = apArg1->md0->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object3*)((uint8_t*)apArg1->mc8 - 1);
            AS3_Traits_dtor(apArg1);
            return;
        }
        if ((apArg1->mc8->m20 & 0x3fffff) != 0)
        {
            void* value4 = apArg1->mc8;
            apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value4);
        }
    }
    AS3_Traits_dtor(apArg1);
}
}   // namespace f4m_14216b910

// @f4 0x14216bb20
// Scaleform::GFx::AS3::Instances::fl::XML::~XML   as3_obj_xml.cpp:4151
namespace f4m_14216bb30 {
// src: PC_PDB_2019 0x14216bb30
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};
		}
	}
}

namespace Scaleform
{
	namespace GFx
	{
		class ASStringNode
		{
		public:
			char m_pad[0x18];
			int m_uiRefCount;

			void ReleaseNode() throw();
		};
	}
}

void AS3_Instance_dtor(void* apObject);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					extern char DAT_142ec1950;

					class __declspec(novtable) XML
					{
					public:
						~XML();

						void* m_pad0[8];
						GFx::ASStringNode* m_pNode;
						RefCountBaseGC<328>* m_pObject;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216bb30
Scaleform::GFx::AS3::Instances::fl::XML::~XML()
{
	*(const void**)this = &Scaleform::GFx::AS3::Instances::fl::DAT_142ec1950;

	if (m_pObject != 0)
	{
		if (reinterpret_cast<uintptr_t>(m_pObject) & 1)
			m_pObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC<328>*>(
				reinterpret_cast<uintptr_t>(m_pObject) - 1);
		else
			m_pObject->Release();
	}

	Scaleform::GFx::ASStringNode* pNode = m_pNode;
	if (--pNode->m_uiRefCount == 0)
		pNode->ReleaseNode();

	AS3_Instance_dtor(this);
}
}   // namespace f4m_14216bb30

// @f4 0x14216d880
// Scaleform::GFx::AS3::Classes::fl::Array::`scalar deleting destructor'
namespace f4m_14216d890 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_Array_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d890

// @f4 0x14216dac0
// Scaleform::GFx::AS3::Classes::fl::Boolean::`scalar deleting destructor'
namespace f4m_14216dad0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_Boolean_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dad0

// @f4 0x14216dc10
// Scaleform::GFx::AS3::Classes::fl::Catch::`scalar deleting destructor'
namespace f4m_14216dc20 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_Catch_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dc20

// @f4 0x14216dc90
// Scaleform::GFx::AS3::Instances::fl::Catch::`scalar deleting destructor'
namespace f4m_14216dca0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Instance_dtor(void*, int);

void* fl_Catch_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dca0

// @f4 0x14216dea0
// Scaleform::GFx::AS3::Classes::ClassClass::`scalar deleting destructor'
namespace f4m_14216deb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ebf770[];
void AS3_Class_dtor(Object*, int);

void* Classes_ClassClass_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebf770;
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216deb0

// @f4 0x14216dfa0
// Scaleform::GFx::AS3::Classes::fl::Date::`scalar deleting destructor'
namespace f4m_14216dfb0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_Date_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dfb0

// @f4 0x14216e140
// Scaleform::GFx::AS3::Classes::fl::Domain::`scalar deleting destructor'
namespace f4m_14216e150 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_Domain_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e150

// @f4 0x14216e180
// Scaleform::GFx::AS3::InstanceTraits::fl::Domain::`scalar deleting destructor'
namespace f4m_14216e190 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_Domain_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e190

// @f4 0x14216e2a0
// Scaleform::GFx::AS3::Classes::fl::Error::`scalar deleting destructor'
namespace f4m_14216e2b0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_Error_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e2b0

// @f4 0x14216e2e0
// Scaleform::GFx::AS3::InstanceTraits::fl::Error::`scalar deleting destructor'
namespace f4m_14216e2f0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_Error_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e2f0

// @f4 0x14216e4b0
// Scaleform::GFx::AS3::Instances::Function::`scalar deleting destructor'
namespace f4m_14216e4c0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Instances_Function_dtor(void*, int);

void* Instances_Function_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Instances_Function_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e4c0

// @f4 0x14216e570
// Scaleform::GFx::AS3::Instances::FunctionBase::`scalar deleting destructor'
namespace f4m_14216e580 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ebed30[];
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* Instances_FunctionBase_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebed30;
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e580

// @f4 0x14216e630
// Scaleform::GFx::AS3::Instances::fl::GlobalObject::`scalar deleting destructor'
namespace f4m_14216e640 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec2ce0[];
void AS3_Instance_dtor(Object*, int);

void* fl_GlobalObject_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec2ce0;
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e640

// @f4 0x14216e730
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript::`scalar deleting destructor'
namespace f4m_14216e740 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec2ce0[];
void AS3_Instance_dtor(Object*, int);

void* fl_GlobalObjectScript_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec2ce0;
    AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e740

// @f4 0x14216e950
// Scaleform::GFx::AS3::Classes::fl::Namespace::`scalar deleting destructor'
namespace f4m_14216e960 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_Namespace_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e960

// @f4 0x14216ea40
// Scaleform::GFx::AS3::NamespaceInstanceFactory::`scalar deleting destructor'
namespace f4m_14216ea50 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_NamespaceInstanceFactory_dtor(void*, int);

void* AS3_NamespaceInstanceFactory_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_NamespaceInstanceFactory_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ea50

// @f4 0x14216eb70
// Scaleform::GFx::AS3::ClassTraits::fl::Object::`scalar deleting destructor'
namespace f4m_14216eb80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void AS3_Traits_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);

void* fl_Object_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216eb80

// @f4 0x14216ebe0
// Scaleform::GFx::AS3::Classes::fl::Object::`scalar deleting destructor'
namespace f4m_14216ebf0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_Object_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ebf0

// @f4 0x14216ec20
// Scaleform::GFx::AS3::InstanceTraits::fl::Object::`scalar deleting destructor'
namespace f4m_14216ec30 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_Object_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ec30

// @f4 0x14216ed10
// Scaleform::GFx::AS3::Classes::fl::QName::`scalar deleting destructor'
namespace f4m_14216ed20 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_QName_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ed20

// @f4 0x14216eef0
// Scaleform::GFx::AS3::ClassTraits::fl::RegExp::`scalar deleting destructor'
namespace f4m_14216ef00 {
class Allocator_14216ef00
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* memory);
};

extern Allocator_14216ef00* Scaleform_Memory_pGlobalHeap;

struct Shared_14216ef00
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void AS3_RefCountBaseGC_ReleaseInternal(Shared_14216ef00* object) throw();

class Base_FUN_14206e3c0
{
public:
    ~Base_FUN_14206e3c0() throw();
    char pad[0xc8];
};

class Obj_14216ef00 : public Base_FUN_14206e3c0
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* fl_RegExp_scalar_deleting_destructor(uint32_t flags);

    Shared_14216ef00* shared;   // 0xC8
};

void* Obj_14216ef00::fl_RegExp_scalar_deleting_destructor(uint32_t flags)
{
    Shared_14216ef00* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared_14216ef00*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
    this->Base_FUN_14206e3c0::~Base_FUN_14206e3c0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14216ef00

// @f4 0x14216ef60
// Scaleform::GFx::AS3::Classes::fl::RegExp::`scalar deleting destructor'
namespace f4m_14216ef70 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_RegExp_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ef70

// @f4 0x14216efa0
// Scaleform::GFx::AS3::InstanceTraits::fl::RegExp::`scalar deleting destructor'
namespace f4m_14216efb0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_RegExp_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216efb0

// @f4 0x14216f140
// Scaleform::GFx::AS3::Classes::fl::String::`scalar deleting destructor'
namespace f4m_14216f150 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_String_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f150

// @f4 0x14216f480
// Scaleform::GFx::AS3::ClassTraits::UserDefined::`scalar deleting destructor'
namespace f4m_14216f490 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void ClassTraits_UserDefined_dtor(void*, int);

void* ClassTraits_UserDefined_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ClassTraits_UserDefined_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f490

// @f4 0x14216f4c0
// Scaleform::GFx::AS3::Classes::UserDefined::`scalar deleting destructor'
namespace f4m_14216f4d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec30d0[];
void Classes_UDBase_dtor(Object*, int);

void* Classes_UserDefined_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec30d0;
    Classes_UDBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f4d0

// @f4 0x14216f730
// Scaleform::GFx::AS3::Classes::fl::XML::`scalar deleting destructor'
namespace f4m_14216f740 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_XML_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f740

// @f4 0x14216f7b0
// Scaleform::GFx::AS3::Instances::fl::XML::`scalar deleting destructor'
namespace f4m_14216f7c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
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
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec1950[];
void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);
void GFx_ASStringNode_ReleaseNode(void*);

void* fl_XML_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec1950;
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object2*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    void* value4 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value4);
    }
    AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f7c0

// @f4 0x14216f9a0
// Scaleform::GFx::AS3::Classes::fl::XMLList::`scalar deleting destructor'
namespace f4m_14216f9b0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_XMLList_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f9b0

// @f4 0x14216fb90
// Scaleform::GFx::AS3::Classes::fl::int_::`scalar deleting destructor'
namespace f4m_14216fba0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_int_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fba0

// @f4 0x14216fc80
// Scaleform::GFx::AS3::Classes::fl::uint::`scalar deleting destructor'
namespace f4m_14216fc90 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_uint_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fc90

// @f4 0x142171280
// Scaleform::GFx::AS3::Instances::fl::XML::AS3Replace   as3_obj_xml.cpp:4400
namespace f4m_142171290 {
// src: PC_PDB_2019 0x142171290
// Scaleform::GFx::AS3::Instances::fl::XML::AS3Replace
// The XML instance does not implement Replace; the operation reports success.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Multiname
{
public:
	char m_data[48];
};

class Value
{
public:
	char m_data[32];
};

// Result of an AS3 operation: one boolean.
class CheckResult
{
public:
	CheckResult(bool a_result) : m_result(a_result) {}

private:
	bool m_result;
};

namespace Instances
{
namespace fl
{

class XML
{
public:
	virtual CheckResult AS3Replace(const Multiname& prop_name, const Value& value);
};

CheckResult XML::AS3Replace(const Multiname& prop_name, const Value& value)
{
	return CheckResult(true);
}

}   // namespace fl
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_142171290

// @f4 0x142171750
// Scaleform::GFx::AS3::Instances::fl::XML::AS3appendChild   as3_obj_xml.cpp:3544
namespace f4m_142171760 {
struct Object;

struct Object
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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22(void*);
};


void fl_XML_AS3appendChild(Object* apArg1)
{
    __int64 tmp;
    apArg1->vf22(&tmp);
}
}   // namespace f4m_142171760

// @f4 0x1421754d0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3getTime   as3_obj_date.cpp:398
namespace f4m_1421754e0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl {

class Date
{
public:
    void getTime(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    double timeValue;
};

// src: STRING "getTime" (method of the ActionScript class Date)
void Date::getTime(double& result)
{
    result = timeValue;
}

}
}
}
}
}
}   // namespace f4m_1421754e0

// @f4 0x1421758e0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3hasComplexContent   as3_obj_xml.cpp:3667
namespace f4m_1421758f0 {
typedef uint64_t (*Callback0R)(void);

void fl_XML_AS3hasComplexContent(int64_t *argument1,uint64_t argument2)
{
  char value1;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*argument1 + 0xe0)))());
  *(bool *)argument2 = value1 == '\0';
  return;
}
}   // namespace f4m_1421758f0

// @f4 0x142175900
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3hasComplexContent   as3_obj_xmllist.cpp:370
namespace f4m_142175910 {
extern void fl_XMLList_AS3hasSimpleContent(void);

void fl_XMLList_AS3hasComplexContent(uint64_t argument1,char *argument2)
{
  fl_XMLList_AS3hasSimpleContent();
  *argument2 = *argument2 == '\0';
  return;
}
}   // namespace f4m_142175910

// @f4 0x142175b10
// Scaleform::GFx::AS3::Instances::fl::XML::AS3hasOwnProperty   as3_obj_xml.cpp:3502
namespace f4m_142175b20 {
struct Object;
struct Object2;

struct Object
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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned char vf29(void*, void*);
};

struct Object2
{
    unsigned char m0; // +0x0
};


void fl_XML_AS3hasOwnProperty(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = apArg1->vf29(apArg3, apArg3);
}
}   // namespace f4m_142175b20

// @f4 0x142175b30
// Scaleform::GFx::AS3::Instances::fl::XML::AS3hasSimpleContent   as3_obj_xml.cpp:3673
namespace f4m_142175b40 {
struct Object;
struct Object2;

struct Object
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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual unsigned char vf28(void*);
};

struct Object2
{
    unsigned char m0; // +0x0
};


void fl_XML_AS3hasSimpleContent(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf28(apArg2);
}
}   // namespace f4m_142175b40

// @f4 0x142175b50
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3hasSimpleContent   as3_obj_xmllist.cpp:377
namespace f4m_142175b60 {
class XML
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual int GetKind();           // slot 26
    virtual void v27();
    virtual bool HasSimpleContent(); // slot 28
};

struct XMLListArray
{
    XML** pData;   // 0x58
    unsigned __int64 Size;  // 0x60
};

class XMLList
{
public:
    void AS3hasSimpleContent(bool& result);
    char pad00[0x58];
    XMLListArray List;
};

// src: PC_PDB_2019 0x142175b60
void XMLList::AS3hasSimpleContent(bool& result)
{
    unsigned __int64 size = List.Size;
    switch (size)
    {
    case 0:
        result = true;
        return;
    case 1:
        result = List.pData[0]->HasSimpleContent();
        return;
    default:
        break;
    }
    result = true;
    for (unsigned __int64 i = 0; i < size; ++i)
    {
        if (List.pData[i]->GetKind() == 1)
        {
            result = false;
            break;
        }
    }
}
}   // namespace f4m_142175b60

// @f4 0x142176880
// Scaleform::GFx::AS3::Instances::fl::XML::AS3length   as3_obj_xml.cpp:3734
namespace f4m_142176890 {
void fl_XML_AS3length(void*, unsigned* result)
{
    *result = 1;
}
}   // namespace f4m_142176890

// @f4 0x142177d60
// Scaleform::GFx::AS3::Instances::fl::XML::AS3normalize   as3_obj_xml.cpp:3863
namespace f4m_142177d70 {
// Scaleform GFx AS3 XML instance and the smart pointer that owns it.
// src: PDB 1.10.155
namespace Scaleform
{
namespace GFx
{
class ASString
{
public:
    void* pNode; // +0x00
};

namespace AS3
{
template <class T>
class SPtr
{
public:
    T* pObject; // +0x00

    SPtr<T>& SetPtr(T* pobject);
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    void** vtable;      // +0x00
    char m_pad08[0x38]; // +0x08
    ASString Text;      // +0x40
    SPtr<XML> Parent;   // +0x48

    void AS3normalize(SPtr<XML>& result);
};

// src: PC_PDB_2019 0x142177d70
void XML::AS3normalize(SPtr<XML>& result)
{
    typedef void (*NormalizeProc)(XML*);

    // The result pointer is still in the second argument slot for the call.
    ((NormalizeProc)this->vtable[46])(this);
    result.SetPtr(this);
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142177d70

// @f4 0x142177d90
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3normalize   as3_obj_xmllist.cpp:410
namespace f4m_142177da0 {
typedef void (*Callback0V)(void);
extern void AS3_SPtr_SetPtr_5(uint64_t, uint64_t);

void fl_XMLList_AS3normalize(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t value2;

  AS3_SPtr_SetPtr_5((uint64_t)(argument2), (uint64_t)(argument1));
  value1 = *(uint64_t *)(argument1 + 0x60);
  value2 = 0;
  if (value1 != 0) {
    do {
      ((Callback0V)(*(uint64_t *)(**(int64_t **)(*(int64_t *)(argument1 + 0x58) + value2 * 8) + 0x170)))();
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_142177da0

// @f4 0x142177f00
// Scaleform::GFx::AS3::Instances::fl::Array::AS3pop   as3_obj_array.cpp:1078
namespace f4m_142177f10 {
struct Container_142177f10
{
    uint64_t count;                      
};

struct Object_142177f10
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    Container_142177f10 list;            
};

void* Impl_SparseArray_At(Container_142177f10* list, uint64_t index);
void AS3_Value_Assign_2(void* arg, void* element);
void Impl_SparseArray_RemoveMultipleAt(Container_142177f10* list, uint64_t index, uint32_t arg3, uint32_t arg4);

void fl_Array_AS3pop(Object_142177f10* self, void* arg)
{
    Container_142177f10* list = &self->list;

    uint64_t count = list->count;
    if (count != 0)
    {
        void* element = Impl_SparseArray_At(list, count - 1);
        AS3_Value_Assign_2(arg, element);

        count = list->count;
        if (count != 0)
        {
            Impl_SparseArray_RemoveMultipleAt(list, count - 1, 1, 0);
        }
    }
}
}   // namespace f4m_142177f10

// @f4 0x142178ac0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3removeNamespace   as3_obj_xml.cpp:3903
namespace f4m_142178ad0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value
			{
			public:
				uint32_t Flags;
				void* Bonus;
				uint64_t value[2];
			};

			template <class T>
			class SPtr
			{
			public:
				SPtr& SetPtr(T* p);

				SPtr& operator=(T* p) { return SetPtr(p); }

				T* pObject;
			};

			namespace Instances
			{
				namespace fl
				{
					class XML
					{
					public:
						virtual ~XML();
						virtual void V01();
						virtual void V02();
						virtual void V03();
						virtual void V04();
						virtual void V05();
						virtual void V06();
						virtual void V07();
						virtual void V08();
						virtual void V09();
						virtual void V10();
						virtual void V11();
						virtual void V12();
						virtual void V13();
						virtual void V14();
						virtual void V15();
						virtual void V16();
						virtual void V17();
						virtual void V18();
						virtual void V19();
						virtual void V20();
						virtual void V21();
						virtual void V22();
						virtual void V23();
						virtual void V24();
						virtual void V25();
						virtual void V26();
						virtual void V27();
						virtual void V28();
						virtual void V29();
						virtual void V30();
						virtual void V31();
						virtual void V32();
						virtual void V33();
						virtual void V34();
						virtual void V35();
						virtual void V36();
						virtual void V37();
						virtual void V38();
						virtual void V39();
						virtual void V40();
						virtual void V41();
						virtual void V42();
						virtual void V43();
						virtual void V44();
						virtual void V45();
						virtual void V46();
						virtual void V47();
						virtual void V48();
						virtual void V49();
						virtual XML* RemoveNamespace(const Value& ns);

						void AS3removeNamespace(SPtr<XML>& result, const Value& ns);
					};

					// src: PC_PDB_2019 0x142178ad0
					void XML::AS3removeNamespace(SPtr<XML>& result, const Value& ns)
					{
						result = RemoveNamespace(ns);
					}
				}
			}
		}
	}
}
}   // namespace f4m_142178ad0

// @f4 0x142179370
// Scaleform::GFx::AS3::Instances::fl::Array::AS3reverse   as3_obj_array.cpp:1109
namespace f4m_142179380 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void AS3_SPtr_SetPtr_6(void*, void*);
void Impl_SparseArray_Reverse(void*, void*);

void fl_Array_AS3reverse(Object* apArg1, void* apArg2)
{
    Impl_SparseArray_Reverse(&apArg1->m40, apArg2);
    AS3_SPtr_SetPtr_6(apArg2, apArg1);
}
}   // namespace f4m_142179380

// @f4 0x142179680
// Scaleform::GFx::AS3::Instances::fl::XML::AS3setChildren   as3_obj_xml.cpp:3941
namespace f4m_142179690 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template <class T>
class SPtr {
public:
    SPtr& SetPtr(T* p);
    SPtr& operator=(T* p) { return SetPtr(p); }
    T* pObject;
};
namespace Instances { namespace fl {
class XML {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void SetChildren(const Value& value);

    void AS3setChildren(SPtr<XML>& result, const Value& value);
};
}}
}}}

// src: PC_PDB_2019 0x142179690
void Scaleform::GFx::AS3::Instances::fl::XML::AS3setChildren(SPtr<XML>& result, const Value& value) {
    SetChildren(value);
    result = this;
}
}   // namespace f4m_142179690

// @f4 0x142179770
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setDate   as3_obj_date.cpp:418
namespace f4m_142179780 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry
    {
        DateEntryZero = 0,
        DateEntryOne = 1,
        DateEntryTwo = 2
    };
    int GetLocalTZA(void) const;
    void applyDateArgs(Value& result, unsigned int argc, Value const* const argv, DateEntry entry, double offset);
    void fl_Date_AS3setDate(Value& result, unsigned int argc, Value const* const argv);
};
}}}}}

void Scaleform::GFx::AS3::Instances::fl::Date::fl_Date_AS3setDate(Value& result, unsigned int argc, Value const* const argv)
{
    double offset = (double)GetLocalTZA();
    applyDateArgs(result, argc, argv, DateEntryTwo, offset);
}
}   // namespace f4m_142179780

// @f4 0x1421797e0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setFullYear   as3_obj_date.cpp:406
namespace f4m_1421797f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date
{
public:
    uint8_t unknown000[0x40];
    int LocalTZA;
    bool UseDST;
    uint8_t unknown045[0x3];
    double TimeValue;

    enum DateEntry
    {
        FullYear = 0
    };

    int GetLocalTZA(void) const;
    void applyDateArgs(Value& result, unsigned int argc, Value const* const argv, DateEntry entry, double value);
    void fl_Date_AS3setFullYear(Value& result, unsigned int argc, Value const* const argv);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::fl_Date_AS3setFullYear(Value& result, unsigned int argc, Value const* const argv)
{
    double offset = static_cast<double>(GetLocalTZA());
    applyDateArgs(result, argc, argv, FullYear, offset);
}
}   // namespace f4m_1421797f0

// @f4 0x142179850
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setHours   as3_obj_date.cpp:424
namespace f4m_142179860 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl {
class Object { public: virtual ~Object(); char pad[0x38]; };
class Date : public Object
{
public:
    enum TimeEntry { teHours = 0 };
    int LocalTZA;
    bool UseDST;
    double TimeValue;
    void AS3setHours(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry te, double offset);
};

// src: PC_PDB_2019 0x142179860
void Date::AS3setHours(Value& result, unsigned int argc, const Value* const argv)
{
    applyTimeArgs(result, argc, argv, teHours, GetLocalTZA());
}
}}}}}
}   // namespace f4m_142179860

// @f4 0x142179a00
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setMilliseconds   as3_obj_date.cpp:442
namespace f4m_142179a10 {
int fl_Date_GetLocalTZA(void* context, void* item, uint32_t index, void* data);
void fl_Date_applyTimeArgs(void* context, void* item, uint32_t index, void* data, int kind, double value);

void fl_Date_AS3setMilliseconds(void* context, void* item, uint32_t index, void* data)
{
    int result = fl_Date_GetLocalTZA(context, item, index, data);
    fl_Date_applyTimeArgs(context, item, index, data, 3, (double)result);
}
}   // namespace f4m_142179a10

// @f4 0x142179a70
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setMinutes   as3_obj_date.cpp:430
namespace f4m_142179a80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date
{
public:
    enum TimeEntry
    {
        minute = 1
    };

    int GetLocalTZA(void) const;
    void applyTimeArgs(Value& result, unsigned int count, Value const* const args, TimeEntry entry, double offset);
    void fl_Date_AS3setMinutes(Value& result, unsigned int count, Value const* const args);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::fl_Date_AS3setMinutes(Value& result, unsigned int count, Value const* const args)
{
    int localTZA = GetLocalTZA();
    applyTimeArgs(result, count, args, minute, (double)localTZA);
}
}   // namespace f4m_142179a80

// @f4 0x142179ae0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setMonth   as3_obj_date.cpp:412
namespace f4m_142179af0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Object
{
public:
    char pad[0x40];
};

class Date : public Object
{
public:
    enum DateEntry
    {
        deYear,
        deMonth,
        deDate
    };

    void AS3setMonth(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyDateArgs(Value& result, unsigned int argc, const Value* const argv, DateEntry de, double tza);

    int LocalTZA;
    bool UseDST;
    double TimeValue;
};

// src: PC_PDB_2019 0x142179af0
void Date::AS3setMonth(Value& result, unsigned int argc, const Value* const argv)
{
    applyDateArgs(result, argc, argv, deMonth, GetLocalTZA());
}

} }

} } }
}   // namespace f4m_142179af0

// @f4 0x142179f10
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setSeconds   as3_obj_date.cpp:436
namespace f4m_142179f20 {
// src: PC_PDB_2019 0x142179f20
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {
class Date
{
public:
    enum TimeEntry { V0, V1, V2 };
    void AS3setSeconds(Value& result, unsigned int argc, const Value* const argv);
    int GetLocalTZA() const;
    void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry te, double tza);
};

void Date::AS3setSeconds(Value& result, unsigned int argc, const Value* const argv)
{
    applyTimeArgs(result, argc, argv, V2, GetLocalTZA());
}
} }

} } }
}   // namespace f4m_142179f20

// @f4 0x14217a4b0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCDate   as3_obj_date.cpp:460
namespace f4m_14217a4c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Date {
public:
    enum DateEntry {
        DATE_ENTRY_DATE = 2
    };
    void applyDateArgs(Value& result, unsigned int count, Value const* const args, DateEntry entry, double value);
};

} } } } }

void fl_Date_AS3setUTCDate(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& result, unsigned int count, Scaleform::GFx::AS3::Value const* const args)
{
    object->applyDateArgs(result, count, args, Scaleform::GFx::AS3::Instances::fl::Date::DATE_ENTRY_DATE, 0.0);
}
}   // namespace f4m_14217a4c0

// @f4 0x14217a4d0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCFullYear   as3_obj_date.cpp:448
namespace f4m_14217a4e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date {
public:
    enum DateEntry {
        DateEntryUnknown000 = 0
    };

    void applyDateArgs(Value& value, uint32_t count, Value const* const args, DateEntry entry, double seconds);
};

} } } } }

void fl_Date_AS3setUTCFullYear(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& value, uint32_t count, Scaleform::GFx::AS3::Value const* const args)
{
    object->applyDateArgs(value, count, args, Scaleform::GFx::AS3::Instances::fl::Date::DateEntryUnknown000, 0.0);
}
}   // namespace f4m_14217a4e0

// @f4 0x14217a4f0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCHours   as3_obj_date.cpp:466
namespace f4m_14217a500 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void fl_Date_AS3setUTCHours(Value& result, unsigned int argc, Value const* argv);

private:
    void fl_Date_applyTimeArgs(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a500
void Scaleform::GFx::AS3::Instances::fl::Date::fl_Date_AS3setUTCHours(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    fl_Date_applyTimeArgs(result, argc, argv, 0, 0.0);
}
}   // namespace f4m_14217a500

// @f4 0x14217a510
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCMilliseconds   as3_obj_date.cpp:484
namespace f4m_14217a520 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void fl_Date_AS3setUTCMilliseconds(Value& result, unsigned int argc, Value const* argv);

private:
    void fl_Date_applyTimeArgs(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a520
void Scaleform::GFx::AS3::Instances::fl::Date::fl_Date_AS3setUTCMilliseconds(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    fl_Date_applyTimeArgs(result, argc, argv, 3, 0.0);
}
}   // namespace f4m_14217a520

// @f4 0x14217a530
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCMinutes   as3_obj_date.cpp:472
namespace f4m_14217a540 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
namespace Instances {
namespace fl {
class Date {
public:
    enum TimeEntry {
        unknown1 = 1
    };
    void applyTimeArgs(class Value& value, unsigned int count, class Value const* const source, enum TimeEntry entry, double seconds);
};
}
}
}
}
}

void fl_Date_AS3setUTCMinutes(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& value, unsigned int count, Scaleform::GFx::AS3::Value const* const source)
{
    object->applyTimeArgs(value, count, source, Scaleform::GFx::AS3::Instances::fl::Date::unknown1, 0.0);
}
}   // namespace f4m_14217a540

// @f4 0x14217a550
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCMonth   as3_obj_date.cpp:454
namespace f4m_14217a560 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void fl_Date_AS3setUTCMonth(Value& result, unsigned int argc, Value const* argv);

private:
    void fl_Date_applyDateArgs(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a560
void Scaleform::GFx::AS3::Instances::fl::Date::fl_Date_AS3setUTCMonth(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    fl_Date_applyDateArgs(result, argc, argv, 1, 0.0);
}
}   // namespace f4m_14217a560

// @f4 0x14217a570
// Scaleform::GFx::AS3::Instances::fl::Date::AS3setUTCSeconds   as3_obj_date.cpp:478
namespace f4m_14217a580 {
// src: PC_PDB_2019 0x14217a580

void fl_Date_applyTimeArgs(void* apThis, void* apResult, unsigned int auiArgCount, const void* apArgs, int aiTimeEntry, double aValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Date
{
public:
    void AS3setUTCSeconds(void* apResult, unsigned int auiArgCount, const void* apArgs);
};

void Date::AS3setUTCSeconds(void* apResult, unsigned int auiArgCount, const void* apArgs)
{
    fl_Date_applyTimeArgs(this, apResult, auiArgCount, apArgs, 2, 0.0);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14217a580

// @f4 0x14217dc30
// Scaleform::GFx::AS3::Instances::fl::Date::AS3toLocaleDateString   as3_obj_date.cpp:273
namespace f4m_14217dc40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3toDateString();

void fl_Date_AS3toLocaleDateString(void)
{
    fl_Date_AS3toDateString();
    return;
}
}   // namespace f4m_14217dc40

// @f4 0x14217dcc0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3toLocaleString   as3_obj_date.cpp:267
namespace f4m_14217dcd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3toString();

void fl_Date_AS3toLocaleString(void)
{
    fl_Date_AS3toString();
    return;
}
}   // namespace f4m_14217dcd0

// @f4 0x14217dcd0
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::AS3toLocaleString   as3_obj_number.cpp:177
namespace f4m_14217dce0 {
void fl_Number_AS3toString();

void fl_Number_AS3toLocaleString(void)
{
    fl_Number_AS3toString();
    return;
}
}   // namespace f4m_14217dce0

// @f4 0x14217dce0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3toLocaleTimeString   as3_obj_date.cpp:279
namespace f4m_14217dcf0 {
void fl_Date_AS3toTimeString();

void fl_Date_AS3toLocaleTimeString(void)
{
    fl_Date_AS3toTimeString();
    return;
}
}   // namespace f4m_14217dcf0

// @f4 0x14217f400
// Scaleform::GFx::AS3::Instances::fl::Date::AS3valueOf   as3_obj_date.cpp:220
namespace f4m_14217f410 {
struct Record_14217f410
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void fl_Date_AS3valueOf(const Record_14217f410* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_14217f410

// @f4 0x14217f470
// Scaleform::GFx::AS3::Instances::fl::QName::AS3valueOf   as3_obj_qname.cpp:81
namespace f4m_14217f480 {
// Same code as 0x141654f60 (matched). Original name unknown.

void AS3_SPtr_SetPtr_7(void*, void*);

void fl_QName_AS3valueOf(void* apArg1, void* apArg2)
{
    AS3_SPtr_SetPtr_7(apArg2, apArg1);
}
}   // namespace f4m_14217f480

// @f4 0x14217f4e0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3valueOf   as3_obj_xml.cpp:4076
namespace f4m_14217f4f0 {
// Same code as 0x141654f60 (matched). Original name unknown.

void AS3_SPtr_SetPtr_2(void*, void*);

void fl_XML_AS3valueOf(void* apArg1, void* apArg2)
{
    AS3_SPtr_SetPtr_2(apArg2, apArg1);
}
}   // namespace f4m_14217f4f0

// @f4 0x14217f4f0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3valueOf   as3_obj_xmllist.cpp:176
namespace f4m_14217f500 {
// Same code as 0x141654f60 (matched). Original name unknown.

void AS3_SPtr_SetPtr_5(void*, void*);

void fl_XMLList_AS3valueOf(void* apArg1, void* apArg2)
{
    AS3_SPtr_SetPtr_5(apArg2, apArg1);
}
}   // namespace f4m_14217f500

// @f4 0x14217fbf0
// Scaleform::GFx::AS3::Instances::fl::XML::AddInScopeNamespace   as3_obj_xml.cpp:4326
namespace f4m_14217fc00 {
// Empty stub: returns immediately without touching any state.
void fl_XML_AddInScopeNamespace() {
}
}   // namespace f4m_14217fc00

// @f4 0x142180a50
// Scaleform::GFx::AS3::Instances::fl::XML::AppendChild   as3_obj_xml.cpp:4336
namespace f4m_142180a60 {
// Scaleform AS3 XML object: the base node the append entry points work on.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};

// Result of a checked operation, returned to the caller through its own buffer.
class CheckResult
{
public:
    CheckResult(bool result = false) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    void DoNotCheck() const {}

    bool Result;
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual CheckResult AppendChild(const Value& child);
};
}
}
}
}
}

// src: PC_PDB_2019 0x142180a60
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl::XML::AppendChild(
    const Scaleform::GFx::AS3::Value& child)
{
    (void)child;
    return true;
}
}   // namespace f4m_142180a60

// @f4 0x142180a60
// Scaleform::GFx::AS3::Instances::fl::XML::AppendChild   as3_obj_xml.cpp:4331
namespace f4m_142180a70 {
// Empty stub: returns immediately without touching any state.
void fl_XML_AppendChild() {
}
}   // namespace f4m_142180a70

// @f4 0x142180a70
// Scaleform::GFx::AS3::Instances::fl::XMLElement::AppendChild   as3_obj_xml.cpp:1013
namespace f4m_142180a80 {
struct Object;

struct Object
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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39(void*, void*, void*);
    uint8_t pad8[0x88];
    void* m90; // +0x90
};


void* fl_XMLElement_AppendChild(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf39(apArg2, apArg1->m90, apArg3);
    return apArg2;
}
}   // namespace f4m_142180a80

// @f4 0x142181300
// Scaleform::GFx::AS3::Instances::fl::ChildGetFirst::Call   as3_obj_xml.cpp:850
namespace f4m_142181310 {
struct Inner_142181310 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void** table;   
};

struct Outer_142181310 {
    uint64_t unk00;
    Inner_142181310* inner;   
    void* slot;               
};
void AS3_SPtr_SetPtr_2(void**,void*);

bool fl_ChildGetFirst_Call(Outer_142181310* obj, uint64_t index)
{
    if (obj->slot == 0)
    {
        Inner_142181310* inner = obj->inner;
        void* item = inner->table[index];
        AS3_SPtr_SetPtr_2((void**)&obj->slot, item);
    }
    return true;
}
}   // namespace f4m_142181310

// @f4 0x142181430
// Scaleform::GFx::AS3::Instances::fl::EmptyCallBack::Call   as3_obj_xml.cpp:809
namespace f4m_142181440 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_EmptyCallBack_Call()
{
    return false;
}
}   // namespace f4m_142181440

// @f4 0x142182130
// Scaleform::GFx::AS3::ClassTraits::ClassClass::Coerce   as3_obj_classclass.cpp:62
namespace f4m_142182140 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value { public: void Assign(const Value& other); uint32_t Flags; void* Bonus; void* v[2]; };
class Traits { public: virtual ~Traits(); };
namespace ClassTraits {
class ClassClass : public Traits {
public:
    virtual bool Coerce(const Value& value, Value& result) const;
};
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142182140
bool ClassTraits::ClassClass::Coerce(const Value& value, Value& result) const {
    result.Assign(value);
    return true;
}
}   // namespace f4m_142182140

// @f4 0x142182230
// Scaleform::GFx::AS3::ClassTraits::fl::Number::Coerce   as3_obj_number.cpp:382
namespace f4m_142182240 {
void fl_Number_CoerceValue();

void fl_Number_Coerce(void)
{
    fl_Number_CoerceValue();
    return;
}
}   // namespace f4m_142182240

// @f4 0x142182300
// Scaleform::GFx::AS3::ClassTraits::fl::int_::Coerce   as3_obj_int.cpp:346
namespace f4m_142182310 {
void fl_int_CoerceValue();

void fl_int_Coerce(void)
{
    fl_int_CoerceValue();
    return;
}
}   // namespace f4m_142182310

// @f4 0x142182310
// Scaleform::GFx::AS3::ClassTraits::fl::uint::Coerce   as3_obj_uint.cpp:347
namespace f4m_142182320 {
void fl_uint_CoerceValue();

void fl_uint_Coerce(void)
{
    fl_uint_CoerceValue();
    return;
}
}   // namespace f4m_142182320

// @f4 0x142184610
// Scaleform::GFx::AS3::Instances::fl::Date::DayFromYear   as3_obj_date.cpp:729
namespace f4m_142184620 {
double fl_Date_DayFromYear(double year)
{
    double a = floor((year - 1969.0) * 0.25);
    double b = (year - 1970.0) * 365.0;
    double c = floor((year - 1901.0) / 100.0);
    double d = floor((year - 1601.0) / 400.0);
    return a + b - c + d;
}
}   // namespace f4m_142184620

// @f4 0x1421846b0
// Scaleform::GFx::AS3::XMLParser::DeclExpatCallback   as3_obj_xml.cpp:697
namespace f4m_1421846c0 {
namespace Scaleform { namespace GFx { namespace AS3 { class XMLParser { public: enum Kind { Kind4 = 4 }; void SetKind4() { SetNodeKind(Kind4); } private: void SetNodeKind(Kind); }; }}}

void AS3_XMLParser_DeclExpatCallback_2(Scaleform::GFx::AS3::XMLParser* parser)
{
    parser->SetKind4();
}
}   // namespace f4m_1421846c0

// @f4 0x142184df0
// Scaleform::GFx::AS3::XMLParser::DefaultExpatCallback   as3_obj_xml.cpp:792
namespace f4m_142184e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void AS3_XMLParser_DefaultExpatCallback_2()
{
}
}   // namespace f4m_142184e00

// @f4 0x142184e00
// Scaleform::GFx::AS3::Instances::fl::XML::DeleteByIndex   as3_obj_xml.cpp:4316
namespace f4m_142184e10 {
// Empty stub: returns immediately without touching any state.
void fl_XML_DeleteByIndex() {
}
}   // namespace f4m_142184e10

// @f4 0x142184e90
// Scaleform::GFx::AS3::Instances::fl::XML::DeleteChildren   as3_obj_xml.cpp:4311
namespace f4m_142184ea0 {
// Empty stub: returns immediately without touching any state.
void fl_XML_DeleteChildren() {
}
}   // namespace f4m_142184ea0

// @f4 0x142184fd0
// Scaleform::GFx::AS3::Instances::fl::Array::DeleteProperty   as3_obj_array.cpp:1990
namespace f4m_142184fe0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

namespace Impl {

class SparseArray
{
public:
    enum OP { opInsert, opRemove };
    void RemoveMultipleAt(unsigned long long ind, unsigned long long num, OP op);

    unsigned long long Length;
};

}

class Object
{
public:
    virtual void vfn0();
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    char pad[0x38];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
public:
};

class Array : public Object
{
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    Impl::SparseArray SA;   // 0x40
};

// src: PC_PDB_2019 0x142184fe0
CheckResult Array::DeleteProperty(const Multiname& prop_name)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result)
    {
        if (ind >= SA.Length)
            return false;
        SA.RemoveMultipleAt(ind, 1, Impl::SparseArray::opRemove);
        return true;
    }
    return AS3::Object::DeleteProperty(prop_name);
}

}}}}}
}   // namespace f4m_142184fe0

// @f4 0x142185070
// Scaleform::GFx::AS3::Instances::fl::XML::DeleteProperty   as3_obj_xml.cpp:4601
namespace f4m_142185080 {
void AS3_Object_DeleteProperty(void*, void*);

void* fl_XML_DeleteProperty(void* apArg1, void* apArg2)
{
    AS3_Object_DeleteProperty(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142185080

// @f4 0x1421859a0
// Scaleform::GFx::AS3::Instances::fl::XML::EqualsInternal   as3_obj_xml.cpp:4231
namespace f4m_1421859b0 {
struct Object_1421859b0
{
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();

    uint8_t field08[0x38];
    void* field40;
};

int fl_XML_EqualsInternal(Object_1421859b0* a, Object_1421859b0* b)
{
    if (a == b)
        return 1;

    int bKind = b->unkd0();
    int aKind = a->unkd0();
    if (aKind != bKind)
        return 2;

    return a->field40 != b->field40 ? 2 : 0;
}
}   // namespace f4m_1421859b0

// @f4 0x142186300
// Scaleform::GFx::AS3::Instances::FunctionBase::Execute   as3_obj_function.cpp:189
namespace f4m_142186310 {
// Empty stub: returns immediately without touching any state.
void Instances_FunctionBase_Execute() {
}
}   // namespace f4m_142186310

// @f4 0x142186310
// Scaleform::GFx::AS3::Instances::fl::GlobalObject::Execute   as3_obj_global.cpp:136
namespace f4m_142186320 {
// Empty stub: returns immediately without touching any state.
void fl_GlobalObject_Execute() {
}
}   // namespace f4m_142186320

// @f4 0x142186930
// Scaleform::GFx::AS3::Instances::FunctionBase::ExecuteUnsafe   as3_obj_function.cpp:184
namespace f4m_142186940 {
// Empty stub: returns immediately without touching any state.
void Instances_FunctionBase_ExecuteUnsafe() {
}
}   // namespace f4m_142186940

// @f4 0x1421869e0
// Scaleform::GFx::AS3::NamespaceArray::Find   as3_obj_xml.cpp:46
namespace f4m_1421869f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
    uint8_t unknown000[0x48];
};

bool StrictEqual(const Value& left, const Value& right);

struct NamespaceEntry
{
    uint8_t unknown000[0x38];
    const void* type;
    uint8_t unknown040[0x8];
    Value value;
};

struct NamespaceArray
{
    NamespaceEntry** entries;
    uint64_t count;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct Namespace
{
    uint8_t unknown000[0x38];
    const void* type;
    uint8_t unknown040[0x8];
    Value value;
};

}}}}}

bool AS3_NamespaceArray_Find(const Scaleform::GFx::AS3::NamespaceArray* object, const Scaleform::GFx::AS3::Instances::fl::Namespace& key)
{
    uint64_t count = object->count;
    for (uint64_t index = 0; index < count; ++index)
    {
        Scaleform::GFx::AS3::NamespaceEntry* entry = object->entries[index];
        if (entry->type == key.type && Scaleform::GFx::AS3::StrictEqual(entry->value, key.value))
            return true;
    }
    return false;
}
}   // namespace f4m_1421869f0

// @f4 0x142187910
// Scaleform::GFx::AS3::Instances::fl::Array::ForEachChild_GC   as3_obj_array.cpp:1814
namespace f4m_142187920 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void AS3_Object_ForEachChild_GC(void*, void*, void*);
void Impl_SparseArray_ForEachChild_GC(void*, void*, void*);

void fl_Array_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    Impl_SparseArray_ForEachChild_GC(&apArg1->m40, apArg2, apArg3);
}
}   // namespace f4m_142187920

// @f4 0x142191c80
// Scaleform::GFx::AS3::Instances::fl::XML::GetAttributes   as3_obj_xml.cpp:4342
namespace f4m_142191c90 {
// Empty stub: returns immediately without touching any state.
void fl_XML_GetAttributes() {
}
}   // namespace f4m_142191c90

// @f4 0x142191e80
// Scaleform::GFx::AS3::Instances::fl::XML::GetChildIndex   as3_obj_xml.cpp:4281
namespace f4m_142191e90 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct CheckResult { bool Result; };

namespace Instances { namespace fl {

class XML {
public:
    CheckResult* GetChildIndex(unsigned char& out) const;
};

// src: PC_PDB_2019 0x142191e90
CheckResult* XML::GetChildIndex(unsigned char& out) const {
    out = 0;
    return (CheckResult*)&out;
}

}}}}}
}   // namespace f4m_142191e90

// @f4 0x142191ee0
// Scaleform::GFx::AS3::Instances::fl::XML::GetChildren   as3_obj_xml.cpp:4276
namespace f4m_142191ef0 {
// Empty stub: returns immediately without touching any state.
void fl_XML_GetChildren() {
}
}   // namespace f4m_142191ef0

// @f4 0x142191ef0
// Scaleform::GFx::AS3::Instances::fl::XML::GetChildren   as3_obj_xml.cpp:4347
namespace f4m_142191f00 {
// Empty stub: returns immediately without touching any state.
void fl_XML_GetChildren_2() {
}
}   // namespace f4m_142191f00

// @f4 0x142192320
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::GetCurrNamespace   as3_obj_xml.cpp:2960
namespace f4m_142192330 {
struct Record_142192330
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 fl_XMLAttr_GetCurrNamespace(const Record_142192330* record)
{
    return record->value;
}
}   // namespace f4m_142192330

// @f4 0x142192330
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetCurrNamespace   as3_obj_xml.cpp:944
namespace f4m_142192340 {
struct Record_142192340
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 fl_XMLElement_GetCurrNamespace(const Record_142192340* record)
{
    return record->value;
}
}   // namespace f4m_142192340

// @f4 0x142192400
// Scaleform::GFx::AS3::Instances::fl::XML::GetDescendants   as3_obj_xml.cpp:4286
namespace f4m_142192410 {
// Empty stub: returns immediately without touching any state.
void fl_XML_GetDescendants() {
}
}   // namespace f4m_142192410

// @f4 0x142192510
// Scaleform::GFx::AS3::Instances::fl::XMLList::GetDescendants   as3_obj_xmllist.cpp:754
namespace f4m_142192520 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void fl_XMLList_GetDescendants(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int64_t *value2;
  uint64_t value3;

  value1 = *(uint64_t *)(argument1 + 0x60);
  value3 = 0;
  if (value1 != 0) {
    do {
      value2 = *(int64_t **)(*(int64_t *)(argument1 + 0x58) + value3 * 8);
      ((Callback3V)(*(uint64_t *)(*value2 + 0x38)))((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(argument3));
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  return;
}
}   // namespace f4m_142192520

// @f4 0x142192680
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript::GetFilePtr   as3_obj_global.cpp:1185
namespace f4m_142192690 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
};


void* fl_GlobalObjectScript_GetFilePtr(Object* apArg1)
{
    return apArg1->mf0;
}
}   // namespace f4m_142192690

// @f4 0x142192690
// Scaleform::GFx::AS3::ClassTraits::UserDefined::GetFilePtr   as3_obj_userdefined.cpp:274
namespace f4m_1421926a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};


void* ClassTraits_UserDefined_GetFilePtr(Object* apArg1)
{
    return apArg1->md0;
}
}   // namespace f4m_1421926a0

// @f4 0x142192730
// Scaleform::GFx::AS3::InstanceTraits::Activation::GetFixedMemSize   as3_obj_activation.cpp:70
namespace f4m_142192740 {
// src: PC_PDB_2019 0x142192740
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {

class GlobalObjectScript {
public:
    virtual unsigned int GetFixedMemSize() const;
};

unsigned int GlobalObjectScript::GetFixedMemSize() const
{
    return 0x40;
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142192740

// @f4 0x142192740
// Scaleform::GFx::AS3::InstanceTraits::Function::GetFixedMemSize   as3_obj_function.cpp:774
namespace f4m_142192750 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{

class Function
{
public:
    // src: PC_PDB_2019 0x142192750
    virtual unsigned int GetFixedMemSize() const;
};

unsigned int Function::GetFixedMemSize() const
{
    return 104;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142192750

// @f4 0x142192750
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObjectScript::GetFixedMemSize   as3_obj_global.cpp:1180
namespace f4m_142192760 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {
class UserDefined { public: virtual unsigned int GetFixedMemSize() const; };
// src: PC_PDB_2019 0x142192760
unsigned int UserDefined::GetFixedMemSize() const { return 72; }
} } } }
}   // namespace f4m_142192760

// @f4 0x142192760
// Scaleform::GFx::AS3::ClassTraits::UserDefined::GetFixedMemSize   as3_obj_userdefined.cpp:145
namespace f4m_142192770 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {

class UserDefined {
public:
    virtual unsigned int ClassTraits_UserDefined_GetFixedMemSize() const;
};

} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142192770
unsigned int Scaleform::GFx::AS3::ClassTraits::UserDefined::ClassTraits_UserDefined_GetFixedMemSize() const
{
    return 80u;
}
}   // namespace f4m_142192770

// @f4 0x1421929f0
// Scaleform::GFx::AS3::Instances::fl::XML::GetInScopeNamespaces   as3_obj_xml.cpp:4321
namespace f4m_142192a00 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_XML_GetInScopeNamespaces();
};

int BGSActionData::fl_XML_GetInScopeNamespaces() {
    return 0;
}
}   // namespace f4m_142192a00

// @f4 0x142192a00
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetInScopeNamespaces   as3_obj_xml.cpp:949
namespace f4m_142192a10 {
namespace Scaleform {
class ArrayDefaultPolicy;
template<class T,int Stat,class Policy> class ArrayLH { public: unsigned __int64 storage[3]; };
namespace GFx { namespace AS3 {
template<class T> class SPtr;
namespace Instances { namespace fl {
class Namespace;
typedef ArrayLH<SPtr<Namespace>,2,ArrayDefaultPolicy> NamespaceArray;
class XMLElement { public:
 unsigned __int64 baseXML[9]; void* Ns; NamespaceArray Namespaces;
 virtual const NamespaceArray* GetInScopeNamespaces() const;
};
// src: PC_PDB_2019 0x142192a10
const NamespaceArray* XMLElement::GetInScopeNamespaces() const { return &Namespaces; }
} } } } }
}   // namespace f4m_142192a10

// @f4 0x142192a10
// Scaleform::GFx::AS3::InstanceTraits::fl::Namespace::GetInternedInstance   as3_obj_namespace.cpp:525
namespace f4m_142192a20 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
};

void AS3_NamespaceInstanceFactory_GetNamespace(void*);

void fl_Namespace_GetInternedInstance(Object* apArg1)
{
    AS3_NamespaceInstanceFactory_GetNamespace(apArg1->mf0);
}
}   // namespace f4m_142192a20

// @f4 0x142192a20
// Scaleform::GFx::AS3::Instances::fl::XML::GetKind   as3_obj_xml.cpp:4162
namespace f4m_142192a30 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int fl_XML_GetKind();
};

int BGSActionData::fl_XML_GetKind() {
    return 0;
}
}   // namespace f4m_142192a30

// @f4 0x142192a30
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::GetKind   as3_obj_xml.cpp:2955
namespace f4m_142192a40 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class XML { public: enum Kind { Element = 5 }; };
class XMLElement : public XML { public: virtual Kind GetKind() const; };
// src: PC_PDB_2019 0x142192a40
XML::Kind XMLElement::GetKind() const { return Element; }
} } } } }
}   // namespace f4m_142192a40

// @f4 0x142192a40
// Scaleform::GFx::AS3::Instances::fl::XMLComment::GetKind   as3_obj_xml.cpp:3105
namespace f4m_142192a50 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int fl_XMLComment_GetKind()
{
    return 3;
}
}   // namespace f4m_142192a50

// @f4 0x142192a50
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetKind   as3_obj_xml.cpp:939
namespace f4m_142192a60 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int fl_XMLElement_GetKind()
{
    return 1;
}
}   // namespace f4m_142192a60

// @f4 0x142192a60
// Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::GetKind   as3_obj_xml.cpp:3047
namespace f4m_142192a70 {
// Fixed result: always reports four.
int fl_XMLProcInstr_GetKind()
{
    return 4;
}
}   // namespace f4m_142192a70

// @f4 0x142192a70
// Scaleform::GFx::AS3::Instances::fl::XMLText::GetKind   as3_obj_xml.cpp:2884
namespace f4m_142192a80 {
// src: PC_PDB_2019 0x142192a80
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct XML {
    enum Kind {
        Kind_Text = 2
    };
    virtual Kind GetKind() const;
};

struct XMLText : XML {
    virtual Kind GetKind() const;
};

XML::Kind XMLText::GetKind() const {
    return Kind_Text;
}

}}}}}
}   // namespace f4m_142192a80

// @f4 0x142192cb0
// Scaleform::GFx::AS3::Instances::FunctionBase::GetMaxParamNum   as3_obj_function.cpp:287
namespace f4m_142192cc0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Instances_FunctionBase_GetMaxParamNum();
};

int BGSActionData::Instances_FunctionBase_GetMaxParamNum() {
    return 0;
}
}   // namespace f4m_142192cc0

// @f4 0x142192e30
// Scaleform::GFx::AS3::Instances::fl::XML::GetName   as3_obj_xml.cpp:4255
namespace f4m_142192e40 {
struct ASString {
	const char* pStr;
};

class XML {
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	ASString Text;
	void* unk48;
public:
	const ASString& fl_XML_GetName() const;
};

const ASString& XML::fl_XML_GetName() const { return Text; }
}   // namespace f4m_142192e40

// @f4 0x142192f20
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::GetNamespace   as3_obj_xml.cpp:3035
namespace f4m_142192f30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Namespace;

class XMLElement {
public:
    virtual void unkVirtual();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    Namespace* Ns;

    virtual const Namespace& GetNamespace() const;
};

// src: PC_PDB_2019 0x142192f30
const Namespace& XMLElement::GetNamespace() const {
    return *Ns;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142192f30

// @f4 0x142192f30
// Scaleform::GFx::AS3::Instances::fl::XMLElement::GetNamespace   as3_obj_xml.cpp:2227
namespace f4m_142192f40 {
struct Record_142192f40
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 fl_XMLElement_GetNamespace(const Record_142192f40* record)
{
    return record->value;
}
}   // namespace f4m_142192f40

// @f4 0x142193730
// Scaleform::GFx::AS3::Instances::fl::Array::GetProperty   as3_obj_array.cpp:1972
namespace f4m_142193740 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    void Assign(const Value& v);
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

namespace Impl {

class SparseArray
{
public:
    const Value& At(unsigned long long ind) const;
};

}

class Object
{
public:
    virtual void vfn0();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    char pad[0x38];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
public:
};

class Array : public Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    Impl::SparseArray SA;   // 0x40
};

// src: PC_PDB_2019 0x142193740
CheckResult Array::GetProperty(const Multiname& prop_name, Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result)
    {
        value.Assign(SA.At(ind));
        return true;
    }
    return AS3::Object::GetProperty(prop_name, value);
}

}}}}}
}   // namespace f4m_142193740

// @f4 0x142193d80
// Scaleform::GFx::AS3::Instances::fl::XML::GetQName   as3_obj_xml.cpp:4352
namespace f4m_142193d90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* fl_XML_GetQName(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_142193d90

// @f4 0x142194830
// Scaleform::GFx::AS3::Instances::fl::XML::HasOwnProperty   as3_obj_xml.cpp:4250
namespace f4m_142194840 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_XML_HasOwnProperty()
{
    return false;
}
}   // namespace f4m_142194840

// @f4 0x142194c00
// Scaleform::GFx::AS3::Instances::fl::XML::HasSimpleContent   as3_obj_xml.cpp:4245
namespace f4m_142194c10 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_XML_HasSimpleContent()
{
    return false;
}
}   // namespace f4m_142194c10

// @f4 0x142194c10
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::HasSimpleContent   as3_obj_xml.cpp:3024
namespace f4m_142194c20 {
// Constant affirmative answer for the interior-cell world location query.
bool fl_XMLAttr_HasSimpleContent()
{
    return true;
}
}   // namespace f4m_142194c20

// @f4 0x142194c20
// Scaleform::GFx::AS3::Instances::fl::XMLElement::HasSimpleContent   as3_obj_xml.cpp:1693
namespace f4m_142194c30 {
struct Element_142194c30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual int unkd0();
};

struct Container_142194c30 {
    uint8_t unk00[0x88];
    Element_142194c30** items;
    uint64_t count;
};

bool fl_XMLElement_HasSimpleContent(Container_142194c30* container)
{
    uint64_t count = container->count;
    uint64_t index = 0;
    if (count != 0) {
        do {
            Element_142194c30* element = container->items[index];
            if (element->unkd0() == 1)
                return false;
            ++index;
        } while (index < count);
    }
    return true;
}
}   // namespace f4m_142194c30

// @f4 0x142194c90
// Scaleform::GFx::AS3::Instances::fl::XMLText::HasSimpleContent   as3_obj_xml.cpp:2889
namespace f4m_142194ca0 {
// Constant affirmative answer for the interior-cell world location query.
bool fl_XMLText_HasSimpleContent()
{
    return true;
}
}   // namespace f4m_142194ca0

// @f4 0x142194ca0
// Scaleform::GFx::AS3::Instances::fl::Date::HourFromTime   as3_obj_date.cpp:844
namespace f4m_142194cb0 {
extern double DAT_142ec3a80;
extern double DAT_142ec3ad0;

double floor_f(double value);
double fmod_f(double value, double divisor);

double fl_Date_HourFromTime(double hours)
{
    double result = fmod_f(floor_f(hours / DAT_142ec3ad0), DAT_142ec3a80);

    if (0.0 > result)
        result += DAT_142ec3a80;

    return result;
}
}   // namespace f4m_142194cb0

// @f4 0x142195c70
// Scaleform::GFx::AS3::Instances::fl::XML::InsertChildAfter   as3_obj_xml.cpp:4299
namespace f4m_142195c80 {
// src: PC_PDB_2019 0x142195c80
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value { uint64_t Flags; uint64_t Bonus; uint64_t value[2]; };

struct CheckResult {
    bool Result;
    CheckResult() : Result(false) {}
};

namespace Instances { namespace fl {

struct XML {
    int unk00[20];
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
};

CheckResult XML::InsertChildAfter(const Value& child1, const Value& child2) {
    CheckResult r;
    return r;
}

} } } } }
}   // namespace f4m_142195c80

// @f4 0x142195d50
// Scaleform::GFx::AS3::Instances::fl::XML::InsertChildAt   as3_obj_xml.cpp:4293
namespace f4m_142195d60 {
// src: PC_PDB_2019 0x142195d60
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
    unsigned long Flags;
};

class CheckResult {
public:
    bool Result;
};

namespace Instances {
namespace fl {

class XML {
public:
    virtual CheckResult InsertChildAt(unsigned __int64 pos, Value const& child);
};

CheckResult XML::InsertChildAt(unsigned __int64 pos, Value const& child) {
    CheckResult r;
    r.Result = false;
    return r;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142195d60

// @f4 0x142196300
// Scaleform::GFx::AS3::Instances::fl::XML::InsertChildBefore   as3_obj_xml.cpp:4305
namespace f4m_142196310 {
struct ScaleformValue
{
    unsigned long m_flags;  // 0x00
    void* m_bonus;          // 0x08
    void* m_value;          // 0x10
};

struct ScaleformCheckResult
{
    ScaleformCheckResult() : m_bResult(false) {}
    ScaleformCheckResult(bool bResult) : m_bResult(bResult) {}
    ScaleformCheckResult(const ScaleformCheckResult& other) : m_bResult(other.m_bResult) {}

    bool m_bResult; // 0x00
};

class ScaleformXML
{
public:
    // src: PC_PDB_2019 0x142196310
    ScaleformCheckResult InsertChildBefore(const ScaleformValue& arChild1, const ScaleformValue& arChild2);
};

ScaleformCheckResult ScaleformXML::InsertChildBefore(const ScaleformValue& arChild1, const ScaleformValue& arChild2)
{
    return ScaleformCheckResult(false);
}
}   // namespace f4m_142196310

// @f4 0x1421964e0
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObject::IsGlobal   as3_obj_global.cpp:1133
namespace f4m_1421964f0 {
// Constant affirmative answer for the interior-cell world location query.
bool fl_GlobalObject_IsGlobal()
{
    return true;
}
}   // namespace f4m_1421964f0

// @f4 0x142197f90
// Scaleform::GFx::AS3::InstanceTraits::fl::Namespace::MakeInternedInstance   as3_obj_namespace.cpp:519
namespace f4m_142197fa0 {
namespace Scaleform {

template <class T> class Pickable {
public:
    T *pV;
    Pickable() : pV(0) {}
    explicit Pickable(T *p) : pV(p) {}
};

template <class T> class Ptr {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
    operator T *() const { return pPtr; }
};

namespace GFx {

class ASConstString {
    char m_data[8];
};

class ASString : public ASConstString {
};

namespace AS3 {

namespace Abc {
enum NamespaceKind {
    NAMESPACE_KIND_PUBLIC = 0,
    NAMESPACE_KIND_INTERNAL,
    NAMESPACE_KIND_PROTECTED,
    NAMESPACE_KIND_PRIVATE,
    NAMESPACE_KIND_EXPLICIT
};
}

class Value {
    unsigned long Flags;
    char m_bonus[8];
    char m_value[16];
};

namespace Instances {
namespace fl {
class Namespace;
}
}

class NamespaceInstanceFactory {
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind,
                                                      ASString const &uri,
                                                      Value const &prefix);
};

namespace InstanceTraits {
namespace fl {

class Namespace {
    char m_pad[0xf0];
    Ptr<NamespaceInstanceFactory> pNamespaceFactory;

public:
    Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind,
                                                            ASString const &uri,
                                                            Value const &prefix);
};

// src: PC_PDB_2019 0x142197fa0
Pickable<Instances::fl::Namespace> Namespace::MakeInternedInstance(Abc::NamespaceKind kind,
                                                                   ASString const &uri,
                                                                   Value const &prefix)
{
    return pNamespaceFactory->MakeNamespace(kind, uri, prefix);
}

}
}

}
}

}
}   // namespace f4m_142197fa0

// @f4 0x1421982b0
// Scaleform::GFx::AS3::InstanceTraits::Activation::MakeObject   as3_obj_activation.cpp:64
namespace f4m_1421982c0 {
// Empty stub: returns immediately without touching any state.
void InstanceTraits_Activation_MakeObject() {
}
}   // namespace f4m_1421982c0

// @f4 0x142198300
// Scaleform::GFx::AS3::InstanceTraits::fl::Boolean::MakeObject   as3_obj_boolean.cpp:56
namespace f4m_142198310 {
// Empty stub: returns immediately without touching any state.
void fl_Boolean_MakeObject() {
}
}   // namespace f4m_142198310

// @f4 0x142198380
// Scaleform::GFx::AS3::InstanceTraits::ClassClass::MakeObject   as3_obj_classclass.cpp:78
namespace f4m_142198390 {
// Empty stub: returns immediately without touching any state.
void InstanceTraits_ClassClass_MakeObject() {
}
}   // namespace f4m_142198390

// @f4 0x142198550
// Scaleform::GFx::AS3::InstanceTraits::fl::GlobalObject::MakeObject   as3_obj_global.cpp:1128
namespace f4m_142198560 {
// Empty stub: returns immediately without touching any state.
void fl_GlobalObject_MakeObject() {
}
}   // namespace f4m_142198560

// @f4 0x1421985c0
// Scaleform::GFx::AS3::InstanceTraits::MethodInd::MakeObject   as3_obj_function.cpp:633
namespace f4m_1421985d0 {
// Empty stub: returns immediately without touching any state.
void InstanceTraits_MethodInd_MakeObject() {
}
}   // namespace f4m_1421985d0

// @f4 0x1421985d0
// Scaleform::GFx::AS3::InstanceTraits::fl::Namespace::MakeObject   as3_obj_namespace.cpp:427
namespace f4m_1421985e0 {
// Empty stub: returns immediately without touching any state.
void fl_Namespace_MakeObject() {
}
}   // namespace f4m_1421985e0

// @f4 0x1421985e0
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::MakeObject   as3_obj_number.cpp:69
namespace f4m_1421985f0 {
// Empty stub: returns immediately without touching any state.
void fl_Number_MakeObject() {
}
}   // namespace f4m_1421985f0

// @f4 0x142198720
// Scaleform::GFx::AS3::InstanceTraits::fl::String::MakeObject   as3_obj_string.cpp:98
namespace f4m_142198730 {
// Empty stub: returns immediately without touching any state.
void fl_String_MakeObject() {
}
}   // namespace f4m_142198730

// @f4 0x142198730
// Scaleform::GFx::AS3::InstanceTraits::Thunk::MakeObject   as3_obj_function.cpp:576
namespace f4m_142198740 {
// Empty stub: returns immediately without touching any state.
void InstanceTraits_Thunk_MakeObject() {
}
}   // namespace f4m_142198740

// @f4 0x142198740
// Scaleform::GFx::AS3::InstanceTraits::ThunkFunction::MakeObject   as3_obj_function.cpp:723
namespace f4m_142198750 {
// Empty stub: returns immediately without touching any state.
void InstanceTraits_ThunkFunction_MakeObject() {
}
}   // namespace f4m_142198750

// @f4 0x142198750
// Scaleform::GFx::AS3::InstanceTraits::VTableInd::MakeObject   as3_obj_function.cpp:680
namespace f4m_142198760 {
// Empty stub: returns immediately without touching any state.
void InstanceTraits_VTableInd_MakeObject() {
}
}   // namespace f4m_142198760

// @f4 0x142198860
// Scaleform::GFx::AS3::InstanceTraits::fl::int_::MakeObject   as3_obj_int.cpp:65
namespace f4m_142198870 {
// Empty stub: returns immediately without touching any state.
void fl_int_MakeObject() {
}
}   // namespace f4m_142198870

// @f4 0x142198870
// Scaleform::GFx::AS3::InstanceTraits::fl::uint::MakeObject   as3_obj_uint.cpp:65
namespace f4m_142198880 {
// Empty stub: returns immediately without touching any state.
void fl_uint_MakeObject() {
}
}   // namespace f4m_142198880

// @f4 0x1421991b0
// Scaleform::GFx::AS3::Instances::fl::Date::MinFromTime   as3_obj_date.cpp:851
namespace f4m_1421991c0 {
extern double DAT_142ec3a88;
extern double DAT_142ec3ac8;

double floor_f(double value);
double fmod_f(double value, double divisor);

double fl_Date_MinFromTime(double hours)
{
    double result = fmod_f(floor_f(hours / DAT_142ec3ac8), DAT_142ec3a88);

    if (0.0 > result)
        result += DAT_142ec3a88;

    return result;
}
}   // namespace f4m_1421991c0

// @f4 0x142199500
// Scaleform::GFx::AS3::Instances::fl::Date::MsFromTime   as3_obj_date.cpp:865
namespace f4m_142199510 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern double DAT_142c68010;
extern "C" double fmod(double, double);

double fl_Date_MsFromTime(double time)
{
    double remainder = fmod(time, DAT_142c68010);
    if (remainder < 0.0)
        remainder += DAT_142c68010;
    return remainder;
}
}   // namespace f4m_142199510

// @f4 0x142199580
// Scaleform::GFx::AS3::Instances::fl::XML::Normalize   as3_obj_xml.cpp:4357
namespace f4m_142199590 {
// Empty stub: returns immediately without touching any state.
void fl_XML_Normalize() {
}
}   // namespace f4m_142199590

// @f4 0x14219b070
// Scaleform::GFx::AS3::ClassTraits::UserDefined::RegisterSlots   as3_obj_userdefined.cpp:135
namespace f4m_14219b080 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class VMAbcFile;

template <class T>
class SPtr
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* GetPtr() const { return pObject; }
    T* pObject;
};

namespace Abc {
class HasTraits
{
public:
    char pad[0x10];
};
class StaticInfo : public HasTraits
{
};
class ClassInfo
{
public:
    const StaticInfo& GetStaticInfo() const { return static_info; }
    char inst_info[0x48];
    StaticInfo static_info;   // 0x48
};
}

class Traits
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned int GetFirstOwnSlotNumber() const;   // slot 6

    CheckResult AddSlots(const Abc::HasTraits& traits, VMAbcFile& file, unsigned int firstSlot);

    char pad08[0xd0 - 0x08];
};

namespace ClassTraits {

class UserDefined : public Traits
{
public:
    CheckResult RegisterSlots();

    VMAbcFile& GetFile() const { return *File; }
    const Abc::ClassInfo& GetClassInfo() const { return class_info; }

    SPtr<VMAbcFile> File;              // 0xd0
    const Abc::ClassInfo& class_info;  // 0xd8
};

// src: PC_PDB_2019 0x14219b080
CheckResult UserDefined::RegisterSlots()
{
    if (!AddSlots(class_info.GetStaticInfo(), *File, GetFirstOwnSlotNumber()).Result)
        return CheckResult(false);
    return CheckResult(true);
}

} } } }
}   // namespace f4m_14219b080

// @f4 0x14219b8e0
// Scaleform::GFx::AS3::Instances::fl::XML::RemoveNamespace   as3_obj_xml.cpp:4389
namespace f4m_14219b8f0 {
// src: PC_PDB_2019 0x14219b8f0
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XML {
public:
    virtual class Scaleform::GFx::AS3::Instances::fl::XML * RemoveNamespace(class Scaleform::GFx::AS3::Value const &);
};
}
}
}
}
}

class Scaleform::GFx::AS3::Instances::fl::XML * Scaleform::GFx::AS3::Instances::fl::XML::RemoveNamespace(class Scaleform::GFx::AS3::Value const &)
{
    return this;
}
}   // namespace f4m_14219b8f0

// @f4 0x14219bb10
// Scaleform::GFx::AS3::Instances::fl::XML::Replace   as3_obj_xml.cpp:4395
namespace f4m_14219bb20 {
struct ScaleformMultiname
{
    int m_kind;        // 0x00
    void* m_object;    // 0x08
    void* m_name[3];   // 0x10
};

struct ScaleformValue
{
    unsigned long m_flags;  // 0x00
    void* m_bonus;          // 0x08
    void* m_value;          // 0x10
};

struct ScaleformCheckResult
{
    ScaleformCheckResult() : m_bResult(false) {}
    ScaleformCheckResult(bool bResult) : m_bResult(bResult) {}
    ScaleformCheckResult(const ScaleformCheckResult& other) : m_bResult(other.m_bResult) {}

    bool m_bResult; // 0x00
};

class ScaleformXML
{
public:
    // src: PC_PDB_2019 0x14219bb20
    ScaleformCheckResult Replace(const ScaleformMultiname& arName, const ScaleformValue& arValue);
};

ScaleformCheckResult ScaleformXML::Replace(const ScaleformMultiname& arName, const ScaleformValue& arValue)
{
    return ScaleformCheckResult(true);
}
}   // namespace f4m_14219bb20

// @f4 0x14219cf10
// Scaleform::GFx::AS3::Instances::fl::XML::ResolveNamespaces   as3_obj_xml.cpp:4384
namespace f4m_14219cf20 {
// Empty stub: returns immediately without touching any state.
void fl_XML_ResolveNamespaces() {
}
}   // namespace f4m_14219cf20

// @f4 0x14219db30
// Scaleform::GFx::AS3::Instances::fl::Date::SecFromTime   as3_obj_date.cpp:858
namespace f4m_14219db40 {
extern double DAT_142ec3a88;
extern double DAT_142c68010;

double floor_f(double value);
double fmod_f(double value, double divisor);

double fl_Date_SecFromTime(double hours)
{
    double result = fmod_f(floor_f(hours / DAT_142c68010), DAT_142ec3a88);

    if (0.0 > result)
        result += DAT_142ec3a88;

    return result;
}
}   // namespace f4m_14219db40

// @f4 0x14219de90
// Scaleform::GFx::AS3::Instances::fl::XML::SetChildren   as3_obj_xml.cpp:4406
namespace f4m_14219dea0 {
// Empty stub: returns immediately without touching any state.
void fl_XML_SetChildren() {
}
}   // namespace f4m_14219dea0

// @f4 0x14219e240
// Scaleform::GFx::AS3::Instances::fl::XML::SetNamespace2   as3_obj_xml.cpp:4611
namespace f4m_14219e250 {
// Empty stub: returns immediately without touching any state.
void fl_XML_SetNamespace2() {
}
}   // namespace f4m_14219e250

// @f4 0x14219e250
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::SetNamespace2   as3_obj_xml.cpp:2984
namespace f4m_14219e260 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void AS3_SPtr_SetPtr_3(void*);

void fl_XMLAttr_SetNamespace2(Object* apArg1)
{
    AS3_SPtr_SetPtr_3(&apArg1->m50);
}
}   // namespace f4m_14219e260

// @f4 0x14219e260
// Scaleform::GFx::AS3::Instances::fl::XMLElement::SetNamespace2   as3_obj_xml.cpp:2249
namespace f4m_14219e270 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void AS3_SPtr_SetPtr_3(void*);

void fl_XMLElement_SetNamespace2(Object* apArg1)
{
    AS3_SPtr_SetPtr_3(&apArg1->m50);
}
}   // namespace f4m_14219e270

// @f4 0x14219e270
// Scaleform::GFx::AS3::Instances::fl::XML::SetNamespace   as3_obj_xml.cpp:4606
namespace f4m_14219e280 {
// Empty stub: returns immediately without touching any state.
void fl_XML_SetNamespace() {
}
}   // namespace f4m_14219e280

// @f4 0x14219e280
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::SetNamespace   as3_obj_xml.cpp:2975
namespace f4m_14219e290 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void AS3_SPtr_SetPtr_3(void*);

void fl_XMLAttr_SetNamespace(Object* apArg1)
{
    AS3_SPtr_SetPtr_3(&apArg1->m50);
}
}   // namespace f4m_14219e290

// @f4 0x14219e290
// Scaleform::GFx::AS3::Instances::fl::XMLElement::SetNamespace   as3_obj_xml.cpp:2232
namespace f4m_14219e2a0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template <class T, int SID, class Policy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt aIndex) { return Data[aIndex]; }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    class ArrayDefaultPolicy
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            class SPtr
            {
            public:
                SPtr& SetPtr(T* apObject);

                SPtr& operator=(T* apObject) { return SetPtr(apObject); }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;

                    class XML
                    {
                    public:
                        virtual ~XML();
                        virtual void v01();
                        virtual void v02();
                        virtual void v03();
                        virtual void v04();
                        virtual void v05();
                        virtual void v06();
                        virtual void v07();
                        virtual void v08();
                        virtual void v09();
                        virtual void v0A();
                        virtual void v0B();
                        virtual void v0C();
                        virtual void v0D();
                        virtual void v0E();
                        virtual void v0F();
                        virtual void v10();
                        virtual void v11();
                        virtual void v12();
                        virtual void v13();
                        virtual void v14();
                        virtual void v15();
                        virtual void v16();
                        virtual void v17();
                        virtual void v18();
                        virtual void v19();
                        virtual void v1A();
                        virtual void v1B();
                        virtual void v1C();
                        virtual void v1D();
                        virtual void v1E();
                        virtual void v1F();
                        virtual void SetNamespace(Namespace& ns);

                        uint64_t unk08;
                        uint64_t unk10;
                        uint64_t unk18;
                        uint64_t unk20;
                        uint64_t unk28;
                        uint64_t unk30;
                        uint64_t unk38;
                        uint64_t unk40;
                        uint64_t unk48;
                    };

                    class XMLAttr : public XML
                    {
                    };

                    class XMLElement : public XML
                    {
                    public:
                        virtual void SetNamespace(Namespace& ns);

                        SPtr<Namespace> Ns;
                        ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
                        ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
                    };
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14219e2a0
void Scaleform::GFx::AS3::Instances::fl::XMLElement::SetNamespace(Namespace& ns)
{
    Ns = &ns;
    const UPInt size = Attrs.GetSize();
    for (UPInt i = 0; i < size; ++i)
        Attrs[i]->SetNamespace(ns);
}
}   // namespace f4m_14219e2a0

// @f4 0x14219e540
// Scaleform::GFx::AS3::Instances::fl::Array::SetProperty   as3_obj_array.cpp:1959
namespace f4m_14219e550 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult() : Result(false) {}
    explicit CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class Value {
public:
    char opaque[32];
};

class Multiname {
public:
    char opaque[48];
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

class Object {
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

namespace Impl {
class SparseArray {
public:
    void Set(unsigned __int64 idx, const Value& value);
};
}

namespace Instances {
namespace fl {
class Array : public Scaleform::GFx::AS3::Object {
public:
    char pad[56];
    Impl::SparseArray SA;
    virtual CheckResult fl_Array_SetProperty(const Multiname& prop_name, const Value& value);
};
}
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14219e550
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl::Array::fl_Array_SetProperty(
    const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result) {
        SA.Set(ind, value);
        return CheckResult(true);
    }
    return Object::SetProperty(prop_name, value);
}
}   // namespace f4m_14219e550

// @f4 0x1421a03c0
// Scaleform::GFx::AS3::Instances::fl::XMLList::SetTargetProperty   as3_obj_xmllist.cpp:1038
namespace f4m_1421a03d0 {
struct RefCounted_1421a64f0;

struct RefCounted_1421a03d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Holder_1421a03d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted_1421a03d0* ref;   
};
void GFx_ASStringNode_ReleaseNode(RefCounted_1421a64f0*);

void fl_XMLList_SetTargetProperty(Holder_1421a03d0* holder, RefCounted_1421a03d0* ref)
{
    RefCounted_1421a03d0* old = holder->ref;
    if (old != 0 && --old->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421a64f0*)old);

    holder->ref = ref;
    if (ref != 0)
        ++ref->refCount;
}
}   // namespace f4m_1421a03d0

// @f4 0x1421a05c0
// Scaleform::GFx::AS3::Classes::fl::Object::SetupSlotValues   as3_obj_object.cpp:473
namespace f4m_1421a05d0 {
// Empty stub: returns immediately without touching any state.
void fl_Object_SetupSlotValues() {
}
}   // namespace f4m_1421a05d0

// @f4 0x1421a05d0
// Scaleform::GFx::AS3::ClassTraits::UserDefined::SetupSlotValues   as3_obj_userdefined.cpp:228
namespace f4m_1421a05e0 {
extern void AS3_Traits_SetupSlotValues(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t ClassTraits_UserDefined_SetupSlotValues(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  AS3_Traits_SetupSlotValues((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0xd0)), (uint64_t)(*(int64_t *)(argument1 + 0xd8) + 0x48), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1421a05e0

// @f4 0x1421a24d0
// Scaleform::GFx::AS3::Instances::fl::XMLComment::ToString   as3_obj_xml.cpp:3116
namespace f4m_1421a24e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class StringBuffer;

class XMLComment {
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8(StringBuffer& buffer, long indent, uint32_t reserved, uint64_t options);
};

void fl_XMLComment_ToString(XMLComment* object, StringBuffer& buffer, long indent)
{
    object->unknown0c8(buffer, indent, 0, 0);
}

}
}
}
}
}
}   // namespace f4m_1421a24e0

// @f4 0x1421a24f0
// Scaleform::GFx::AS3::Instances::fl::XMLElement::ToString   as3_obj_xml.cpp:1086
namespace f4m_1421a2500 {
struct Child_1421a2500 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(void* arg, uint32_t value) = 0;
    virtual void unkc8() = 0;
    virtual uint32_t unkd0() = 0;
};

struct Object_1421a2500 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8(void* arg, uint32_t value, uint32_t extra, uint64_t index) = 0;
    uint8_t unk08Pad[0x80]; 
    Child_1421a2500** children; 
    uint64_t childCount; 
};

bool fl_XMLElement_HasSimpleContent(Object_1421a2500* object, void* arg, uint32_t value);

void fl_XMLElement_ToString(Object_1421a2500* object, void* arg, uint32_t value)
{
    if (fl_XMLElement_HasSimpleContent(object, arg, value)) {
        uint64_t count = object->childCount;
        for (uint64_t index = 0; index < count; ++index) {
            Child_1421a2500* child = object->children[index];
            if (child->unkd0() == 2)
                child->unkc0(arg, value);
        }
    } else {
        object->unkc8(arg, value, 0, 0);
    }
}
}   // namespace f4m_1421a2500

// @f4 0x1421a27c0
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::ToXMLString   as3_obj_xml.cpp:3008
namespace f4m_1421a27d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void fl_XML_EscapeAttributeValue(void*, void*);

void fl_XMLAttr_ToXMLString(Object* apArg1, void* apArg2)
{
    fl_XML_EscapeAttributeValue(apArg2, &apArg1->m58);
}
}   // namespace f4m_1421a27d0

// @f4 0x1421a3ba0
// Scaleform::GFx::AS3::Instances::fl::Date::WeekDay   as3_obj_date.cpp:716
namespace f4m_1421a3bb0 {
extern double DAT_142ec3ad8;
extern double DAT_142ec3a70;
extern double DAT_142d264e0;

int fl_Date_WeekDay(double value)
{
    int result = (int)fmod(floor(value / DAT_142ec3ad8) + DAT_142d264e0, DAT_142ec3a70);
    if (result < 0)
        result += 7;
    return result;
}
}   // namespace f4m_1421a3bb0

// @f4 0x1421a45f0
// Scaleform::GFx::AS3::Instances::fl::Date::dateGet   as3_obj_date.cpp:516
namespace f4m_1421a4600 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getDate();

void fl_Date_dateGet(void)
{
    fl_Date_AS3getDate();
    return;
}
}   // namespace f4m_1421a4600

// @f4 0x1421a4600
// Scaleform::GFx::AS3::Instances::fl::Date::dateSet   as3_obj_date.cpp:522
namespace f4m_1421a4610 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value;

class Date
{
public:
    int GetLocalTZA(void) const;

    enum DateEntry
    {
    };

    void applyDateArg(enum DateEntry, double, double);
};

void fl_Date_dateSet(Date* object, const Value& result, double value)
{
    double adjusted = value;
    int offset = object->GetLocalTZA();
    object->applyDateArg((enum Date::DateEntry)2, adjusted, (double)offset);
}

}
}
}
}
}
}   // namespace f4m_1421a4610

// @f4 0x1421a46a0
// Scaleform::GFx::AS3::Instances::fl::Date::dateUTCSet   as3_obj_date.cpp:613
namespace f4m_1421a46b0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl {

class Date
{
public:
    enum DateEntry { Date_FullYear, Date_Month, Date_Day };

    void applyDateArg(DateEntry entry, double value, double timeZoneOffset);

    void dateUTCSet(const Value& result, double value);
};

// src: STRING "dateUTC" (property setter of the ActionScript class Date)
void Date::dateUTCSet(const Value&, double value)
{
    applyDateArg(Date_Day, value, 0.0);   // no time zone offset: UTC
}

}
}
}
}
}
}   // namespace f4m_1421a46b0

// @f4 0x1421a46b0
// Scaleform::GFx::AS3::Instances::fl::Date::dayGet   as3_obj_date.cpp:692
namespace f4m_1421a46c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getDay();

void fl_Date_dayGet(void)
{
    fl_Date_AS3getDay();
    return;
}
}   // namespace f4m_1421a46c0

// @f4 0x1421a46c0
// Scaleform::GFx::AS3::Instances::fl::Date::dayUTCGet   as3_obj_date.cpp:698
namespace f4m_1421a46d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getUTCDay();

void fl_Date_dayUTCGet(void)
{
    fl_Date_AS3getUTCDay();
    return;
}
}   // namespace f4m_1421a46d0

// @f4 0x1421a4ac0
// Scaleform::GFx::AS3::Classes::fl::XML::defaultSettings   as3_obj_xml.cpp:4889
namespace f4m_1421a4ad0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_XML_AS3defaultSettings();

void fl_XML_defaultSettings(void)
{
    fl_XML_AS3defaultSettings();
    return;
}
}   // namespace f4m_1421a4ad0

// @f4 0x1421a4af0
// Scaleform::GFx::AS3::Instances::fl::RegExp::dotallGet   as3_obj_regexp.cpp:139
namespace f4m_1421a4b00 {
struct Record_1421a4b00 { unsigned char unknown[0x60]; unsigned flags; };

void fl_RegExp_dotallGet(const Record_1421a4b00* self, unsigned char* result)
{
    *result = (self->flags & 0x4u) != 0;
}
}   // namespace f4m_1421a4b00

// @f4 0x1421a4c90
// Scaleform::GFx::AS3::Instances::fl::Error::errorIDGet   as3_obj_error.cpp:66
namespace f4m_1421a4ca0 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl {

class Error
{
public:
    void errorIDGet(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    SInt32 errorID;
};

// src: STRING "errorID" (property getter of the ActionScript class Error)
void Error::errorIDGet(SInt32& result)
{
    result = errorID;
}

}
}
}
}
}
}   // namespace f4m_1421a4ca0

// @f4 0x1421a4e50
// Scaleform::GFx::AS3::Instances::fl::RegExp::extendedGet   as3_obj_regexp.cpp:149
namespace f4m_1421a4e60 {
struct Record_1421a4e60 { unsigned char unknown[0x60]; unsigned flags; };

void fl_RegExp_extendedGet(const Record_1421a4e60* self, unsigned char* result)
{
    *result = (self->flags & 0x8u) != 0;
}
}   // namespace f4m_1421a4e60

// @f4 0x1421a5250
// Scaleform::GFx::AS3::Classes::fl::String::fromCharCode   as3_obj_string.cpp:1154
namespace f4m_1421a5260 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_String_AS3fromCharCode();

void fl_String_fromCharCode(void)
{
    fl_String_AS3fromCharCode();
    return;
}
}   // namespace f4m_1421a5260

// @f4 0x1421a5380
// Scaleform::GFx::AS3::Instances::fl::Date::fullYearGet   as3_obj_date.cpp:490
namespace f4m_1421a5390 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getFullYear();

void fl_Date_fullYearGet(void)
{
    fl_Date_AS3getFullYear();
    return;
}
}   // namespace f4m_1421a5390

// @f4 0x1421a5390
// Scaleform::GFx::AS3::Instances::fl::Date::fullYearSet   as3_obj_date.cpp:496
namespace f4m_1421a53a0 {
int fl_Date_GetLocalTZA(void* self);
void fl_Date_applyDateArg(void* self, void* unused, double value, double converted);

void fl_Date_fullYearSet(void* self, double value, double second)
{
    int result = fl_Date_GetLocalTZA(self);
    fl_Date_applyDateArg(self, 0, second, (double)result);
}
}   // namespace f4m_1421a53a0

// @f4 0x1421a5420
// Scaleform::GFx::AS3::Instances::fl::Date::fullYearUTCSet   as3_obj_date.cpp:587
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a5430 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0 };
    enum TimeEntry { FirstTime = 0 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void fl_Date_fullYearUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyDateArg(Scaleform::GFx::AS3::Instances::fl::Date::FirstDate, value, 0.0);
}
}   // namespace f4m_1421a5430
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a5860
// Scaleform::GFx::AS3::Instances::fl::RegExp::globalGet   as3_obj_regexp.cpp:87
namespace f4m_1421a5870 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl {

class RegExp
{
public:
    void globalGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    bool global;
};

// src: STRING "global" (property getter of the ActionScript class RegExp)
void RegExp::globalGet(bool& result)
{
    result = global;
}

}
}
}
}
}
}   // namespace f4m_1421a5870

// @f4 0x1421a5890
// Scaleform::GFx::AS3::Instances::fl::Date::hoursGet   as3_obj_date.cpp:529
namespace f4m_1421a58a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getHours();

void fl_Date_hoursGet(void)
{
    fl_Date_AS3getHours();
    return;
}
}   // namespace f4m_1421a58a0

// @f4 0x1421a58a0
// Scaleform::GFx::AS3::Instances::fl::Date::hoursSet   as3_obj_date.cpp:535
namespace f4m_1421a58b0 {
int fl_Date_GetLocalTZA(void* self);
void fl_Date_applyTimeArg(void* self, void* unused, double value, double converted);

void fl_Date_hoursSet(void* self, double value, double second)
{
    int result = fl_Date_GetLocalTZA(self);
    fl_Date_applyTimeArg(self, 0, second, (double)result);
}
}   // namespace f4m_1421a58b0

// @f4 0x1421a58e0
// Scaleform::GFx::AS3::Instances::fl::Date::hoursUTCGet   as3_obj_date.cpp:620
namespace f4m_1421a58f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getUTCHours();

void fl_Date_hoursUTCGet(void)
{
    fl_Date_AS3getUTCHours();
    return;
}
}   // namespace f4m_1421a58f0

// @f4 0x1421a58f0
// Scaleform::GFx::AS3::Instances::fl::Date::hoursUTCSet   as3_obj_date.cpp:626
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a5900 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0 };
    enum TimeEntry { FirstTime = 0 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void fl_Date_hoursUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(Scaleform::GFx::AS3::Instances::fl::Date::FirstTime, value, 0.0);
}
}   // namespace f4m_1421a5900
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a5900
// Scaleform::GFx::AS3::Instances::fl::RegExp::ignoreCaseGet   as3_obj_regexp.cpp:97
namespace f4m_1421a5910 {
struct Record_1421a5910
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void fl_RegExp_ignoreCaseGet(const Record_1421a5910* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_1421a5910

// @f4 0x1421a5cf0
// Scaleform::GFx::AS3::Instances::fl::RegExp::lastIndexGet   as3_obj_regexp.cpp:117
namespace f4m_1421a5d00 {
struct Record_1421a5d00
{
    unsigned char unknown[0x5c];
    unsigned value;
};

void fl_RegExp_lastIndexGet(const Record_1421a5d00* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_1421a5d00

// @f4 0x1421a5d00
// Scaleform::GFx::AS3::Instances::fl::RegExp::lastIndexSet   as3_obj_regexp.cpp:127
namespace f4m_1421a5d10 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl {

class RegExp
{
public:
    void lastIndexSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    SInt32 lastIndex;
};

// src: STRING "lastIndex" (property setter of the ActionScript class RegExp)
void RegExp::lastIndexSet(const Value&, SInt32 value)
{
    lastIndex = value;
}

}
}
}
}
}
}   // namespace f4m_1421a5d10

// @f4 0x1421a5df0
// Scaleform::GFx::AS3::Instances::FunctionBase::lengthGet   as3_obj_function.cpp:292
namespace f4m_1421a5e00 {
struct Object;
struct Object2;

struct Object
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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual int vf22(void*);
};

struct Object2
{
    int m0; // +0x0
};


void Instances_FunctionBase_lengthGet(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf22(apArg2);
}
}   // namespace f4m_1421a5e00

// @f4 0x1421a6010
// Scaleform::GFx::AS3::Instances::fl::Array::lengthSet   as3_obj_array.cpp:1050
namespace f4m_1421a6020 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
class SparseArray { public: void Resize(uint64_t); };
}}}}
struct ArrayOwner { unsigned char unknown[0x40]; Scaleform::GFx::AS3::Impl::SparseArray array; };

void fl_Array_lengthSet(ArrayOwner* self, void*, unsigned count)
{
    self->array.Resize(count);
}
}   // namespace f4m_1421a6020

// @f4 0x1421a6680
// Scaleform::GFx::AS3::Instances::fl::Date::millisecondsGet   as3_obj_date.cpp:568
namespace f4m_1421a6690 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getMilliseconds();

void fl_Date_millisecondsGet(void)
{
    fl_Date_AS3getMilliseconds();
    return;
}
}   // namespace f4m_1421a6690

// @f4 0x1421a6690
// Scaleform::GFx::AS3::Instances::fl::Date::millisecondsSet   as3_obj_date.cpp:574
namespace f4m_1421a66a0 {
int fl_Date_GetLocalTZA(void* self);
void fl_Date_applyTimeArg(void*,void*,double,double);

void fl_Date_millisecondsSet(void* self, double a, double b)
{
    int count = fl_Date_GetLocalTZA(self);
    fl_Date_applyTimeArg(self, (void*)3, b, (double)count);
}
}   // namespace f4m_1421a66a0

// @f4 0x1421a6740
// Scaleform::GFx::AS3::Instances::fl::Date::millisecondsUTCSet   as3_obj_date.cpp:665
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a6750 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void fl_Date_millisecondsUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(3), value, 0.0);
}
}   // namespace f4m_1421a6750
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a6890
// Scaleform::GFx::AS3::Instances::fl::Date::minutesGet   as3_obj_date.cpp:542
namespace f4m_1421a68a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getMinutes();

void fl_Date_minutesGet(void)
{
    fl_Date_AS3getMinutes();
    return;
}
}   // namespace f4m_1421a68a0

// @f4 0x1421a68a0
// Scaleform::GFx::AS3::Instances::fl::Date::minutesSet   as3_obj_date.cpp:548
namespace f4m_1421a68b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Value;

class Date
{
public:
    int GetLocalTZA(void) const;
    enum TimeEntry;
    void applyTimeArg(TimeEntry entry, double first, double second);
    void fl_Date_minutesSet(const Value& result, double value);
};

} } } } }

void Scaleform::GFx::AS3::Instances::fl::Date::fl_Date_minutesSet(const Value& result, double value)
{
    int localTZA = GetLocalTZA();
    applyTimeArg(TimeEntry(1), value, static_cast<double>(localTZA));
}
}   // namespace f4m_1421a68b0

// @f4 0x1421a68e0
// Scaleform::GFx::AS3::Instances::fl::Date::minutesUTCGet   as3_obj_date.cpp:633
namespace f4m_1421a68f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getUTCMinutes();

void fl_Date_minutesUTCGet(void)
{
    fl_Date_AS3getUTCMinutes();
    return;
}
}   // namespace f4m_1421a68f0

// @f4 0x1421a68f0
// Scaleform::GFx::AS3::Instances::fl::Date::minutesUTCSet   as3_obj_date.cpp:639
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a6900 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void fl_Date_minutesUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(1), value, 0.0);
}
}   // namespace f4m_1421a6900
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a6900
// Scaleform::GFx::AS3::Instances::fl::Date::monthGet   as3_obj_date.cpp:503
namespace f4m_1421a6910 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getMonth();

void fl_Date_monthGet(void)
{
    fl_Date_AS3getMonth();
    return;
}
}   // namespace f4m_1421a6910

// @f4 0x1421a6910
// Scaleform::GFx::AS3::Instances::fl::Date::monthSet   as3_obj_date.cpp:509
namespace f4m_1421a6920 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct Value;

namespace Instances
{
namespace fl
{

enum DateEntry
{
    DateEntry_Month = 1
};

struct Date
{
    int GetLocalTZA() const;
    void applyDateArg(DateEntry entry, double value, double localTZA);
    void monthSet(Value const& result, double value);
};

}
}
}
}
}

int fl_Date_GetLocalTZA(void* obj);
void fl_Date_applyDateArg(void* obj, int entry, double value, double localTZA);

// src: PC_PDB_2019 0x1421a6920
void Scaleform::GFx::AS3::Instances::fl::Date::monthSet(Scaleform::GFx::AS3::Value const& result, double value)
{
    int localTZA = fl_Date_GetLocalTZA(this);
    fl_Date_applyDateArg(this, 1, value, static_cast<double>(localTZA));
}
}   // namespace f4m_1421a6920

// @f4 0x1421a69b0
// Scaleform::GFx::AS3::Instances::fl::Date::monthUTCSet   as3_obj_date.cpp:600
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a69c0 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void fl_Date_monthUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyDateArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::DateEntry>(1), value, 0.0);
}
}   // namespace f4m_1421a69c0
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a69c0
// Scaleform::GFx::AS3::Instances::fl::RegExp::multilineGet   as3_obj_regexp.cpp:107
namespace f4m_1421a69d0 {
struct Record_1421a69d0 { unsigned char unknown[0x60]; unsigned flags; };

void fl_RegExp_multilineGet(const Record_1421a69d0* self, unsigned char* result)
{
    *result = (self->flags & 0x2u) != 0;
}
}   // namespace f4m_1421a69d0

// @f4 0x1421a70b0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::print   as3_obj_global.cpp:826
namespace f4m_1421a70c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_GlobalObjectCPP_trace();

void fl_GlobalObjectCPP_print(void)
{
    fl_GlobalObjectCPP_trace();
    return;
}
}   // namespace f4m_1421a70c0

// @f4 0x1421a7320
// Scaleform::GFx::AS3::Instances::fl::XML::prototypeSet   as3_obj_xml.cpp:3484
namespace f4m_1421a7330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_XML_prototypeSet()
{
}
}   // namespace f4m_1421a7330

// @f4 0x1421a7330
// Scaleform::GFx::AS3::Instances::fl::XMLList::prototypeSet   as3_obj_xmllist.cpp:135
namespace f4m_1421a7340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_XMLList_prototypeSet()
{
}
}   // namespace f4m_1421a7340

// @f4 0x1421a7450
// Scaleform::GFx::AS3::Instances::fl::Date::secondsGet   as3_obj_date.cpp:555
namespace f4m_1421a7460 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getSeconds();

void fl_Date_secondsGet(void)
{
    fl_Date_AS3getSeconds();
    return;
}
}   // namespace f4m_1421a7460

// @f4 0x1421a7460
// Scaleform::GFx::AS3::Instances::fl::Date::secondsSet   as3_obj_date.cpp:561
namespace f4m_1421a7470 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value;

			namespace Instances
			{
				namespace fl
				{
					class Date
					{
					public:
						enum TimeEntry { Hour = 0, Minute = 1, Second = 2 };

						void secondsSet(const Value& result, double value);
						int GetLocalTZA() const;
						void applyTimeArg(TimeEntry entry, double value, double tza);
					};

					// src: PC_PDB_2019 0x1421a7470
					void Date::secondsSet(const Value&, double value)
					{
						applyTimeArg(Second, value, GetLocalTZA());
					}
				}
			}
		}
	}
}
}   // namespace f4m_1421a7470

// @f4 0x1421a74a0
// Scaleform::GFx::AS3::Instances::fl::Date::secondsUTCGet   as3_obj_date.cpp:646
namespace f4m_1421a74b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getUTCSeconds();

void fl_Date_secondsUTCGet(void)
{
    fl_Date_AS3getUTCSeconds();
    return;
}
}   // namespace f4m_1421a74b0

// @f4 0x1421a74b0
// Scaleform::GFx::AS3::Instances::fl::Date::secondsUTCSet   as3_obj_date.cpp:652
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a74c0 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void fl_Date_secondsUTCSet(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(2), value, 0.0);
}
}   // namespace f4m_1421a74c0
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a7bc0
// Scaleform::GFx::AS3::Classes::fl::XML::setSettings   as3_obj_xml.cpp:4868
namespace f4m_1421a7bd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_XML_AS3setSettings();

void fl_XML_setSettings(void)
{
    fl_XML_AS3setSettings();
    return;
}
}   // namespace f4m_1421a7bd0

// @f4 0x1421a7d40
// Scaleform::GFx::AS3::Classes::fl::XML::settings   as3_obj_xml.cpp:4826
namespace f4m_1421a7d50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_XML_AS3settings();

void fl_XML_settings(void)
{
    fl_XML_AS3settings();
    return;
}
}   // namespace f4m_1421a7d50

// @f4 0x1421a7ef0
// Scaleform::GFx::AS3::Instances::fl::Date::timeGet   as3_obj_date.cpp:672
namespace f4m_1421a7f00 {
struct Record_1421a7f00
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void fl_Date_timeGet(const Record_1421a7f00* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1421a7f00

// @f4 0x1421a7f90
// Scaleform::GFx::AS3::Instances::fl::Date::timezoneOffsetGet   as3_obj_date.cpp:686
namespace f4m_1421a7fa0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_Date_AS3getTimezoneOffset();

void fl_Date_timezoneOffsetGet(void)
{
    fl_Date_AS3getTimezoneOffset();
    return;
}
}   // namespace f4m_1421a7fa0
