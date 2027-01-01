// @f4 0x140b33800
// GenericMenu::ShowGenericMenu   genericmenu.cpp:224
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "TESObjectREFR.h"

namespace BSStringPool
{
    class Entry;
}

class BSFixedString;
class TESObjectREFR;
class PipboyManager;

extern unsigned int DAT_1458d4178;      // guard of the empty string
extern BSFixedString DAT_1458d4170;     // the empty string
extern void QEmptyString_2_destroy_empty();            // destructor of the empty string

// Interned string handle; its constructor, destructor and assignments are the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);                                       // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                                        // src: PC_PDB_2019 0x141b41e60
    BSFixedString& operator=(const BSFixedString& a_other);                  // src: PC_PDB_2019 0x141b41ed0
    BSFixedString& operator=(BSFixedString&& a_other);                       // src: PC_PDB_2019 0x141b41fc0

    // The empty interned string, made once.
    static const BSFixedString& QEmptyString()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = DAT_1458d4178;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_1458d4178 = flags;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;     // 0x00
};

// The engine's reference-counted pointer to an object.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* a_object)
    {
        if (a_object)
        {
            T* pOld = m_pObject;
            if (pOld != a_object)
            {
                a_object->IncRefCount();
                m_pObject = a_object;
                if (pOld)
                    pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;                   // 0x00
};

// Files the thread's allocations under one memory context while it lives.
class AutoMemContext
{
public:
    explicit AutoMemContext(unsigned int a_context)                          // src: PC_PDB_2019 0x1400078e0 (constructor)
        : eOldContext(etMemContextS)
    {
        etMemContextS = a_context;
    }

    ~AutoMemContext()
    {
        etMemContextS = eOldContext;
    }

    unsigned int eOldContext;       // 0x00
};

// The manager of the Pip-Boy's animations.
class PipboyManager
{
public:
    static PipboyManager& QInstance();

    void PlayPipboyGenericOpenAnim(const BSFixedString& a_menuName, const BSFixedString& a_animName, bool a_skipDefault);   // src: PC_PDB_2019 0x140c1f290
};

namespace InterfaceStrings
{
    const BSFixedString& QGenericMenu();                                     // src: PC_PDB_2019 0x14204b370
}

extern BSFixedString GenericMenu_strPath;      // the menu's file name
extern BSFixedString GenericMenu_strAnim;      // the open animation's name
extern BSFixedString GenericMenu_strAnimClose;      // the close animation's name
extern bool GenericMenu_bRendersOnGeometry;               // whether the menu is shown on the Pip-Boy
extern bool GenericMenu_bSkipPipboyDefaultClose_S;               // whether the Pip-Boy's default close animation is skipped
extern unsigned int GenericMenu_uiScaleMode;       // how the menu is scaled
extern NiPointer<TESObjectREFR> GenericMenu_spPickRef;   // the object the menu shows
extern PipboyManager* DAT_1459d9dd0;     // the Pip-Boy manager's instance

inline PipboyManager& PipboyManager::QInstance()
{
    return *DAT_1459d9dd0;
}

// The menu that shows a generic message.
class GenericMenu
{
public:
    static void ShowGenericMenu(const char* apFileName, const char* apAnimName, const char* apAnimCloseName,
                                unsigned int auiOnPipboyFlag, unsigned int auiScaleMode, TESObjectREFR* apObjectREFR,
                                const char* apMenuName, bool abSkipPipboyDefaultOpen, bool abSkipPipboyDefaultClose);   // src: PC_PDB_2019 0x140b33810
};

void GenericMenu::ShowGenericMenu(const char* apFileName, const char* apAnimName, const char* apAnimCloseName,
                                  unsigned int auiOnPipboyFlag, unsigned int auiScaleMode, TESObjectREFR* apObjectREFR,
                                  const char* apMenuName, bool abSkipPipboyDefaultOpen, bool abSkipPipboyDefaultClose)
{
    AutoMemContext memContext(0x42);

    GenericMenu_spPickRef = apObjectREFR;
    GenericMenu_bRendersOnGeometry = auiOnPipboyFlag != 0;
    GenericMenu_bSkipPipboyDefaultClose_S = abSkipPipboyDefaultClose;

    if (apFileName)
    {
        BSFixedString strMenuName(apMenuName);

        GenericMenu_strPath = BSFixedString(apFileName);
        GenericMenu_strAnim = BSFixedString(apAnimName);
        GenericMenu_strAnimClose = BSFixedString(apAnimCloseName);
        GenericMenu_uiScaleMode = auiScaleMode;

        if (GenericMenu_bRendersOnGeometry)
        {
            const BSFixedString& menuName = apMenuName ? strMenuName : InterfaceStrings::QGenericMenu();
            PipboyManager::QInstance().PlayPipboyGenericOpenAnim(menuName, GenericMenu_strAnim, abSkipPipboyDefaultOpen);
        }
    }
    else
    {
        GenericMenu_strPath = BSFixedString::QEmptyString();
        GenericMenu_strAnim = BSFixedString::QEmptyString();
        GenericMenu_strAnimClose = BSFixedString::QEmptyString();
    }
}
