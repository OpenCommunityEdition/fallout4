#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <xmemory>
#include <memory>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1406a1f50
// ActorValueOwner::GetIsPlayerOwner   actorvalueowner.cpp:43
namespace f4m_1406a1f60 {
class ActorValueOwner;

bool ActorValueOwner_GetIsPlayerOwner(const ActorValueOwner*)
{
    return false;
}
}   // namespace f4m_1406a1f60

// @f4 0x1406a1f60
// ActorValueOwner::GetClampedActorValue   actorvalueowner.cpp:33
namespace f4m_1406a1f70 {
struct FUN_1406a1f70_Target;
void ActorValueInfo_ClampActorValue(FUN_1406a1f70_Target* target, float value);

// Reasoned: passes this object's value (virtual at 0x08) to the target.
class FUN_1406a1f70_Object
{
public:
    virtual void  Unk000();
    virtual float GetValue(); // 0x08

    void ActorValueOwner_GetClampedActorValue(FUN_1406a1f70_Target* target);
};

void FUN_1406a1f70_Object::ActorValueOwner_GetClampedActorValue(FUN_1406a1f70_Target* target)
{
    ActorValueInfo_ClampActorValue(target, GetValue());
}
}   // namespace f4m_1406a1f70

// @f4 0x1406a1fa0
// <lambda_1252c71728b27b68685017cabeb4a509>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a1fb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1252c717_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a1fb0

// @f4 0x1406a2030
// <lambda_eed14540b74468447b5b8bb8a9042897>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a2040 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_eed14540_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406a2040

// @f4 0x1406a2050
// <lambda_eed14540b74468447b5b8bb8a9042897>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406a2060 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_eed14540(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a2060

// @f4 0x142a55a50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a55a60 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a55a60

// @f4 0x142bb8140
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb8150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bb8150
