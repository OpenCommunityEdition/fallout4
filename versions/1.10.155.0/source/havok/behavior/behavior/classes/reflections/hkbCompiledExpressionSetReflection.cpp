#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0fc0
// finishLoadedObjecthkbCompiledExpressionSetToken   hkbcompiledexpressionsetreflection.cpp:142
namespace f4m_141de0fd0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbCompiledExpressionSetToken_f() {
}
}   // namespace f4m_141de0fd0

// @f4 0x141de0fd0
// cleanupLoadedObjecthkbCompiledExpressionSetToken   hkbcompiledexpressionsetreflection.cpp:148
namespace f4m_141de0fe0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbCompiledExpressionSetToken_f() {
}
}   // namespace f4m_141de0fe0

// @f4 0x141de0fe0
// finishLoadedObjecthkbCompiledExpressionSet   hkbcompiledexpressionsetreflection.cpp:198
namespace f4m_141de0ff0 {
extern uint8_t DAT_142dfe808;

void finishLoadedObjecthkbCompiledExpressionSet_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dfe808;
    }
}
}   // namespace f4m_141de0ff0

// @f4 0x141de1000
// cleanupLoadedObjecthkbCompiledExpressionSet   hkbcompiledexpressionsetreflection.cpp:204
namespace f4m_141de1010 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCompiledExpressionSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1010

// @f4 0x141de1010
// getVtablehkbCompiledExpressionSet   hkbcompiledexpressionsetreflection.cpp:208
namespace f4m_141de1020 {
extern unsigned char DAT_142dfe808[];

void* getVtablehkbCompiledExpressionSet_f()
{
    return DAT_142dfe808;
}
}   // namespace f4m_141de1020

// @f4 0x141de1020
// hkArray<hkbCompiledExpressionSet::Token,hkContainerHeapAllocator>::hkArray<hkbCompiledExpressionSet::Token,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de1030 {
// src: PC_PDB_2019 0x141de1030  hkEnum<hkbCompiledExpressionSet::Token::Operator,signed char>::hkEnum<hkbCompiledExpressionSet::Token::Operator,signed char>()
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141de1030

// @f4 0x141de1030
// hkArrayBase<hkbCompiledExpressionSet::Token>::hkArrayBase<hkbCompiledExpressionSet::Token>   hkarray.h:291
namespace f4m_141de1040 {
// src: PC_PDB_2019 0x141de1040  hkArrayBase<hkbCompiledExpressionSet::Token>::hkArrayBase<hkbCompiledExpressionSet::Token>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141de1040

// @f4 0x141de1040
// hkEnum<enum hkbCompiledExpressionSet::Token::Operator,signed char>::hkEnum<enum hkbCompiledExpressionSet::Token::Operator,signed char>   hkbasetypes.h:749
namespace f4m_141de1050 {
// src: PC_PDB_2019 0x141de1050  hkbCompiledExpressionSet::Token::Token(hkFinishLoadedObjectFlag)
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141de1050

// @f4 0x141de1050
// hkEnum<enum hkbCompiledExpressionSet::Token::TokenType,signed char>::hkEnum<enum hkbCompiledExpressionSet::Token::TokenType,signed char>   hkbasetypes.h:749
namespace f4m_141de1060 {
// src: PC_PDB_2019 0x141de1060  hkEnum<hkbCompiledExpressionSet::Token::TokenType,signed char>::hkEnum<hkbCompiledExpressionSet::Token::TokenType,signed char>()
struct hkEnum_ctor_2
{
    hkEnum_ctor_2();
};

hkEnum_ctor_2::hkEnum_ctor_2()
{
}
}   // namespace f4m_141de1060

// @f4 0x141de1060
// hkbCompiledExpressionSet::Token::Token   hkbcompiledexpressionset.h:147
namespace f4m_141de1070 {
// src: PC_PDB_2019 0x141de1070  
struct hkbCompiledExpressionSet_Token_ctor
{
    hkbCompiledExpressionSet_Token_ctor();
};

hkbCompiledExpressionSet_Token_ctor::hkbCompiledExpressionSet_Token_ctor()
{
}
}   // namespace f4m_141de1070

// @f4 0x141de1070
// hkbCompiledExpressionSet::hkbCompiledExpressionSet   hkbcompiledexpressionset.h:219
namespace f4m_141de1080 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dfe808[];

Object* hkbCompiledExpressionSet_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dfe808;
    return apArg1;
}
}   // namespace f4m_141de1080

// @f4 0x141de1080
// hkbCompiledExpressionSet::Token::operator new   hkbcompiledexpressionset.h:58
namespace f4m_141de1090 {
// src: PC_PDB_2019 0x141de1090  static void* hkbCompiledExpressionSet::operator new(unsigned __int64, void* p)
void* hkbCompiledExpressionSet_Token_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de1090

// @f4 0x141de1090
// hkbCompiledExpressionSet::operator new   hkbcompiledexpressionset.h:32
namespace f4m_141de10a0 {
// src: PC_PDB_2019 0x141de10a0  static void* hkbCompiledExpressionSet::operator new(unsigned __int64, void* p)
void* hkbCompiledExpressionSet_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de10a0

// @f4 0x142afa850
// `dynamic initializer for 'hkbCompiledExpressionSetClass''   hkbcompiledexpressionsetreflection.cpp:188
namespace f4m_142afa860 {
extern unsigned char hkbCompiledExpressionSet_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbCompiledExpressionSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCompiledExpressionSetClass()
{
    hkClass_ctor(hkbCompiledExpressionSetClass_f, "hkbCompiledExpressionSet", hkReferencedObjectClass_f, 56, 0, 0, 0, 0, hkbCompiledExpressionSet_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afa860

// @f4 0x142afa8c0
// `dynamic initializer for 'hkbCompiledExpressionSetTokenClass''   hkbcompiledexpressionsetreflection.cpp:132
namespace f4m_142afa8d0 {
extern unsigned char hkbCompiledExpressionSetTokenEnums[];
extern unsigned char hkbCompiledExpressionSet_TokenClass_Members_f[];
extern unsigned char hkbCompiledExpressionSetTokenClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCompiledExpressionSetTokenClass()
{
    hkClass_ctor(hkbCompiledExpressionSetTokenClass_f, "hkbCompiledExpressionSetToken", 0, 8, 0, 0, hkbCompiledExpressionSetTokenEnums, 2, hkbCompiledExpressionSet_TokenClass_Members_f, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afa8d0

// @f4 0x142afa930
// `dynamic initializer for 'hkbCompiledExpressionSetTypeInfo''   hkbcompiledexpressionsetreflection.cpp:230
namespace f4m_142afa940 {
extern const void* hkbCompiledExpressionSetTypeInfo_f;
extern const void* DAT_146566358;
extern void (*DAT_146566360)();
extern void (*DAT_146566368)();
extern void* DAT_146566370;
extern unsigned __int64 DAT_146566378;
extern char DAT_142dddab0[];
extern char DAT_142e4c4c0[];
void* getVtablehkbCompiledExpressionSet_f();
void finishLoadedObjecthkbCompiledExpressionSet_f();
void cleanupLoadedObjecthkbCompiledExpressionSet_f();

void init_hkbCompiledExpressionSetTypeInfo()
{
	void* pResult = getVtablehkbCompiledExpressionSet_f();
	hkbCompiledExpressionSetTypeInfo_f = DAT_142dddab0;
	DAT_146566358 = DAT_142e4c4c0;
	DAT_146566360 = finishLoadedObjecthkbCompiledExpressionSet_f;
	DAT_146566368 = cleanupLoadedObjecthkbCompiledExpressionSet_f;
	DAT_146566370 = pResult;
	DAT_146566378 = 0x38;
}
}   // namespace f4m_142afa940

// @f4 0x142afa990
// `dynamic initializer for 'hkbCompiledExpressionSet_TokenClass_Members''   hkbcompiledexpressionsetreflection.cpp:115
namespace f4m_142afa9a0 {
extern uint64_t hkbCompiledExpressionSetTokenTokenTypeEnum;
extern uint64_t DAT_143856c08;
extern uint64_t hkbCompiledExpressionSetTokenOperatorEnum;
extern uint64_t DAT_143856c30;

// src: REASONED; Copies two static values in order.
void init_hkbCompiledExpressionSet_TokenClass_Members() {
    DAT_143856c08 = hkbCompiledExpressionSetTokenTokenTypeEnum;
    DAT_143856c30 = hkbCompiledExpressionSetTokenOperatorEnum;
}
}   // namespace f4m_142afa9a0
