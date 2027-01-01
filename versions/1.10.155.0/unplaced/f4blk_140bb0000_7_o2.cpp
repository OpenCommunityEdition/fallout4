#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"


// 1.10.163: 0x140bb7fe4
namespace f4m_140bb7fe4 {
class UIMessage;

// src: RTTI ScopeMenu, primary and secondary interfaces
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    long refCount;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
};

// src: RTTI ScopeMenu
// The two virtual destructors require an adjustment through BSInputEventUser.
class ScopeMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    explicit ScopeMenu(const UIMessage&);
    virtual ~ScopeMenu();
};

// src: PC_PDB_2019 0x140bb6df0
// Establish the virtual tables that reference the secondary destructor thunk.
ScopeMenu::ScopeMenu(const UIMessage&)
{
}
}   // namespace f4m_140bb7fe4
