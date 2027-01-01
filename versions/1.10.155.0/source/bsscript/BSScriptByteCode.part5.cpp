#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"

// @f4 0x142c07b50
// `dynamic atexit destructor for 'BSScript::ByteCode::Argument::NoneArgument''
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_142c07b60 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// A value with its kind; three of the kinds keep a string.
#pragma pack(push, 4)
struct TypedValue
{
    enum { Kind_String1 = 1, Kind_String2 = 2, Kind_String8 = 8 };

    ~TypedValue()
    {
        switch (kind)
        {
        case Kind_String1:
        case Kind_String2:
        case Kind_String8:
            AsString().~BSFixedString();
            break;
        }
    }

    uint32_t kind;
    uint64_t data;

    BSFixedString& AsString() { return *reinterpret_cast<BSFixedString*>(&data); }
};
#pragma pack(pop)
extern TypedValue ByteCode_Argument_NoneArgument;

// Exit-time destructor of the global value.
void destroy_NoneArgument()
{
    ByteCode_Argument_NoneArgument.~TypedValue();
}
}   // namespace f4m_142c07b60
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
