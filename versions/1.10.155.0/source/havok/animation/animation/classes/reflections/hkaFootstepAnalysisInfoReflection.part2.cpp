#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12b60
// finishLoadedObjecthkaFootstepAnalysisInfo   hkafootstepanalysisinforeflection.cpp:81
namespace f4m_141e12b70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaFootstepAnalysisInfo_ctor(void* apThis);

void finishLoadedObjecthkaFootstepAnalysisInfo_f(void* apThis)
{
	if (apThis)
		hkaFootstepAnalysisInfo_ctor(apThis);
}
}   // namespace f4m_141e12b70

// @f4 0x141e12b80
// cleanupLoadedObjecthkaFootstepAnalysisInfo   hkafootstepanalysisinforeflection.cpp:87
namespace f4m_141e12b90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaFootstepAnalysisInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12b90

// @f4 0x141e12b90
// getVtablehkaFootstepAnalysisInfo   hkafootstepanalysisinforeflection.cpp:91
namespace f4m_141e12ba0 {
// src: PC_PDB_2019 0x141e12ba0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkaFootstepAnalysisInfo
{
public:
    hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0xc8];
};

const void* getVtablehkaFootstepAnalysisInfo()
{
    hkaFootstepAnalysisInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141e12ba0

// @f4 0x141e12bc0
// finishLoadedObjecthkaFootstepAnalysisInfoContainer   hkafootstepanalysisinforeflection.cpp:149
namespace f4m_141e12bd0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98830;

void finishLoadedObjecthkaFootstepAnalysisInfoContainer_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98830;
    }
}
}   // namespace f4m_141e12bd0

// @f4 0x141e12be0
// cleanupLoadedObjecthkaFootstepAnalysisInfoContainer   hkafootstepanalysisinforeflection.cpp:155
namespace f4m_141e12bf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12bf0

// @f4 0x141e12bf0
// getVtablehkaFootstepAnalysisInfoContainer   hkafootstepanalysisinforeflection.cpp:159
namespace f4m_141e12c00 {
extern unsigned char DAT_142e98830[];

void* getVtablehkaFootstepAnalysisInfoContainer_f()
{
    return DAT_142e98830;
}
}   // namespace f4m_141e12c00

// @f4 0x142b13f70
// `dynamic initializer for 'hkaFootstepAnalysisInfoClass''   hkafootstepanalysisinforeflection.cpp:71
namespace f4m_142b13f80 {
extern unsigned char hkaFootstepAnalysisInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaFootstepAnalysisInfoClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaFootstepAnalysisInfoClass()
{
    hkClass_ctor(hkaFootstepAnalysisInfoClass_f, "hkaFootstepAnalysisInfo", hkReferencedObjectClass_f, 208, 0, 0, 0, 0, hkaFootstepAnalysisInfoClass_Members, 14, 0, 0, 0, 1);
}
}   // namespace f4m_142b13f80

// @f4 0x142b13fe0
// `dynamic initializer for 'hkaFootstepAnalysisInfoContainerClass''   hkafootstepanalysisinforeflection.cpp:139
namespace f4m_142b13ff0 {
extern unsigned char hkaFootstepAnalysisInfoContainerClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaFootstepAnalysisInfoContainerClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaFootstepAnalysisInfoContainerClass()
{
    hkClass_ctor(hkaFootstepAnalysisInfoContainerClass_f, "hkaFootstepAnalysisInfoContainer", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkaFootstepAnalysisInfoContainerClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b13ff0

// @f4 0x142b14050
// `dynamic initializer for 'hkaFootstepAnalysisInfoContainerTypeInfo''   hkafootstepanalysisinforeflection.cpp:181
namespace f4m_142b14060 {
extern const char* hkaFootstepAnalysisInfoContainerTypeInfo_f;
extern const char* DAT_146576e58;
extern void* DAT_146576e60;
extern void* DAT_146576e68;
extern void* DAT_146576e70;
extern unsigned __int64 DAT_146576e78;
void* getVtablehkaFootstepAnalysisInfoContainer_f();
void finishLoadedObjecthkaFootstepAnalysisInfoContainer_f(void* apObject);
void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer_f(void* apObject);

void init_hkaFootstepAnalysisInfoContainerTypeInfo()
{
	void* pType = getVtablehkaFootstepAnalysisInfoContainer_f();
	hkaFootstepAnalysisInfoContainerTypeInfo_f = "hkaFootstepAnalysisInfoContainer";
	DAT_146576e58 = "!hkaFootstepAnalysisInfoContainer";
	DAT_146576e60 = finishLoadedObjecthkaFootstepAnalysisInfoContainer_f;
	DAT_146576e68 = cleanupLoadedObjecthkaFootstepAnalysisInfoContainer_f;
	DAT_146576e70 = pType;
	DAT_146576e78 = 0x20;
}
}   // namespace f4m_142b14060

// @f4 0x142b140b0
// `dynamic initializer for 'hkaFootstepAnalysisInfoTypeInfo''   hkafootstepanalysisinforeflection.cpp:113
namespace f4m_142b140c0 {
extern const void* hkaFootstepAnalysisInfoTypeInfo_f;
extern const void* DAT_146576dd8;
extern void (*DAT_146576de0)();
extern void (*DAT_146576de8)();
extern void* DAT_146576df0;
extern unsigned __int64 DAT_146576df8;
extern char DAT_142e98850[];
extern char DAT_142e98868[];
void* getVtablehkaFootstepAnalysisInfo_f();
void finishLoadedObjecthkaFootstepAnalysisInfo_f();
void cleanupLoadedObjecthkaFootstepAnalysisInfo_f();

void init_hkaFootstepAnalysisInfoTypeInfo()
{
	void* pResult = getVtablehkaFootstepAnalysisInfo_f();
	hkaFootstepAnalysisInfoTypeInfo_f = DAT_142e98850;
	DAT_146576dd8 = DAT_142e98868;
	DAT_146576de0 = finishLoadedObjecthkaFootstepAnalysisInfo_f;
	DAT_146576de8 = cleanupLoadedObjecthkaFootstepAnalysisInfo_f;
	DAT_146576df0 = pResult;
	DAT_146576df8 = 0xd0;
}
}   // namespace f4m_142b140c0
