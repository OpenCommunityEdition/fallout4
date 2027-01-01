#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409f9ff0
// SetCustomMapMarkerCommand::Init   setcustommapmarkercommand.cpp:43
namespace f4m_1409fa000 {
namespace Json {

// A JSON value: array element access and conversions.
class Value {
public:
    Value& Json_Value_op_at(uint32_t index);
    bool Json_Value_asBool() const;
    float Json_Value_asFloat() const;
    uint32_t Json_Value_size() const;
};

}  // namespace Json

// Places a custom map marker: two coordinates and an optional flag.  src: RTTI (class name)
struct SetCustomMapMarkerCommand {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float x;
    float y;
    bool unk30;

    void SetCustomMapMarkerCommand_Init(Json::Value& arguments);
};

// Reads the command's arguments from a JSON array.
void SetCustomMapMarkerCommand::SetCustomMapMarkerCommand_Init(Json::Value& arguments)
{
    x = arguments.Json_Value_op_at(0).Json_Value_asFloat();
    y = arguments.Json_Value_op_at(1).Json_Value_asFloat();
    if (arguments.Json_Value_size() >= 3) {
        unk30 = arguments.Json_Value_op_at(2).Json_Value_asBool();
    }
}
}   // namespace f4m_1409fa000

// @f4 0x142a76720
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a76730 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a76730

// @f4 0x142a76730
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a76740 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a76740

// @f4 0x142bc7610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc7620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc7620

// @f4 0x142bc7620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc7630
