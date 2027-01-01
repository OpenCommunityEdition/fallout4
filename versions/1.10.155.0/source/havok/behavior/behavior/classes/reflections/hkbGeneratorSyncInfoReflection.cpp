#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6030
// cleanupLoadedObjecthkbGeneratorSyncInfoSyncPoint   hkbgeneratorsyncinforeflection.cpp:69
namespace f4m_141de6040 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfoSyncPoint_f() {
}
}   // namespace f4m_141de6040

// @f4 0x141de6040
// finishLoadedObjecthkbGeneratorSyncInfoActiveInterval   hkbgeneratorsyncinforeflection.cpp:115
namespace f4m_141de6050 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbGeneratorSyncInfoActiveInterval_f() {
}
}   // namespace f4m_141de6050

// @f4 0x141de6050
// cleanupLoadedObjecthkbGeneratorSyncInfoActiveInterval   hkbgeneratorsyncinforeflection.cpp:121
namespace f4m_141de6060 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfoActiveInterval_f() {
}
}   // namespace f4m_141de6060

// @f4 0x141de6060
// finishLoadedObjecthkbGeneratorSyncInfo   hkbgeneratorsyncinforeflection.cpp:175
namespace f4m_141de6070 {
void hkbGeneratorSyncInfo_ctor(void* object);

void finishLoadedObjecthkbGeneratorSyncInfo_f(void* object)
{
    if (object != 0)
        hkbGeneratorSyncInfo_ctor(object);
}
}   // namespace f4m_141de6070

// @f4 0x141de6080
// cleanupLoadedObjecthkbGeneratorSyncInfo   hkbgeneratorsyncinforeflection.cpp:181
namespace f4m_141de6090 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfo_f() {
}
}   // namespace f4m_141de6090

// @f4 0x141de6090
// finishLoadedObjecthkbReferencedGeneratorSyncInfo   hkbgeneratorsyncinforeflection.cpp:229
namespace f4m_141de60a0 {
void hkbReferencedGeneratorSyncInfo_ctor(void* object);

void finishLoadedObjecthkbReferencedGeneratorSyncInfo_f(void* object)
{
    if (object != 0)
        hkbReferencedGeneratorSyncInfo_ctor(object);
}
}   // namespace f4m_141de60a0

// @f4 0x141de60b0
// cleanupLoadedObjecthkbReferencedGeneratorSyncInfo   hkbgeneratorsyncinforeflection.cpp:235
namespace f4m_141de60c0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbReferencedGeneratorSyncInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de60c0

// @f4 0x141de60c0
// getVtablehkbReferencedGeneratorSyncInfo   hkbgeneratorsyncinforeflection.cpp:239
namespace f4m_141de60d0 {
// src: REASONED 0x141de60d0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbReferencedGeneratorSyncInfo
{
public:
	hkbReferencedGeneratorSyncInfo(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbReferencedGeneratorSyncInfo()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbReferencedGeneratorSyncInfo obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de60d0

// @f4 0x142afe840
// `dynamic initializer for 'hkbGeneratorSyncInfoActiveIntervalClass''   hkbgeneratorsyncinforeflection.cpp:105
namespace f4m_142afe850 {
extern unsigned char hkbGeneratorSyncInfo_ActiveIntervalClass_Members[];
extern unsigned char hkbGeneratorSyncInfoActiveIntervalClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorSyncInfoActiveIntervalClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoActiveIntervalClass_f, "hkbGeneratorSyncInfoActiveInterval", 0, 20, 0, 0, 0, 0, hkbGeneratorSyncInfo_ActiveIntervalClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afe850

// @f4 0x142afe8a0
// `dynamic initializer for 'hkbGeneratorSyncInfoClass''   hkbgeneratorsyncinforeflection.cpp:165
namespace f4m_142afe8b0 {
extern unsigned char hkbGeneratorSyncInfoClass_Members[];
extern unsigned char hkbGeneratorSyncInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbGeneratorSyncInfoClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoClass_f, "hkbGeneratorSyncInfo", 0, 168, 0, 0, 0, 0, hkbGeneratorSyncInfoClass_Members, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142afe8b0

// @f4 0x142afe910
// `dynamic initializer for 'hkbGeneratorSyncInfoSyncPointClass''   hkbgeneratorsyncinforeflection.cpp:59
namespace f4m_142afe920 {
extern const char hkbGeneratorSyncInfo_SyncPointClass_Members[];
extern unsigned char hkbGeneratorSyncInfoSyncPointClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorSyncInfoSyncPointClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoSyncPointClass_f, "hkbGeneratorSyncInfoSyncPoint", 0, 8, 0, 0, 0, 0, hkbGeneratorSyncInfo_SyncPointClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afe920

// @f4 0x142afe970
// `dynamic initializer for 'hkbReferencedGeneratorSyncInfoClass''   hkbgeneratorsyncinforeflection.cpp:219
namespace f4m_142afe980 {
class hkClassMember;

class hkClass
{
public:
    void hkClass_ctor(const char* name, const hkClass* parent, int objectSize, const void* interfaces,
                       int interfaceCount, const void* enums, int enumCount, const hkClassMember* members,
                       int memberCount, const void* defaults, const void* attributes, uint32_t flags,
                       uint32_t version);
};

extern hkClass hkbReferencedGeneratorSyncInfoClass_f;
extern hkClass hkReferencedObjectClass_f;
extern const hkClassMember hkbReferencedGeneratorSyncInfoClass_Members[];

// Static initializer: builds the reflection class for hkbReferencedGeneratorSyncInfo.
void init_hkbReferencedGeneratorSyncInfoClass()
{
    hkbReferencedGeneratorSyncInfoClass_f.hkClass_ctor("hkbReferencedGeneratorSyncInfo", &hkReferencedObjectClass_f, 0xb8, 0, 0, 0, 0,
                                hkbReferencedGeneratorSyncInfoClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afe980

// @f4 0x142afe9e0
// `dynamic initializer for 'hkbReferencedGeneratorSyncInfoTypeInfo''   hkbgeneratorsyncinforeflection.cpp:261
namespace f4m_142afe9f0 {
extern const char* hkbReferencedGeneratorSyncInfoTypeInfo_f;
extern const char* DAT_146568b38;
extern void* DAT_146568b40;
extern void* DAT_146568b48;
extern void* DAT_146568b50;
extern unsigned __int64 DAT_146568b58;
void* getVtablehkbReferencedGeneratorSyncInfo_f();
void finishLoadedObjecthkbReferencedGeneratorSyncInfo_f(void* apObject);
void cleanupLoadedObjecthkbReferencedGeneratorSyncInfo_f(void* apObject);

void init_hkbReferencedGeneratorSyncInfoTypeInfo()
{
	void* pType = getVtablehkbReferencedGeneratorSyncInfo_f();
	hkbReferencedGeneratorSyncInfoTypeInfo_f = "hkbReferencedGeneratorSyncInfo";
	DAT_146568b38 = "!hkbReferencedGeneratorSyncInfo";
	DAT_146568b40 = finishLoadedObjecthkbReferencedGeneratorSyncInfo_f;
	DAT_146568b48 = cleanupLoadedObjecthkbReferencedGeneratorSyncInfo_f;
	DAT_146568b50 = pType;
	DAT_146568b58 = 0xb8;
}
}   // namespace f4m_142afe9f0
