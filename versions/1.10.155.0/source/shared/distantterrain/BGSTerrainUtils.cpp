#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407caa90
// BGSTerrainUtils::BuildMeshTemporaryFileName   bgsterrainutils.cpp:174
namespace f4m_1407caaa0 {
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);

int BGSTerrainUtils_BuildMeshTemporaryFileName(char* buffer, uint32_t size, const char* name,
                  int16_t a4, int16_t a5, int a6)
{
    return BSsprintf(buffer, size,
        "Data\\Meshes\\Terrain\\Scratch\\%s.TMP.%u.%i,%i.HEM",
        name, a6, a4, a5);
}
}   // namespace f4m_1407caaa0

// @f4 0x1407caad0
// BGSTerrainUtils::BuildMeshFileName   bgsterrainutils.cpp:180
namespace f4m_1407caae0 {
int BSsprintf(char* buffer, uint64_t bufferSize, const char* format, ...);

int BGSTerrainUtils_BuildMeshFileName(char* buffer, uint32_t size, const char* name, int16_t first, int16_t second, uint32_t count)
{
    return BSsprintf(buffer, size, "Data\\Meshes\\Terrain\\%s\\%s.%u.%i.%i.BTR", name, name, count, first, second);
}
}   // namespace f4m_1407caae0

// @f4 0x1407cab10
// BGSTerrainUtils::BuildDiffuseTextureFileName   bgsterrainutils.cpp:186
namespace f4m_1407cab20 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainTexturePath_1407cab20(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i.DDS", name, name, lod, x, y); }
}   // namespace f4m_1407cab20

// @f4 0x1407cab50
// BGSTerrainUtils::BuildNormalTextureFileName   bgsterrainutils.cpp:192
namespace f4m_1407cab60 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainNormalMapPath_1407cab60(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i_msn.DDS", name, name, lod, x, y); }
}   // namespace f4m_1407cab60

// @f4 0x1407cab90
// BGSTerrainUtils::GetLandNoiseTextureFileName   bgsterrainutils.cpp:162
namespace f4m_1407caba0 {
// src: reasoned name

extern unsigned char DAT_142d01f70[];

void* BGSTerrainUtils_GetLandNoiseTextureFileName()
{
    return DAT_142d01f70;
}
}   // namespace f4m_1407caba0

// @f4 0x1407caba0
// BGSTerrainUtils::GetLandDetailNormalTextureFileName   bgsterrainutils.cpp:168
namespace f4m_1407cabb0 {
// src: reasoned name

extern unsigned char DAT_142d01f90[];

void* BGSTerrainUtils_GetLandDetailNormalTextureFileName()
{
    return DAT_142d01f90;
}
}   // namespace f4m_1407cabb0

// @f4 0x1407cabb0
// BGSTerrainUtils::QObjectDetailLevelForDimension   bgsterrainutils.cpp:332
namespace f4m_1407cabc0 {
uint32_t BGSTerrainUtils_QObjectDetailLevelForDimension(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    if (!(value1 == 4)) {
        if (!(value1 == 8)) {
            if (!(value1 == 16)) {
                return (value1 != 0x20) ? 0 : 3;
            }
            return 2;
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407cabc0

// @f4 0x1407cabf0
// BGSTerrainUtils::BuildLocalTerrainMeshFileName   bgsterrainutils.cpp:204
namespace f4m_1407cac00 {
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

extern const char DAT_142d020a0[];

void BGSTerrainUtils_BuildLocalTerrainMeshFileName(char* buffer, uint32_t bufferSize, const char* name, int16_t first, int16_t second)
{
    FormatTextBuffer(buffer, bufferSize, DAT_142d020a0, name, name, first, second);
}
}   // namespace f4m_1407cac00

// @f4 0x1407cac30
// BGSTerrainUtils::BuildObjectMeshFileName   bgsterrainutils.cpp:198
namespace f4m_1407cac40 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

int BGSTerrainUtils_BuildObjectMeshFileName(char* buffer, uint32_t size, const char* worldName, int16_t x, int16_t y, uint32_t level)
{
    return FormatTextBuffer(buffer, size, "Data\\Meshes\\Terrain\\%s\\Objects\\%s.%u.%i.%i.BTO", worldName, worldName, level, x, y);
}
}   // namespace f4m_1407cac40

// @f4 0x1407cac70
// BGSTerrainUtils::BuildObjectDiffuseTextureAtlasFileName   bgsterrainutils.cpp:210
namespace f4m_1407cac80 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD texture path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects.DDS"
int BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects.DDS", worldSpace, worldSpace);
}
}   // namespace f4m_1407cac80

// @f4 0x1407caca0
// BGSTerrainUtils::BuildObjectNormalTextureAtlasFileName   bgsterrainutils.cpp:216
namespace f4m_1407cacb0 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD normal map path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects_n.DDS"
int BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_n.DDS", worldSpace, worldSpace);
}
}   // namespace f4m_1407cacb0

// @f4 0x1407cacd0
// BGSTerrainUtils::BuildObjectSpecTextureAtlasFileName   bgsterrainutils.cpp:222
namespace f4m_1407cace0 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD specular map path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects_s.DDS"
int BGSTerrainUtils_BuildObjectSpecTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_s.DDS", worldSpace, worldSpace);
}
}   // namespace f4m_1407cace0

// @f4 0x1407cad00
// BGSTerrainUtils::BuildTreeMeshFileName   bgsterrainutils.cpp:258
namespace f4m_1407cad10 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainTreePath_1407cad10(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.%u.%i.%i.BTT", name, name, lod, x, y); }
}   // namespace f4m_1407cad10

// @f4 0x1407cad40
// BGSTerrainUtils::BuildTreeTextureFileName   bgsterrainutils.cpp:270
namespace f4m_1407cad50 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the tree LOD texture path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Trees\%sTreeLOD.DDS"
int BGSTerrainUtils_BuildTreeTextureFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Trees\\%sTreeLOD.DDS", worldSpace, worldSpace);
}
}   // namespace f4m_1407cad50

// @f4 0x1407cad70
// BGSTerrainUtils::BuildTreeTypeListFileName   bgsterrainutils.cpp:264
namespace f4m_1407cad80 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the tree list path of a worldspace.  src: STRING "Data\Meshes\Terrain\%s\Trees\%s.LST"
int BGSTerrainUtils_BuildTreeTypeListFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.LST", worldSpace, worldSpace);
}
}   // namespace f4m_1407cad80

// @f4 0x1407cada0
// BGSTerrainUtils::BuildDiffuseSourceTextureFileName   bgsterrainutils.cpp:228
namespace f4m_1407cadb0 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainSourceTexturePath_1407cadb0(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i.tga", name, name, lod, x, y); }
}   // namespace f4m_1407cadb0

// @f4 0x1407cade0
// BGSTerrainUtils::BuildNormalSourceTextureFileName   bgsterrainutils.cpp:234
namespace f4m_1407cadf0 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainSourceNormalMapPath_1407cadf0(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i_msn.tga", name, name, lod, x, y); }
}   // namespace f4m_1407cadf0

// @f4 0x1407cae20
// BGSTerrainUtils::BuildObjectDiffuseSourceTextureAtlasFileName   bgsterrainutils.cpp:240
namespace f4m_1407cae30 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source texture path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects.tga"
int BGSTerrainUtils_BuildObjectDiffuseSourceTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects.tga", worldSpace, worldSpace);
}
}   // namespace f4m_1407cae30

// @f4 0x1407cae50
// BGSTerrainUtils::BuildObjectNormalSourceTextureAtlasFileName   bgsterrainutils.cpp:246
namespace f4m_1407cae60 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source normal map path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects_n.tga"
int BGSTerrainUtils_BuildObjectNormalSourceTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_n.tga", worldSpace, worldSpace);
}
}   // namespace f4m_1407cae60

// @f4 0x1407cae80
// BGSTerrainUtils::BuildObjectSpecSourceTextureAtlasFileName   bgsterrainutils.cpp:252
namespace f4m_1407cae90 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source specular map path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects_s.tga"
int BGSTerrainUtils_BuildObjectSpecSourceTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_s.tga", worldSpace, worldSpace);
}
}   // namespace f4m_1407cae90

// @f4 0x1407caeb0
// BGSTerrainUtils::BuildVisDataFileName   bgsterrainutils.cpp:327
namespace f4m_1407caec0 {
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

extern const char DAT_142d02350[];

void BGSTerrainUtils_BuildVisDataFileName(char* buffer, uint32_t bufferSize, const char* name, int16_t first, int16_t second)
{
    FormatTextBuffer(buffer, bufferSize, DAT_142d02350, name, name, first, second);
}
}   // namespace f4m_1407caec0

// @f4 0x1407cb040
// <lambda_9851a495cfb7911634365fcba5b24032>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407cb050 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9851a495_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407cb050

// @f4 0x1407cb110
// <lambda_69bb7b41ce7caa930ed120f194a4ae7d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407cb120 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_69bb7b41_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407cb120

// @f4 0x1407cb130
// <lambda_69bb7b41ce7caa930ed120f194a4ae7d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407cb140 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_69bb7b41(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407cb140

// @f4 0x1407cb160
// BSTIOStream::TIStream<BSIOStreamTraits>::operator>>   bstiostream.h:73
namespace f4m_1407cb170 {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_op_shift_right(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Read(auiArg0 + 8, auiArg1, 2);
	return auiArg0;
}
}   // namespace f4m_1407cb170

// @f4 0x142a67d10
// `dynamic initializer for 'BGSTerrainUtils::LandMutex''   bgsterrainutils.cpp:23
namespace f4m_142a67d20 {
extern unsigned char BGSTerrainUtils_LandMutex[];
extern unsigned char destroy_LandMutex[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_LandMutex()
{
    InitializeCriticalSection(&BGSTerrainUtils_LandMutex);
    atexit_f((void (*)())&destroy_LandMutex);
}
}   // namespace f4m_142a67d20

// @f4 0x142a67d70
// `anonymous namespace'::`dynamic initializer for 'ToggleRefExtraName''   bgsterrainutils.cpp:530
namespace f4m_142a67d80 {
struct BSFixedString;
extern BSFixedString DAT_145a545a0;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_ToggleRefExtraName();
int atexit_f(void (*function)());

// Builds the global "ToggleRefID" string and schedules its release.  src: STRING "ToggleRefID"
int init_ToggleRefExtraName()
{
    BSFixedString_ctor(&DAT_145a545a0, "ToggleRefID");
    return atexit_f(destroy_ToggleRefExtraName);
}
}   // namespace f4m_142a67d80

// @f4 0x142bbf1d0
// `dynamic atexit destructor for 'BGSTerrainUtils::LandMutex''
namespace f4m_142bbf1e0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BGSTerrainUtils_LandMutex;

void destroy_LandMutex_2()
{
    DeleteCriticalSection(&BGSTerrainUtils_LandMutex);
}
}   // namespace f4m_142bbf1e0

// @f4 0x142bbf210
// `anonymous namespace'::`dynamic atexit destructor for 'ToggleRefExtraName''
namespace f4m_142bbf220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a545a0;
void BSFixedString_dtor(void *object);

void destroy_ToggleRefExtraName() { BSFixedString_dtor(&DAT_145a545a0); }
}   // namespace f4m_142bbf220
