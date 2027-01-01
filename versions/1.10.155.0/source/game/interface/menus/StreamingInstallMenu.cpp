#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140bc58a0
// StreamingInstallMenu::~StreamingInstallMenu   streaminginstallmenu.cpp:124
namespace f4m_140bc58b0 {
void BSTArray_dtor(char*);
void GameMenuBase_dtor(char*);
extern char DAT_142d26648[];
extern char DAT_142d266f8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StreamingInstallMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x128) - 0x128)) = DAT_142d26648;
    *reinterpret_cast<char**>(((arg0 + 0x128) - 0x118)) = DAT_142d266f8;
    BSTArray_dtor((arg0 + 0x128));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x110));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
    }
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value6 != 0) {
        char* value7 = *reinterpret_cast<char**>(value6);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value6))[0](value6, 1);
    }
    char* value10 = *reinterpret_cast<char**>((arg0 + 0x100));
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>(value10);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value10))[0](value10, 1);
    }
    char* value14 = *reinterpret_cast<char**>((arg0 + 0xF8));
    if (value14 != 0) {
        char* value15 = *reinterpret_cast<char**>(value14);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value14))[0](value14, 1);
    }
    char* value18 = *reinterpret_cast<char**>((arg0 + 0xF0));
    if (value18 != 0) {
        char* value19 = *reinterpret_cast<char**>(value18);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value18))[0](value18, 1);
    }
    char* value22 = *reinterpret_cast<char**>((arg0 + 0xE8));
    if (value22 != 0) {
        char* value23 = *reinterpret_cast<char**>(value22);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value22))[0](value22, 1);
    }
    GameMenuBase_dtor(arg0);
}
}   // namespace f4m_140bc58b0

// @f4 0x140bc5970
// StreamingInstallMenu::ProcessMessage   streaminginstallmenu.cpp:347
namespace f4m_140bc5980 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_UserEvent = 6,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    // src: PC_PDB_2019 (bound names)
    bool Set(const C* text, unsigned __int64 length);
    BSStringT& operator+=(const C* text);
    const C* c_str() const { return pString ? pString : ""; }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
        kContext_Menu = 3,                   // src: reasoned
        kContext_StreamingInstallMenu = 30,  // src: reasoned
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// A Bink movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie plays.  src: PC_PDB_2019 (struct name); layout src: reasoned (32 bytes, flags at +18)
    struct PlaybackSettings {
        // Movie::PlaybackSettings::Create  // src: PC_PDB_2019 0x142483730
        static PlaybackSettings Movie_PlaybackSettings_Create(char* name, unsigned char type, char* suffix, unsigned int language);

        uint64_t unknown00[3];
        uint8_t unknownFlag0 : 1;
        uint8_t bLoop : 1;          // src: reasoned
        uint8_t unknownFlag2 : 1;
        uint8_t bSkippable : 1;     // src: reasoned
        uint8_t unknownFlag4 : 1;
        uint8_t unknownFlag5 : 1;
        uint8_t unknownFlag6 : 1;
        uint8_t unknownFlag7 : 1;
        uint8_t pad19[7];
    };
};

// Plays Bink movies.  src: PC_PDB_2019 (class name)
class MoviePlayer {
public:
    // src: PC_PDB_2019 (bound name)
    bool PlayBackground(const Movie::PlaybackSettings& settings);
};
// The movie player.  src: reasoned
extern MoviePlayer* pMoviePlayer_f;

// System information.  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
};
class BSSysInfoSystemUtility {
public:
    // The game's languages.  src: PC_PDB_2019 (enum name)
    enum LANGUAGE {
    };
    // src: PC_PDB_2019 (bound names)
    static BSSysInfoSystemUtility& QInstance();
    static LANGUAGE GetLanguage(const char* const name);
    static LANGUAGE GetEFIGSLanguage(LANGUAGE language);
    // The file suffixes of the languages.  src: reasoned
    static const char* const BSSysInfoSystemUtility_LanguageStringsA[];
};

// The game's language.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> sLanguage;

// The event that starts the install movie, the movie's name and its language suffix, and whether the background
// still shows.  src: reasoned
extern BSFixedString StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo;
extern BSString StreamingInstallMenu_VideoToPlay;
extern BSString StreamingInstallMenu_VideoToPlaySuffixToTry;
extern bool StreamingInstallMenu_MovieIsPreLoading;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The menu shown while the game streams its install.  src: PC_PDB_2019 (class name)
class StreamingInstallMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// Handles a message to the streaming install menu: its input contexts when it opens or closes, and the event that
// plays the install movie in the game's language and hides the background.
// src: PC_PDB_2019 0x140bc5980
UI_MESSAGE_RESULTS StreamingInstallMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
        DAT_1459da210->PopInputContext(UserEvents::kContext_StreamingInstallMenu);
        break;
    case kMessage_Hide:
        DAT_1459da210->PopInputContext(UserEvents::kContext_Menu);
        break;
    case kMessage_UserEvent:
        if (arMessage.QData() && static_cast<BSUIMessageData*>(arMessage.QData())->fixedData.pData == StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo.pData) {
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            BSSysInfoSystemUtility::LANGUAGE language = BSSysInfoSystemUtility::GetLanguage(sLanguage.uValue.str);
            StreamingInstallMenu_VideoToPlaySuffixToTry.Set("_", 0);
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            StreamingInstallMenu_VideoToPlaySuffixToTry += BSSysInfoSystemUtility::BSSysInfoSystemUtility_LanguageStringsA[language];
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            Movie::PlaybackSettings settings;
            settings = Movie::PlaybackSettings::Movie_PlaybackSettings_Create(const_cast<char*>(StreamingInstallMenu_VideoToPlay.c_str()), 0x30,
                const_cast<char*>(StreamingInstallMenu_VideoToPlaySuffixToTry.c_str()), BSSysInfoSystemUtility::GetEFIGSLanguage(language));
            settings.unknownFlag0 = 1;
            settings.unknownFlag2 = 1;
            settings.unknownFlag6 = 1;
            pMoviePlayer_f->PlayBackground(settings);
            menuObj.Invoke("HideBackground");
            StreamingInstallMenu_MovieIsPreLoading = false;
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_140bc5980

// @f4 0x140bc5b60
// StreamingInstallMenu::AdvanceMovie   streaminginstallmenu.cpp:143
namespace f4m_140bc5b70 {
struct ObjectInterface_140bc5b70;

struct BString_140bc5b70 {
    char* data; 
    uint16_t length; 
};

struct Value_140bc5b70 {
    ObjectInterface_140bc5b70* object; 
    uint32_t type; 
    union {
        uint8_t releaseFlag; 
        void* releasePointer; 
    };
};

struct Menu_140bc5b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    ObjectInterface_140bc5b70* objectInterface; 
    uint32_t flags; 
    uint32_t unk2c; 
    void* context; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    uint64_t unke0; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint8_t flag120; 
    uint8_t flag121; 
};

struct StreamUtility_140bc5b70 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28();
};

struct Movie_140bc5b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint32_t state; 
};

struct MoviePlayer_140bc5b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    Movie_140bc5b70* currentMovie; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint8_t unk50; 
    uint8_t flag51; 
};

struct MessageData_140bc5b70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct MessageResult_140bc5b70 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t flags;
};

extern uint8_t StreamingInstallMenu_MovieIsPreLoading;
extern MoviePlayer_140bc5b70* pMoviePlayer_f;
extern const char* DAT_14378a840;
extern BString_140bc5b70 StreamingInstallMenu_VideoToPlay;
extern uint16_t DAT_145a68c10;
extern BString_140bc5b70 StreamingInstallMenu_VideoToPlaySuffixToTry;
extern const char* DAT_1436d4b40;
extern const char* BSSysInfoSystemUtility_LanguageStringsA[];
extern char DAT_142c5cf1c;
extern char DAT_142c4bb83;
extern void* DAT_1458d0ac8;

struct GameMenuBase {
    void AdvanceMovie(float elapsed, uint32_t counter);
};

void AdvanceMovie_140bc5b70(Menu_140bc5b70* menu, float elapsed, uint32_t counter)
{
    ((GameMenuBase*)menu)->AdvanceMovie(elapsed, counter);
}
void StreamingInstallMenu_UpdateVideoPlaylist(Menu_140bc5b70* menu, float elapsed);
StreamUtility_140bc5b70* BSGameStreamUtility_QInstance();
void Main_StartLoadGameData();
void MoviePlayer_Stop(MoviePlayer_140bc5b70* player);
bool Value_ObjectInterface_Invoke(ObjectInterface_140bc5b70* objectInterface, void* context, Value_140bc5b70* result, const char* name, const Value_140bc5b70* args, uint64_t count, bool flag);
void Value_ObjectInterface_ObjectRelease(ObjectInterface_140bc5b70* objectInterface, Value_140bc5b70* value, void* data);
bool BSStringT_Set(BString_140bc5b70* string, const char* text, uint64_t length);
void BSSystemUtility_QInstance();
void BSSysInfoSystemUtility_QInstance();
int BSSysInfoSystemUtility_GetLanguage(const char* languageName);
void BSStringT_op_add(BString_140bc5b70* string, const char* suffix);
MessageResult_140bc5b70* Movie_PlaybackSettings_Create(MessageData_140bc5b70* data, const char* title, uint8_t flags, const char* message, uint32_t count);
void MoviePlayer_ClearPreloaded(MoviePlayer_140bc5b70* player);
void MoviePlayer_PlayBackground(MoviePlayer_140bc5b70* player, const MessageResult_140bc5b70* result);
void* InterfaceStrings_QStreamingInstallMenu();
void UIMessageQueue_AddMessage(void* target, void* value, uint32_t mode);
void MainMenu_OpenMainMenuAfterInstallScreen();

void StreamingInstallMenu_AdvanceMovie(Menu_140bc5b70* menu, float elapsed, uint32_t counter)
{
    AdvanceMovie_140bc5b70(menu, elapsed, counter);
    StreamUtility_140bc5b70* utility = BSGameStreamUtility_QInstance();
    if (!utility->unk28() || StreamingInstallMenu_MovieIsPreLoading != 0)
        return StreamingInstallMenu_UpdateVideoPlaylist(menu, elapsed);

    if (menu->flag120 == 0)
    {
        Main_StartLoadGameData();
        if (pMoviePlayer_f)
            MoviePlayer_Stop(pMoviePlayer_f);

        Value_ObjectInterface_Invoke(menu->objectInterface, menu->context, 0, "ShowBackground", 0, 0, (menu->flags & 0x8f) == 0xa);

        Value_140bc5b70 arg;
        arg.object = 0;
        arg.type = 2;
        arg.releaseFlag = 0;

        Value_ObjectInterface_Invoke(menu->objectInterface, menu->context, 0, "SetProgressVisible", &arg, 1, (menu->flags & 0x8f) == 0xa);

        const bool release = ((arg.type >> 6) & 1) != 0;
        menu->flag120 = 1;
        if (release)
            Value_ObjectInterface_ObjectRelease(arg.object, &arg, arg.releasePointer);
        if (menu->flag120 == 0)
            return;
    }

    Movie_140bc5b70* movie = pMoviePlayer_f->currentMovie;
    bool finished;
    if (movie)
        finished = movie->state == 2;
    else
        finished = false;
    if (!finished)
    {
    if (menu->flag121 == 0)
    {
        BSStringT_Set(&StreamingInstallMenu_VideoToPlay, DAT_14378a840, 0);

        uint32_t textLength;
        if (DAT_145a68c10 == 0xffff)
        {
            char* text = StreamingInstallMenu_VideoToPlay.data;
            textLength = (uint32_t)strlen(text);
        }
        else
        {
            textLength = DAT_145a68c10;
        }

        if (textLength != 0)
        {
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            int language = BSSysInfoSystemUtility_GetLanguage(DAT_1436d4b40);
            BSStringT_Set(&StreamingInstallMenu_VideoToPlaySuffixToTry, &DAT_142c5cf1c, 0);
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            BSStringT_op_add(&StreamingInstallMenu_VideoToPlaySuffixToTry, BSSysInfoSystemUtility_LanguageStringsA[language]);

            MessageData_140bc5b70 options;
            MessageResult_140bc5b70* result = Movie_PlaybackSettings_Create(&options,
                StreamingInstallMenu_VideoToPlay.data ? StreamingInstallMenu_VideoToPlay.data : &DAT_142c4bb83,
                0x30,
                StreamingInstallMenu_VideoToPlaySuffixToTry.data ? StreamingInstallMenu_VideoToPlaySuffixToTry.data : &DAT_142c4bb83,
                1);

            MessageResult_140bc5b70 messageResult = *result;
            messageResult.flags |= 4;

            Value_ObjectInterface_Invoke(menu->objectInterface, menu->context, 0, "HideBackground", 0, 0, (menu->flags & 0x8f) == 0xa);
            MoviePlayer_ClearPreloaded(pMoviePlayer_f);
            MoviePlayer_PlayBackground(pMoviePlayer_f, &messageResult);
        }

        menu->flag121 = 1;
    }
    else
    {
        menu->flag120 = 0;
        pMoviePlayer_f->flag51 = 1;
        void* target = DAT_1458d0ac8;
        void* value = InterfaceStrings_QStreamingInstallMenu();
        UIMessageQueue_AddMessage(target, value, 4);
        MainMenu_OpenMainMenuAfterInstallScreen();
    }
    }
}
}   // namespace f4m_140bc5b70

// @f4 0x140bc5e80
// StreamingInstallMenu::MapCodeObjectFunctions   streaminginstallmenu.cpp:325
namespace f4m_140bc5e90 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "RequestRefreshInstallProgress" and 0.  src: STRING "RequestRefreshInstallProgress"
void CallRequestRefreshInstallProgress(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "RequestRefreshInstallProgress", 0);
}
}   // namespace f4m_140bc5e90

// @f4 0x140bc5fa0
// StreamingInstallMenu::OpenStreamingInstallMenu   streaminginstallmenu.cpp:135
namespace f4m_140bc5fb0 {
extern void* DAT_1458d0ac8;

void* InterfaceStrings_QStreamingInstallMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void StreamingInstallMenu_OpenStreamingInstallMenu()
{
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QStreamingInstallMenu(), 1);
}
}   // namespace f4m_140bc5fb0

// @f4 0x140bc5fd0
// StreamingInstallMenu::OnThreadVideoLoaded   streaminginstallmenu.cpp:227
namespace f4m_140bc5fe0 {
struct BSGameStreamUtility; // src: PDB 1.10.155

struct BSGameStreamUtilityVtbl // src: reasoned
{
    void *pad[5];
    signed char (*doGetAllGameDataAvailable)(BSGameStreamUtility *);
};

struct BSGameStreamUtility // src: PDB 1.10.155
{
    BSGameStreamUtilityVtbl *vtbl;
};

extern BSGameStreamUtility* BSGameStreamUtility_QInstance(void); // BSGameStreamUtility::QInstance // src: PDB 1.10.155
extern const void* InterfaceStrings_QStreamingInstallMenu(void); // InterfaceStrings::QStreamingInstallMenu // src: PDB 1.10.155
extern void BSUIMessageData_SendUIStringMessage(const void*, int, const void*); // BSUIMessageData::SendUIStringMessage // src: PDB 1.10.155
extern void MoviePlayer_Stop(void*); // MoviePlayer::Stop // src: PDB 1.10.155

// Globals from DECLS.txt
extern unsigned char StreamingInstallMenu_MovieIsPreLoading; // StreamingInstallMenu::MovieIsPreLoading // src: PDB 1.10.155
extern unsigned char *StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo[]; // StreamingInstallMenu::MsgThreadHasFinishedPreLoadingVideo // src: PDB 1.10.155
extern void *pMoviePlayer_f; // StreamingInstallMenu::pMoviePlayer // src: PDB 1.10.155

// StreamingInstallMenu::OnThreadVideoLoaded // src: PDB 1.10.155
void __fastcall StreamingInstallMenu_OnThreadVideoLoaded(void)
{
    BSGameStreamUtility *pUtility = BSGameStreamUtility_QInstance();
    if (pUtility->vtbl->doGetAllGameDataAvailable(pUtility))
    {
        StreamingInstallMenu_MovieIsPreLoading = 0;
        if (pMoviePlayer_f != NULL)
            MoviePlayer_Stop(pMoviePlayer_f);
    }
    else
    {
        const void *pString = InterfaceStrings_QStreamingInstallMenu();
        BSUIMessageData_SendUIStringMessage(pString, 6, StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo);
    }
}
}   // namespace f4m_140bc5fe0

// @f4 0x140bc63c0
// StreamingInstallMenu::InitializeMovieSources   streaminginstallmenu.cpp:389
namespace f4m_140bc63d0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Slot16 {
    void* block;
    uint64_t other;
};

struct SlotArray {
    Slot16* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Holder_140bc63d0 {
    char pad[0x128];
    SlotArray slots;

    void StreamingInstallMenu_InitializeMovieSources();
};

extern void* DAT_143782878;
extern const char DAT_142d26914[];
void BSStringUtilities_SplitString(void*, const char*, SlotArray*, void*);

void Holder_140bc63d0::StreamingInstallMenu_InitializeMovieSources()
{
    SlotArray* arr = &slots;
    if (arr->data) {
        uint32_t count = arr->size;
        if (count != 0) {
            Slot16* it = arr->data;
            uint64_t i = count;
            do {
                void* block = it->block;
                if (block) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(block, false);
                    it->block = 0;
                }
                ++it;
                --i;
            } while (i != 0);
        }
        arr->size = 0;
    }
    BSStringUtilities_SplitString(DAT_143782878, DAT_142d26914, arr, 0);
}
}   // namespace f4m_140bc63d0

// @f4 0x140bc6490
// <lambda_57a8c7e31d49107b8d971bf3feb30d24>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bc64a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_57a8c7e3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc64a0

// @f4 0x140bc6510
// <lambda_b0f77f72debed0c2eeb8b0e8f27ea88b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bc6520 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b0f77f72_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc6520

// @f4 0x140bc65a0
// <lambda_798da265c3ebf868d81be130d3d87e68>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bc65b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_798da265_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bc65b0

// @f4 0x140bc65c0
// <lambda_798da265c3ebf868d81be130d3d87e68>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bc65d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_798da265(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bc65d0

// @f4 0x140bc6610
// <lambda_71253a6e00b85ebccba39a02b7d8e5c8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bc6620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_71253a6e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bc6620

// @f4 0x140bc6660
// <lambda_71253a6e00b85ebccba39a02b7d8e5c8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bc6670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_71253a6e(ManagedObject* const& object)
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
}   // namespace f4m_140bc6670

// @f4 0x140bc6980
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Movie,char const [30]>   bsgfxobject.h:91
namespace f4m_140bc6990 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140bc6990

// @f4 0x140bc6a40
// TMenuFactory<StreamingInstallMenu,&g_pStreamingInstallMenuNameA>::TMenuFactory<StreamingInstallMenu,&g_pStreamingInstallMenuNameA>   tmenufactory.h:39
namespace f4m_140bc6a50 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the StreamingInstallMenu creator with the UI, creating the UI on first use.  src: STRING "StreamingInstallMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "StreamingInstallMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140bc6a50

// @f4 0x140bc6ab0
// StreamingInstallMenu::`scalar deleting destructor'
namespace f4m_140bc6ac0 {
extern "C" void StreamingInstallMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *StreamingInstallMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::StreamingInstallMenu_scalar_deleting_destructor(unsigned int flag)
{
    StreamingInstallMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140bc6ac0

// @f4 0x140bc6af0
// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140bc6b00 {
struct Tag {};

struct Value_140bc6b00
{
    void* unk00;     
    uint16_t unk08;  
    uint16_t unk0a;  
};

struct ValueArray_140bc6b00 : BSTArrayHeapAllocator, BSTArrayBase
{
};

uint32_t BSTArray_Add(ValueArray_140bc6b00* array, Value_140bc6b00* value, Tag)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(Value_140bc6b00));
    Value_140bc6b00* slot = static_cast<Value_140bc6b00*>(array->data) + index;
    if (slot)
    {
        slot->unk00 = 0;
        slot->unk08 = value->unk08;
        slot->unk0a = value->unk0a;
        void* oldPointer = value->unk00;
        value->unk00 = 0;
        slot->unk00 = oldPointer;
        value->unk08 = 0;
        value->unk0a = 0;
    }
    return index;
}
}   // namespace f4m_140bc6b00

// @f4 0x142a8bdf0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8be00 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a8be00

// @f4 0x142a8be20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8be30 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8be30

// @f4 0x142a8be30
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8be40 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8be40()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8be40

// @f4 0x142a8be80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8be90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8be90

// @f4 0x142a8be90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8bea0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8bea0

// @f4 0x142a8bea0
// `dynamic initializer for 'StreamingInstallMenu::MsgThreadHasFinishedPreLoadingVideo''   streaminginstallmenu.cpp:69
namespace f4m_142a8beb0 {
class BSFixedString;

extern BSFixedString StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MsgThreadHasFinishedPreLoadingVideo();

// src: The initializer's string literal supplies the name.
void InitializeMsgFinishedPreLoadingVideoFixedString()
{
    BSFixedString_ctor(&StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo, "MsgFinishedPreLoadingVideo");
    atexit_f(destroy_MsgThreadHasFinishedPreLoadingVideo);
}
}   // namespace f4m_142a8beb0

// @f4 0x142a8bed0
// `dynamic initializer for 'StreamingInstallMenu::VideoToPlay''   streaminginstallmenu.cpp:65
namespace f4m_142a8bee0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char StreamingInstallMenu_VideoToPlay[];
void BSStringT_Set(void*, void*, int);
void atexit_f(void (*)());
void destroy_VideoToPlay();

void init_VideoToPlay()
{
    BSStringT_Set(StreamingInstallMenu_VideoToPlay, DAT_142c4bb83, 0);
    atexit_f(destroy_VideoToPlay);
}
}   // namespace f4m_142a8bee0

// @f4 0x142a8bf00
// `dynamic initializer for 'StreamingInstallMenu::VideoToPlaySuffixToTry''   streaminginstallmenu.cpp:66
namespace f4m_142a8bf10 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char StreamingInstallMenu_VideoToPlaySuffixToTry[];
void BSStringT_Set(void*, void*, int);
void atexit_f(void (*)());
void destroy_VideoToPlaySuffixToTry();

void init_VideoToPlaySuffixToTry()
{
    BSStringT_Set(StreamingInstallMenu_VideoToPlaySuffixToTry, DAT_142c4bb83, 0);
    atexit_f(destroy_VideoToPlaySuffixToTry);
}
}   // namespace f4m_142a8bf10

// @f4 0x142a8bf30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8bf40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8bf40

// @f4 0x142a8bfa0
// `dynamic initializer for 'g_StreamingInstallMenuFactory''   streaminginstallmenu.cpp:41
namespace f4m_142a8bfb0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_StreamingInstallMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "StreamingInstallMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8bfb0

// @f4 0x142bd0b40
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd0b50 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd0b50() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd0b50

// @f4 0x142bd0ba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd0bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd0bb0

// @f4 0x142bd0bb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd0bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd0bc0

// @f4 0x142bd0bc0
// `dynamic atexit destructor for 'StreamingInstallMenu::MsgThreadHasFinishedPreLoadingVideo''
namespace f4m_142bd0bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo;
void BSFixedString_dtor(void *object);

void destroy_MsgThreadHasFinishedPreLoadingVideo() { BSFixedString_dtor(&StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo); }
}   // namespace f4m_142bd0bd0

// @f4 0x142bd0bd0
// `dynamic atexit destructor for 'StreamingInstallMenu::VideoToPlay''
namespace f4m_142bd0be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* StreamingInstallMenu_VideoToPlay;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void destroy_VideoToPlay()
{
    void* rbx = StreamingInstallMenu_VideoToPlay;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        StreamingInstallMenu_VideoToPlay = 0;
    }
}
}   // namespace f4m_142bd0be0

// @f4 0x142bd0c30
// `dynamic atexit destructor for 'StreamingInstallMenu::VideoToPlaySuffixToTry''
namespace f4m_142bd0c40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* StreamingInstallMenu_VideoToPlaySuffixToTry;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void destroy_VideoToPlaySuffixToTry()
{
    void* rbx = StreamingInstallMenu_VideoToPlaySuffixToTry;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        StreamingInstallMenu_VideoToPlaySuffixToTry = 0;
    }
}
}   // namespace f4m_142bd0c40
