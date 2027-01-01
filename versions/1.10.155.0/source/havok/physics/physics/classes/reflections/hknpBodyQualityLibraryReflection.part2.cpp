#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e037f0
// finishLoadedObjecthknpBodyQualityLibrary   hknpbodyqualitylibraryreflection.cpp:72
namespace f4m_141e03800 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpBodyQualityLibrary_ctor(void* apThis);

void finishLoadedObjecthknpBodyQualityLibrary_f(void* apThis)
{
	if (apThis)
		hknpBodyQualityLibrary_ctor(apThis);
}
}   // namespace f4m_141e03800

// @f4 0x141e03810
// cleanupLoadedObjecthknpBodyQualityLibrary   hknpbodyqualitylibraryreflection.cpp:78
namespace f4m_141e03820 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpBodyQualityLibrary_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03820

// @f4 0x141e03820
// getVtablehknpBodyQualityLibrary   hknpbodyqualitylibraryreflection.cpp:82
namespace f4m_141e03830 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x218];
};

void hknpBodyQualityLibrary_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpBodyQualityLibrary_f()
{
    Result result;
    hknpBodyQualityLibrary_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e03830

// @f4 0x142b0f5b0
// `dynamic initializer for 'hknpBodyQualityLibraryClass''   hknpbodyqualitylibraryreflection.cpp:62
namespace f4m_142b0f5c0 {
extern unsigned char hknpBodyQualityLibrary_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpBodyQualityLibraryClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpBodyQualityLibraryClass()
{
    hkClass_ctor(hknpBodyQualityLibraryClass_f, "hknpBodyQualityLibrary", hkReferencedObjectClass_f, 544, 0, 0, 0, 0, hknpBodyQualityLibrary_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f5c0

// @f4 0x142b0f620
// `dynamic initializer for 'hknpBodyQualityLibraryTypeInfo''   hknpbodyqualitylibraryreflection.cpp:104
namespace f4m_142b0f630 {
extern "C" {
void* getVtablehknpBodyQualityLibrary_f();
extern const char* hknpBodyQualityLibraryTypeInfo_f;
extern const char* DAT_146573c08;
extern void* DAT_146573c10;
extern void* DAT_146573c18;
extern void* DAT_146573c20;
extern unsigned __int64 DAT_146573c28;
extern char finishLoadedObjecthknpBodyQualityLibrary_2;
extern char cleanupLoadedObjecthknpBodyQualityLibrary_2;
}

// Registers the hknpBodyQualityLibrary singleton descriptor.
// src: STRING "hknpBodyQualityLibrary"
void RegisterHknpBodyQualityLibrary()
{
    void* quality = getVtablehknpBodyQualityLibrary_f();
    hknpBodyQualityLibraryTypeInfo_f = "hknpBodyQualityLibrary";
    DAT_146573c28 = 0x220;
    DAT_146573c08 = "!hknpBodyQualityLibrary";
    DAT_146573c10 = &finishLoadedObjecthknpBodyQualityLibrary_2;
    DAT_146573c18 = &cleanupLoadedObjecthknpBodyQualityLibrary_2;
    DAT_146573c20 = quality;
}
}   // namespace f4m_142b0f630
