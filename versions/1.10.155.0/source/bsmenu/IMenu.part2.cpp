#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14210ece0
// IMenu::IMenu   imenu.cpp:47
namespace f4m_14210ecf0 {
namespace Scaleform {
// The reference count of Scaleform objects.  src: PC_PDB_2019 (class name); layout src: modding community
// (Scaleform SDK: RefCount is volatile)
class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
    volatile int RefCount;
};
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    T* pObject;
};
namespace GFx {
class Movie;
// A function a movie calls in the game.  src: PC_PDB_2019 (class name)
class FunctionHandler : public RefCountImplCore {
public:
    virtual ~FunctionHandler();
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    Value() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};

// How deep a menu is drawn.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_DEPTH_PRIORITY {
    kDepth_StandardMenu = 6,
};
// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
    enum INPUT_CONTEXT_ID {
        kContext_None = 34,
    };
}

// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    IMenu();
    virtual ~IMenu();

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                                // +58
    unsigned int AdvanceWithoutRenderCount;                    // +5C
    bool bPassesTopMenuTest;                              // +60
    bool bMenuCanBeVisible;                               // +61
    bool bHasQuadsForCumstomRenderer;                      // +62
    bool bHasDoneFirstAdvanceMovie;                       // +63
    unsigned char ucDepthPriority;                               // +64
    UserEvents::INPUT_CONTEXT_ID eInputContext;           // +68
};

// Sets a menu up with no movie, no flags, standard depth and no input context.
// src: PC_PDB_2019 0x14210ecf0
IMenu::IMenu()
    : uiMenuFlags(0), AdvanceWithoutRenderCount(0), bPassesTopMenuTest(true), bMenuCanBeVisible(true),
      bHasQuadsForCumstomRenderer(false), bHasDoneFirstAdvanceMovie(false), ucDepthPriority(kDepth_StandardMenu),
      eInputContext(UserEvents::kContext_None)
{
}
}   // namespace f4m_14210ecf0
