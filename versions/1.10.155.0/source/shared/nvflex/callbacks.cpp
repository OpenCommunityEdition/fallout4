#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140255100
// <lambda_7cdf9bbe4f8f67d420e150ee62fc1e8a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140255110 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7cdf9bbe_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140255110

// @f4 0x140255180
// <lambda_db680ba2ddd7bd49b1bb6aa947114106>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140255190 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_db680ba2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140255190

// @f4 0x140255210
// <lambda_5ebbf27c37cbebe22ec8581112e0e9bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140255220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ebbf27c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140255220

// @f4 0x140255260
// <lambda_5ebbf27c37cbebe22ec8581112e0e9bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140255270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ebbf27c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140255270

// @f4 0x1402552e0
// <lambda_5bb5c81b59b82d2730188827ebbf99ac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402552f0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_5bb5c81b_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402552f0

// @f4 0x140255300
// <lambda_5bb5c81b59b82d2730188827ebbf99ac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140255310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5bb5c81b(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140255310

// @f4 0x1429bd150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bd160 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bd160

// @f4 0x1429bd160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bd170 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bd170

// @f4 0x1429bd170
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bd180 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bd180

// @f4 0x1429bd180
// NVFlex::`dynamic initializer for 'default_collisionDistance''   defaults.h:22
namespace f4m_1429bd190 {
extern float default_radius_f;
extern float DAT_142c4b1a0;
extern float default_collisionDistance_f;

void NVFlex_init_default_collisionDistance()
{
	default_collisionDistance_f = DAT_142c4b1a0 * default_radius_f;
}
}   // namespace f4m_1429bd190

// @f4 0x1429bd1a0
// NVFlex::`dynamic initializer for 'default_gravity''   defaults.h:37
namespace f4m_1429bd1b0 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c20;
extern float default_gravity_f;

void NVFlex_init_default_gravity()
{
	default_gravity_f = DAT_142c66c20 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd1b0

// @f4 0x1429bd1c0
// NVFlex::`dynamic initializer for 'default_maxSpeed''   defaults.h:28
namespace f4m_1429bd1d0 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c1c;
extern float default_maxSpeed_f;

void NVFlex_init_default_maxSpeed()
{
	default_maxSpeed_f = DAT_142c66c1c * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd1d0

// @f4 0x1429bd1e0
// NVFlex::`dynamic initializer for 'default_radius''   defaults.h:20
namespace f4m_1429bd1f0 {
extern float fHk2BSScaleSC;
extern float DAT_142c54428;
extern float default_radius_f;

void NVFlex_init_default_radius()
{
	default_radius_f = DAT_142c54428 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd1f0

// @f4 0x1429bd200
// NVFlex::`dynamic initializer for 'default_sleepThreshold''   defaults.h:32
namespace f4m_1429bd210 {
extern float default_radius_f;
extern float DAT_142c56178;
extern float default_sleepThreshold_f;

void NVFlex_init_default_sleepThreshold()
{
	default_sleepThreshold_f = DAT_142c56178 * default_radius_f;
}
}   // namespace f4m_1429bd210

// @f4 0x1429bd220
// NVFlex::`dynamic initializer for 'default_solidRestDistance''   defaults.h:33
namespace f4m_1429bd230 {
extern float default_radius_f;
extern float default_solidRestDistance_f;

void NVFlex_init_default_solidRestDistance()
{
    default_solidRestDistance_f = default_radius_f;
}
}   // namespace f4m_1429bd230

// @f4 0x1429bd240
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bd250 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429bd250

// @f4 0x1429bd260
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bd270 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e1084;
extern "C" float DAT_1458e1088;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e1084 = v;
    DAT_1458e1088 = v;
}
}   // namespace f4m_1429bd270

// @f4 0x1429bd290
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bd2a0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e1074;
extern "C" float DAT_1458e1078;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e1074 = v;
    DAT_1458e1078 = v;
}
}   // namespace f4m_1429bd2a0

// @f4 0x142b60b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b60b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b60b90

// @f4 0x142b60b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b60ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b60ba0
