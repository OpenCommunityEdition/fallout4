#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d111d0
// AppResourceLoaders::InitSDM   appresourceloaders.cpp:38
namespace f4m_140d111e0 {
struct ResourceDatabase {
    unsigned char databaseState[0x108];
    unsigned group;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSMaterialDB { struct DBTraits; }
namespace BSPrecomputedVisibility { namespace BSVisDB { struct DBTraits; }}
namespace BSStaticTriShapeDB { struct DBTraits; }
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits; }}
namespace BSModelDB { struct DBTraits; }
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BGSTerrainVisibilityDataDB { struct DBTraits; }
namespace BSFaceGenDB { namespace TRI { struct DBTraits; }}
namespace BSFaceGenDB { namespace FG { struct DBTraits; }}
namespace BShkbHkxDB { struct DBTraits; }
namespace LipSynchAnimDB { struct DBTraits; }

namespace BSResource {
template<class Traits> struct EntryDB : ResourceDatabase {};
}

struct ResourceManager;
extern ResourceManager* pIOManager;
extern __declspec(thread) unsigned etMemContextS;
extern void IOManager_RegisterResourceDB(ResourceManager*, ResourceDatabase*, unsigned capacity, unsigned category);
extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;
extern BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;
extern BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* DAT_145975e20;
extern BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* DAT_1438ccfd8;
extern BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* DAT_1458d08a8;
extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;
extern BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;
extern BSResource::EntryDB<BGSBtoDB::DBTraits>* DAT_145a077c8;
extern BSResource::EntryDB<BGSBttDB::DBTraits>* DAT_145a1cc18;
extern BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* DAT_145a545b8;
extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;
extern BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* DAT_1459de828;
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;
extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

template<class Traits>
inline void RegisterDatabase(BSResource::EntryDB<Traits>* database, unsigned capacity, unsigned category, unsigned group)
{
    IOManager_RegisterResourceDB(pIOManager, database, capacity, category);
    database->group = group;
}

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    void restore() const { etMemContextS = previous; }
};

void AppResourceLoaders_InitSDM()
{
    MemoryContext context(9);

    RegisterDatabase(DAT_1458d0800, 1024, 1, 1);
    RegisterDatabase(DAT_1458cf070, 8192, 1, 2);
    RegisterDatabase(DAT_145975e20, 64, 2, 3);
    RegisterDatabase(DAT_1438ccfd8, 16384, 2, 3);
    RegisterDatabase(DAT_1458d08a8, 4096, 2, 3);
    RegisterDatabase(DAT_1458cd0a0, 4096, 2, 4);
    RegisterDatabase(DAT_145a40070, 512, 2, 4);
    RegisterDatabase(DAT_145a077c8, 512, 2, 4);
    RegisterDatabase(DAT_145a1cc18, 1024, 2, 4);
    RegisterDatabase(DAT_145a545b8, 64, 4, 4);
    RegisterDatabase(DAT_1458d08a0, 512, 4, 5);
    RegisterDatabase(DAT_1459de828, 512, 4, 5);
    RegisterDatabase(DAT_1438ccfd0, 1024, 4, 5);
    RegisterDatabase(DAT_1458d0790, 2147483647, 3, 6);

    context.restore();
}
}   // namespace f4m_140d111e0

// @f4 0x140d114a0
// AppResourceLoaders::KillSDM   appresourceloaders.cpp:70
namespace f4m_140d114b0 {
// Does nothing (an empty override or callback).
void AppResourceLoaders_KillSDM()
{
}
}   // namespace f4m_140d114b0

// @f4 0x140d11640
// <lambda_09b1da626fc36b368e6a3226b0e84986>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d11650 {
struct Manager_140d11650
{
    char pad000[0x200];
    char registry[0x8];         // 0x200
};

extern Manager_140d11650* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_4(void* registry, void* object, uint32_t id);

// Registers the object under the id with the manager's registry; always returns false.
bool lambda_09b1da62_op_call(const uint32_t* id, void** object)
{
    if (*object)
        BSResource_Streamer_RescheduleEntry_4(DAT_1438ccfd0->registry, *object, *id);
    return false;
}
}   // namespace f4m_140d11650

// @f4 0x140d11750
// <lambda_535005697941cb10fc9968b8e7308681>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d11760 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_53500569_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d11760

// @f4 0x140d11770
// <lambda_535005697941cb10fc9968b8e7308681>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d11780 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_53500569(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d11780

// @f4 0x140d119c0
// <lambda_80639a3cfa13c86a81a9bf6812fdeb93>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d119d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80639a3c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d119d0

// @f4 0x140d11a10
// <lambda_80639a3cfa13c86a81a9bf6812fdeb93>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d11a20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80639a3c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d11a20

// @f4 0x140d11a90
// AppResourceLoaders::Register<BSResource::EntryDB<BGSBtoDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11aa0 {
struct Object
{
    uint8_t unknown000[0x108];
    uint32_t unknown108;
};

extern void* pIOManager;

void IOManager_RegisterResourceDB(void* context, Object* object);

void AppResourceLoaders_Register(Object* object, uint32_t value)
{
    IOManager_RegisterResourceDB(pIOManager, object);
    object->unknown108 = value;
}
}   // namespace f4m_140d11aa0

// @f4 0x140d11ac0
// AppResourceLoaders::Register<BSResource::EntryDB<BGSBtrDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11ad0 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_2(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11ad0

// @f4 0x140d11af0
// AppResourceLoaders::Register<BSResource::EntryDB<BGSBttDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11b00 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_3(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11b00

// @f4 0x140d11b20
// AppResourceLoaders::Register<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11b30 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_4(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11b30

// @f4 0x140d11b50
// AppResourceLoaders::Register<BSResource::EntryDB<BSMaterialDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11b60 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_5(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11b60

// @f4 0x140d11b80
// AppResourceLoaders::Register<BSResource::EntryDB<BSModelDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11b90 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_6(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11b90

// @f4 0x140d11bb0
// AppResourceLoaders::Register<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11bc0 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_7(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11bc0

// @f4 0x140d11be0
// AppResourceLoaders::Register<BSResource::EntryDB<BSTextureDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11bf0 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_8(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11bf0

// @f4 0x140d11c10
// AppResourceLoaders::Register<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11c20 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_9(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11c20

// @f4 0x140d11c40
// AppResourceLoaders::Register<BSResource::EntryDB<BShkbHkxDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11c50 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_10(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11c50

// @f4 0x140d11c70
// AppResourceLoaders::Register<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11c80 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_11(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11c80

// @f4 0x140d11ca0
// AppResourceLoaders::Register<BSResource::EntryDB<LipSynchAnimDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11cb0 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_12(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11cb0

// @f4 0x140d11cd0
// AppResourceLoaders::Register<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11ce0 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_13(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11ce0

// @f4 0x140d11d00
// AppResourceLoaders::Register<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> *>   appresourceloaders.cpp:32
namespace f4m_140d11d10 {
extern void* pIOManager;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_14(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11d10

// @f4 0x142a9e1d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9e1e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9e1e0

// @f4 0x142a9e1e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9e1f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9e1f0

// @f4 0x142a9e200
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9e210 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73a34;
extern float DAT_145a73a38;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73a34 = fBS2HkScaleSC_f;
	DAT_145a73a38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9e210

// @f4 0x142a9e230
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9e240 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73a24;
extern float DAT_145a73a28;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73a24 = fHk2BSScaleSC;
	DAT_145a73a28 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9e240
