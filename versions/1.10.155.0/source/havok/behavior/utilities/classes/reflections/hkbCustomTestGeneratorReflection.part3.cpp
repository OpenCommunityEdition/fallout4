#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedf20
// finishLoadedObjecthkbCustomTestGenerator   hkbcustomtestgeneratorreflection.cpp:110
namespace f4m_141dedf30 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGenerator_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGenerator_f(void* apThis)
{
	if (apThis)
		hkbCustomTestGenerator_ctor(apThis);
}
}   // namespace f4m_141dedf30

// @f4 0x141dedf40
// cleanupLoadedObjecthkbCustomTestGenerator   hkbcustomtestgeneratorreflection.cpp:116
namespace f4m_141dedf50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedf50

// @f4 0x141dedf50
// getVtablehkbCustomTestGenerator   hkbcustomtestgeneratorreflection.cpp:120
namespace f4m_141dedf60 {
void hkbCustomTestGenerator_ctor(void* buffer, uint32_t value);

uint64_t getVtablehkbCustomTestGenerator_f()
{
    uint8_t buffer[0x690];
    hkbCustomTestGenerator_ctor(buffer, 0);
    return *reinterpret_cast<uint64_t*>(buffer);
}
}   // namespace f4m_141dedf60

// @f4 0x141dedf80
// finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes   hkbcustomtestgeneratorreflection.cpp:793
namespace f4m_141dedf90 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorAnnotatedTypes_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes_f(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorAnnotatedTypes_ctor(apThis);
}
}   // namespace f4m_141dedf90

// @f4 0x141dedfa0
// cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes   hkbcustomtestgeneratorreflection.cpp:799
namespace f4m_141dedfb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedfb0

// @f4 0x141dedfb0
// getVtablehkbCustomTestGeneratorAnnotatedTypes   hkbcustomtestgeneratorreflection.cpp:803
namespace f4m_141dedfc0 {
// src: PC_PDB_2019 0x141dedfc0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing; // 0x00
};

class hkbCustomTestGeneratorAnnotatedTypes
{
public:
    hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    void* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    void* m_unknownb0;
    void* m_unknownb8;
    void* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    void* m_unknown110;
    void* m_unknown118;
    void* m_unknown120;
    void* m_unknown128;
    void* m_unknown130;
    void* m_unknown138;
    void* m_unknown140;
    void* m_unknown148;
    void* m_unknown150;
    void* m_unknown158;
    void* m_unknown160;
    void* m_unknown168;
    void* m_unknown170;
    void* m_unknown178;
    void* m_unknown180;
    void* m_unknown188;
    void* m_unknown190;
    void* m_unknown198;
    void* m_unknown1a0;
    void* m_unknown1a8;
    void* m_unknown1b0;
    void* m_unknown1b8;
    void* m_unknown1c0;
    void* m_unknown1c8;
    void* m_unknown1d0;
    void* m_unknown1d8;
    void* m_unknown1e0;
    void* m_unknown1e8;
    void* m_unknown1f0;
    void* m_unknown1f8;
    void* m_unknown200;
    void* m_unknown208;
    void* m_unknown210;
    void* m_unknown218;
    void* m_unknown220;
    void* m_unknown228;
    void* m_unknown230;
    void* m_unknown238;
    void* m_unknown240;
    void* m_unknown248;
    void* m_unknown250;
    void* m_unknown258;
    void* m_unknown260;
    void* m_unknown268;
    void* m_unknown270;
    void* m_unknown278;
    void* m_unknown280;
    void* m_unknown288;
    void* m_unknown290;
    void* m_unknown298;
    void* m_unknown2a0;
    void* m_unknown2a8;
    void* m_unknown2b0;
    void* m_unknown2b8;
    void* m_unknown2c0;
    void* m_unknown2c8;
    void* m_unknown2d0;
    void* m_unknown2d8;
    void* m_unknown2e0;
    void* m_unknown2e8;
    void* m_unknown2f0;
    void* m_unknown2f8;
    void* m_unknown300;
    void* m_unknown308;
    void* m_unknown310;
    void* m_unknown318;
    void* m_unknown320;
    void* m_unknown328;
    void* m_unknown330;
    void* m_unknown338;
    void* m_unknown340;
    void* m_unknown348;
    void* m_unknown350;
    void* m_unknown358;
    void* m_unknown360;
    void* m_unknown368;
    void* m_unknown370;
    void* m_unknown378;
    void* m_unknown380;
    void* m_unknown388;
    void* m_unknown390;
    void* m_unknown398;
    void* m_unknown3a0;
    void* m_unknown3a8;
    void* m_unknown3b0;
    void* m_unknown3b8;
    void* m_unknown3c0;
    void* m_unknown3c8;
    void* m_unknown3d0;
    void* m_unknown3d8;
    void* m_unknown3e0;
    void* m_unknown3e8;
    void* m_unknown3f0;
    void* m_unknown3f8;
    void* m_unknown400;
    void* m_unknown408;
    void* m_unknown410;
    void* m_unknown418;
    void* m_unknown420;
    void* m_unknown428;
    void* m_unknown430;
    void* m_unknown438;
    void* m_unknown440;
    void* m_unknown448;
    void* m_unknown450;
    void* m_unknown458;
    void* m_unknown460;
    void* m_unknown468;
    void* m_unknown470;
    void* m_unknown478;
    void* m_unknown480;
    void* m_unknown488;
    void* m_unknown490;
    void* m_unknown498;
    void* m_unknown4a0;
    void* m_unknown4a8;
    void* m_unknown4b0;
    void* m_unknown4b8;
    void* m_unknown4c0;
    void* m_unknown4c8;
    void* m_unknown4d0;
    void* m_unknown4d8;
    void* m_unknown4e0;
    void* m_unknown4e8;
    void* m_unknown4f0;
    void* m_unknown4f8;
    void* m_unknown500;
    void* m_unknown508;
    void* m_unknown510;
    void* m_unknown518;
    void* m_unknown520;
    void* m_unknown528;
    void* m_unknown530;
    void* m_unknown538;
    void* m_unknown540;
    void* m_unknown548;
    void* m_unknown550;
    void* m_unknown558;
    void* m_unknown560;
    void* m_unknown568;
    void* m_unknown570;
    void* m_unknown578;
    void* m_unknown580;
    void* m_unknown588;
    void* m_unknown590;
    void* m_unknown598;
    void* m_unknown5a0;
    void* m_unknown5a8;
    void* m_unknown5b0;
    void* m_unknown5b8;
    void* m_unknown5c0;
    void* m_unknown5c8;
    void* m_unknown5d0;
    void* m_unknown5d8;
    void* m_unknown5e0;
    void* m_unknown5e8;
    void* m_unknown5f0;
    void* m_unknown5f8;
    void* m_unknown600;
    void* m_unknown608;
    void* m_unknown610;
    void* m_unknown618;
    void* m_unknown620;
    void* m_unknown628;
    void* m_unknown630;
    void* m_unknown638;
    void* m_unknown640;
    void* m_unknown648;
    void* m_unknown650;
    void* m_unknown658;
    void* m_unknown660;
    void* m_unknown668;
    void* m_unknown670;
    void* m_unknown678;
};

void* getVtablehkbCustomTestGeneratorAnnotatedTypes_f()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hkbCustomTestGeneratorAnnotatedTypes local(flag);
    return local.m_unknown00;
}
}   // namespace f4m_141dedfc0

// @f4 0x141dedfe0
// finishLoadedObjecthkbCustomTestGeneratorBoneTypes   hkbcustomtestgeneratorreflection.cpp:986
namespace f4m_141dedff0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorBoneTypes_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorBoneTypes_f(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorBoneTypes_ctor(apThis);
}
}   // namespace f4m_141dedff0

// @f4 0x141dee000
// cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes   hkbcustomtestgeneratorreflection.cpp:992
namespace f4m_141dee010 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee010

// @f4 0x141dee010
// getVtablehkbCustomTestGeneratorBoneTypes   hkbcustomtestgeneratorreflection.cpp:996
namespace f4m_141dee020 {
void hkbCustomTestGeneratorBoneTypes_ctor(void* buffer, uint32_t zero);

void* getVtablehkbCustomTestGeneratorBoneTypes_f()
{
    uint8_t buffer[0x5b8];
    hkbCustomTestGeneratorBoneTypes_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141dee020

// @f4 0x141dee040
// finishLoadedObjecthkbCustomTestGeneratorComplexTypes   hkbcustomtestgeneratorreflection.cpp:1434
namespace f4m_141dee050 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorComplexTypes_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorComplexTypes_f(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorComplexTypes_ctor(apThis);
}
}   // namespace f4m_141dee050

// @f4 0x141dee060
// cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes   hkbcustomtestgeneratorreflection.cpp:1440
namespace f4m_141dee070 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee070

// @f4 0x141dee070
// getVtablehkbCustomTestGeneratorComplexTypes   hkbcustomtestgeneratorreflection.cpp:1444
namespace f4m_141dee080 {
void hkbCustomTestGeneratorComplexTypes_ctor(void* buffer, int value);

void* getVtablehkbCustomTestGeneratorComplexTypes_f()
{
    uint8_t buffer[0x178];
    hkbCustomTestGeneratorComplexTypes_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141dee080

// @f4 0x141dee0a0
// finishLoadedObjecthkbCustomTestGeneratorHiddenTypes   hkbcustomtestgeneratorreflection.cpp:1538
namespace f4m_141dee0b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorHiddenTypes_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorHiddenTypes_f(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorHiddenTypes_ctor(apThis);
}
}   // namespace f4m_141dee0b0

// @f4 0x141dee0c0
// cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes   hkbcustomtestgeneratorreflection.cpp:1544
namespace f4m_141dee0d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee0d0

// @f4 0x141dee0d0
// getVtablehkbCustomTestGeneratorHiddenTypes   hkbcustomtestgeneratorreflection.cpp:1548
namespace f4m_141dee0e0 {
// src: REASONED - constructs an hkbCustomTestGeneratorHiddenTypes on the stack (zeroed finish flag)
// and returns the pointer-sized field at its start. Its constructor is not named in the shared map.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbCustomTestGeneratorHiddenTypes
{
public:
    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void hkbCustomTestGeneratorHiddenTypes_ctor(void *pThis, hkFinishLoadedObjectFlag flag);

void *getVtablehkbCustomTestGeneratorHiddenTypes_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbCustomTestGeneratorHiddenTypes tmp;
    hkbCustomTestGeneratorHiddenTypes_ctor(&tmp, flag);
    return tmp.m_first;
}
}   // namespace f4m_141dee0e0

// @f4 0x141dee100
// finishLoadedObjecthkbCustomTestGeneratorNestedTypes   hkbcustomtestgeneratorreflection.cpp:1628
namespace f4m_141dee110 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorNestedTypes_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorNestedTypes_f(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorNestedTypes_ctor(apThis);
}
}   // namespace f4m_141dee110

// @f4 0x141dee120
// cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes   hkbcustomtestgeneratorreflection.cpp:1634
namespace f4m_141dee130 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee130

// @f4 0x141dee130
// getVtablehkbCustomTestGeneratorNestedTypes   hkbcustomtestgeneratorreflection.cpp:1638
namespace f4m_141dee140 {
void hkbCustomTestGeneratorNestedTypes_ctor(void* buffer, uint32_t flags);

void* getVtablehkbCustomTestGeneratorNestedTypes_f()
{
    uint8_t buffer[0x590];
    hkbCustomTestGeneratorNestedTypes_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141dee140

// @f4 0x141dee160
// finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase   hkbcustomtestgeneratorreflection.cpp:1970
namespace f4m_141dee170 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorNestedTypesBase_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase_f(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorNestedTypesBase_ctor(apThis);
}
}   // namespace f4m_141dee170

// @f4 0x141dee180
// cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase   hkbcustomtestgeneratorreflection.cpp:1976
namespace f4m_141dee190 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee190

// @f4 0x141dee190
// getVtablehkbCustomTestGeneratorNestedTypesBase   hkbcustomtestgeneratorreflection.cpp:1980
namespace f4m_141dee1a0 {
void hkbCustomTestGeneratorNestedTypesBase_ctor(void* out, uint32_t flags);

void* getVtablehkbCustomTestGeneratorNestedTypesBase_f()
{
    uint8_t buffer[0x2b8];
    hkbCustomTestGeneratorNestedTypesBase_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141dee1a0

// @f4 0x141dee1c0
// finishLoadedObjecthkbCustomTestGeneratorSimpleTypes   hkbcustomtestgeneratorreflection.cpp:2429
namespace f4m_141dee1d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorSimpleTypes_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorSimpleTypes_f(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorSimpleTypes_ctor(apThis);
}
}   // namespace f4m_141dee1d0

// @f4 0x141dee1e0
// cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes   hkbcustomtestgeneratorreflection.cpp:2435
namespace f4m_141dee1f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee1f0

// @f4 0x142b03ed0
// `dynamic initializer for 'hkbCustomTestGeneratorAnnotatedTypesClass''   hkbcustomtestgeneratorreflection.cpp:783
namespace f4m_142b03ee0 {
extern unsigned char hkbCustomTestGeneratorAnnotatedTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorAnnotatedTypesClass_f[];
extern unsigned char hkbCustomTestGeneratorBoneTypesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorAnnotatedTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorAnnotatedTypesClass_f, "hkbCustomTestGeneratorAnnotatedTypes", hkbCustomTestGeneratorBoneTypesClass_f, 1664, 0, 0, 0, 0, hkbCustomTestGeneratorAnnotatedTypesClass_Members, 44, 0, 0, 0, 0);
}
}   // namespace f4m_142b03ee0

// @f4 0x142b03f40
// `dynamic initializer for 'hkbCustomTestGeneratorAnnotatedTypesTypeInfo''   hkbcustomtestgeneratorreflection.cpp:825
namespace f4m_142b03f50 {
extern const char* hkbCustomTestGeneratorAnnotatedTypesTypeInfo_f;
extern const char* DAT_14656c448;
extern void* DAT_14656c450;
extern void* DAT_14656c458;
extern void* DAT_14656c460;
extern unsigned __int64 DAT_14656c468;
void* getVtablehkbCustomTestGeneratorAnnotatedTypes_f();
void finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes_f(void* apObject);
void cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes_f(void* apObject);

void init_hkbCustomTestGeneratorAnnotatedTypesTypeInfo()
{
	void* pType = getVtablehkbCustomTestGeneratorAnnotatedTypes_f();
	hkbCustomTestGeneratorAnnotatedTypesTypeInfo_f = "hkbCustomTestGeneratorAnnotatedTypes";
	DAT_14656c448 = "!hkbCustomTestGeneratorAnnotatedTypes";
	DAT_14656c450 = finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes_f;
	DAT_14656c458 = cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes_f;
	DAT_14656c460 = pType;
	DAT_14656c468 = 0x680;
}
}   // namespace f4m_142b03f50

// @f4 0x142b03fa0
// `dynamic initializer for 'hkbCustomTestGeneratorBoneTypesClass''   hkbcustomtestgeneratorreflection.cpp:976
namespace f4m_142b03fb0 {
extern unsigned char hkbCustomTestGeneratorBoneTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorBoneTypesClass_f[];
extern unsigned char hkbCustomTestGeneratorNestedTypesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorBoneTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorBoneTypesClass_f, "hkbCustomTestGeneratorBoneTypes", hkbCustomTestGeneratorNestedTypesClass_f, 1472, 0, 0, 0, 0, hkbCustomTestGeneratorBoneTypesClass_Members, 14, 0, 0, 0, 0);
}
}   // namespace f4m_142b03fb0

// @f4 0x142b04010
// `dynamic initializer for 'hkbCustomTestGeneratorBoneTypesTypeInfo''   hkbcustomtestgeneratorreflection.cpp:1018
namespace f4m_142b04020 {
extern const char* hkbCustomTestGeneratorBoneTypesTypeInfo_f;
extern const char* DAT_14656c4c8;
extern void* DAT_14656c4d0;
extern void* DAT_14656c4d8;
extern void* DAT_14656c4e0;
extern unsigned __int64 DAT_14656c4e8;
void* getVtablehkbCustomTestGeneratorBoneTypes_f();
void finishLoadedObjecthkbCustomTestGeneratorBoneTypes_f(void* apObject);
void cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes_f(void* apObject);

void init_hkbCustomTestGeneratorBoneTypesTypeInfo()
{
	void* pType = getVtablehkbCustomTestGeneratorBoneTypes_f();
	hkbCustomTestGeneratorBoneTypesTypeInfo_f = "hkbCustomTestGeneratorBoneTypes";
	DAT_14656c4c8 = "!hkbCustomTestGeneratorBoneTypes";
	DAT_14656c4d0 = finishLoadedObjecthkbCustomTestGeneratorBoneTypes_f;
	DAT_14656c4d8 = cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes_f;
	DAT_14656c4e0 = pType;
	DAT_14656c4e8 = 0x5c0;
}
}   // namespace f4m_142b04020

// @f4 0x142b04070
// `dynamic initializer for 'hkbCustomTestGeneratorClass''   hkbcustomtestgeneratorreflection.cpp:100
namespace f4m_142b04080 {
extern unsigned char hkbCustomTestGenerator_Members[];
extern unsigned char hkbCustomTestGenerator_Attributes[];
extern unsigned char hkbCustomTestGeneratorClass_f[];
extern unsigned char hkbCustomTestGeneratorAnnotatedTypesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, uint32_t);

void init_hkbCustomTestGeneratorClass()
{
    hkClass_ctor(hkbCustomTestGeneratorClass_f, "hkbCustomTestGenerator", hkbCustomTestGeneratorAnnotatedTypesClass_f, 1680, 0, 0, 0, 0, hkbCustomTestGenerator_Members, 2, 0, hkbCustomTestGenerator_Attributes, 0, 4);
}
}   // namespace f4m_142b04080

// @f4 0x142b040e0
// `dynamic initializer for 'hkbCustomTestGeneratorComplexTypesClass''   hkbcustomtestgeneratorreflection.cpp:1424
namespace f4m_142b040f0 {
extern unsigned char hkbCustomTestGeneratorComplexTypesEnums[];
extern unsigned char hkbCustomTestGeneratorComplexTypesClass_Members_f[];
extern unsigned char hkbCustomTestGeneratorComplexTypesClass_f[];
extern unsigned char hkbCustomTestGeneratorSimpleTypesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorComplexTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorComplexTypesClass_f, "hkbCustomTestGeneratorComplexTypes", hkbCustomTestGeneratorSimpleTypesClass_f, 384, 0, 0, hkbCustomTestGeneratorComplexTypesEnums, 2, hkbCustomTestGeneratorComplexTypesClass_Members_f, 29, 0, 0, 0, 0);
}
}   // namespace f4m_142b040f0

// @f4 0x142b04150
// `dynamic initializer for 'hkbCustomTestGeneratorComplexTypesClass_Members''   hkbcustomtestgeneratorreflection.cpp:1383
namespace f4m_142b04160 {
extern void* hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
extern void* hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
extern void* DAT_14385bbd0;
extern void* DAT_14385bbf8;
extern void* DAT_14385bc20;
extern void* DAT_14385bc48;
extern void* DAT_14385bc70;
extern void* DAT_14385bc98;
extern void* DAT_14385bcc0;
extern void* DAT_14385bce8;
extern void* DAT_14385bd10;
extern void* DAT_14385bd38;
extern void* DAT_14385bd60;
extern void* DAT_14385bd88;
extern void* DAT_14385bdb0;
extern void* DAT_14385bdd8;
extern void* DAT_14385be00;
extern void* DAT_14385be28;
extern void* DAT_14385be50;
extern void* DAT_14385be78;
extern void* DAT_14385bea0;
extern void* DAT_14385bec8;
extern void* DAT_14385bef0;
extern void* DAT_14385bf18;
extern void* DAT_14385bf40;
extern void* DAT_14385bf68;

void* init_hkbCustomTestGeneratorComplexTypesClass_Members()
{
    DAT_14385bbd0 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bbf8 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bc20 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bc48 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bc70 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bc98 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bcc0 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bce8 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bd10 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bd38 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bd60 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bd88 = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    DAT_14385bdb0 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385bdd8 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385be00 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385be28 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385be50 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385be78 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385bea0 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385bec8 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385bef0 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385bf18 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385bf40 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    DAT_14385bf68 = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    return hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
}
}   // namespace f4m_142b04160

// @f4 0x142b04210
// `dynamic initializer for 'hkbCustomTestGeneratorComplexTypesTypeInfo''   hkbcustomtestgeneratorreflection.cpp:1466
namespace f4m_142b04220 {
extern const void* hkbCustomTestGeneratorComplexTypesTypeInfo_f;
extern const void* DAT_14656c548;
extern void (*DAT_14656c550)();
extern void (*DAT_14656c558)();
extern void* DAT_14656c560;
extern unsigned __int64 DAT_14656c568;
extern char DAT_142e6d480[];
extern char DAT_142e6d4a8[];
void* getVtablehkbCustomTestGeneratorComplexTypes_f();
void finishLoadedObjecthkbCustomTestGeneratorComplexTypes_f();
void cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes_f();

void init_hkbCustomTestGeneratorComplexTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorComplexTypes_f();
	hkbCustomTestGeneratorComplexTypesTypeInfo_f = DAT_142e6d480;
	DAT_14656c548 = DAT_142e6d4a8;
	DAT_14656c550 = finishLoadedObjecthkbCustomTestGeneratorComplexTypes_f;
	DAT_14656c558 = cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes_f;
	DAT_14656c560 = pResult;
	DAT_14656c568 = 0x180;
}
}   // namespace f4m_142b04220

// @f4 0x142b04270
// `dynamic initializer for 'hkbCustomTestGeneratorHiddenTypesClass''   hkbcustomtestgeneratorreflection.cpp:1528
namespace f4m_142b04280 {
extern unsigned char hkbCustomTestGeneratorHiddenTypes_Members[];
extern unsigned char hkbReferencePoseGeneratorClass[];
extern unsigned char hkbCustomTestGeneratorHiddenTypesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorHiddenTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorHiddenTypesClass_f, "hkbCustomTestGeneratorHiddenTypes", hkbReferencePoseGeneratorClass, 152, 0, 0, 0, 0, hkbCustomTestGeneratorHiddenTypes_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b04280

// @f4 0x142b042e0
// `dynamic initializer for 'hkbCustomTestGeneratorHiddenTypesTypeInfo''   hkbcustomtestgeneratorreflection.cpp:1570
namespace f4m_142b042f0 {
extern const void* hkbCustomTestGeneratorHiddenTypesTypeInfo_f;
extern const void* DAT_14656c5c8;
extern void (*DAT_14656c5d0)();
extern void (*DAT_14656c5d8)();
extern void* DAT_14656c5e0;
extern unsigned __int64 DAT_14656c5e8;
extern char DAT_142e6d4d0[];
extern char DAT_142e6d4f8[];
void* getVtablehkbCustomTestGeneratorHiddenTypes_f();
void finishLoadedObjecthkbCustomTestGeneratorHiddenTypes_f();
void cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes_f();

void init_hkbCustomTestGeneratorHiddenTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorHiddenTypes_f();
	hkbCustomTestGeneratorHiddenTypesTypeInfo_f = DAT_142e6d4d0;
	DAT_14656c5c8 = DAT_142e6d4f8;
	DAT_14656c5d0 = finishLoadedObjecthkbCustomTestGeneratorHiddenTypes_f;
	DAT_14656c5d8 = cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes_f;
	DAT_14656c5e0 = pResult;
	DAT_14656c5e8 = 0x98;
}
}   // namespace f4m_142b042f0

// @f4 0x142b04340
// `dynamic initializer for 'hkbCustomTestGeneratorNestedTypesBaseClass''   hkbcustomtestgeneratorreflection.cpp:1960
namespace f4m_142b04350 {
extern unsigned char hkbCustomTestGeneratorNestedTypesBaseClass_Members[];
extern unsigned char hkbCustomTestGeneratorComplexTypesClass_f[];
extern unsigned char hkbCustomTestGeneratorNestedTypesBaseClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorNestedTypesBaseClass()
{
    hkClass_ctor(hkbCustomTestGeneratorNestedTypesBaseClass_f, "hkbCustomTestGeneratorNestedTypesBase", hkbCustomTestGeneratorComplexTypesClass_f, 704, 0, 0, 0, 0, hkbCustomTestGeneratorNestedTypesBaseClass_Members, 23, 0, 0, 0, 0);
}
}   // namespace f4m_142b04350

// @f4 0x142b043b0
// `dynamic initializer for 'hkbCustomTestGeneratorNestedTypesBaseTypeInfo''   hkbcustomtestgeneratorreflection.cpp:2002
namespace f4m_142b043c0 {
extern const char* hkbCustomTestGeneratorNestedTypesBaseTypeInfo_f;
extern const char* DAT_14656c6c8;
extern void* DAT_14656c6d0;
extern void* DAT_14656c6d8;
extern void* DAT_14656c6e0;
extern unsigned __int64 DAT_14656c6e8;
void* getVtablehkbCustomTestGeneratorNestedTypesBase_f();
void finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase_f(void* apObject);
void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase_f(void* apObject);

void init_hkbCustomTestGeneratorNestedTypesBaseTypeInfo()
{
	void* pType = getVtablehkbCustomTestGeneratorNestedTypesBase_f();
	hkbCustomTestGeneratorNestedTypesBaseTypeInfo_f = "hkbCustomTestGeneratorNestedTypesBase";
	DAT_14656c6c8 = "!hkbCustomTestGeneratorNestedTypesBase";
	DAT_14656c6d0 = finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase_f;
	DAT_14656c6d8 = cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase_f;
	DAT_14656c6e0 = pType;
	DAT_14656c6e8 = 0x2c0;
}
}   // namespace f4m_142b043c0

// @f4 0x142b04410
// `dynamic initializer for 'hkbCustomTestGeneratorNestedTypesClass''   hkbcustomtestgeneratorreflection.cpp:1618
namespace f4m_142b04420 {
extern unsigned char hkbCustomTestGeneratorNestedTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorNestedTypesClass_f[];
extern unsigned char hkbCustomTestGeneratorNestedTypesBaseClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorNestedTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorNestedTypesClass_f, "hkbCustomTestGeneratorNestedTypes", hkbCustomTestGeneratorNestedTypesBaseClass_f, 1424, 0, 0, 0, 0, hkbCustomTestGeneratorNestedTypesClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b04420

// @f4 0x142b04480
// `dynamic initializer for 'hkbCustomTestGeneratorNestedTypesTypeInfo''   hkbcustomtestgeneratorreflection.cpp:1660
namespace f4m_142b04490 {
extern const char* hkbCustomTestGeneratorNestedTypesTypeInfo_f;
extern const char* DAT_14656c648;
extern void* DAT_14656c650;
extern void* DAT_14656c658;
extern void* DAT_14656c660;
extern unsigned __int64 DAT_14656c668;
void* getVtablehkbCustomTestGeneratorNestedTypes_f();
void finishLoadedObjecthkbCustomTestGeneratorNestedTypes_f(void* apObject);
void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes_f(void* apObject);

void init_hkbCustomTestGeneratorNestedTypesTypeInfo()
{
	void* pType = getVtablehkbCustomTestGeneratorNestedTypes_f();
	hkbCustomTestGeneratorNestedTypesTypeInfo_f = "hkbCustomTestGeneratorNestedTypes";
	DAT_14656c648 = "!hkbCustomTestGeneratorNestedTypes";
	DAT_14656c650 = finishLoadedObjecthkbCustomTestGeneratorNestedTypes_f;
	DAT_14656c658 = cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes_f;
	DAT_14656c660 = pType;
	DAT_14656c668 = 0x590;
}
}   // namespace f4m_142b04490

// @f4 0x142b044e0
// `dynamic initializer for 'hkbCustomTestGeneratorSimpleTypesClass''   hkbcustomtestgeneratorreflection.cpp:2419
namespace f4m_142b044f0 {
extern unsigned char hkbCustomTestGeneratorSimpleTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorSimpleTypes_Default[];
extern unsigned char hkbCustomTestGeneratorHiddenTypesClass_f[];
extern unsigned char hkbCustomTestGeneratorSimpleTypesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbCustomTestGeneratorSimpleTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorSimpleTypesClass_f, "hkbCustomTestGeneratorSimpleTypes", hkbCustomTestGeneratorHiddenTypesClass_f, 256, 0, 0, 0, 0, hkbCustomTestGeneratorSimpleTypesClass_Members, 29, hkbCustomTestGeneratorSimpleTypes_Default, 0, 0, 0);
}
}   // namespace f4m_142b044f0

// @f4 0x142b04550
// `dynamic initializer for 'hkbCustomTestGeneratorSimpleTypesTypeInfo''   hkbcustomtestgeneratorreflection.cpp:2461
namespace f4m_142b04560 {
extern const void* hkbCustomTestGeneratorSimpleTypesTypeInfo_f;
extern const void* DAT_14656c748;
extern void (*DAT_14656c750)();
extern void (*DAT_14656c758)();
extern void* DAT_14656c760;
extern unsigned __int64 DAT_14656c768;
extern char DAT_142e6d5c0[];
extern char DAT_142e6d5e8[];
void* getVtablehkbCustomTestGeneratorSimpleTypes();
void finishLoadedObjecthkbCustomTestGeneratorSimpleTypes_f();
void cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes_f();

void init_hkbCustomTestGeneratorSimpleTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorSimpleTypes();
	hkbCustomTestGeneratorSimpleTypesTypeInfo_f = DAT_142e6d5c0;
	DAT_14656c748 = DAT_142e6d5e8;
	DAT_14656c750 = finishLoadedObjecthkbCustomTestGeneratorSimpleTypes_f;
	DAT_14656c758 = cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes_f;
	DAT_14656c760 = pResult;
	DAT_14656c768 = 0x100;
}
}   // namespace f4m_142b04560

// @f4 0x142b045b0
// `dynamic initializer for 'hkbCustomTestGeneratorTypeInfo''   hkbcustomtestgeneratorreflection.cpp:142
namespace f4m_142b045c0 {
extern const char* hkbCustomTestGeneratorTypeInfo_f;
extern const char* DAT_14656c3c8;
extern void* DAT_14656c3d0;
extern void* DAT_14656c3d8;
extern void* DAT_14656c3e0;
extern unsigned __int64 DAT_14656c3e8;
void* getVtablehkbCustomTestGenerator_f();
void finishLoadedObjecthkbCustomTestGenerator_f(void* apObject);
void cleanupLoadedObjecthkbCustomTestGenerator_f(void* apObject);

void init_hkbCustomTestGeneratorTypeInfo()
{
	void* pType = getVtablehkbCustomTestGenerator_f();
	hkbCustomTestGeneratorTypeInfo_f = "hkbCustomTestGenerator";
	DAT_14656c3c8 = "!hkbCustomTestGenerator";
	DAT_14656c3d0 = finishLoadedObjecthkbCustomTestGenerator_f;
	DAT_14656c3d8 = cleanupLoadedObjecthkbCustomTestGenerator_f;
	DAT_14656c3e0 = pType;
	DAT_14656c3e8 = 0x690;
}
}   // namespace f4m_142b045c0
