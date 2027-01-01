#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_system.h"
#include "scaleform/kernel/sf_wstring.h"

namespace Scaleform { class File; class KeyModifiers; class Log; class String; class SysAllocBase; class WStringBuffer; struct ArrayDefaultPolicy; template <class T, class U> class StringHash; template <class T, int U> struct AllocatorGH; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ASIMEManager; class ASSupport; class AccelerometerInterface; class ActionControl; class ButtonDef; class Clipboard; class DisplayObjectBase; class Event; class ExtensionContextInterface; class ExternalInterface; class FSCommandHandler; class FileOpenerBase; class FontCompactorParams; class FontLib; class FontMap; class FontMapImpl; class FontPackParams; class FontProvider; class FontResource; class GeolocationInterface; class IMEManagerBase; class ImageCreateInfo; class ImageCreator; class ImageFileHandlerRegistry; class ImagePackParams; class ImagePacker; class ImportVisitor; class InteractiveObject; class LoadProcess; class Loader; class LoaderImpl; class LogState; class MemoryContext; class Movie; class MovieDef; class MovieImpl; class MultitouchInterface; class ParseControl; class PlaceObject2Tag; class PlaceObject3Tag; class ProgressHandler; class RemoveObject2Tag; class RemoveObjectTag; class ResourceId; class ResourceLib; class SharedObjectManagerBase; class State; class StateBag; class Stream; class TaskManager; class TestStream; class TextKeyMap; class Translator; class URLBuilder; class UrlNavigator; class UserEventHandler; class VirtualKeyboardInterface; class ZlibSupportBase; struct CharacterCreateInfo; struct MemoryParams; struct MovieInfo; struct TagInfo; }}
namespace Scaleform { namespace GFx { namespace XML { class SupportBase; }}}
namespace Scaleform { namespace Render { class Font; class FontProvider; }}
namespace Scaleform { namespace Render { namespace Text { class StyledText; }}}

namespace Scaleform {

namespace GFx {

class State : public Scaleform::RefCountBase<Scaleform::GFx::State, 2> {
public:
    enum StateType {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
        State_MultitouchInterface,
        State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
        State_AccelerometerInterface,
        State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support,
    };
    State(Scaleform::GFx::State::StateType stype) : SType(stype) { }
    virtual ~State() {}
    Scaleform::GFx::State::StateType GetStateType() const { return SType; }
protected:
    Scaleform::GFx::State::StateType SType;  // 0x10
};

class Translator : public Scaleform::GFx::State {
public:
    enum TranslateCaps {
        Cap_ReceiveHtml = 1,
        Cap_StripTrailingNewLines,
        Cap_BidirectionalText = 4,
    };
    enum WordWrappingTypes {
        WWT_Default,
        WWT_Asian,
        WWT_Prohibition,
        WWT_NoHangulWrap = 4,
        WWT_Hyphenation = 8,
        WWT_Custom = 128,
        WWT_Korean = 6,
        WWT_Japanese = 2,
        WWT_Chinese,
    };
    class TranslateInfo {
    public:
        TranslateInfo() : pKey(NULL), pResult(NULL), pInstanceName(NULL), Flags(0) { }
        const wchar_t * GetKey() const { return pKey; }
        bool IsKeyHtml() const;
        const char * GetInstanceName() const { return pInstanceName; }
        void SetResult(const char *, unsigned __int64);
        void SetResult(const wchar_t *, unsigned __int64);
        void SetResultHtml(const char *, unsigned __int64);
        void SetResultHtml(const wchar_t *, unsigned __int64);
    protected:
        const wchar_t * pKey;  // 0x0
        Scaleform::WStringBuffer * pResult;  // 0x8
        const char * pInstanceName;  // 0x10
        unsigned char Flags;  // 0x18
    };
    struct LineFormatDesc {
        const wchar_t * pParaText;  // 0x0
        unsigned __int64 ParaTextLen;  // 0x8
        const float * pWidths;  // 0x10
        unsigned __int64 LineStartPos;  // 0x18
        unsigned __int64 NumCharsInLine;  // 0x20
        float VisibleRectWidth;  // 0x28
        float CurrentLineWidth;  // 0x2c
        float LineWidthBeforeWordWrap;  // 0x30
        float DashSymbolWidth;  // 0x34
        unsigned char Alignment;  // 0x38
        unsigned __int64 ProposedWordWrapPoint;  // 0x40
        bool UseHyphenation;  // 0x48
    };
    virtual unsigned int GetCaps() const { return 0; }
    virtual void Translate(Scaleform::GFx::Translator::TranslateInfo * ptranslateInfo) {}
    virtual bool OnWordWrapping(Scaleform::GFx::Translator::LineFormatDesc *);
    virtual bool OnBidirectionalText(const wchar_t *, unsigned __int64, wchar_t *, unsigned int *, bool *);
    Translator(unsigned int wwMode) : State(State_Translator), WWMode(wwMode) { }
    Translator() : State(State_Translator), WWMode(WWT_Default) { }
    bool CanReceiveHtml() const { return (GetCaps() & 1) != 0; }
    bool NeedStripNewLines() const { return (GetCaps() & Cap_StripTrailingNewLines) != 0; }
    bool HandlesCustomWordWrapping() const { return WWMode != 0; }
    bool HandlesBidirectionalText() const { return (GetCaps() & Cap_BidirectionalText) != 0; }
    unsigned int WWMode;  // 0x18
};

class ActionControl : public Scaleform::GFx::State {
public:
    enum ActionControlFlags {
        Action_Verbose = 1,
        Action_ErrorSuppress,
        Action_LogRootFilenames = 4,
        Action_LogChildFilenames = 8,
        Action_LogAllFilenames = 12,
        Action_LongFilenames = 16,
    };
    ActionControl(unsigned int);
    void SetActionFlags(unsigned int);
    unsigned int GetActionFlags() const { return ActionFlags; }
    void SetVerboseAction(bool);
    void SetActionErrorSuppress(bool);
    void SetLogRootFilenames(bool);
    void SetLogChildFilenames(bool);
    void SetLogAllFilenames(bool);
    void SetLongFilenames(bool);
protected:
    unsigned int ActionFlags;  // 0x18
};

class UserEventHandler : public Scaleform::GFx::State {
public:
    virtual void HandleEvent(Scaleform::GFx::Movie *, const Scaleform::GFx::Event &) = 0;
    UserEventHandler();
};

class TestStream : public Scaleform::GFx::State {
public:
    virtual bool GetParameter(const char *, Scaleform::String *) = 0;
    virtual bool SetParameter(const char *, const char *) = 0;
    TestStream();
    char TestStatus[4];  // an unnamed type
};

class FSCommandHandler : public Scaleform::GFx::State {
public:
    virtual void Callback(Scaleform::GFx::Movie *, const char *, const char *) = 0;
    FSCommandHandler();
};

class FileOpenerBase : public Scaleform::GFx::State {
public:
    virtual Scaleform::File * OpenFile(const char *, int, int) = 0;
    virtual __int64 GetFileModifyTime(const char *) = 0;
    virtual Scaleform::File * OpenFileEx(const char *, Scaleform::Log *, int, int) = 0;
    FileOpenerBase();
};

class FileOpener : public Scaleform::GFx::FileOpenerBase {
public:
    virtual Scaleform::File * OpenFile(const char *, int, int);
    virtual __int64 GetFileModifyTime(const char *);
    virtual Scaleform::File * OpenFileEx(const char *, Scaleform::Log *, int, int);
};

class URLBuilder : public Scaleform::GFx::State {
public:
    enum FileUse {
        File_Regular,
        File_Import,
        File_ImageImport,
        File_LoadMovie,
        File_LoadVars,
        File_LoadXML,
        File_LoadCSS,
        File_Sound,
    };
    enum UrlMethod {
        Url_Method_None,
        Url_Method_Get,
        Url_Method_Post,
    };
    struct LocationInfo {
        LocationInfo(Scaleform::GFx::URLBuilder::FileUse use, const Scaleform::String & fileName, const Scaleform::String & parentPath) : Use(use), FileName(fileName), ParentPath(parentPath) {
        }

        Scaleform::GFx::URLBuilder::FileUse Use;  // 0x0
        Scaleform::String FileName;  // 0x8
        Scaleform::String ParentPath;  // 0x10
    };
    virtual void BuildURL(Scaleform::String *, const Scaleform::GFx::URLBuilder::LocationInfo &);
    URLBuilder() : State(State_URLBuilder) { }
    static bool IsPathAbsolute(const char *);
    static bool ExtractFilePath(Scaleform::String *);
    static bool IsProtocol(const Scaleform::String &);
    static void DefaultBuildURL(Scaleform::String *, const Scaleform::GFx::URLBuilder::LocationInfo &);
};

class ParseControl : public Scaleform::GFx::State {
public:
    enum VerboseParseConstants {
        VerboseParseNone,
        VerboseParse,
        VerboseParseAction,
        VerboseParseShape = 16,
        VerboseParseMorphShape = 32,
        VerboseParseAllShapes = 48,
        VerboseParseAll = 51,
    };
    ParseControl(unsigned int parseFlags) : State(State_ParseControl), ParseFlags(parseFlags) { }
    void SetParseFlags(unsigned int parseFlags) { ParseFlags = parseFlags; }
    unsigned int GetParseFlags() const { return ParseFlags; }
    bool IsVerboseParse() const { return ParseFlags & 1; }
    bool IsVerboseParseShape() const;
    bool IsVerboseParseMorphShape() const;
    bool IsVerboseParseAction() const;
protected:
    unsigned int ParseFlags;  // 0x18
};

class ProgressHandler : public Scaleform::GFx::State {
public:
    struct Info {
        Info(const Scaleform::String & fileUrl, unsigned int bytesLoaded, unsigned int totalBytes, unsigned int frameLoading, unsigned int totalFrames) : FileUrl(fileUrl), BytesLoaded(bytesLoaded), TotalBytes(totalBytes), FrameLoading(frameLoading), TotalFrames(totalFrames) {
        }

        Scaleform::String FileUrl;  // 0x0
        unsigned int BytesLoaded;  // 0x8
        unsigned int TotalBytes;  // 0xc
        unsigned int FrameLoading;  // 0x10
        unsigned int TotalFrames;  // 0x14
    };
    struct TagInfo {
        TagInfo(const Scaleform::String & fileUrl, int tagType, int tagOffset, int tagLength, int tagDataOffset) : FileUrl(fileUrl), TagType(tagType), TagOffset(tagOffset), TagLength(tagLength), TagDataOffset(tagDataOffset) {
        }

        Scaleform::String FileUrl;  // 0x0
        int TagType;  // 0x8
        int TagOffset;  // 0xc
        int TagLength;  // 0x10
        int TagDataOffset;  // 0x14
    };
    virtual void ProgressUpdate(const Scaleform::GFx::ProgressHandler::Info &) = 0;
    virtual void LoadTagUpdate(const Scaleform::GFx::ProgressHandler::TagInfo &, bool);
    ProgressHandler() : State(State_ProgressHandler) { }
};

class FontPackParams : public Scaleform::GFx::State {
public:
    struct TextureConfig {
        TextureConfig() : NominalSize(48), PadPixels(3), TextureWidth(1024), TextureHeight(1024) { }
        int NominalSize;  // 0x0
        int PadPixels;  // 0x4
        int TextureWidth;  // 0x8
        int TextureHeight;  // 0xc
    };
    virtual Scaleform::GFx::State::StateType GetStateType() const;
    FontPackParams();
    void GetTextureConfig(Scaleform::GFx::FontPackParams::TextureConfig * ptextureConfig) {
        ptextureConfig->NominalSize = PackTextureConfig.NominalSize;
        ptextureConfig->PadPixels = PackTextureConfig.PadPixels;
        ptextureConfig->TextureWidth = PackTextureConfig.TextureWidth;
        ptextureConfig->TextureHeight = PackTextureConfig.TextureHeight;
    }
    void SetTextureConfig(const Scaleform::GFx::FontPackParams::TextureConfig &);
    bool GetUseSeparateTextures() const { return SeparateTextures; }
    void SetUseSeparateTextures(bool);
    int GetGlyphCountLimit() const { return GlyphCountLimit; }
    void SetGlyphCountLimit(int);
    float GetDrawGlyphScale(int);
    static float GetTextureGlyphMaxHeight(const Scaleform::GFx::FontResource *);
    static const float GlyphBoundBox;
private:
    Scaleform::GFx::FontPackParams::TextureConfig PackTextureConfig;  // 0x18
    bool SeparateTextures;  // 0x28
    int GlyphCountLimit;  // 0x2c
};

class FontCompactorParams : public Scaleform::GFx::State {
public:
    FontCompactorParams(unsigned int, bool);
    virtual ~FontCompactorParams();
    unsigned int GetNominalSize() const { return NominalSize; }
    bool NeedMergeContours() const { return MergeContours; }
private:
    unsigned int NominalSize;  // 0x18
    bool MergeContours;  // 0x1c
};

class FontProvider : public Scaleform::GFx::State {
public:
    virtual Scaleform::Render::Font * CreateFontA(const char *, unsigned int);
    virtual void LoadFontNames(Scaleform::StringHash<Scaleform::String, Scaleform::AllocatorGH<Scaleform::String, 2> > &);
    FontProvider(Scaleform::Render::FontProvider *);
    virtual ~FontProvider();
protected:
    Scaleform::Ptr<Scaleform::Render::FontProvider> pFontProvider;  // 0x18
};

class FontMap : public Scaleform::GFx::State {
public:
    enum MapFontFlags {
        MFF_Original = 16,
        MFF_NoAutoFit = 32,
        MFF_Normal = 0,
        MFF_Italic,
        MFF_Bold,
        MFF_BoldItalic,
        MFF_FauxItalic,
        MFF_FauxBold = 8,
        MFF_FauxBoldItalic = 12,
    };
    class MapEntry {
    public:
        MapEntry(const Scaleform::GFx::FontMap::MapEntry & other) : Name(other.Name), ScaleFactor(other.ScaleFactor), Flags(other.Flags) { }
        MapEntry(const Scaleform::String & name, Scaleform::GFx::FontMap::MapFontFlags flags, float scaleFactor) : Name(name), ScaleFactor(scaleFactor), Flags(flags) {
        }

        MapEntry() : ScaleFactor(1.0f), Flags(MFF_Original) { }
        Scaleform::GFx::FontMap::MapEntry & operator=(const Scaleform::GFx::FontMap::MapEntry & other) {
            Name = other.Name;
            ScaleFactor = other.ScaleFactor;
            Flags = other.Flags;
            return *this;
        }

        unsigned int UpdateFontFlags(unsigned int fontFlags) {
            return Flags == MFF_Original ? fontFlags : (fontFlags & ~MFF_BoldItalic) | (Flags & ~MFF_FauxBoldItalic);
        }

        unsigned int GetOverridenFlags() const {
            const unsigned faux = (Flags & MFF_FauxBoldItalic) ? Flags >> 2 : 0;
            return (faux & MFF_BoldItalic) | (Flags & MFF_NoAutoFit);
        }

        Scaleform::String Name;  // 0x0
        float ScaleFactor;  // 0x8
        Scaleform::GFx::FontMap::MapFontFlags Flags;  // 0xc
    };
    FontMap();
    virtual ~FontMap();
    bool MapFont(const wchar_t *, const wchar_t *, Scaleform::GFx::FontMap::MapFontFlags, float);
    bool MapFont(const char *, const char *, Scaleform::GFx::FontMap::MapFontFlags, float);
    bool GetFontMapping(Scaleform::GFx::FontMap::MapEntry *, const char *);
private:
    Scaleform::GFx::FontMapImpl * pImpl;  // 0x18
};

class Clipboard : public Scaleform::GFx::State {
public:
    enum Formats {
        Format_None,
        Format_Text,
        Format_RichText,
        Format_Bitmap = 4,
        Format_FileList = 8,
        Format_FilePromise_List = 16,
        Format_Html = 32,
        Format_URL = 64,
    };
    virtual unsigned long GetSupportedFormats() { return 0; }
    virtual unsigned long GetAvailableFormats() { return 0; }
    virtual bool HasFormat(Scaleform::GFx::Clipboard::Formats) { return false; }
    virtual const Scaleform::WStringBuffer & GetText();
    virtual Scaleform::Render::Text::StyledText * GetStyledText();
    virtual bool ContainsRichText() const { return pStyledText != 0; }
    virtual void OnTextStore(const wchar_t *, unsigned __int64) {}
    virtual void Clear() {}
    virtual void ClearData(Scaleform::GFx::Clipboard::Formats) {}
protected:
    void SetPlainText(const wchar_t *, unsigned __int64);
    void SetStyledText(Scaleform::Render::Text::StyledText *);
    void ReleaseStyledText();
public:
    Clipboard();
    virtual ~Clipboard();
    void SetText(const wchar_t *, unsigned __int64);
    void SetText(const Scaleform::String &);
    void SetTextAndStyledText(const wchar_t *, unsigned __int64, Scaleform::Render::Text::StyledText *);
protected:
    Scaleform::WStringBuffer PlainText;  // 0x18
    Scaleform::Render::Text::StyledText * pStyledText;  // 0x38
};

class TextKeyMap : public Scaleform::GFx::State {
public:
    enum KeyAction {
        KeyAct_None,
        KeyAct_ToggleSelectionMode,
        KeyAct_EnterSelectionMode,
        KeyAct_LeaveSelectionMode,
        KeyAct_Left,
        KeyAct_Right,
        KeyAct_Up,
        KeyAct_Down,
        KeyAct_PageUp,
        KeyAct_PageDown,
        KeyAct_LineHome,
        KeyAct_LineEnd,
        KeyAct_PageHome,
        KeyAct_PageEnd,
        KeyAct_DocHome,
        KeyAct_DocEnd,
        KeyAct_Backspace,
        KeyAct_Delete,
        KeyAct_Return,
        KeyAct_Copy,
        KeyAct_Paste,
        KeyAct_Cut,
        KeyAct_SelectAll,
    };
    enum KeyState {
        State_Down,
        State_Up,
    };
    struct KeyMapEntry {
        KeyMapEntry(Scaleform::GFx::TextKeyMap::KeyAction action, unsigned int keyCode, unsigned char specKeysPressed, Scaleform::GFx::TextKeyMap::KeyState state) : Action(action), KeyCode(keyCode), SpecKeysPressed(specKeysPressed), mState(state) {
        }

        KeyMapEntry() : KeyCode(0xFFFFFFFF) {}
        Scaleform::GFx::TextKeyMap::KeyAction Action;  // 0x0
        unsigned int KeyCode;  // 0x4
        unsigned int SpecKeysPressed;  // 0x8
        Scaleform::GFx::TextKeyMap::KeyState mState;  // 0xc
    };
    TextKeyMap();
    Scaleform::GFx::TextKeyMap * InitWindowsKeyMap();
    Scaleform::GFx::TextKeyMap * InitMacKeyMap();
    void AddKeyEntry(const Scaleform::GFx::TextKeyMap::KeyMapEntry &);
    const Scaleform::GFx::TextKeyMap::KeyMapEntry * FindFirstEntry(unsigned int) const;
    const Scaleform::GFx::TextKeyMap::KeyMapEntry * FindNextEntry(const Scaleform::GFx::TextKeyMap::KeyMapEntry *) const;
    const Scaleform::GFx::TextKeyMap::KeyMapEntry * Find(unsigned int, const Scaleform::KeyModifiers &, Scaleform::GFx::TextKeyMap::KeyState) const;
    Scaleform::Array<Scaleform::GFx::TextKeyMap::KeyMapEntry, 2, Scaleform::ArrayDefaultPolicy> Map;  // 0x18
};

class ImagePackParamsBase : public Scaleform::GFx::State {
public:
    enum SizeOptionType {
        PackSize_1,
        PackSize_4,
        PackSize_PowerOf2,
        PackSize_128,
    };
    struct TextureConfig {
        TextureConfig();
        int TextureWidth;  // 0x0
        int TextureHeight;  // 0x4
        Scaleform::GFx::ImagePackParamsBase::SizeOptionType SizeOptions;  // 0x8
        bool Square;  // 0xc
    };
    virtual Scaleform::GFx::State::StateType GetStateType() const;
    virtual Scaleform::GFx::ImagePacker * Begin(Scaleform::GFx::ResourceId *, Scaleform::GFx::ImageCreator *, Scaleform::GFx::ImageCreateInfo *) const = 0;
    ImagePackParamsBase();
    void GetTextureConfig(Scaleform::GFx::ImagePackParamsBase::TextureConfig *) const;
    void SetTextureConfig(const Scaleform::GFx::ImagePackParamsBase::TextureConfig &);
private:
    Scaleform::GFx::ImagePackParamsBase::TextureConfig PackTextureConfig;  // 0x18
};

class ImagePackParams : public Scaleform::GFx::ImagePackParamsBase {
public:
    virtual Scaleform::GFx::ImagePacker * Begin(Scaleform::GFx::ResourceId *, Scaleform::GFx::ImageCreator *, Scaleform::GFx::ImageCreateInfo *) const;
};

class ZlibSupportBase : public Scaleform::GFx::State {
public:
    virtual Scaleform::File * CreateZlibFile(Scaleform::File *) = 0;
    virtual void InflateWrapper(Scaleform::GFx::Stream *, void *, int) = 0;
    ZlibSupportBase();
};

class ZlibSupport : public Scaleform::GFx::ZlibSupportBase {
public:
    virtual Scaleform::File * CreateZlibFile(Scaleform::File *);
    virtual void InflateWrapper(Scaleform::GFx::Stream *, void *, int);
};

class ASSupport : public Scaleform::GFx::State {
public:
    virtual Scaleform::GFx::MovieImpl * CreateMovie(Scaleform::GFx::MemoryContext *) = 0;
    virtual Scaleform::Ptr<Scaleform::GFx::ASIMEManager> CreateASIMEManager() = 0;
    virtual Scaleform::GFx::MemoryContext * CreateMemoryContext(const char *, const Scaleform::GFx::MemoryParams &, bool) = 0;
    virtual Scaleform::GFx::DisplayObjectBase * CreateCharacterInstance(Scaleform::GFx::MovieImpl *, const Scaleform::GFx::CharacterCreateInfo &, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId, Scaleform::GFx::CharacterDef::CharacterDefType) = 0;
    virtual void DoActions() = 0;
    virtual unsigned char GetAVMVersion() const = 0;
    virtual Scaleform::GFx::PlaceObject2Tag * AllocPlaceObject2Tag(Scaleform::GFx::LoadProcess *, unsigned __int64, unsigned char) = 0;
    virtual Scaleform::GFx::PlaceObject3Tag * AllocPlaceObject3Tag(Scaleform::GFx::LoadProcess *, unsigned __int64) = 0;
    virtual Scaleform::GFx::RemoveObjectTag * AllocRemoveObjectTag(Scaleform::GFx::LoadProcess *) = 0;
    virtual Scaleform::GFx::RemoveObject2Tag * AllocRemoveObject2Tag(Scaleform::GFx::LoadProcess *) = 0;
    virtual void DoActionLoader(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &) = 0;
    virtual void DoInitActionLoader(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &) = 0;
    virtual void ReadButtonActions(Scaleform::GFx::LoadProcess *, Scaleform::GFx::ButtonDef *, Scaleform::GFx::TagType) = 0;
    virtual void ReadButton2ActionConditions(Scaleform::GFx::LoadProcess *, Scaleform::GFx::ButtonDef *, Scaleform::GFx::TagType) = 0;
    ASSupport(Scaleform::GFx::State::StateType stype) : State(stype) { }
};

class UrlNavigator : public Scaleform::GFx::State {
public:
    virtual void NavigateToUrl(const Scaleform::String &) = 0;
    UrlNavigator();
};

class StateBag : public Scaleform::GFx::FileTypeConstants {
protected:
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const { return 0; }
public:
    virtual ~StateBag() {}
    virtual void SetState(Scaleform::GFx::State::StateType state, Scaleform::GFx::State * pstate) {
        StateBag *pimpl = GetStateBagImpl();
        if (pimpl)
            pimpl->SetState(state, pstate);
    }

    virtual Scaleform::GFx::State * GetStateAddRef(Scaleform::GFx::State::StateType state) const {
        const StateBag *pimpl = GetStateBagImpl();
        return pimpl ? pimpl->GetStateAddRef(state) : NULL;
    }

    virtual void GetStatesAddRef(Scaleform::GFx::State ** pstateList, const Scaleform::GFx::State::StateType * pstates, unsigned int count) const {
        const StateBag *pimpl = GetStateBagImpl();
        if (pimpl)
            pimpl->GetStatesAddRef(pstateList, pstates, count);
    }

    void SetLog(Scaleform::Log *);
    Scaleform::Ptr<Scaleform::Log> GetLog() const;
    void SetLogState(Scaleform::GFx::LogState *);
    Scaleform::Ptr<Scaleform::GFx::LogState> GetLogState() const;
    void SetTranslator(Scaleform::GFx::Translator * ptr) { SetState(Scaleform::GFx::State::State_Translator, ptr); }
    Scaleform::Ptr<Scaleform::GFx::Translator> GetTranslator() const {
        return *static_cast<Translator *>(GetStateAddRef(State::State_Translator));
    }

    void SetImageFileHandlerRegistry(Scaleform::GFx::ImageFileHandlerRegistry *);
    Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const;
    void SetActionControl(Scaleform::GFx::ActionControl * ptr) { SetState(State::State_ActionControl, ptr); }
    Scaleform::Ptr<Scaleform::GFx::ActionControl> GetActionControl() const {
        return *static_cast<ActionControl *>(GetStateAddRef(State::State_ActionControl));
    }

    void SetUserEventHandler(Scaleform::GFx::UserEventHandler * ptr) { SetState(State::State_UserEventHandler, ptr); }
    Scaleform::Ptr<Scaleform::GFx::UserEventHandler> GetUserEventHandler() const {
        return *static_cast<UserEventHandler *>(GetStateAddRef(State::State_UserEventHandler));
    }

    void SetFSCommandHandler(Scaleform::GFx::FSCommandHandler * ptr) { SetState(State::State_FSCommandHandler, ptr); }
    Scaleform::Ptr<Scaleform::GFx::FSCommandHandler> GetFSCommandHandler() const {
        return *static_cast<FSCommandHandler *>(GetStateAddRef(State::State_FSCommandHandler));
    }

    void SetTestStream(Scaleform::GFx::TestStream * ptr) { SetState(State::State_TestStream, ptr); }
    Scaleform::Ptr<Scaleform::GFx::TestStream> GetTestStream() const {
        return *static_cast<TestStream *>(GetStateAddRef(State::State_TestStream));
    }

    void SetExternalInterface(Scaleform::GFx::ExternalInterface *);
    Scaleform::Ptr<Scaleform::GFx::ExternalInterface> GetExternalInterface() const;
    void SetExtensionContextInterface(Scaleform::GFx::ExtensionContextInterface *);
    Scaleform::Ptr<Scaleform::GFx::ExtensionContextInterface> GetExtensionContextInterface() const;
    void SetMultitouchInterface(Scaleform::GFx::MultitouchInterface *);
    Scaleform::Ptr<Scaleform::GFx::MultitouchInterface> GetMultitouchInterface() const;
    void SetVirtualKeyboardInterface(Scaleform::GFx::VirtualKeyboardInterface *);
    Scaleform::Ptr<Scaleform::GFx::VirtualKeyboardInterface> GetVirtualKeyboardInterface() const;
    void SetAccelerometerInterface(Scaleform::GFx::AccelerometerInterface *);
    Scaleform::Ptr<Scaleform::GFx::AccelerometerInterface> GetAccelerometerInterface() const;
    void SetGeolocationInterface(Scaleform::GFx::GeolocationInterface *);
    Scaleform::Ptr<Scaleform::GFx::GeolocationInterface> GetGeolocationInterface() const;
    void SetFileOpener(Scaleform::GFx::FileOpenerBase * ptr) { SetState(State::State_FileOpener, ptr); }
    Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> GetFileOpener() const {
        return *static_cast<FileOpenerBase *>(GetStateAddRef(State::State_FileOpener));
    }

    Scaleform::File * OpenFileEx(const char *, Scaleform::Log *);
    Scaleform::File * OpenFile(const char *);
    void SetURLBuilder(Scaleform::GFx::URLBuilder * ptr) { SetState(State::State_URLBuilder, ptr); }
    Scaleform::Ptr<Scaleform::GFx::URLBuilder> GetURLBuilder() const {
        return *static_cast<URLBuilder *>(GetStateAddRef(State::State_URLBuilder));
    }

    void SetImageCreator(Scaleform::GFx::ImageCreator * ptr);
    Scaleform::Ptr<Scaleform::GFx::ImageCreator> GetImageCreator() const;
    void SetParseControl(Scaleform::GFx::ParseControl * ptr) { SetState(State::State_ParseControl, ptr); }
    Scaleform::Ptr<Scaleform::GFx::ParseControl> GetParseControl() const {
        return *static_cast<ParseControl *>(GetStateAddRef(State::State_ParseControl));
    }

    void SetProgressHandler(Scaleform::GFx::ProgressHandler * ptr) { SetState(State::State_ProgressHandler, ptr); }
    Scaleform::Ptr<Scaleform::GFx::ProgressHandler> GetProgressHandler() const {
        return *static_cast<ProgressHandler *>(GetStateAddRef(State::State_ProgressHandler));
    }

    void SetImportVisitor(Scaleform::GFx::ImportVisitor *);
    Scaleform::Ptr<Scaleform::GFx::ImportVisitor> GetImportVisitor() const;
    void SetFontPackParams(Scaleform::GFx::FontPackParams * ptr) { SetState(State::State_FontPackParams, ptr); }
    Scaleform::Ptr<Scaleform::GFx::FontPackParams> GetFontPackParams() const {
        return *static_cast<FontPackParams *>(GetStateAddRef(State::State_FontPackParams));
    }

    void SetFontLib(Scaleform::GFx::FontLib * pri);
    Scaleform::Ptr<Scaleform::GFx::FontLib> GetFontLib() const;
    void SetDefaultFontLibName(const char *);
    const char * GetDefaultFontLibName() const;
    void SetFontProvider(Scaleform::GFx::FontProvider * ptr) { SetState(State::State_FontProvider, ptr); }
    Scaleform::Ptr<Scaleform::GFx::FontProvider> GetFontProvider() const {
        return *static_cast<FontProvider *>(GetStateAddRef(State::State_FontProvider));
    }

    void SetFontMap(Scaleform::GFx::FontMap * ptr) { SetState(Scaleform::GFx::State::State_FontMap, ptr); }
    Scaleform::Ptr<Scaleform::GFx::FontMap> GetFontMap() const { return *static_cast<FontMap *>(GetStateAddRef(State::State_FontMap)); }
    void SetImagePackParams(Scaleform::GFx::ImagePackParams *);
    Scaleform::Ptr<Scaleform::GFx::ImagePackParams> GetImagePackerParams() const;
    void SetTaskManager(Scaleform::GFx::TaskManager *);
    Scaleform::Ptr<Scaleform::GFx::TaskManager> GetTaskManager() const;
    void SetClipboard(Scaleform::GFx::Clipboard * ptr) { SetState(State::State_Clipboard, ptr); }
    Scaleform::Ptr<Scaleform::GFx::Clipboard> GetClipboard() const {
        return *static_cast<Clipboard *>(GetStateAddRef(State::State_Clipboard));
    }

    void SetTextKeyMap(Scaleform::GFx::TextKeyMap * ptr) { SetState(State::State_TextKeyMap, ptr); }
    Scaleform::Ptr<Scaleform::GFx::TextKeyMap> GetTextKeyMap() const {
        return *static_cast<TextKeyMap *>(GetStateAddRef(State::State_TextKeyMap));
    }

    void SetIMEManager(Scaleform::GFx::IMEManagerBase *);
    Scaleform::Ptr<Scaleform::GFx::IMEManagerBase> GetIMEManager() const;
    void SetXMLSupport(Scaleform::GFx::XML::SupportBase *);
    Scaleform::Ptr<Scaleform::GFx::XML::SupportBase> GetXMLSupport() const;
    void SetZlibSupport(Scaleform::GFx::ZlibSupportBase * ptr) { SetState(State::State_ZlibSupport, ptr); }
    Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> GetZlibSupport() const {
        return *static_cast<ZlibSupportBase *>(GetStateAddRef(State::State_ZlibSupport));
    }

    void SetFontCompactorParams(Scaleform::GFx::FontCompactorParams * ptr) { SetState(State::State_FontCompactorParams, ptr); }
    Scaleform::Ptr<Scaleform::GFx::FontCompactorParams> GetFontCompactorParams() const {
        return *static_cast<FontCompactorParams *>(GetStateAddRef(State::State_FontCompactorParams));
    }

    void SetSharedObjectManager(Scaleform::GFx::SharedObjectManagerBase *);
    Scaleform::Ptr<Scaleform::GFx::SharedObjectManagerBase> GetSharedObjectManager() const;
    void SetUrlNavigator(Scaleform::GFx::UrlNavigator * ptr) { SetState(State::State_UrlNavigator, ptr); }
    Scaleform::Ptr<Scaleform::GFx::UrlNavigator> GetUrlNavigator() const {
        return *static_cast<UrlNavigator *>(GetStateAddRef(State::State_UrlNavigator));
    }

    void SetAS2Support(Scaleform::GFx::ASSupport * ptr) { SetState(State::State_AS2Support, ptr); }
    Scaleform::Ptr<Scaleform::GFx::ASSupport> GetAS2Support() const {
        return *static_cast<ASSupport *>(GetStateAddRef(State::State_AS2Support));
    }

    void SetAS3Support(Scaleform::GFx::ASSupport * ptr) { SetState(Scaleform::GFx::State::State_AS3Support, ptr); }
    Scaleform::Ptr<Scaleform::GFx::ASSupport> GetAS3Support() const {
        return *static_cast<ASSupport *>(GetStateAddRef(State::State_AS3Support));
    }
};

struct MovieInfo {
    enum SWFFlagConstants {
        SWF_Compressed = 1,
        SWF_Stripped = 16,
    };
    void Clear() {
        Version = 0;
        Flags = 0;
        Width = 0;
        Height = 0;
        FrameCount = 0;
        TagCount = 0;
        FPS = 0.0f;
        ExporterVersion = 0;
        ExporterFlags = 0;
    }
    bool IsStripped() const;
    bool IsCompressed() const;
    unsigned int Version;  // 0x0
    unsigned int Flags;  // 0x4
    int Width;  // 0x8
    int Height;  // 0xc
    float FPS;  // 0x10
    unsigned int FrameCount;  // 0x14
    unsigned int TagCount;  // 0x18
    unsigned short ExporterVersion;  // 0x1c
    unsigned long ExporterFlags;  // 0x20
};

struct ExporterInfo {
    enum ExportFlagConstants {
        EXF_GlyphTexturesExported = 1,
        EXF_GradientTexturesExported,
        EXF_GlyphsStripped = 16,
    };
    Scaleform::GFx::FileTypeConstants::FileFormatType Format;  // 0x0
    const char * pPrefix;  // 0x8
    const char * pSWFName;  // 0x10
    unsigned short Version;  // 0x18
    unsigned int ExportFlags;  // 0x1c
};

class Loader : public Scaleform::GFx::StateBag {
public:
    enum LoadConstants {
        LoadAll,
        LoadWaitCompletion,
        LoadWaitFrame1,
        LoadOrdered = 16,
        LoadOnThread = 64,
        LoadKeepBindData = 128,
        LoadImageFiles = 0x10000,
        LoadDisableSWF = 0x80000,
        LoadDisableImports = 0x100000,
        LoadQuietOpen = 0x200000,
        LoadDebugHeap = 0x10000000,
    };
    struct LoaderConfig {
        LoaderConfig(const Scaleform::GFx::Loader::LoaderConfig &);
        LoaderConfig(unsigned int loadFlags, const Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> & pfileOpener, const Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> & pzlib) : DefLoadFlags(loadFlags), pFileOpener(pfileOpener), pZLibSupport(pzlib) {
        }

        unsigned int DefLoadFlags;  // 0x0
        Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> pFileOpener;  // 0x8
        Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> pZLibSupport;  // 0x10
    };
protected:
    virtual bool CheckTagLoader(int) const;
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const;
public:
    Loader(const Scaleform::GFx::Loader &);
    Loader(const Scaleform::Ptr<Scaleform::GFx::FileOpenerBase> &, const Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> &);
    Loader(const Scaleform::GFx::Loader::LoaderConfig &);
    virtual ~Loader();
    void SetResourceLib(Scaleform::GFx::ResourceLib *);
    Scaleform::GFx::ResourceLib * GetResourceLib() const;
    bool GetMovieInfo(const char *, Scaleform::GFx::MovieInfo *, bool, unsigned int);
    Scaleform::GFx::MovieDef * CreateMovie(const char *, unsigned int, unsigned __int64);
    void UnpinAll();
    void CancelLoading();
    Scaleform::GFx::LoaderImpl * GetLoaderImpl() const;
private:
    void InitLoader(const Scaleform::GFx::Loader::LoaderConfig &);
    Scaleform::GFx::LoaderImpl * pImpl;  // 0x8
    Scaleform::GFx::ResourceLib * pStrongResourceLib;  // 0x10
    unsigned int DefLoadFlags;  // 0x18
};

class System : public Scaleform::System {
public:
    System(const Scaleform::MemoryHeap::HeapDesc &, Scaleform::SysAllocBase *);
    System(Scaleform::SysAllocBase *);
    ~System();
    static void Init(Scaleform::SysAllocBase * psysAlloc) {
        Scaleform::MemoryHeap::HeapDesc kHeapDesc(0, 16, 0x4000, 0x4000, 0x40000, 0, 1, 0);
        Init(kHeapDesc, psysAlloc);
    }
    static void Init(const Scaleform::MemoryHeap::HeapDesc &, Scaleform::SysAllocBase *);
    static void Destroy();
};

}  // namespace GFx

}  // namespace Scaleform
