#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x14038d670
// BGSKeyword::SetFormEditorID   bgskeyword.h:165
namespace f4m_14038d680 {
// Sets the keyword's editor ID from a text: always succeeds.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h; constructor and destructor bound by the f4decomp symbol map
class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);   // assigns another fixed string

    void* data;
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSKeyword); formEditorID after CommonLibF4 TESForms.h
class BGSKeyword : public TESForm
{
public:
    bool BGSKeyword_SetFormEditorID(const char* editorID);   // SetFormEditorID

    BSFixedString formEditorID;   // 020
};

bool BGSKeyword::BGSKeyword_SetFormEditorID(const char* editorID)
{
    formEditorID.BSFixedString_op_assign(BSFixedString(editorID));
    return true;
}
}   // namespace f4m_14038d680
