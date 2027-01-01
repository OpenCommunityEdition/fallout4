#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"


// 1.10.163: 0x140ba7d3c
namespace f4m_140ba7d3c {
// src: RTTI PowerArmorModMenu base interfaces
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

private:
    // src: reasoned from the reference-counted function handler layout
    int refCount;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
};

// src: PC_PDB_2019 0x140ba7d3c
// src: RTTI PowerArmorModMenu
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    IMenu();
    virtual ~IMenu();
};

class PowerArmorModMenu : public IMenu
{
public:
    virtual ~PowerArmorModMenu();
};

// src: PC_PDB_2019 0x140ba7f10
class UIMessage;
extern char* g_pPowerArmorModMenuNameA;

template <class Menu, char** Name>
class TMenuFactory
{
public:
    static IMenu* CreateMenu(const UIMessage&)
    {
        return new Menu;
    }
};

template class TMenuFactory<PowerArmorModMenu, &g_pPowerArmorModMenuNameA>;
}   // namespace f4m_140ba7d3c
