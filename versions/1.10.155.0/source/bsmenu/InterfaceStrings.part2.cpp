#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14204a820
// InterfaceStrings::QBarterMenu   interfacestrings.cpp:26
namespace f4m_14204a830 {
extern int DAT_1465776f8;
extern unsigned char BarterMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QBarterMenu_2_destroy_BarterMenuStr();

void* InterfaceStrings_QBarterMenu()
{
    if ((DAT_1465776f8 & 1) == 0)
    {
        DAT_1465776f8 = DAT_1465776f8 | 1;
        BSFixedString_ctor(BarterMenuStr_f, "BarterMenu");
        atexit_f(QBarterMenu_2_destroy_BarterMenuStr);
    }
    return BarterMenuStr_f;
}
}   // namespace f4m_14204a830

// @f4 0x14204a880
// InterfaceStrings::QBookMenu   interfacestrings.cpp:27
namespace f4m_14204a890 {
extern int DAT_146577708;
extern unsigned char BookMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QBookMenu_2_destroy_BookMenuStr();

void* InterfaceStrings_QBookMenu()
{
    if ((DAT_146577708 & 1) == 0)
    {
        DAT_146577708 = DAT_146577708 | 1;
        BSFixedString_ctor(BookMenuStr_f, "BookMenu");
        atexit_f(QBookMenu_2_destroy_BookMenuStr);
    }
    return BookMenuStr_f;
}
}   // namespace f4m_14204a890

// @f4 0x14204a8e0
// InterfaceStrings::QBSOverlayMenu   interfacestrings.cpp:28
namespace f4m_14204a8f0 {
extern int DAT_146577718;
extern unsigned char BSOverlayMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QBSOverlayMenu_2_destroy_BSOverlayMenuStr();

void* InterfaceStrings_QBSOverlayMenu()
{
    if ((DAT_146577718 & 1) == 0)
    {
        DAT_146577718 = DAT_146577718 | 1;
        BSFixedString_ctor(BSOverlayMenuStr_f, "BSOverlayMenu");
        atexit_f(QBSOverlayMenu_2_destroy_BSOverlayMenuStr);
    }
    return BSOverlayMenuStr_f;
}
}   // namespace f4m_14204a8f0

// @f4 0x14204a940
// InterfaceStrings::QButtonBarMenu   interfacestrings.cpp:29
namespace f4m_14204a950 {
extern int DAT_146577728;
extern unsigned char ButtonBarMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QButtonBarMenu_2_destroy_ButtonBarMenuStr();

void* InterfaceStrings_QButtonBarMenu()
{
    if ((DAT_146577728 & 1) == 0)
    {
        DAT_146577728 = DAT_146577728 | 1;
        BSFixedString_ctor(ButtonBarMenuStr_f, "ButtonBarMenu");
        atexit_f(QButtonBarMenu_2_destroy_ButtonBarMenuStr);
    }
    return ButtonBarMenuStr_f;
}
}   // namespace f4m_14204a950

// @f4 0x14204a9a0
// InterfaceStrings::QButtonBarWidget   interfacestrings.cpp:30
namespace f4m_14204a9b0 {
extern int DAT_146577738;
extern unsigned char ButtonBarWidgetStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QButtonBarWidget_2_destroy_ButtonBarWidgetStr();

void* InterfaceStrings_QButtonBarWidget()
{
    if ((DAT_146577738 & 1) == 0)
    {
        DAT_146577738 = DAT_146577738 | 1;
        BSFixedString_ctor(ButtonBarWidgetStr_f, "ButtonBarWidget");
        atexit_f(QButtonBarWidget_2_destroy_ButtonBarWidgetStr);
    }
    return ButtonBarWidgetStr_f;
}
}   // namespace f4m_14204a9b0

// @f4 0x14204aa00
// InterfaceStrings::QCloseMenu   interfacestrings.cpp:31
namespace f4m_14204aa10 {
extern int DAT_146577748;
extern unsigned char CloseMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCloseMenu_2_destroy_CloseMenuStr();

void* InterfaceStrings_QCloseMenu()
{
    if ((DAT_146577748 & 1) == 0)
    {
        DAT_146577748 = DAT_146577748 | 1;
        BSFixedString_ctor(CloseMenuStr_f, "CloseMenu");
        atexit_f(QCloseMenu_2_destroy_CloseMenuStr);
    }
    return CloseMenuStr_f;
}
}   // namespace f4m_14204aa10

// @f4 0x14204aa60
// InterfaceStrings::QClosingAllMenus   interfacestrings.cpp:32
namespace f4m_14204aa70 {
extern int DAT_146577758;
extern unsigned char ClosingAllMenusStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClosingAllMenus_2_destroy_ClosingAllMenusStr();

void* InterfaceStrings_QClosingAllMenus()
{
    if ((DAT_146577758 & 1) == 0)
    {
        DAT_146577758 = DAT_146577758 | 1;
        BSFixedString_ctor(ClosingAllMenusStr_f, "ClosingAllMenus");
        atexit_f(QClosingAllMenus_2_destroy_ClosingAllMenusStr);
    }
    return ClosingAllMenusStr_f;
}
}   // namespace f4m_14204aa70

// @f4 0x14204aac0
// InterfaceStrings::QConsole   interfacestrings.cpp:33
namespace f4m_14204aad0 {
extern int DAT_146577768;
extern unsigned char ConsoleStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QConsole_2_destroy_ConsoleStr();

void* InterfaceStrings_QConsole()
{
    if ((DAT_146577768 & 1) == 0)
    {
        DAT_146577768 = DAT_146577768 | 1;
        BSFixedString_ctor(ConsoleStr_f, "Console");
        atexit_f(QConsole_2_destroy_ConsoleStr);
    }
    return ConsoleStr_f;
}
}   // namespace f4m_14204aad0

// @f4 0x14204ab20
// InterfaceStrings::QConsoleNativeUIMenu   interfacestrings.cpp:34
namespace f4m_14204ab30 {
extern int DAT_146577778;
extern unsigned char ConsoleNativeUIMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QConsoleNativeUIMenu_2_destroy_ConsoleNativeUIMenuStr();

void* InterfaceStrings_QConsoleNativeUIMenu()
{
    if ((DAT_146577778 & 1) == 0)
    {
        DAT_146577778 = DAT_146577778 | 1;
        BSFixedString_ctor(ConsoleNativeUIMenuStr_f, "ConsoleNativeUIMenu");
        atexit_f(QConsoleNativeUIMenu_2_destroy_ConsoleNativeUIMenuStr);
    }
    return ConsoleNativeUIMenuStr_f;
}
}   // namespace f4m_14204ab30

// @f4 0x14204ab80
// InterfaceStrings::QContainerMenu   interfacestrings.cpp:35
namespace f4m_14204ab90 {
extern int DAT_146577788;
extern unsigned char ContainerMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QContainerMenu_2_destroy_ContainerMenuStr();

void* InterfaceStrings_QContainerMenu()
{
    if ((DAT_146577788 & 1) == 0)
    {
        DAT_146577788 = DAT_146577788 | 1;
        BSFixedString_ctor(ContainerMenuStr_f, "ContainerMenu");
        atexit_f(QContainerMenu_2_destroy_ContainerMenuStr);
    }
    return ContainerMenuStr_f;
}
}   // namespace f4m_14204ab90

// @f4 0x14204abe0
// InterfaceStrings::QCookingMenu   interfacestrings.cpp:36
namespace f4m_14204abf0 {
extern int DAT_146577798;
extern unsigned char CookingMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCookingMenu_2_destroy_CookingMenuStr();

void* InterfaceStrings_QCookingMenu()
{
    if ((DAT_146577798 & 1) == 0)
    {
        DAT_146577798 = DAT_146577798 | 1;
        BSFixedString_ctor(CookingMenuStr_f, "CookingMenu");
        atexit_f(QCookingMenu_2_destroy_CookingMenuStr);
    }
    return CookingMenuStr_f;
}
}   // namespace f4m_14204abf0

// @f4 0x14204ac40
// InterfaceStrings::QCraftingMenu   interfacestrings.cpp:37
namespace f4m_14204ac50 {
extern int DAT_1465777a8;
extern unsigned char CraftingMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCraftingMenu_2_destroy_CraftingMenuStr();

void* InterfaceStrings_QCraftingMenu()
{
    if ((DAT_1465777a8 & 1) == 0)
    {
        DAT_1465777a8 = DAT_1465777a8 | 1;
        BSFixedString_ctor(CraftingMenuStr_f, "CraftingMenu");
        atexit_f(QCraftingMenu_2_destroy_CraftingMenuStr);
    }
    return CraftingMenuStr_f;
}
}   // namespace f4m_14204ac50

// @f4 0x14204aca0
// InterfaceStrings::QCreationClubMenu   interfacestrings.cpp:38
namespace f4m_14204acb0 {
extern int DAT_1465777b8;
extern unsigned char CreationClubMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCreationClubMenu_2_destroy_CreationClubMenuStr();

void* InterfaceStrings_QCreationClubMenu()
{
    if ((DAT_1465777b8 & 1) == 0)
    {
        DAT_1465777b8 = DAT_1465777b8 | 1;
        BSFixedString_ctor(CreationClubMenuStr_f, "CreationClubMenu");
        atexit_f(QCreationClubMenu_2_destroy_CreationClubMenuStr);
    }
    return CreationClubMenuStr_f;
}
}   // namespace f4m_14204acb0

// @f4 0x14204ad00
// InterfaceStrings::QCreditsMenu   interfacestrings.cpp:39
namespace f4m_14204ad10 {
extern int DAT_1465777c8;
extern unsigned char CreditsMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCreditsMenu_2_destroy_CreditsMenuStr();

void* InterfaceStrings_QCreditsMenu()
{
    if ((DAT_1465777c8 & 1) == 0)
    {
        DAT_1465777c8 = DAT_1465777c8 | 1;
        BSFixedString_ctor(CreditsMenuStr_f, "CreditsMenu");
        atexit_f(QCreditsMenu_2_destroy_CreditsMenuStr);
    }
    return CreditsMenuStr_f;
}
}   // namespace f4m_14204ad10

// @f4 0x14204ad60
// InterfaceStrings::QCursorMenu   interfacestrings.cpp:40
namespace f4m_14204ad70 {
extern int DAT_1465777d8;
extern unsigned char CursorMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCursorMenu_2_destroy_CursorMenuStr();

void* InterfaceStrings_QCursorMenu()
{
    if ((DAT_1465777d8 & 1) == 0)
    {
        DAT_1465777d8 = DAT_1465777d8 | 1;
        BSFixedString_ctor(CursorMenuStr_f, "CursorMenu");
        atexit_f(QCursorMenu_2_destroy_CursorMenuStr);
    }
    return CursorMenuStr_f;
}
}   // namespace f4m_14204ad70

// @f4 0x14204adc0
// InterfaceStrings::QDebugTextMenu   interfacestrings.cpp:41
namespace f4m_14204add0 {
extern int DAT_1465777e8;
extern unsigned char DebugTextMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDebugTextMenu_2_destroy_DebugTextMenuStr();

void* InterfaceStrings_QDebugTextMenu()
{
    if ((DAT_1465777e8 & 1) == 0)
    {
        DAT_1465777e8 = DAT_1465777e8 | 1;
        BSFixedString_ctor(DebugTextMenuStr_f, "DebugTextMenu");
        atexit_f(QDebugTextMenu_2_destroy_DebugTextMenuStr);
    }
    return DebugTextMenuStr_f;
}
}   // namespace f4m_14204add0

// @f4 0x14204ae20
// InterfaceStrings::QDialogueHideButtons   interfacestrings.cpp:42
namespace f4m_14204ae30 {
extern int DAT_1465777f8;
extern unsigned char DialogueHideButtonsStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDialogueHideButtons_2_destroy_DialogueHideButtonsStr();

void* InterfaceStrings_QDialogueHideButtons()
{
    if ((DAT_1465777f8 & 1) == 0)
    {
        DAT_1465777f8 = DAT_1465777f8 | 1;
        BSFixedString_ctor(DialogueHideButtonsStr_f, "DialogueHideButtons");
        atexit_f(QDialogueHideButtons_2_destroy_DialogueHideButtonsStr);
    }
    return DialogueHideButtonsStr_f;
}
}   // namespace f4m_14204ae30

// @f4 0x14204ae80
// InterfaceStrings::QDialogueInDialogueCamera   interfacestrings.cpp:43
namespace f4m_14204ae90 {
extern uint32_t DAT_146577808;
extern void* DialogueInDialogueCameraStr_f;
extern void QDialogueInDialogueCamera_2_destroy_DialogueInDialogueCameraStr();
void BSFixedString_ctor(void** str, const char* text);
int atexit_f(void (*func)());

// src: STRING "DialogueInDialogueCamera": returns the lazily constructed cached string.
void** GetDialogueInDialogueCameraString()
{
    if (!(DAT_146577808 & 1)) {
        DAT_146577808 |= 1;
        BSFixedString_ctor(&DialogueInDialogueCameraStr_f, "DialogueInDialogueCamera");
        atexit_f(QDialogueInDialogueCamera_2_destroy_DialogueInDialogueCameraStr);
    }
    return &DialogueInDialogueCameraStr_f;
}
}   // namespace f4m_14204ae90

// @f4 0x14204aee0
// InterfaceStrings::QDialogueLookingAtSpeaker   interfacestrings.cpp:44
namespace f4m_14204aef0 {
extern int DAT_146577818;
extern unsigned char DialogueLookingAtSpeakerStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDialogueLookingAtSpeaker_2_destroy_DialogueLookingAtSpeakerStr();

void* InterfaceStrings_QDialogueLookingAtSpeaker()
{
    if ((DAT_146577818 & 1) == 0)
    {
        DAT_146577818 = DAT_146577818 | 1;
        BSFixedString_ctor(DialogueLookingAtSpeakerStr_f, "DialogueLookingAtSpeaker");
        atexit_f(QDialogueLookingAtSpeaker_2_destroy_DialogueLookingAtSpeakerStr);
    }
    return DialogueLookingAtSpeakerStr_f;
}
}   // namespace f4m_14204aef0

// @f4 0x14204af40
// InterfaceStrings::QDialogueMenu   interfacestrings.cpp:45
namespace f4m_14204af50 {
extern int DAT_146577828;
extern unsigned char DialogueMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDialogueMenu_2_destroy_DialogueMenuStr();

void* InterfaceStrings_QDialogueMenu()
{
    if ((DAT_146577828 & 1) == 0)
    {
        DAT_146577828 = DAT_146577828 | 1;
        BSFixedString_ctor(DialogueMenuStr_f, "DialogueMenu");
        atexit_f(QDialogueMenu_2_destroy_DialogueMenuStr);
    }
    return DialogueMenuStr_f;
}
}   // namespace f4m_14204af50

// @f4 0x14204afa0
// InterfaceStrings::QDialogueSetButtonText   interfacestrings.cpp:46
namespace f4m_14204afb0 {
extern int DAT_146577838;
extern unsigned char DialogueSetButtonTextStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDialogueSetButtonText_2_destroy_DialogueSetButtonTextStr();

void* InterfaceStrings_QDialogueSetButtonText()
{
    if ((DAT_146577838 & 1) == 0)
    {
        DAT_146577838 = DAT_146577838 | 1;
        BSFixedString_ctor(DialogueSetButtonTextStr_f, "DialogueSetButtonText");
        atexit_f(QDialogueSetButtonText_2_destroy_DialogueSetButtonTextStr);
    }
    return DialogueSetButtonTextStr_f;
}
}   // namespace f4m_14204afb0

// @f4 0x14204b000
// InterfaceStrings::QDialogueShowButtons   interfacestrings.cpp:47
namespace f4m_14204b010 {
extern int DAT_146577848;
extern unsigned char DialogueShowButtonsStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDialogueShowButtons_2_destroy_DialogueShowButtonsStr();

void* InterfaceStrings_QDialogueShowButtons()
{
    if ((DAT_146577848 & 1) == 0)
    {
        DAT_146577848 = DAT_146577848 | 1;
        BSFixedString_ctor(DialogueShowButtonsStr_f, "DialogueShowButtons");
        atexit_f(QDialogueShowButtons_2_destroy_DialogueShowButtonsStr);
    }
    return DialogueShowButtonsStr_f;
}
}   // namespace f4m_14204b010

// @f4 0x14204b060
// InterfaceStrings::QDialogueShowSpeechChallenge   interfacestrings.cpp:48
namespace f4m_14204b070 {
extern int DAT_146577858;
extern unsigned char DialogueShowSpeechChallengeStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDialogueShowSpeechChallenge_2_destroy_DialogueShowSpeechChallengeStr();

void* InterfaceStrings_QDialogueShowSpeechChallenge()
{
    if ((DAT_146577858 & 1) == 0)
    {
        DAT_146577858 = DAT_146577858 | 1;
        BSFixedString_ctor(DialogueShowSpeechChallengeStr_f, "DialogueShowSpeechChallenge");
        atexit_f(QDialogueShowSpeechChallenge_2_destroy_DialogueShowSpeechChallengeStr);
    }
    return DialogueShowSpeechChallengeStr_f;
}
}   // namespace f4m_14204b070

// @f4 0x14204b0c0
// InterfaceStrings::QExamineConfirmMenu   interfacestrings.cpp:49
namespace f4m_14204b0d0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_146577868;
extern FixedString ExamineConfirmMenuStr_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QExamineConfirmMenu_2_destroy_ExamineConfirmMenuStr();

// The menu name, built on first use and released at exit.
const FixedString* InterfaceStrings_QExamineConfirmMenu()
{
    if (!(DAT_146577868 & 1))
    {
        DAT_146577868 |= 1;
        BSFixedString_ctor(&ExamineConfirmMenuStr_f, "ExamineConfirmMenu");
        atexit_f(QExamineConfirmMenu_2_destroy_ExamineConfirmMenuStr);
    }
    return &ExamineConfirmMenuStr_f;
}
}   // namespace f4m_14204b0d0

// @f4 0x14204b120
// InterfaceStrings::QExamineMenu   interfacestrings.cpp:50
namespace f4m_14204b130 {
extern int DAT_146577878;
extern unsigned char ExamineMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QExamineMenu_2_destroy_ExamineMenuStr();

void* InterfaceStrings_QExamineMenu()
{
    if ((DAT_146577878 & 1) == 0)
    {
        DAT_146577878 = DAT_146577878 | 1;
        BSFixedString_ctor(ExamineMenuStr_f, "ExamineMenu");
        atexit_f(QExamineMenu_2_destroy_ExamineMenuStr);
    }
    return ExamineMenuStr_f;
}
}   // namespace f4m_14204b130

// @f4 0x14204b180
// InterfaceStrings::QExamineMenuItem3D   interfacestrings.cpp:51
namespace f4m_14204b190 {
extern int DAT_146577888;
extern unsigned char ExamineMenuItem3DStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QExamineMenuItem3D_2_destroy_ExamineMenuItem3DStr();

void* InterfaceStrings_QExamineMenuItem3D()
{
    if ((DAT_146577888 & 1) == 0)
    {
        DAT_146577888 = DAT_146577888 | 1;
        BSFixedString_ctor(ExamineMenuItem3DStr_f, "ExamineMenuItem3D");
        atexit_f(QExamineMenuItem3D_2_destroy_ExamineMenuItem3DStr);
    }
    return ExamineMenuItem3DStr_f;
}
}   // namespace f4m_14204b190

// @f4 0x14204b1e0
// InterfaceStrings::QFaderMenu   interfacestrings.cpp:52
namespace f4m_14204b1f0 {
extern int DAT_146577898;
extern unsigned char FaderMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QFaderMenu_2_destroy_FaderMenuStr();

void* InterfaceStrings_QFaderMenu()
{
    if ((DAT_146577898 & 1) == 0)
    {
        DAT_146577898 = DAT_146577898 | 1;
        BSFixedString_ctor(FaderMenuStr_f, "FaderMenu");
        atexit_f(QFaderMenu_2_destroy_FaderMenuStr);
    }
    return FaderMenuStr_f;
}
}   // namespace f4m_14204b1f0

// @f4 0x14204b240
// InterfaceStrings::QFavoritesMenu   interfacestrings.cpp:53
namespace f4m_14204b250 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_1465778a8;
extern FixedString FavoritesMenuStr_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QFavoritesMenu_2_destroy_FavoritesMenuStr();

// The "FavoritesMenu" name, built on first use and released at exit.
const FixedString* InterfaceStrings_QFavoritesMenu()
{
    if (!(DAT_1465778a8 & 1))
    {
        DAT_1465778a8 |= 1;
        BSFixedString_ctor(&FavoritesMenuStr_f, "FavoritesMenu");
        atexit_f(QFavoritesMenu_2_destroy_FavoritesMenuStr);
    }
    return &FavoritesMenuStr_f;
}
}   // namespace f4m_14204b250

// @f4 0x14204b2a0
// InterfaceStrings::QFlatScreenModel   interfacestrings.cpp:54
namespace f4m_14204b2b0 {
extern int DAT_1465778b8;
extern unsigned char FlatScreenModelStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QFlatScreenModel_2_destroy_FlatScreenModelStr();

void* InterfaceStrings_QFlatScreenModel()
{
    if ((DAT_1465778b8 & 1) == 0)
    {
        DAT_1465778b8 = DAT_1465778b8 | 1;
        BSFixedString_ctor(FlatScreenModelStr_f, "FlatScreenModel");
        atexit_f(QFlatScreenModel_2_destroy_FlatScreenModelStr);
    }
    return FlatScreenModelStr_f;
}
}   // namespace f4m_14204b2b0

// @f4 0x14204b300
// InterfaceStrings::QFloatingQuestMarkers   interfacestrings.cpp:55
namespace f4m_14204b310 {
extern int DAT_1465778c8;
extern unsigned char FloatingQuestMarkersStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QFloatingQuestMarkers_2_destroy_FloatingQuestMarkersStr();

void* InterfaceStrings_QFloatingQuestMarkers()
{
    if ((DAT_1465778c8 & 1) == 0)
    {
        DAT_1465778c8 = DAT_1465778c8 | 1;
        BSFixedString_ctor(FloatingQuestMarkersStr_f, "FloatingQuestMarkers");
        atexit_f(QFloatingQuestMarkers_2_destroy_FloatingQuestMarkersStr);
    }
    return FloatingQuestMarkersStr_f;
}
}   // namespace f4m_14204b310

// @f4 0x14204b360
// InterfaceStrings::QGenericMenu   interfacestrings.cpp:56
namespace f4m_14204b370 {
extern int DAT_1465778d8;
extern unsigned char GenericMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QGenericMenu_2_destroy_GenericMenuStr();

void* InterfaceStrings_QGenericMenu()
{
    if ((DAT_1465778d8 & 1) == 0)
    {
        DAT_1465778d8 = DAT_1465778d8 | 1;
        BSFixedString_ctor(GenericMenuStr_f, "GenericMenu");
        atexit_f(QGenericMenu_2_destroy_GenericMenuStr);
    }
    return GenericMenuStr_f;
}
}   // namespace f4m_14204b370

// @f4 0x14204b3c0
// InterfaceStrings::QGraphWidget   interfacestrings.cpp:57
namespace f4m_14204b3d0 {
extern int DAT_1465778e8;
extern unsigned char GraphWidgetStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QGraphWidget_2_destroy_GraphWidgetStr();

void* InterfaceStrings_QGraphWidget()
{
    if ((DAT_1465778e8 & 1) == 0)
    {
        DAT_1465778e8 = DAT_1465778e8 | 1;
        BSFixedString_ctor(GraphWidgetStr_f, "GraphWidget");
        atexit_f(QGraphWidget_2_destroy_GraphWidgetStr);
    }
    return GraphWidgetStr_f;
}
}   // namespace f4m_14204b3d0

// @f4 0x14204b420
// InterfaceStrings::QHUDCamData   interfacestrings.cpp:58
namespace f4m_14204b430 {
extern const char DAT_142eae9c8[];     // "HUDCamData"
extern unsigned char HUDCamDataStr_f[]; // the lazily constructed HUDCamData string
extern unsigned DAT_1465778f8;        // one-bit initialization guard

extern "C" {
    void __fastcall BSFixedString_ctor(void* string, const char* value); // BSFixedString::BSFixedString
    int __cdecl atexit_f(void (__cdecl* callback)());          // register an atexit callback
    void __cdecl QHUDCamData_2_destroy_HUDCamDataStr();                                   // destructor for the static string
}

// InterfaceStrings::QHUDCamData  // src: PDB 1.10.155
extern "C" unsigned char* InterfaceStrings_QHUDCamData()
{
    unsigned int guard = DAT_1465778f8;
    if ((guard & 1) == 0)
    {
        DAT_1465778f8 = guard | 1;
        BSFixedString_ctor(HUDCamDataStr_f, DAT_142eae9c8);
        atexit_f(QHUDCamData_2_destroy_HUDCamDataStr);
    }
    return HUDCamDataStr_f;
}
}   // namespace f4m_14204b430

// @f4 0x14204b480
// InterfaceStrings::QHUDScreenModel   interfacestrings.cpp:60
namespace f4m_14204b490 {
extern int DAT_146577918;
extern unsigned char HUDScreenModelStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QHUDScreenModel_2_destroy_HUDScreenModelStr();

void* InterfaceStrings_QHUDScreenModel()
{
    if ((DAT_146577918 & 1) == 0)
    {
        DAT_146577918 = DAT_146577918 | 1;
        BSFixedString_ctor(HUDScreenModelStr_f, "HUDScreenModel");
        atexit_f(QHUDScreenModel_2_destroy_HUDScreenModelStr);
    }
    return HUDScreenModelStr_f;
}
}   // namespace f4m_14204b490

// @f4 0x14204b4e0
// InterfaceStrings::QHUDMenu   interfacestrings.cpp:59
namespace f4m_14204b4f0 {
extern int DAT_146577908;
extern unsigned char HUDMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QHUDMenu_2_destroy_HUDMenuStr();

void* InterfaceStrings_QHUDMenu()
{
    if ((DAT_146577908 & 1) == 0)
    {
        DAT_146577908 = DAT_146577908 | 1;
        BSFixedString_ctor(HUDMenuStr_f, "HUDMenu");
        atexit_f(QHUDMenu_2_destroy_HUDMenuStr);
    }
    return HUDMenuStr_f;
}
}   // namespace f4m_14204b4f0

// @f4 0x14204b540
// InterfaceStrings::QInventoryMenu   interfacestrings.cpp:61
namespace f4m_14204b550 {
extern int DAT_146577928;
extern unsigned char InventoryMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QInventoryMenu_2_destroy_InventoryMenuStr();

void* InterfaceStrings_QInventoryMenu()
{
    if ((DAT_146577928 & 1) == 0)
    {
        DAT_146577928 = DAT_146577928 | 1;
        BSFixedString_ctor(InventoryMenuStr_f, "InventoryMenu");
        atexit_f(QInventoryMenu_2_destroy_InventoryMenuStr);
    }
    return InventoryMenuStr_f;
}
}   // namespace f4m_14204b550

// @f4 0x14204b5a0
// InterfaceStrings::QJournalSetttingsSaved   interfacestrings.cpp:62
namespace f4m_14204b5b0 {
struct FixedString
{
    const char* text;
};

extern FixedString JournalSetttingsSavedStr_f;
extern uint32_t DAT_146577938;
void QJournalSetttingsSaved_2_destroy_JournalSetttingsSavedStr();
int atexit_f(void (*cleanup)());
FixedString* BSFixedString_ctor(FixedString* string, const char* text);

const FixedString* InterfaceStrings_QJournalSetttingsSaved()
{
    if (!(DAT_146577938 & 1))
    {
        DAT_146577938 |= 1;
        BSFixedString_ctor(&JournalSetttingsSavedStr_f, "JournalSetttingsSaved");
        atexit_f(QJournalSetttingsSaved_2_destroy_JournalSetttingsSavedStr);
    }
    return &JournalSetttingsSavedStr_f;
}
}   // namespace f4m_14204b5b0

// @f4 0x14204b600
// InterfaceStrings::QKinectMenu   interfacestrings.cpp:63
namespace f4m_14204b610 {
extern int DAT_146577948;
extern unsigned char KinectMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QKinectMenu_2_destroy_KinectMenuStr();

void* InterfaceStrings_QKinectMenu()
{
    if ((DAT_146577948 & 1) == 0)
    {
        DAT_146577948 = DAT_146577948 | 1;
        BSFixedString_ctor(KinectMenuStr_f, "KinectMenu");
        atexit_f(QKinectMenu_2_destroy_KinectMenuStr);
    }
    return KinectMenuStr_f;
}
}   // namespace f4m_14204b610

// @f4 0x14204b660
// InterfaceStrings::QLevelUpMenu   interfacestrings.cpp:64
namespace f4m_14204b670 {
extern int DAT_146577958;
extern unsigned char LevelUpMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLevelUpMenu_2_destroy_LevelUpMenuStr();

void* InterfaceStrings_QLevelUpMenu()
{
    if ((DAT_146577958 & 1) == 0)
    {
        DAT_146577958 = DAT_146577958 | 1;
        BSFixedString_ctor(LevelUpMenuStr_f, "LevelUpMenu");
        atexit_f(QLevelUpMenu_2_destroy_LevelUpMenuStr);
    }
    return LevelUpMenuStr_f;
}
}   // namespace f4m_14204b670

// @f4 0x14204b6c0
// InterfaceStrings::QLoadingMenu   interfacestrings.cpp:65
namespace f4m_14204b6d0 {
extern int DAT_146577968;
extern unsigned char LoadingMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLoadingMenu_2_destroy_LoadingMenuStr();

void* InterfaceStrings_QLoadingMenu()
{
    if ((DAT_146577968 & 1) == 0)
    {
        DAT_146577968 = DAT_146577968 | 1;
        BSFixedString_ctor(LoadingMenuStr_f, "LoadingMenu");
        atexit_f(QLoadingMenu_2_destroy_LoadingMenuStr);
    }
    return LoadingMenuStr_f;
}
}   // namespace f4m_14204b6d0

// @f4 0x14204b720
// InterfaceStrings::QLoadingMenuFadeIn   interfacestrings.cpp:66
namespace f4m_14204b730 {
extern int DAT_146577978;
extern unsigned char LoadingMenuFadeInStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLoadingMenuFadeIn_2_destroy_LoadingMenuFadeInStr();

void* InterfaceStrings_QLoadingMenuFadeIn()
{
    if ((DAT_146577978 & 1) == 0)
    {
        DAT_146577978 = DAT_146577978 | 1;
        BSFixedString_ctor(LoadingMenuFadeInStr_f, "LoadingMenuFadeIn");
        atexit_f(QLoadingMenuFadeIn_2_destroy_LoadingMenuFadeInStr);
    }
    return LoadingMenuFadeInStr_f;
}
}   // namespace f4m_14204b730

// @f4 0x14204b780
// InterfaceStrings::QLoadingMenuNewLocation   interfacestrings.cpp:67
namespace f4m_14204b790 {
extern int DAT_146577988;
extern unsigned char LoadingMenuNewLocationStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLoadingMenuNewLocation_2_destroy_LoadingMenuNewLocationStr();

void* InterfaceStrings_QLoadingMenuNewLocation()
{
    if ((DAT_146577988 & 1) == 0)
    {
        DAT_146577988 = DAT_146577988 | 1;
        BSFixedString_ctor(LoadingMenuNewLocationStr_f, "LoadingMenuNewLocation");
        atexit_f(QLoadingMenuNewLocation_2_destroy_LoadingMenuNewLocationStr);
    }
    return LoadingMenuNewLocationStr_f;
}
}   // namespace f4m_14204b790

// @f4 0x14204b7e0
// InterfaceStrings::QLockpickingMenu   interfacestrings.cpp:68
namespace f4m_14204b7f0 {
struct FixedString
{
    const char* text;
};

extern FixedString LockpickingMenuStr_f;
extern uint32_t DAT_146577998;
void QLockpickingMenu_2_destroy_LockpickingMenuStr();
int atexit_f(void (*cleanup)());
FixedString* BSFixedString_ctor(FixedString* string, const char* text);

const FixedString* InterfaceStrings_QLockpickingMenu()
{
    if (!(DAT_146577998 & 1))
    {
        DAT_146577998 |= 1;
        BSFixedString_ctor(&LockpickingMenuStr_f, "LockpickingMenu");
        atexit_f(QLockpickingMenu_2_destroy_LockpickingMenuStr);
    }
    return &LockpickingMenuStr_f;
}
}   // namespace f4m_14204b7f0

// @f4 0x14204b840
// InterfaceStrings::QLockpickingMenu3D   interfacestrings.cpp:69
namespace f4m_14204b850 {
extern int DAT_1465779a8;
extern unsigned char LockpickingMenu3DStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLockpickingMenu3D_2_destroy_LockpickingMenu3DStr();

void* InterfaceStrings_QLockpickingMenu3D()
{
    if ((DAT_1465779a8 & 1) == 0)
    {
        DAT_1465779a8 = DAT_1465779a8 | 1;
        BSFixedString_ctor(LockpickingMenu3DStr_f, "LockpickingMenu3D");
        atexit_f(QLockpickingMenu3D_2_destroy_LockpickingMenu3DStr);
    }
    return LockpickingMenu3DStr_f;
}
}   // namespace f4m_14204b850

// @f4 0x14204b8a0
// InterfaceStrings::QLooksMenu   interfacestrings.cpp:70
namespace f4m_14204b8b0 {
extern int DAT_1465779b8;
extern unsigned char LooksMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLooksMenu_2_destroy_LooksMenuStr();

void* InterfaceStrings_QLooksMenu()
{
    if ((DAT_1465779b8 & 1) == 0)
    {
        DAT_1465779b8 = DAT_1465779b8 | 1;
        BSFixedString_ctor(LooksMenuStr_f, "LooksMenu");
        atexit_f(QLooksMenu_2_destroy_LooksMenuStr);
    }
    return LooksMenuStr_f;
}
}   // namespace f4m_14204b8b0

// @f4 0x14204b900
// InterfaceStrings::QMagicMenu   interfacestrings.cpp:71
namespace f4m_14204b910 {
extern int DAT_1465779c8;
extern unsigned char MagicMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMagicMenu_2_destroy_MagicMenuStr();

void* InterfaceStrings_QMagicMenu()
{
    if ((DAT_1465779c8 & 1) == 0)
    {
        DAT_1465779c8 = DAT_1465779c8 | 1;
        BSFixedString_ctor(MagicMenuStr_f, "MagicMenu");
        atexit_f(QMagicMenu_2_destroy_MagicMenuStr);
    }
    return MagicMenuStr_f;
}
}   // namespace f4m_14204b910

// @f4 0x14204b960
// InterfaceStrings::QMainMenu   interfacestrings.cpp:72
namespace f4m_14204b970 {
extern int DAT_1465779d8;
extern unsigned char MainMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMainMenu_2_destroy_MainMenuStr();

void* InterfaceStrings_QMainMenu()
{
    if ((DAT_1465779d8 & 1) == 0)
    {
        DAT_1465779d8 = DAT_1465779d8 | 1;
        BSFixedString_ctor(MainMenuStr_f, "MainMenu");
        atexit_f(QMainMenu_2_destroy_MainMenuStr);
    }
    return MainMenuStr_f;
}
}   // namespace f4m_14204b970

// @f4 0x14204b9c0
// InterfaceStrings::QMapMenu   interfacestrings.cpp:73
namespace f4m_14204b9d0 {
extern int DAT_1465779e8;
extern unsigned char MapMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMapMenu_2_destroy_MapMenuStr();

void* InterfaceStrings_QMapMenu()
{
    if ((DAT_1465779e8 & 1) == 0)
    {
        DAT_1465779e8 = DAT_1465779e8 | 1;
        BSFixedString_ctor(MapMenuStr_f, "MapMenu");
        atexit_f(QMapMenu_2_destroy_MapMenuStr);
    }
    return MapMenuStr_f;
}
}   // namespace f4m_14204b9d0

// @f4 0x14204ba20
// InterfaceStrings::QMenuTextureDegradeEvent   interfacestrings.cpp:74
namespace f4m_14204ba30 {
extern int DAT_1465779f8;
extern unsigned char MenuTextureDegradeEventStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMenuTextureDegradeEvent_2_destroy_MenuTextureDegradeEventStr();

void* InterfaceStrings_QMenuTextureDegradeEvent()
{
    if ((DAT_1465779f8 & 1) == 0)
    {
        DAT_1465779f8 = DAT_1465779f8 | 1;
        BSFixedString_ctor(MenuTextureDegradeEventStr_f, "MenuTextureDegradeEvent");
        atexit_f(QMenuTextureDegradeEvent_2_destroy_MenuTextureDegradeEventStr);
    }
    return MenuTextureDegradeEventStr_f;
}
}   // namespace f4m_14204ba30

// @f4 0x14204ba80
// InterfaceStrings::QMessageBoxMenu   interfacestrings.cpp:75
namespace f4m_14204ba90 {
extern int DAT_146577a08;
extern unsigned char MessageBoxMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMessageBoxMenu_2_destroy_MessageBoxMenuStr();

void* InterfaceStrings_QMessageBoxMenu()
{
    if ((DAT_146577a08 & 1) == 0)
    {
        DAT_146577a08 = DAT_146577a08 | 1;
        BSFixedString_ctor(MessageBoxMenuStr_f, "MessageBoxMenu");
        atexit_f(QMessageBoxMenu_2_destroy_MessageBoxMenuStr);
    }
    return MessageBoxMenuStr_f;
}
}   // namespace f4m_14204ba90

// @f4 0x14204bae0
// InterfaceStrings::QMultiActivateMenu   interfacestrings.cpp:76
namespace f4m_14204baf0 {
extern int DAT_146577a18;
extern unsigned char MultiActivateMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateMenu_2_destroy_MultiActivateMenuStr();

void* InterfaceStrings_QMultiActivateMenu()
{
    if ((DAT_146577a18 & 1) == 0)
    {
        DAT_146577a18 = DAT_146577a18 | 1;
        BSFixedString_ctor(MultiActivateMenuStr_f, "MultiActivateMenu");
        atexit_f(QMultiActivateMenu_2_destroy_MultiActivateMenuStr);
    }
    return MultiActivateMenuStr_f;
}
}   // namespace f4m_14204baf0

// @f4 0x14204bb40
// InterfaceStrings::QNoMenu   interfacestrings.cpp:77
namespace f4m_14204bb50 {
extern int DAT_146577a28;
extern unsigned char NoMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QNoMenu_2_destroy_NoMenuStr();

void* InterfaceStrings_QNoMenu()
{
    if ((DAT_146577a28 & 1) == 0)
    {
        DAT_146577a28 = DAT_146577a28 | 1;
        BSFixedString_ctor(NoMenuStr_f, "NoMenu");
        atexit_f(QNoMenu_2_destroy_NoMenuStr);
    }
    return NoMenuStr_f;
}
}   // namespace f4m_14204bb50

// @f4 0x14204bba0
// InterfaceStrings::QOnPipboyOpening   interfacestrings.cpp:78
namespace f4m_14204bbb0 {
extern int DAT_146577a38;
extern unsigned char OnPipboyOpeningStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QOnPipboyOpening_2_destroy_OnPipboyOpeningStr();

void* InterfaceStrings_QOnPipboyOpening()
{
    if ((DAT_146577a38 & 1) == 0)
    {
        DAT_146577a38 = DAT_146577a38 | 1;
        BSFixedString_ctor(OnPipboyOpeningStr_f, "OnPipboyOpening");
        atexit_f(QOnPipboyOpening_2_destroy_OnPipboyOpeningStr);
    }
    return OnPipboyOpeningStr_f;
}
}   // namespace f4m_14204bbb0

// @f4 0x14204bc00
// InterfaceStrings::QPauseMenu   interfacestrings.cpp:79
namespace f4m_14204bc10 {
extern int DAT_146577a48;
extern unsigned char PauseMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPauseMenu_2_destroy_PauseMenuStr();

void* InterfaceStrings_QPauseMenu()
{
    if ((DAT_146577a48 & 1) == 0)
    {
        DAT_146577a48 = DAT_146577a48 | 1;
        BSFixedString_ctor(PauseMenuStr_f, "PauseMenu");
        atexit_f(QPauseMenu_2_destroy_PauseMenuStr);
    }
    return PauseMenuStr_f;
}
}   // namespace f4m_14204bc10

// @f4 0x14204bc60
// InterfaceStrings::QPauseMenuBackOutFromLoadGame   interfacestrings.cpp:80
namespace f4m_14204bc70 {
extern int DAT_146577a58;
extern unsigned char PauseMenuBackOutFromLoadGameStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPauseMenuBackOutFromLoadGame_2_destroy_PauseMenuBackOutFromLoadGameStr();

void* InterfaceStrings_QPauseMenuBackOutFromLoadGame()
{
    if ((DAT_146577a58 & 1) == 0)
    {
        DAT_146577a58 = DAT_146577a58 | 1;
        BSFixedString_ctor(PauseMenuBackOutFromLoadGameStr_f, "PauseMenuBackOutFromLoadGame");
        atexit_f(QPauseMenuBackOutFromLoadGame_2_destroy_PauseMenuBackOutFromLoadGameStr);
    }
    return PauseMenuBackOutFromLoadGameStr_f;
}
}   // namespace f4m_14204bc70

// @f4 0x14204bcc0
// InterfaceStrings::QPipboyHolotapeMenu   interfacestrings.cpp:81
namespace f4m_14204bcd0 {
extern int DAT_146577a68;
extern unsigned char PipboyHolotapeMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPipboyHolotapeMenu_2_destroy_PipboyHolotapeMenuStr();

void* InterfaceStrings_QPipboyHolotapeMenu()
{
    if ((DAT_146577a68 & 1) == 0)
    {
        DAT_146577a68 = DAT_146577a68 | 1;
        BSFixedString_ctor(PipboyHolotapeMenuStr_f, "PipboyHolotapeMenu");
        atexit_f(QPipboyHolotapeMenu_2_destroy_PipboyHolotapeMenuStr);
    }
    return PipboyHolotapeMenuStr_f;
}
}   // namespace f4m_14204bcd0

// @f4 0x14204bd20
// InterfaceStrings::QPipboyMenu   interfacestrings.cpp:82
namespace f4m_14204bd30 {
extern int DAT_146577a78;
extern unsigned char PipboyMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPipboyMenu_2_destroy_PipboyMenuStr();

void* InterfaceStrings_QPipboyMenu()
{
    if ((DAT_146577a78 & 1) == 0)
    {
        DAT_146577a78 = DAT_146577a78 | 1;
        BSFixedString_ctor(PipboyMenuStr_f, "PipboyMenu");
        atexit_f(QPipboyMenu_2_destroy_PipboyMenuStr);
    }
    return PipboyMenuStr_f;
}
}   // namespace f4m_14204bd30

// @f4 0x14204bd80
// InterfaceStrings::QPipboyOpeningSequenceMenu   interfacestrings.cpp:83
namespace f4m_14204bd90 {
extern int DAT_146577a88;
extern unsigned char PipboyOpeningSequenceMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPipboyOpeningSequenceMenu_2_destroy_PipboyOpeningSequenceMenuStr();

void* InterfaceStrings_QPipboyOpeningSequenceMenu()
{
    if ((DAT_146577a88 & 1) == 0)
    {
        DAT_146577a88 = DAT_146577a88 | 1;
        BSFixedString_ctor(PipboyOpeningSequenceMenuStr_f, "PipboyOpeningSequenceMenu");
        atexit_f(QPipboyOpeningSequenceMenu_2_destroy_PipboyOpeningSequenceMenuStr);
    }
    return PipboyOpeningSequenceMenuStr_f;
}
}   // namespace f4m_14204bd90

// @f4 0x14204bde0
// InterfaceStrings::QPlayBinkMenu   interfacestrings.cpp:84
namespace f4m_14204bdf0 {
extern int DAT_146577a98;
extern unsigned char PlayBinkMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPlayBinkMenu_2_destroy_PlayBinkMenuStr();

void* InterfaceStrings_QPlayBinkMenu()
{
    if ((DAT_146577a98 & 1) == 0)
    {
        DAT_146577a98 = DAT_146577a98 | 1;
        BSFixedString_ctor(PlayBinkMenuStr_f, "PlayBinkMenu");
        atexit_f(QPlayBinkMenu_2_destroy_PlayBinkMenuStr);
    }
    return PlayBinkMenuStr_f;
}
}   // namespace f4m_14204bdf0

// @f4 0x14204be40
// InterfaceStrings::QPowerArmorHUDMenu   interfacestrings.cpp:85
namespace f4m_14204be50 {
extern int DAT_146577aa8;
extern unsigned char PowerArmorHUDMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPowerArmorHUDMenu_2_destroy_PowerArmorHUDMenuStr();

void* InterfaceStrings_QPowerArmorHUDMenu()
{
    if ((DAT_146577aa8 & 1) == 0)
    {
        DAT_146577aa8 = DAT_146577aa8 | 1;
        BSFixedString_ctor(PowerArmorHUDMenuStr_f, "PowerArmorHUDMenu");
        atexit_f(QPowerArmorHUDMenu_2_destroy_PowerArmorHUDMenuStr);
    }
    return PowerArmorHUDMenuStr_f;
}
}   // namespace f4m_14204be50

// @f4 0x14204bea0
// InterfaceStrings::QPowerArmorModMenu   interfacestrings.cpp:86
namespace f4m_14204beb0 {
extern int DAT_146577ab8;
extern unsigned char PowerArmorModMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPowerArmorModMenu_2_destroy_PowerArmorModMenuStr();

void* InterfaceStrings_QPowerArmorModMenu()
{
    if ((DAT_146577ab8 & 1) == 0)
    {
        DAT_146577ab8 = DAT_146577ab8 | 1;
        BSFixedString_ctor(PowerArmorModMenuStr_f, "PowerArmorModMenu");
        atexit_f(QPowerArmorModMenu_2_destroy_PowerArmorModMenuStr);
    }
    return PowerArmorModMenuStr_f;
}
}   // namespace f4m_14204beb0

// @f4 0x14204bf00
// InterfaceStrings::QPreviousMod   interfacestrings.cpp:87
namespace f4m_14204bf10 {
extern uint32_t DAT_146577ac8;
extern void* PreviousModStr_f;
extern void QPreviousMod_2_destroy_PreviousModStr();
void BSFixedString_ctor(void** str, const char* text);
int atexit_f(void (*func)());

// src: STRING "PreviousMod": returns the lazily constructed cached string.
void** GetPreviousModString()
{
    if (!(DAT_146577ac8 & 1)) {
        DAT_146577ac8 |= 1;
        BSFixedString_ctor(&PreviousModStr_f, "PreviousMod");
        atexit_f(QPreviousMod_2_destroy_PreviousModStr);
    }
    return &PreviousModStr_f;
}
}   // namespace f4m_14204bf10

// @f4 0x14204bf60
// InterfaceStrings::QPreviousSelect   interfacestrings.cpp:88
namespace f4m_14204bf70 {
extern int DAT_146577ad8;
extern unsigned char PreviousSelectStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPreviousSelect_2_destroy_PreviousSelectStr();

void* InterfaceStrings_QPreviousSelect()
{
    if ((DAT_146577ad8 & 1) == 0)
    {
        DAT_146577ad8 = DAT_146577ad8 | 1;
        BSFixedString_ctor(PreviousSelectStr_f, "PreviousSelect");
        atexit_f(QPreviousSelect_2_destroy_PreviousSelectStr);
    }
    return PreviousSelectStr_f;
}
}   // namespace f4m_14204bf70

// @f4 0x14204bfc0
// InterfaceStrings::QPromptMenu   interfacestrings.cpp:89
namespace f4m_14204bfd0 {
extern int DAT_146577ae8;
extern unsigned char PromptMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPromptMenu_2_destroy_PromptMenuStr();

void* InterfaceStrings_QPromptMenu()
{
    if ((DAT_146577ae8 & 1) == 0)
    {
        DAT_146577ae8 = DAT_146577ae8 | 1;
        BSFixedString_ctor(PromptMenuStr_f, "PromptMenu");
        atexit_f(QPromptMenu_2_destroy_PromptMenuStr);
    }
    return PromptMenuStr_f;
}
}   // namespace f4m_14204bfd0

// @f4 0x14204c020
// InterfaceStrings::QQuantityData   interfacestrings.cpp:90
namespace f4m_14204c030 {
extern int DAT_146577af8;
extern unsigned char QuantityDataStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuantityData_2_destroy_QuantityDataStr();

void* InterfaceStrings_QQuantityData()
{
    if ((DAT_146577af8 & 1) == 0)
    {
        DAT_146577af8 = DAT_146577af8 | 1;
        BSFixedString_ctor(QuantityDataStr_f, "QuantityData");
        atexit_f(QQuantityData_2_destroy_QuantityDataStr);
    }
    return QuantityDataStr_f;
}
}   // namespace f4m_14204c030

// @f4 0x14204c080
// InterfaceStrings::QQuantityMenu   interfacestrings.cpp:91
namespace f4m_14204c090 {
extern int DAT_146577b08;
extern unsigned char QuantityMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuantityMenu_2_destroy_QuantityMenuStr();

void* InterfaceStrings_QQuantityMenu()
{
    if ((DAT_146577b08 & 1) == 0)
    {
        DAT_146577b08 = DAT_146577b08 | 1;
        BSFixedString_ctor(QuantityMenuStr_f, "QuantityMenu");
        atexit_f(QQuantityMenu_2_destroy_QuantityMenuStr);
    }
    return QuantityMenuStr_f;
}
}   // namespace f4m_14204c090

// @f4 0x14204c0e0
// InterfaceStrings::QRaceSexMenu   interfacestrings.cpp:92
namespace f4m_14204c0f0 {
extern int DAT_146577b18;
extern unsigned char RaceSexMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QRaceSexMenu_2_destroy_RaceSexMenuStr();

void* InterfaceStrings_QRaceSexMenu()
{
    if ((DAT_146577b18 & 1) == 0)
    {
        DAT_146577b18 = DAT_146577b18 | 1;
        BSFixedString_ctor(RaceSexMenuStr_f, "RaceSexMenu");
        atexit_f(QRaceSexMenu_2_destroy_RaceSexMenuStr);
    }
    return RaceSexMenuStr_f;
}
}   // namespace f4m_14204c0f0

// @f4 0x14204c140
// InterfaceStrings::QRefreshMenu   interfacestrings.cpp:93
namespace f4m_14204c150 {
extern int DAT_146577b28;
extern unsigned char RefreshMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QRefreshMenu_2_destroy_RefreshMenuStr();

void* InterfaceStrings_QRefreshMenu()
{
    if ((DAT_146577b28 & 1) == 0)
    {
        DAT_146577b28 = DAT_146577b28 | 1;
        BSFixedString_ctor(RefreshMenuStr_f, "RefreshMenu");
        atexit_f(QRefreshMenu_2_destroy_RefreshMenuStr);
    }
    return RefreshMenuStr_f;
}
}   // namespace f4m_14204c150

// @f4 0x14204c1a0
// InterfaceStrings::QScopeMenu   interfacestrings.cpp:94
namespace f4m_14204c1b0 {
extern int DAT_146577b38;
extern unsigned char ScopeMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QScopeMenu_2_destroy_ScopeMenuStr();

void* InterfaceStrings_QScopeMenu()
{
    if ((DAT_146577b38 & 1) == 0)
    {
        DAT_146577b38 = DAT_146577b38 | 1;
        BSFixedString_ctor(ScopeMenuStr_f, "ScopeMenu");
        atexit_f(QScopeMenu_2_destroy_ScopeMenuStr);
    }
    return ScopeMenuStr_f;
}
}   // namespace f4m_14204c1b0

// @f4 0x14204c200
// InterfaceStrings::QShowJournal   interfacestrings.cpp:95
namespace f4m_14204c210 {
struct FixedString
{
    const char* text;
};

extern FixedString ShowJournalStr_f;
extern uint32_t DAT_146577b48;
void QShowJournal_2_destroy_ShowJournalStr();
int atexit_f(void (*cleanup)());
FixedString* BSFixedString_ctor(FixedString* string, const char* text);

const FixedString* InterfaceStrings_QShowJournal()
{
    if (!(DAT_146577b48 & 1))
    {
        DAT_146577b48 |= 1;
        BSFixedString_ctor(&ShowJournalStr_f, "ShowJournal");
        atexit_f(QShowJournal_2_destroy_ShowJournalStr);
    }
    return &ShowJournalStr_f;
}
}   // namespace f4m_14204c210

// @f4 0x14204c260
// InterfaceStrings::QSitWaitMenu   interfacestrings.cpp:96
namespace f4m_14204c270 {
extern int DAT_146577b58;
extern unsigned char SitWaitMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSitWaitMenu_2_destroy_SitWaitMenuStr();

void* InterfaceStrings_QSitWaitMenu()
{
    if ((DAT_146577b58 & 1) == 0)
    {
        DAT_146577b58 = DAT_146577b58 | 1;
        BSFixedString_ctor(SitWaitMenuStr_f, "SitWaitMenu");
        atexit_f(QSitWaitMenu_2_destroy_SitWaitMenuStr);
    }
    return SitWaitMenuStr_f;
}
}   // namespace f4m_14204c270

// @f4 0x14204c2c0
// InterfaceStrings::QSleepWaitMenu   interfacestrings.cpp:97
namespace f4m_14204c2d0 {
extern int DAT_146577b68;
extern unsigned char SleepWaitMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSleepWaitMenu_2_destroy_SleepWaitMenuStr();

void* InterfaceStrings_QSleepWaitMenu()
{
    if ((DAT_146577b68 & 1) == 0)
    {
        DAT_146577b68 = DAT_146577b68 | 1;
        BSFixedString_ctor(SleepWaitMenuStr_f, "SleepWaitMenu");
        atexit_f(QSleepWaitMenu_2_destroy_SleepWaitMenuStr);
    }
    return SleepWaitMenuStr_f;
}
}   // namespace f4m_14204c2d0

// @f4 0x14204c320
// InterfaceStrings::QSoundMenuCancel   interfacestrings.cpp:98
namespace f4m_14204c330 {
extern int DAT_146577b78;
extern unsigned char SoundMenuCancelStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSoundMenuCancel_2_destroy_SoundMenuCancelStr();

void* InterfaceStrings_QSoundMenuCancel()
{
    if ((DAT_146577b78 & 1) == 0)
    {
        DAT_146577b78 = DAT_146577b78 | 1;
        BSFixedString_ctor(SoundMenuCancelStr_f, "SoundMenuCancel");
        atexit_f(QSoundMenuCancel_2_destroy_SoundMenuCancelStr);
    }
    return SoundMenuCancelStr_f;
}
}   // namespace f4m_14204c330

// @f4 0x14204c380
// InterfaceStrings::QSoundMenuOK   interfacestrings.cpp:99
namespace f4m_14204c390 {
extern int DAT_146577b88;
extern unsigned char SoundMenuOKStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSoundMenuOK_2_destroy_SoundMenuOKStr();

void* InterfaceStrings_QSoundMenuOK()
{
    if ((DAT_146577b88 & 1) == 0)
    {
        DAT_146577b88 = DAT_146577b88 | 1;
        BSFixedString_ctor(SoundMenuOKStr_f, "SoundMenuOK");
        atexit_f(QSoundMenuOK_2_destroy_SoundMenuOKStr);
    }
    return SoundMenuOKStr_f;
}
}   // namespace f4m_14204c390

// @f4 0x14204c3e0
// InterfaceStrings::QSPECIALMenu   interfacestrings.cpp:100
namespace f4m_14204c3f0 {
extern int DAT_146577b98;
extern unsigned char SPECIALMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSPECIALMenu_2_destroy_SPECIALMenuStr();

void* InterfaceStrings_QSPECIALMenu()
{
    if ((DAT_146577b98 & 1) == 0)
    {
        DAT_146577b98 = DAT_146577b98 | 1;
        BSFixedString_ctor(SPECIALMenuStr_f, "SPECIALMenu");
        atexit_f(QSPECIALMenu_2_destroy_SPECIALMenuStr);
    }
    return SPECIALMenuStr_f;
}
}   // namespace f4m_14204c3f0

// @f4 0x14204c440
// InterfaceStrings::QStatsMenu   interfacestrings.cpp:101
namespace f4m_14204c450 {
extern int DAT_146577ba8;
extern unsigned char StatsMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QStatsMenu_2_destroy_StatsMenuStr();

void* InterfaceStrings_QStatsMenu()
{
    if ((DAT_146577ba8 & 1) == 0)
    {
        DAT_146577ba8 = DAT_146577ba8 | 1;
        BSFixedString_ctor(StatsMenuStr_f, "StatsMenu");
        atexit_f(QStatsMenu_2_destroy_StatsMenuStr);
    }
    return StatsMenuStr_f;
}
}   // namespace f4m_14204c450

// @f4 0x14204c4a0
// InterfaceStrings::QStreamingInstallMenu   interfacestrings.cpp:102
namespace f4m_14204c4b0 {
extern int DAT_146577bb8;
extern unsigned char StreamingInstallMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QStreamingInstallMenu_2_destroy_StreamingInstallMenuStr();

void* InterfaceStrings_QStreamingInstallMenu()
{
    if ((DAT_146577bb8 & 1) == 0)
    {
        DAT_146577bb8 = DAT_146577bb8 | 1;
        BSFixedString_ctor(StreamingInstallMenuStr_f, "StreamingInstallMenu");
        atexit_f(QStreamingInstallMenu_2_destroy_StreamingInstallMenuStr);
    }
    return StreamingInstallMenuStr_f;
}
}   // namespace f4m_14204c4b0

// @f4 0x14204c500
// InterfaceStrings::QTerminalHolotapeMenu   interfacestrings.cpp:103
namespace f4m_14204c510 {
extern int DAT_146577bc8;
extern unsigned char TerminalHolotapeMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTerminalHolotapeMenu_2_destroy_TerminalHolotapeMenuStr();

void* InterfaceStrings_QTerminalHolotapeMenu()
{
    if ((DAT_146577bc8 & 1) == 0)
    {
        DAT_146577bc8 = DAT_146577bc8 | 1;
        BSFixedString_ctor(TerminalHolotapeMenuStr_f, "TerminalHolotapeMenu");
        atexit_f(QTerminalHolotapeMenu_2_destroy_TerminalHolotapeMenuStr);
    }
    return TerminalHolotapeMenuStr_f;
}
}   // namespace f4m_14204c510

// @f4 0x14204c560
// InterfaceStrings::QTerminalMenu   interfacestrings.cpp:104
namespace f4m_14204c570 {
extern int DAT_146577bd8;
extern unsigned char TerminalMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTerminalMenu_2_destroy_TerminalMenuStr();

void* InterfaceStrings_QTerminalMenu()
{
    if ((DAT_146577bd8 & 1) == 0)
    {
        DAT_146577bd8 = DAT_146577bd8 | 1;
        BSFixedString_ctor(TerminalMenuStr_f, "TerminalMenu");
        atexit_f(QTerminalMenu_2_destroy_TerminalMenuStr);
    }
    return TerminalMenuStr_f;
}
}   // namespace f4m_14204c570

// @f4 0x14204c5c0
// InterfaceStrings::QTerminalRenderOverride   interfacestrings.cpp:105
namespace f4m_14204c5d0 {
extern int DAT_146577be8;
extern unsigned char TerminalRenderOverrideStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTerminalRenderOverride_2_destroy_TerminalRenderOverrideStr();

void* InterfaceStrings_QTerminalRenderOverride()
{
    if ((DAT_146577be8 & 1) == 0)
    {
        DAT_146577be8 = DAT_146577be8 | 1;
        BSFixedString_ctor(TerminalRenderOverrideStr_f, "TerminalRenderOverride");
        atexit_f(QTerminalRenderOverride_2_destroy_TerminalRenderOverrideStr);
    }
    return TerminalRenderOverrideStr_f;
}
}   // namespace f4m_14204c5d0

// @f4 0x14204c620
// InterfaceStrings::QTextureWidget   interfacestrings.cpp:106
namespace f4m_14204c630 {
extern int DAT_146577bf8;
extern unsigned char TextureWidgetStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTextureWidget_2_destroy_TextureWidgetStr();

void* InterfaceStrings_QTextureWidget()
{
    if ((DAT_146577bf8 & 1) == 0)
    {
        DAT_146577bf8 = DAT_146577bf8 | 1;
        BSFixedString_ctor(TextureWidgetStr_f, "TextureWidget");
        atexit_f(QTextureWidget_2_destroy_TextureWidgetStr);
    }
    return TextureWidgetStr_f;
}
}   // namespace f4m_14204c630

// @f4 0x14204c680
// InterfaceStrings::QTextWidget   interfacestrings.cpp:107
namespace f4m_14204c690 {
extern int DAT_146577c08;
extern unsigned char TextWidgetStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTextWidget_2_destroy_TextWidgetStr();

void* InterfaceStrings_QTextWidget()
{
    if ((DAT_146577c08 & 1) == 0)
    {
        DAT_146577c08 = DAT_146577c08 | 1;
        BSFixedString_ctor(TextWidgetStr_f, "TextWidget");
        atexit_f(QTextWidget_2_destroy_TextWidgetStr);
    }
    return TextWidgetStr_f;
}
}   // namespace f4m_14204c690

// @f4 0x14204c6e0
// InterfaceStrings::QTitleSequenceMenu   interfacestrings.cpp:108
namespace f4m_14204c6f0 {
extern int DAT_146577c18;
extern unsigned char TitleSequenceMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTitleSequenceMenu_2_destroy_TitleSequenceMenuStr();

void* InterfaceStrings_QTitleSequenceMenu()
{
    if ((DAT_146577c18 & 1) == 0)
    {
        DAT_146577c18 = DAT_146577c18 | 1;
        BSFixedString_ctor(TitleSequenceMenuStr_f, "TitleSequenceMenu");
        atexit_f(QTitleSequenceMenu_2_destroy_TitleSequenceMenuStr);
    }
    return TitleSequenceMenuStr_f;
}
}   // namespace f4m_14204c6f0

// @f4 0x14204c740
// InterfaceStrings::QTopMenu   interfacestrings.cpp:109
namespace f4m_14204c750 {
extern int DAT_146577c28;
extern unsigned char TopMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTopMenu_2_destroy_TopMenuStr();

void* InterfaceStrings_QTopMenu()
{
    if ((DAT_146577c28 & 1) == 0)
    {
        DAT_146577c28 = DAT_146577c28 | 1;
        BSFixedString_ctor(TopMenuStr_f, "TopMenu");
        atexit_f(QTopMenu_2_destroy_TopMenuStr);
    }
    return TopMenuStr_f;
}
}   // namespace f4m_14204c750

// @f4 0x14204c7a0
// InterfaceStrings::QTutorialMenu   interfacestrings.cpp:110
namespace f4m_14204c7b0 {
// Lazily builds the static "TutorialMenu" name string and returns it.
// src: string "TutorialMenu"
extern unsigned int DAT_146577c38;
extern void* TutorialMenuStr_f;
extern "C" void QTutorialMenu_2_destroy_TutorialMenuStr();
void BSFixedString_ctor(void** str, const char* text);
int atexit_f(void (*fn)());

void** InterfaceStrings_QTutorialMenu()
{
    if (!(DAT_146577c38 & 1)) {
        DAT_146577c38 |= 1;
        BSFixedString_ctor(&TutorialMenuStr_f, "TutorialMenu");
        atexit_f(QTutorialMenu_2_destroy_TutorialMenuStr);
    }
    return &TutorialMenuStr_f;
}
}   // namespace f4m_14204c7b0

// @f4 0x14204c800
// InterfaceStrings::QTweenMenu   interfacestrings.cpp:111
namespace f4m_14204c810 {
extern int DAT_146577c48;
extern unsigned char TweenMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTweenMenu_2_destroy_TweenMenuStr();

void* InterfaceStrings_QTweenMenu()
{
    if ((DAT_146577c48 & 1) == 0)
    {
        DAT_146577c48 = DAT_146577c48 | 1;
        BSFixedString_ctor(TweenMenuStr_f, "TweenMenu");
        atexit_f(QTweenMenu_2_destroy_TweenMenuStr);
    }
    return TweenMenuStr_f;
}
}   // namespace f4m_14204c810

// @f4 0x14204c860
// InterfaceStrings::QVATSMenu   interfacestrings.cpp:112
namespace f4m_14204c870 {
extern int DAT_146577c58;
extern unsigned char VATSMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QVATSMenu_2_destroy_VATSMenuStr();

void* InterfaceStrings_QVATSMenu()
{
    if ((DAT_146577c58 & 1) == 0)
    {
        DAT_146577c58 = DAT_146577c58 | 1;
        BSFixedString_ctor(VATSMenuStr_f, "VATSMenu");
        atexit_f(QVATSMenu_2_destroy_VATSMenuStr);
    }
    return VATSMenuStr_f;
}
}   // namespace f4m_14204c870

// @f4 0x14204c8c0
// InterfaceStrings::QVertibirdMenu   interfacestrings.cpp:113
namespace f4m_14204c8d0 {
extern int DAT_146577c68;
extern unsigned char VertibirdMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QVertibirdMenu_2_destroy_VertibirdMenuStr();

void* InterfaceStrings_QVertibirdMenu()
{
    if ((DAT_146577c68 & 1) == 0)
    {
        DAT_146577c68 = DAT_146577c68 | 1;
        BSFixedString_ctor(VertibirdMenuStr_f, "VertibirdMenu");
        atexit_f(QVertibirdMenu_2_destroy_VertibirdMenuStr);
    }
    return VertibirdMenuStr_f;
}
}   // namespace f4m_14204c8d0

// @f4 0x14204c920
// InterfaceStrings::QVignetteMenu   interfacestrings.cpp:114
namespace f4m_14204c930 {
extern int DAT_146577c78;
extern unsigned char VignetteMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QVignetteMenu_2_destroy_VignetteMenuStr();

void* InterfaceStrings_QVignetteMenu()
{
    if ((DAT_146577c78 & 1) == 0)
    {
        DAT_146577c78 = DAT_146577c78 | 1;
        BSFixedString_ctor(VignetteMenuStr_f, "VignetteMenu");
        atexit_f(QVignetteMenu_2_destroy_VignetteMenuStr);
    }
    return VignetteMenuStr_f;
}
}   // namespace f4m_14204c930

// @f4 0x14204c980
// InterfaceStrings::QVoiceHolotape   interfacestrings.cpp:115
namespace f4m_14204c990 {
struct FixedString
{
    const char* text;
};

extern FixedString VoiceHolotapeStr_f;
extern uint32_t DAT_146577c88;

void BSFixedString_ctor(FixedString* destination, const char* text);
void QVoiceHolotape_2_destroy_VoiceHolotapeStr();
int atexit_f(void (*cleanup)());
FixedString* InterfaceStrings_QVoiceHolotape()
{
    if (!(DAT_146577c88 & 1u))
    {
        DAT_146577c88 |= 1u;
        BSFixedString_ctor(&VoiceHolotapeStr_f, "VoiceHolotape");
        atexit_f(QVoiceHolotape_2_destroy_VoiceHolotapeStr);
    }
    return &VoiceHolotapeStr_f;
}
}   // namespace f4m_14204c990

// @f4 0x14204c9e0
// InterfaceStrings::QWorkshop_CaravanMenu   interfacestrings.cpp:116
namespace f4m_14204c9f0 {
extern int DAT_146577c98;
extern unsigned char Workshop_CaravanMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QWorkshop_CaravanMenu_2_destroy_Workshop_CaravanMenuStr();

void* InterfaceStrings_QWorkshop_CaravanMenu()
{
    if ((DAT_146577c98 & 1) == 0)
    {
        DAT_146577c98 = DAT_146577c98 | 1;
        BSFixedString_ctor(Workshop_CaravanMenuStr_f, "Workshop_CaravanMenu");
        atexit_f(QWorkshop_CaravanMenu_2_destroy_Workshop_CaravanMenuStr);
    }
    return Workshop_CaravanMenuStr_f;
}
}   // namespace f4m_14204c9f0

// @f4 0x14204ca40
// InterfaceStrings::QWorkshopMenu   interfacestrings.cpp:117
namespace f4m_14204ca50 {
extern int DAT_146577ca8;
extern unsigned char WorkshopMenuStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QWorkshopMenu_2_destroy_WorkshopMenuStr();

void* InterfaceStrings_QWorkshopMenu()
{
    if ((DAT_146577ca8 & 1) == 0)
    {
        DAT_146577ca8 = DAT_146577ca8 | 1;
        BSFixedString_ctor(WorkshopMenuStr_f, "WorkshopMenu");
        atexit_f(QWorkshopMenu_2_destroy_WorkshopMenuStr);
    }
    return WorkshopMenuStr_f;
}
}   // namespace f4m_14204ca50

// @f4 0x14204caa0
// InterfaceStrings::QBackgroundScreenModel   interfacestrings.cpp:118
namespace f4m_14204cab0 {
extern int DAT_146577cb8;
extern unsigned char BackgroundScreenModelStr_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QBackgroundScreenModel_2_destroy_BackgroundScreenModelStr();

void* InterfaceStrings_QBackgroundScreenModel()
{
    if ((DAT_146577cb8 & 1) == 0)
    {
        DAT_146577cb8 = DAT_146577cb8 | 1;
        BSFixedString_ctor(BackgroundScreenModelStr_f, "BackgroundScreenModel");
        atexit_f(QBackgroundScreenModel_2_destroy_BackgroundScreenModelStr);
    }
    return BackgroundScreenModelStr_f;
}
}   // namespace f4m_14204cab0

// @f4 0x142c00ac0
// `InterfaceStrings::QBSOverlayMenu'::`2'::`dynamic atexit destructor for 'BSOverlayMenuStr''
namespace f4m_142c00ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSOverlayMenuStr_f;
void BSFixedString_dtor(void *object);

void QBSOverlayMenu_2_destroy_BSOverlayMenuStr() { BSFixedString_dtor(&BSOverlayMenuStr_f); }
}   // namespace f4m_142c00ad0

// @f4 0x142c00ad0
// `InterfaceStrings::QBackgroundScreenModel'::`2'::`dynamic atexit destructor for 'BackgroundScreenModelStr''
namespace f4m_142c00ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BackgroundScreenModelStr_f;
void BSFixedString_dtor(void *object);

void QBackgroundScreenModel_2_destroy_BackgroundScreenModelStr() { BSFixedString_dtor(&BackgroundScreenModelStr_f); }
}   // namespace f4m_142c00ae0

// @f4 0x142c00ae0
// `InterfaceStrings::QBarterMenu'::`2'::`dynamic atexit destructor for 'BarterMenuStr''
namespace f4m_142c00af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BarterMenuStr_f;
void BSFixedString_dtor(void *object);

void QBarterMenu_2_destroy_BarterMenuStr() { BSFixedString_dtor(&BarterMenuStr_f); }
}   // namespace f4m_142c00af0

// @f4 0x142c00af0
// `InterfaceStrings::QBookMenu'::`2'::`dynamic atexit destructor for 'BookMenuStr''
namespace f4m_142c00b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BookMenuStr_f;
void BSFixedString_dtor(void *object);

void QBookMenu_2_destroy_BookMenuStr() { BSFixedString_dtor(&BookMenuStr_f); }
}   // namespace f4m_142c00b00

// @f4 0x142c00b00
// `InterfaceStrings::QButtonBarMenu'::`2'::`dynamic atexit destructor for 'ButtonBarMenuStr''
namespace f4m_142c00b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ButtonBarMenuStr_f;
void BSFixedString_dtor(void *object);

void QButtonBarMenu_2_destroy_ButtonBarMenuStr() { BSFixedString_dtor(&ButtonBarMenuStr_f); }
}   // namespace f4m_142c00b10

// @f4 0x142c00b10
// `InterfaceStrings::QButtonBarWidget'::`2'::`dynamic atexit destructor for 'ButtonBarWidgetStr''
namespace f4m_142c00b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ButtonBarWidgetStr_f;
void BSFixedString_dtor(void *object);

void QButtonBarWidget_2_destroy_ButtonBarWidgetStr() { BSFixedString_dtor(&ButtonBarWidgetStr_f); }
}   // namespace f4m_142c00b20

// @f4 0x142c00b20
// `InterfaceStrings::QCloseMenu'::`2'::`dynamic atexit destructor for 'CloseMenuStr''
namespace f4m_142c00b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CloseMenuStr_f;
void BSFixedString_dtor(void *object);

void QCloseMenu_2_destroy_CloseMenuStr() { BSFixedString_dtor(&CloseMenuStr_f); }
}   // namespace f4m_142c00b30

// @f4 0x142c00b30
// `InterfaceStrings::QClosingAllMenus'::`2'::`dynamic atexit destructor for 'ClosingAllMenusStr''
namespace f4m_142c00b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ClosingAllMenusStr_f;
void BSFixedString_dtor(void *object);

void QClosingAllMenus_2_destroy_ClosingAllMenusStr() { BSFixedString_dtor(&ClosingAllMenusStr_f); }
}   // namespace f4m_142c00b40

// @f4 0x142c00b40
// `InterfaceStrings::QConsoleNativeUIMenu'::`2'::`dynamic atexit destructor for 'ConsoleNativeUIMenuStr''
namespace f4m_142c00b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConsoleNativeUIMenuStr_f;
void BSFixedString_dtor(void *object);

void QConsoleNativeUIMenu_2_destroy_ConsoleNativeUIMenuStr() { BSFixedString_dtor(&ConsoleNativeUIMenuStr_f); }
}   // namespace f4m_142c00b50

// @f4 0x142c00b50
// `InterfaceStrings::QConsole'::`2'::`dynamic atexit destructor for 'ConsoleStr''
namespace f4m_142c00b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConsoleStr_f;
void BSFixedString_dtor(void *object);

void QConsole_2_destroy_ConsoleStr() { BSFixedString_dtor(&ConsoleStr_f); }
}   // namespace f4m_142c00b60

// @f4 0x142c00b60
// `InterfaceStrings::QContainerMenu'::`2'::`dynamic atexit destructor for 'ContainerMenuStr''
namespace f4m_142c00b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ContainerMenuStr_f;
void BSFixedString_dtor(void *object);

void QContainerMenu_2_destroy_ContainerMenuStr() { BSFixedString_dtor(&ContainerMenuStr_f); }
}   // namespace f4m_142c00b70

// @f4 0x142c00b70
// `InterfaceStrings::QCookingMenu'::`2'::`dynamic atexit destructor for 'CookingMenuStr''
namespace f4m_142c00b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CookingMenuStr_f;
void BSFixedString_dtor(void *object);

void QCookingMenu_2_destroy_CookingMenuStr() { BSFixedString_dtor(&CookingMenuStr_f); }
}   // namespace f4m_142c00b80

// @f4 0x142c00b80
// `InterfaceStrings::QCraftingMenu'::`2'::`dynamic atexit destructor for 'CraftingMenuStr''
namespace f4m_142c00b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CraftingMenuStr_f;
void BSFixedString_dtor(void *object);

void QCraftingMenu_2_destroy_CraftingMenuStr() { BSFixedString_dtor(&CraftingMenuStr_f); }
}   // namespace f4m_142c00b90

// @f4 0x142c00b90
// `InterfaceStrings::QCreationClubMenu'::`2'::`dynamic atexit destructor for 'CreationClubMenuStr''
namespace f4m_142c00ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CreationClubMenuStr_f;
void BSFixedString_dtor(void *object);

void QCreationClubMenu_2_destroy_CreationClubMenuStr() { BSFixedString_dtor(&CreationClubMenuStr_f); }
}   // namespace f4m_142c00ba0

// @f4 0x142c00ba0
// `InterfaceStrings::QCreditsMenu'::`2'::`dynamic atexit destructor for 'CreditsMenuStr''
namespace f4m_142c00bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CreditsMenuStr_f;
void BSFixedString_dtor(void *object);

void QCreditsMenu_2_destroy_CreditsMenuStr() { BSFixedString_dtor(&CreditsMenuStr_f); }
}   // namespace f4m_142c00bb0

// @f4 0x142c00bb0
// `InterfaceStrings::QCursorMenu'::`2'::`dynamic atexit destructor for 'CursorMenuStr''
namespace f4m_142c00bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CursorMenuStr_f;
void BSFixedString_dtor(void *object);

void QCursorMenu_2_destroy_CursorMenuStr() { BSFixedString_dtor(&CursorMenuStr_f); }
}   // namespace f4m_142c00bc0

// @f4 0x142c00bc0
// `InterfaceStrings::QDebugTextMenu'::`2'::`dynamic atexit destructor for 'DebugTextMenuStr''
namespace f4m_142c00bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DebugTextMenuStr_f;
void BSFixedString_dtor(void *object);

void QDebugTextMenu_2_destroy_DebugTextMenuStr() { BSFixedString_dtor(&DebugTextMenuStr_f); }
}   // namespace f4m_142c00bd0

// @f4 0x142c00bd0
// `InterfaceStrings::QDialogueHideButtons'::`2'::`dynamic atexit destructor for 'DialogueHideButtonsStr''
namespace f4m_142c00be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueHideButtonsStr_f;
void BSFixedString_dtor(void *object);

void QDialogueHideButtons_2_destroy_DialogueHideButtonsStr() { BSFixedString_dtor(&DialogueHideButtonsStr_f); }
}   // namespace f4m_142c00be0

// @f4 0x142c00be0
// `InterfaceStrings::QDialogueInDialogueCamera'::`2'::`dynamic atexit destructor for 'DialogueInDialogueCameraStr''
namespace f4m_142c00bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueInDialogueCameraStr_f;
void BSFixedString_dtor(void *object);

void QDialogueInDialogueCamera_2_destroy_DialogueInDialogueCameraStr_2() { BSFixedString_dtor(&DialogueInDialogueCameraStr_f); }
}   // namespace f4m_142c00bf0

// @f4 0x142c00bf0
// `InterfaceStrings::QDialogueLookingAtSpeaker'::`2'::`dynamic atexit destructor for 'DialogueLookingAtSpeakerStr''
namespace f4m_142c00c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueLookingAtSpeakerStr_f;
void BSFixedString_dtor(void *object);

void QDialogueLookingAtSpeaker_2_destroy_DialogueLookingAtSpeakerStr() { BSFixedString_dtor(&DialogueLookingAtSpeakerStr_f); }
}   // namespace f4m_142c00c00

// @f4 0x142c00c00
// `InterfaceStrings::QDialogueMenu'::`2'::`dynamic atexit destructor for 'DialogueMenuStr''
namespace f4m_142c00c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueMenuStr_f;
void BSFixedString_dtor(void *object);

void QDialogueMenu_2_destroy_DialogueMenuStr() { BSFixedString_dtor(&DialogueMenuStr_f); }
}   // namespace f4m_142c00c10

// @f4 0x142c00c10
// `InterfaceStrings::QDialogueSetButtonText'::`2'::`dynamic atexit destructor for 'DialogueSetButtonTextStr''
namespace f4m_142c00c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueSetButtonTextStr_f;
void BSFixedString_dtor(void *object);

void QDialogueSetButtonText_2_destroy_DialogueSetButtonTextStr() { BSFixedString_dtor(&DialogueSetButtonTextStr_f); }
}   // namespace f4m_142c00c20

// @f4 0x142c00c20
// `InterfaceStrings::QDialogueShowButtons'::`2'::`dynamic atexit destructor for 'DialogueShowButtonsStr''
namespace f4m_142c00c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueShowButtonsStr_f;
void BSFixedString_dtor(void *object);

void QDialogueShowButtons_2_destroy_DialogueShowButtonsStr() { BSFixedString_dtor(&DialogueShowButtonsStr_f); }
}   // namespace f4m_142c00c30

// @f4 0x142c00c30
// `InterfaceStrings::QDialogueShowSpeechChallenge'::`2'::`dynamic atexit destructor for 'DialogueShowSpeechChallengeStr''
namespace f4m_142c00c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueShowSpeechChallengeStr_f;
void BSFixedString_dtor(void *object);

void QDialogueShowSpeechChallenge_2_destroy_DialogueShowSpeechChallengeStr() { BSFixedString_dtor(&DialogueShowSpeechChallengeStr_f); }
}   // namespace f4m_142c00c40

// @f4 0x142c00c40
// `InterfaceStrings::QExamineConfirmMenu'::`2'::`dynamic atexit destructor for 'ExamineConfirmMenuStr''
namespace f4m_142c00c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExamineConfirmMenuStr_f;
void BSFixedString_dtor(void *object);

void QExamineConfirmMenu_2_destroy_ExamineConfirmMenuStr_2() { BSFixedString_dtor(&ExamineConfirmMenuStr_f); }
}   // namespace f4m_142c00c50

// @f4 0x142c00c50
// `InterfaceStrings::QExamineMenuItem3D'::`2'::`dynamic atexit destructor for 'ExamineMenuItem3DStr''
namespace f4m_142c00c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExamineMenuItem3DStr_f;
void BSFixedString_dtor(void *object);

void QExamineMenuItem3D_2_destroy_ExamineMenuItem3DStr() { BSFixedString_dtor(&ExamineMenuItem3DStr_f); }
}   // namespace f4m_142c00c60

// @f4 0x142c00c60
// `InterfaceStrings::QExamineMenu'::`2'::`dynamic atexit destructor for 'ExamineMenuStr''
namespace f4m_142c00c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExamineMenuStr_f;
void BSFixedString_dtor(void *object);

void QExamineMenu_2_destroy_ExamineMenuStr() { BSFixedString_dtor(&ExamineMenuStr_f); }
}   // namespace f4m_142c00c70

// @f4 0x142c00c70
// `InterfaceStrings::QFaderMenu'::`2'::`dynamic atexit destructor for 'FaderMenuStr''
namespace f4m_142c00c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FaderMenuStr_f;
void BSFixedString_dtor(void *object);

void QFaderMenu_2_destroy_FaderMenuStr() { BSFixedString_dtor(&FaderMenuStr_f); }
}   // namespace f4m_142c00c80

// @f4 0x142c00c80
// `InterfaceStrings::QFavoritesMenu'::`2'::`dynamic atexit destructor for 'FavoritesMenuStr''
namespace f4m_142c00c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FavoritesMenuStr_f;
void BSFixedString_dtor(void *object);

void QFavoritesMenu_2_destroy_FavoritesMenuStr_2() { BSFixedString_dtor(&FavoritesMenuStr_f); }
}   // namespace f4m_142c00c90

// @f4 0x142c00c90
// `InterfaceStrings::QFlatScreenModel'::`2'::`dynamic atexit destructor for 'FlatScreenModelStr''
namespace f4m_142c00ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlatScreenModelStr_f;
void BSFixedString_dtor(void *object);

void QFlatScreenModel_2_destroy_FlatScreenModelStr() { BSFixedString_dtor(&FlatScreenModelStr_f); }
}   // namespace f4m_142c00ca0

// @f4 0x142c00ca0
// `InterfaceStrings::QFloatingQuestMarkers'::`2'::`dynamic atexit destructor for 'FloatingQuestMarkersStr''
namespace f4m_142c00cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FloatingQuestMarkersStr_f;
void BSFixedString_dtor(void *object);

void QFloatingQuestMarkers_2_destroy_FloatingQuestMarkersStr() { BSFixedString_dtor(&FloatingQuestMarkersStr_f); }
}   // namespace f4m_142c00cb0

// @f4 0x142c00cb0
// `InterfaceStrings::QGenericMenu'::`2'::`dynamic atexit destructor for 'GenericMenuStr''
namespace f4m_142c00cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenuStr_f;
void BSFixedString_dtor(void *object);

void QGenericMenu_2_destroy_GenericMenuStr() { BSFixedString_dtor(&GenericMenuStr_f); }
}   // namespace f4m_142c00cc0

// @f4 0x142c00cc0
// `InterfaceStrings::QGraphWidget'::`2'::`dynamic atexit destructor for 'GraphWidgetStr''
namespace f4m_142c00cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GraphWidgetStr_f;
void BSFixedString_dtor(void *object);

void QGraphWidget_2_destroy_GraphWidgetStr() { BSFixedString_dtor(&GraphWidgetStr_f); }
}   // namespace f4m_142c00cd0

// @f4 0x142c00cd0
// `InterfaceStrings::QHUDCamData'::`2'::`dynamic atexit destructor for 'HUDCamDataStr''
namespace f4m_142c00ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCamDataStr_f;
void BSFixedString_dtor(void *object);

void QHUDCamData_2_destroy_HUDCamDataStr() { BSFixedString_dtor(&HUDCamDataStr_f); }
}   // namespace f4m_142c00ce0

// @f4 0x142c00ce0
// `InterfaceStrings::QHUDMenu'::`2'::`dynamic atexit destructor for 'HUDMenuStr''
namespace f4m_142c00cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDMenuStr_f;
void BSFixedString_dtor(void *object);

void QHUDMenu_2_destroy_HUDMenuStr() { BSFixedString_dtor(&HUDMenuStr_f); }
}   // namespace f4m_142c00cf0

// @f4 0x142c00cf0
// `InterfaceStrings::QHUDScreenModel'::`2'::`dynamic atexit destructor for 'HUDScreenModelStr''
namespace f4m_142c00d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDScreenModelStr_f;
void BSFixedString_dtor(void *object);

void QHUDScreenModel_2_destroy_HUDScreenModelStr() { BSFixedString_dtor(&HUDScreenModelStr_f); }
}   // namespace f4m_142c00d00

// @f4 0x142c00d00
// `InterfaceStrings::QInventoryMenu'::`2'::`dynamic atexit destructor for 'InventoryMenuStr''
namespace f4m_142c00d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InventoryMenuStr_f;
void BSFixedString_dtor(void *object);

void QInventoryMenu_2_destroy_InventoryMenuStr() { BSFixedString_dtor(&InventoryMenuStr_f); }
}   // namespace f4m_142c00d10

// @f4 0x142c00d10
// `InterfaceStrings::QJournalSetttingsSaved'::`2'::`dynamic atexit destructor for 'JournalSetttingsSavedStr''
namespace f4m_142c00d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JournalSetttingsSavedStr_f;
void BSFixedString_dtor(void *object);

void QJournalSetttingsSaved_2_destroy_JournalSetttingsSavedStr() { BSFixedString_dtor(&JournalSetttingsSavedStr_f); }
}   // namespace f4m_142c00d20

// @f4 0x142c00d20
// `InterfaceStrings::QKinectMenu'::`2'::`dynamic atexit destructor for 'KinectMenuStr''
namespace f4m_142c00d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KinectMenuStr_f;
void BSFixedString_dtor(void *object);

void QKinectMenu_2_destroy_KinectMenuStr() { BSFixedString_dtor(&KinectMenuStr_f); }
}   // namespace f4m_142c00d30

// @f4 0x142c00d30
// `InterfaceStrings::QLevelUpMenu'::`2'::`dynamic atexit destructor for 'LevelUpMenuStr''
namespace f4m_142c00d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LevelUpMenuStr_f;
void BSFixedString_dtor(void *object);

void QLevelUpMenu_2_destroy_LevelUpMenuStr() { BSFixedString_dtor(&LevelUpMenuStr_f); }
}   // namespace f4m_142c00d40

// @f4 0x142c00d40
// `InterfaceStrings::QLoadingMenuFadeIn'::`2'::`dynamic atexit destructor for 'LoadingMenuFadeInStr''
namespace f4m_142c00d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMenuFadeInStr_f;
void BSFixedString_dtor(void *object);

void QLoadingMenuFadeIn_2_destroy_LoadingMenuFadeInStr() { BSFixedString_dtor(&LoadingMenuFadeInStr_f); }
}   // namespace f4m_142c00d50

// @f4 0x142c00d50
// `InterfaceStrings::QLoadingMenuNewLocation'::`2'::`dynamic atexit destructor for 'LoadingMenuNewLocationStr''
namespace f4m_142c00d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMenuNewLocationStr_f;
void BSFixedString_dtor(void *object);

void QLoadingMenuNewLocation_2_destroy_LoadingMenuNewLocationStr() { BSFixedString_dtor(&LoadingMenuNewLocationStr_f); }
}   // namespace f4m_142c00d60

// @f4 0x142c00d60
// `InterfaceStrings::QLoadingMenu'::`2'::`dynamic atexit destructor for 'LoadingMenuStr''
namespace f4m_142c00d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMenuStr_f;
void BSFixedString_dtor(void *object);

void QLoadingMenu_2_destroy_LoadingMenuStr() { BSFixedString_dtor(&LoadingMenuStr_f); }
}   // namespace f4m_142c00d70

// @f4 0x142c00d70
// `InterfaceStrings::QLockpickingMenu3D'::`2'::`dynamic atexit destructor for 'LockpickingMenu3DStr''
namespace f4m_142c00d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LockpickingMenu3DStr_f;
void BSFixedString_dtor(void *object);

void QLockpickingMenu3D_2_destroy_LockpickingMenu3DStr() { BSFixedString_dtor(&LockpickingMenu3DStr_f); }
}   // namespace f4m_142c00d80

// @f4 0x142c00d80
// `InterfaceStrings::QLockpickingMenu'::`2'::`dynamic atexit destructor for 'LockpickingMenuStr''
namespace f4m_142c00d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LockpickingMenuStr_f;
void BSFixedString_dtor(void *object);

void QLockpickingMenu_2_destroy_LockpickingMenuStr() { BSFixedString_dtor(&LockpickingMenuStr_f); }
}   // namespace f4m_142c00d90

// @f4 0x142c00d90
// `InterfaceStrings::QLooksMenu'::`2'::`dynamic atexit destructor for 'LooksMenuStr''
namespace f4m_142c00da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LooksMenuStr_f;
void BSFixedString_dtor(void *object);

void QLooksMenu_2_destroy_LooksMenuStr() { BSFixedString_dtor(&LooksMenuStr_f); }
}   // namespace f4m_142c00da0

// @f4 0x142c00da0
// `InterfaceStrings::QMagicMenu'::`2'::`dynamic atexit destructor for 'MagicMenuStr''
namespace f4m_142c00db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicMenuStr_f;
void BSFixedString_dtor(void *object);

void QMagicMenu_2_destroy_MagicMenuStr() { BSFixedString_dtor(&MagicMenuStr_f); }
}   // namespace f4m_142c00db0

// @f4 0x142c00db0
// `InterfaceStrings::QMainMenu'::`2'::`dynamic atexit destructor for 'MainMenuStr''
namespace f4m_142c00dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenuStr_f;
void BSFixedString_dtor(void *object);

void QMainMenu_2_destroy_MainMenuStr() { BSFixedString_dtor(&MainMenuStr_f); }
}   // namespace f4m_142c00dc0

// @f4 0x142c00dc0
// `InterfaceStrings::QMapMenu'::`2'::`dynamic atexit destructor for 'MapMenuStr''
namespace f4m_142c00dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMenuStr_f;
void BSFixedString_dtor(void *object);

void QMapMenu_2_destroy_MapMenuStr() { BSFixedString_dtor(&MapMenuStr_f); }
}   // namespace f4m_142c00dd0

// @f4 0x142c00dd0
// `InterfaceStrings::QMenuTextureDegradeEvent'::`2'::`dynamic atexit destructor for 'MenuTextureDegradeEventStr''
namespace f4m_142c00de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuTextureDegradeEventStr_f;
void BSFixedString_dtor(void *object);

void QMenuTextureDegradeEvent_2_destroy_MenuTextureDegradeEventStr() { BSFixedString_dtor(&MenuTextureDegradeEventStr_f); }
}   // namespace f4m_142c00de0

// @f4 0x142c00de0
// `InterfaceStrings::QMessageBoxMenu'::`2'::`dynamic atexit destructor for 'MessageBoxMenuStr''
namespace f4m_142c00df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MessageBoxMenuStr_f;
void BSFixedString_dtor(void *object);

void QMessageBoxMenu_2_destroy_MessageBoxMenuStr() { BSFixedString_dtor(&MessageBoxMenuStr_f); }
}   // namespace f4m_142c00df0

// @f4 0x142c00df0
// `InterfaceStrings::QMultiActivateMenu'::`2'::`dynamic atexit destructor for 'MultiActivateMenuStr''
namespace f4m_142c00e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MultiActivateMenuStr_f;
void BSFixedString_dtor(void *object);

void QMultiActivateMenu_2_destroy_MultiActivateMenuStr() { BSFixedString_dtor(&MultiActivateMenuStr_f); }
}   // namespace f4m_142c00e00

// @f4 0x142c00e00
// `InterfaceStrings::QNoMenu'::`2'::`dynamic atexit destructor for 'NoMenuStr''
namespace f4m_142c00e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoMenuStr_f;
void BSFixedString_dtor(void *object);

void QNoMenu_2_destroy_NoMenuStr() { BSFixedString_dtor(&NoMenuStr_f); }
}   // namespace f4m_142c00e10

// @f4 0x142c00e10
// `InterfaceStrings::QOnPipboyOpening'::`2'::`dynamic atexit destructor for 'OnPipboyOpeningStr''
namespace f4m_142c00e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnPipboyOpeningStr_f;
void BSFixedString_dtor(void *object);

void QOnPipboyOpening_2_destroy_OnPipboyOpeningStr() { BSFixedString_dtor(&OnPipboyOpeningStr_f); }
}   // namespace f4m_142c00e20

// @f4 0x142c00e20
// `InterfaceStrings::QPauseMenuBackOutFromLoadGame'::`2'::`dynamic atexit destructor for 'PauseMenuBackOutFromLoadGameStr''
namespace f4m_142c00e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PauseMenuBackOutFromLoadGameStr_f;
void BSFixedString_dtor(void *object);

void QPauseMenuBackOutFromLoadGame_2_destroy_PauseMenuBackOutFromLoadGameStr() { BSFixedString_dtor(&PauseMenuBackOutFromLoadGameStr_f); }
}   // namespace f4m_142c00e30

// @f4 0x142c00e30
// `InterfaceStrings::QPauseMenu'::`2'::`dynamic atexit destructor for 'PauseMenuStr''
namespace f4m_142c00e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PauseMenuStr_f;
void BSFixedString_dtor(void *object);

void QPauseMenu_2_destroy_PauseMenuStr() { BSFixedString_dtor(&PauseMenuStr_f); }
}   // namespace f4m_142c00e40

// @f4 0x142c00e40
// `InterfaceStrings::QPipboyHolotapeMenu'::`2'::`dynamic atexit destructor for 'PipboyHolotapeMenuStr''
namespace f4m_142c00e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyHolotapeMenuStr_f;
void BSFixedString_dtor(void *object);

void QPipboyHolotapeMenu_2_destroy_PipboyHolotapeMenuStr() { BSFixedString_dtor(&PipboyHolotapeMenuStr_f); }
}   // namespace f4m_142c00e50

// @f4 0x142c00e50
// `InterfaceStrings::QPipboyMenu'::`2'::`dynamic atexit destructor for 'PipboyMenuStr''
namespace f4m_142c00e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMenuStr_f;
void BSFixedString_dtor(void *object);

void QPipboyMenu_2_destroy_PipboyMenuStr() { BSFixedString_dtor(&PipboyMenuStr_f); }
}   // namespace f4m_142c00e60

// @f4 0x142c00e60
// `InterfaceStrings::QPipboyOpeningSequenceMenu'::`2'::`dynamic atexit destructor for 'PipboyOpeningSequenceMenuStr''
namespace f4m_142c00e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyOpeningSequenceMenuStr_f;
void BSFixedString_dtor(void *object);

void QPipboyOpeningSequenceMenu_2_destroy_PipboyOpeningSequenceMenuStr() { BSFixedString_dtor(&PipboyOpeningSequenceMenuStr_f); }
}   // namespace f4m_142c00e70

// @f4 0x142c00e70
// `InterfaceStrings::QPlayBinkMenu'::`2'::`dynamic atexit destructor for 'PlayBinkMenuStr''
namespace f4m_142c00e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayBinkMenuStr_f;
void BSFixedString_dtor(void *object);

void QPlayBinkMenu_2_destroy_PlayBinkMenuStr() { BSFixedString_dtor(&PlayBinkMenuStr_f); }
}   // namespace f4m_142c00e80

// @f4 0x142c00e80
// `InterfaceStrings::QPowerArmorHUDMenu'::`2'::`dynamic atexit destructor for 'PowerArmorHUDMenuStr''
namespace f4m_142c00e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorHUDMenuStr_f;
void BSFixedString_dtor(void *object);

void QPowerArmorHUDMenu_2_destroy_PowerArmorHUDMenuStr() { BSFixedString_dtor(&PowerArmorHUDMenuStr_f); }
}   // namespace f4m_142c00e90

// @f4 0x142c00e90
// `InterfaceStrings::QPowerArmorModMenu'::`2'::`dynamic atexit destructor for 'PowerArmorModMenuStr''
namespace f4m_142c00ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorModMenuStr_f;
void BSFixedString_dtor(void *object);

void QPowerArmorModMenu_2_destroy_PowerArmorModMenuStr() { BSFixedString_dtor(&PowerArmorModMenuStr_f); }
}   // namespace f4m_142c00ea0

// @f4 0x142c00ea0
// `InterfaceStrings::QPreviousMod'::`2'::`dynamic atexit destructor for 'PreviousModStr''
namespace f4m_142c00eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PreviousModStr_f;
void BSFixedString_dtor(void *object);

void QPreviousMod_2_destroy_PreviousModStr_2() { BSFixedString_dtor(&PreviousModStr_f); }
}   // namespace f4m_142c00eb0

// @f4 0x142c00eb0
// `InterfaceStrings::QPreviousSelect'::`2'::`dynamic atexit destructor for 'PreviousSelectStr''
namespace f4m_142c00ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PreviousSelectStr_f;
void BSFixedString_dtor(void *object);

void QPreviousSelect_2_destroy_PreviousSelectStr() { BSFixedString_dtor(&PreviousSelectStr_f); }
}   // namespace f4m_142c00ec0

// @f4 0x142c00ec0
// `InterfaceStrings::QPromptMenu'::`2'::`dynamic atexit destructor for 'PromptMenuStr''
namespace f4m_142c00ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PromptMenuStr_f;
void BSFixedString_dtor(void *object);

void QPromptMenu_2_destroy_PromptMenuStr() { BSFixedString_dtor(&PromptMenuStr_f); }
}   // namespace f4m_142c00ed0

// @f4 0x142c00ed0
// `InterfaceStrings::QQuantityData'::`2'::`dynamic atexit destructor for 'QuantityDataStr''
namespace f4m_142c00ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuantityDataStr_f;
void BSFixedString_dtor(void *object);

void QQuantityData_2_destroy_QuantityDataStr() { BSFixedString_dtor(&QuantityDataStr_f); }
}   // namespace f4m_142c00ee0

// @f4 0x142c00ee0
// `InterfaceStrings::QQuantityMenu'::`2'::`dynamic atexit destructor for 'QuantityMenuStr''
namespace f4m_142c00ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuantityMenuStr_f;
void BSFixedString_dtor(void *object);

void QQuantityMenu_2_destroy_QuantityMenuStr() { BSFixedString_dtor(&QuantityMenuStr_f); }
}   // namespace f4m_142c00ef0

// @f4 0x142c00ef0
// `InterfaceStrings::QRaceSexMenu'::`2'::`dynamic atexit destructor for 'RaceSexMenuStr''
namespace f4m_142c00f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RaceSexMenuStr_f;
void BSFixedString_dtor(void *object);

void QRaceSexMenu_2_destroy_RaceSexMenuStr() { BSFixedString_dtor(&RaceSexMenuStr_f); }
}   // namespace f4m_142c00f00

// @f4 0x142c00f00
// `InterfaceStrings::QRefreshMenu'::`2'::`dynamic atexit destructor for 'RefreshMenuStr''
namespace f4m_142c00f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RefreshMenuStr_f;
void BSFixedString_dtor(void *object);

void QRefreshMenu_2_destroy_RefreshMenuStr() { BSFixedString_dtor(&RefreshMenuStr_f); }
}   // namespace f4m_142c00f10

// @f4 0x142c00f10
// `InterfaceStrings::QSPECIALMenu'::`2'::`dynamic atexit destructor for 'SPECIALMenuStr''
namespace f4m_142c00f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SPECIALMenuStr_f;
void BSFixedString_dtor(void *object);

void QSPECIALMenu_2_destroy_SPECIALMenuStr() { BSFixedString_dtor(&SPECIALMenuStr_f); }
}   // namespace f4m_142c00f20

// @f4 0x142c00f20
// `InterfaceStrings::QScopeMenu'::`2'::`dynamic atexit destructor for 'ScopeMenuStr''
namespace f4m_142c00f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ScopeMenuStr_f;
void BSFixedString_dtor(void *object);

void QScopeMenu_2_destroy_ScopeMenuStr() { BSFixedString_dtor(&ScopeMenuStr_f); }
}   // namespace f4m_142c00f30

// @f4 0x142c00f30
// `InterfaceStrings::QShowJournal'::`2'::`dynamic atexit destructor for 'ShowJournalStr''
namespace f4m_142c00f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ShowJournalStr_f;
void BSFixedString_dtor(void *object);

void QShowJournal_2_destroy_ShowJournalStr_2() { BSFixedString_dtor(&ShowJournalStr_f); }
}   // namespace f4m_142c00f40

// @f4 0x142c00f40
// `InterfaceStrings::QSitWaitMenu'::`2'::`dynamic atexit destructor for 'SitWaitMenuStr''
namespace f4m_142c00f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SitWaitMenuStr_f;
void BSFixedString_dtor(void *object);

void QSitWaitMenu_2_destroy_SitWaitMenuStr() { BSFixedString_dtor(&SitWaitMenuStr_f); }
}   // namespace f4m_142c00f50

// @f4 0x142c00f50
// `InterfaceStrings::QSleepWaitMenu'::`2'::`dynamic atexit destructor for 'SleepWaitMenuStr''
namespace f4m_142c00f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SleepWaitMenuStr_f;
void BSFixedString_dtor(void *object);

void QSleepWaitMenu_2_destroy_SleepWaitMenuStr() { BSFixedString_dtor(&SleepWaitMenuStr_f); }
}   // namespace f4m_142c00f60

// @f4 0x142c00f60
// `InterfaceStrings::QSoundMenuCancel'::`2'::`dynamic atexit destructor for 'SoundMenuCancelStr''
namespace f4m_142c00f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SoundMenuCancelStr_f;
void BSFixedString_dtor(void *object);

void QSoundMenuCancel_2_destroy_SoundMenuCancelStr() { BSFixedString_dtor(&SoundMenuCancelStr_f); }
}   // namespace f4m_142c00f70

// @f4 0x142c00f70
// `InterfaceStrings::QSoundMenuOK'::`2'::`dynamic atexit destructor for 'SoundMenuOKStr''
namespace f4m_142c00f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SoundMenuOKStr_f;
void BSFixedString_dtor(void *object);

void QSoundMenuOK_2_destroy_SoundMenuOKStr() { BSFixedString_dtor(&SoundMenuOKStr_f); }
}   // namespace f4m_142c00f80

// @f4 0x142c00f80
// `InterfaceStrings::QStatsMenu'::`2'::`dynamic atexit destructor for 'StatsMenuStr''
namespace f4m_142c00f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StatsMenuStr_f;
void BSFixedString_dtor(void *object);

void QStatsMenu_2_destroy_StatsMenuStr() { BSFixedString_dtor(&StatsMenuStr_f); }
}   // namespace f4m_142c00f90

// @f4 0x142c00f90
// `InterfaceStrings::QStreamingInstallMenu'::`2'::`dynamic atexit destructor for 'StreamingInstallMenuStr''
namespace f4m_142c00fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StreamingInstallMenuStr_f;
void BSFixedString_dtor(void *object);

void QStreamingInstallMenu_2_destroy_StreamingInstallMenuStr() { BSFixedString_dtor(&StreamingInstallMenuStr_f); }
}   // namespace f4m_142c00fa0

// @f4 0x142c00fa0
// `InterfaceStrings::QTerminalHolotapeMenu'::`2'::`dynamic atexit destructor for 'TerminalHolotapeMenuStr''
namespace f4m_142c00fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalHolotapeMenuStr_f;
void BSFixedString_dtor(void *object);

void QTerminalHolotapeMenu_2_destroy_TerminalHolotapeMenuStr() { BSFixedString_dtor(&TerminalHolotapeMenuStr_f); }
}   // namespace f4m_142c00fb0

// @f4 0x142c00fb0
// `InterfaceStrings::QTerminalMenu'::`2'::`dynamic atexit destructor for 'TerminalMenuStr''
namespace f4m_142c00fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalMenuStr_f;
void BSFixedString_dtor(void *object);

void QTerminalMenu_2_destroy_TerminalMenuStr() { BSFixedString_dtor(&TerminalMenuStr_f); }
}   // namespace f4m_142c00fc0

// @f4 0x142c00fc0
// `InterfaceStrings::QTerminalRenderOverride'::`2'::`dynamic atexit destructor for 'TerminalRenderOverrideStr''
namespace f4m_142c00fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalRenderOverrideStr_f;
void BSFixedString_dtor(void *object);

void QTerminalRenderOverride_2_destroy_TerminalRenderOverrideStr() { BSFixedString_dtor(&TerminalRenderOverrideStr_f); }
}   // namespace f4m_142c00fd0

// @f4 0x142c00fd0
// `InterfaceStrings::QTextWidget'::`2'::`dynamic atexit destructor for 'TextWidgetStr''
namespace f4m_142c00fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TextWidgetStr_f;
void BSFixedString_dtor(void *object);

void QTextWidget_2_destroy_TextWidgetStr() { BSFixedString_dtor(&TextWidgetStr_f); }
}   // namespace f4m_142c00fe0

// @f4 0x142c00fe0
// `InterfaceStrings::QTextureWidget'::`2'::`dynamic atexit destructor for 'TextureWidgetStr''
namespace f4m_142c00ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TextureWidgetStr_f;
void BSFixedString_dtor(void *object);

void QTextureWidget_2_destroy_TextureWidgetStr() { BSFixedString_dtor(&TextureWidgetStr_f); }
}   // namespace f4m_142c00ff0

// @f4 0x142c00ff0
// `InterfaceStrings::QTitleSequenceMenu'::`2'::`dynamic atexit destructor for 'TitleSequenceMenuStr''
namespace f4m_142c01000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TitleSequenceMenuStr_f;
void BSFixedString_dtor(void *object);

void QTitleSequenceMenu_2_destroy_TitleSequenceMenuStr() { BSFixedString_dtor(&TitleSequenceMenuStr_f); }
}   // namespace f4m_142c01000

// @f4 0x142c01000
// `InterfaceStrings::QTopMenu'::`2'::`dynamic atexit destructor for 'TopMenuStr''
namespace f4m_142c01010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TopMenuStr_f;
void BSFixedString_dtor(void *object);

void QTopMenu_2_destroy_TopMenuStr() { BSFixedString_dtor(&TopMenuStr_f); }
}   // namespace f4m_142c01010

// @f4 0x142c01010
// `InterfaceStrings::QTutorialMenu'::`2'::`dynamic atexit destructor for 'TutorialMenuStr''
namespace f4m_142c01020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TutorialMenuStr_f;
void BSFixedString_dtor(void *object);

void QTutorialMenu_2_destroy_TutorialMenuStr_2() { BSFixedString_dtor(&TutorialMenuStr_f); }
}   // namespace f4m_142c01020

// @f4 0x142c01020
// `InterfaceStrings::QTweenMenu'::`2'::`dynamic atexit destructor for 'TweenMenuStr''
namespace f4m_142c01030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TweenMenuStr_f;
void BSFixedString_dtor(void *object);

void QTweenMenu_2_destroy_TweenMenuStr() { BSFixedString_dtor(&TweenMenuStr_f); }
}   // namespace f4m_142c01030

// @f4 0x142c01030
// `InterfaceStrings::QVATSMenu'::`2'::`dynamic atexit destructor for 'VATSMenuStr''
namespace f4m_142c01040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMenuStr_f;
void BSFixedString_dtor(void *object);

void QVATSMenu_2_destroy_VATSMenuStr() { BSFixedString_dtor(&VATSMenuStr_f); }
}   // namespace f4m_142c01040

// @f4 0x142c01040
// `InterfaceStrings::QVertibirdMenu'::`2'::`dynamic atexit destructor for 'VertibirdMenuStr''
namespace f4m_142c01050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VertibirdMenuStr_f;
void BSFixedString_dtor(void *object);

void QVertibirdMenu_2_destroy_VertibirdMenuStr() { BSFixedString_dtor(&VertibirdMenuStr_f); }
}   // namespace f4m_142c01050

// @f4 0x142c01050
// `InterfaceStrings::QVignetteMenu'::`2'::`dynamic atexit destructor for 'VignetteMenuStr''
namespace f4m_142c01060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VignetteMenuStr_f;
void BSFixedString_dtor(void *object);

void QVignetteMenu_2_destroy_VignetteMenuStr() { BSFixedString_dtor(&VignetteMenuStr_f); }
}   // namespace f4m_142c01060

// @f4 0x142c01060
// `InterfaceStrings::QVoiceHolotape'::`2'::`dynamic atexit destructor for 'VoiceHolotapeStr''
namespace f4m_142c01070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VoiceHolotapeStr_f;
void BSFixedString_dtor(void *object);

void QVoiceHolotape_2_destroy_VoiceHolotapeStr() { BSFixedString_dtor(&VoiceHolotapeStr_f); }
}   // namespace f4m_142c01070

// @f4 0x142c01070
// `InterfaceStrings::QWorkshopMenu'::`2'::`dynamic atexit destructor for 'WorkshopMenuStr''
namespace f4m_142c01080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopMenuStr_f;
void BSFixedString_dtor(void *object);

void QWorkshopMenu_2_destroy_WorkshopMenuStr() { BSFixedString_dtor(&WorkshopMenuStr_f); }
}   // namespace f4m_142c01080

// @f4 0x142c01080
// `InterfaceStrings::QWorkshop_CaravanMenu'::`2'::`dynamic atexit destructor for 'Workshop_CaravanMenuStr''
namespace f4m_142c01090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_CaravanMenuStr_f;
void BSFixedString_dtor(void *object);

void QWorkshop_CaravanMenu_2_destroy_Workshop_CaravanMenuStr() { BSFixedString_dtor(&Workshop_CaravanMenuStr_f); }
}   // namespace f4m_142c01090
