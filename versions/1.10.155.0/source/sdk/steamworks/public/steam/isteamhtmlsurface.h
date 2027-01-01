#pragma once
#include "sdk/steamworks/public/steam/isteamclient.h"

struct HTML_BrowserReady_t;
struct HTML_CanGoBackAndForward_t;
struct HTML_ChangedTitle_t;
struct HTML_CloseBrowser_t;
struct HTML_FileOpenDialog_t;
struct HTML_FinishedRequest_t;
struct HTML_HideToolTip_t;
struct HTML_HorizontalScroll_t;
struct HTML_JSAlert_t;
struct HTML_JSConfirm_t;
struct HTML_LinkAtPosition_t;
struct HTML_NeedsPaint_t;
struct HTML_NewWindow_t;
struct HTML_OpenLinkInNewTab_t;
struct HTML_SearchResults_t;
struct HTML_SetCursor_t;
struct HTML_ShowToolTip_t;
struct HTML_StartRequest_t;
struct HTML_StatusText_t;
struct HTML_URLChanged_t;
struct HTML_UpdateToolTip_t;
struct HTML_VerticalScroll_t;

class ISteamHTMLSurface {
public:
    enum EHTMLMouseButton {
        eHTMLMouseButton_Left,
        eHTMLMouseButton_Right,
        eHTMLMouseButton_Middle,
    };
    enum EMouseCursor {
        dc_user,
        dc_none,
        dc_arrow,
        dc_ibeam,
        dc_hourglass,
        dc_waitarrow,
        dc_crosshair,
        dc_up,
        dc_sizenw,
        dc_sizese,
        dc_sizene,
        dc_sizesw,
        dc_sizew,
        dc_sizee,
        dc_sizen,
        dc_sizes,
        dc_sizewe,
        dc_sizens,
        dc_sizeall,
        dc_no,
        dc_hand,
        dc_blank,
        dc_middle_pan,
        dc_north_pan,
        dc_north_east_pan,
        dc_east_pan,
        dc_south_east_pan,
        dc_south_pan,
        dc_south_west_pan,
        dc_west_pan,
        dc_north_west_pan,
        dc_alias,
        dc_cell,
        dc_colresize,
        dc_copycur,
        dc_verticaltext,
        dc_rowresize,
        dc_zoomin,
        dc_zoomout,
        dc_help,
        dc_custom,
        dc_last,
    };
    enum EHTMLKeyModifiers {
        k_eHTMLKeyModifier_None,
        k_eHTMLKeyModifier_AltDown,
        k_eHTMLKeyModifier_CtrlDown,
        k_eHTMLKeyModifier_ShiftDown = 4,
    };
    virtual ~ISteamHTMLSurface();
    virtual bool Init() = 0;
    virtual bool Shutdown() = 0;
    virtual unsigned __int64 CreateBrowser(const char *, const char *) = 0;
    virtual void RemoveBrowser(unsigned int) = 0;
    virtual void LoadURL(unsigned int, const char *, const char *) = 0;
    virtual void SetSize(unsigned int, unsigned int, unsigned int) = 0;
    virtual void StopLoad(unsigned int) = 0;
    virtual void Reload(unsigned int) = 0;
    virtual void GoBack(unsigned int) = 0;
    virtual void GoForward(unsigned int) = 0;
    virtual void AddHeader(unsigned int, const char *, const char *) = 0;
    virtual void ExecuteJavascript(unsigned int, const char *) = 0;
    virtual void MouseUp(unsigned int, ISteamHTMLSurface::EHTMLMouseButton) = 0;
    virtual void MouseDown(unsigned int, ISteamHTMLSurface::EHTMLMouseButton) = 0;
    virtual void MouseDoubleClick(unsigned int, ISteamHTMLSurface::EHTMLMouseButton) = 0;
    virtual void MouseMove(unsigned int, int, int) = 0;
    virtual void MouseWheel(unsigned int, int) = 0;
    virtual void KeyDown(unsigned int, unsigned int, ISteamHTMLSurface::EHTMLKeyModifiers) = 0;
    virtual void KeyUp(unsigned int, unsigned int, ISteamHTMLSurface::EHTMLKeyModifiers) = 0;
    virtual void KeyChar(unsigned int, unsigned int, ISteamHTMLSurface::EHTMLKeyModifiers) = 0;
    virtual void SetHorizontalScroll(unsigned int, unsigned int) = 0;
    virtual void SetVerticalScroll(unsigned int, unsigned int) = 0;
    virtual void SetKeyFocus(unsigned int, bool) = 0;
    virtual void ViewSource(unsigned int) = 0;
    virtual void CopyToClipboard(unsigned int) = 0;
    virtual void PasteFromClipboard(unsigned int) = 0;
    virtual void Find(unsigned int, const char *, bool, bool) = 0;
    virtual void StopFind(unsigned int) = 0;
    virtual void GetLinkAtPosition(unsigned int, int, int) = 0;
    virtual void SetCookie(const char *, const char *, const char *, const char *, unsigned int, bool, bool) = 0;
    virtual void SetPageScaleFactor(unsigned int, float, int, int) = 0;
    virtual void SetBackgroundMode(unsigned int, bool) = 0;
    virtual void AllowStartRequest(unsigned int, bool) = 0;
    virtual void JSDialogResponse(unsigned int, bool) = 0;
    virtual void FileLoadDialogResponse(unsigned int, const char **) = 0;
};

struct HTML_BrowserReady_t : public SteamCallback_t {
    static HTML_BrowserReady_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
};

struct HTML_NeedsPaint_t : public SteamCallback_t {
    static HTML_NeedsPaint_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_3(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_4(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_5(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_6(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_7(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_8(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_9(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_10(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_11(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pBGRA;  // 0x8
    unsigned int unWide;  // 0x10
    unsigned int unTall;  // 0x14
    unsigned int unUpdateX;  // 0x18
    unsigned int unUpdateY;  // 0x1c
    unsigned int unUpdateWide;  // 0x20
    unsigned int unUpdateTall;  // 0x24
    unsigned int unScrollX;  // 0x28
    unsigned int unScrollY;  // 0x2c
    float flPageScale;  // 0x30
    unsigned int unPageSerial;  // 0x34
};

struct HTML_StartRequest_t : public SteamCallback_t {
    static HTML_StartRequest_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_3(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_4(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchURL;  // 0x8
    const char * pchTarget;  // 0x10
    const char * pchPostData;  // 0x18
    bool bIsRedirect;  // 0x20
};

struct HTML_CloseBrowser_t : public SteamCallback_t {
    static HTML_CloseBrowser_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
};

struct HTML_URLChanged_t : public SteamCallback_t {
    static HTML_URLChanged_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_3(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_4(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_5(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchURL;  // 0x8
    const char * pchPostData;  // 0x10
    bool bIsRedirect;  // 0x18
    const char * pchPageTitle;  // 0x20
    bool bNewNavigation;  // 0x28
};

struct HTML_FinishedRequest_t : public SteamCallback_t {
    static HTML_FinishedRequest_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchURL;  // 0x8
    const char * pchPageTitle;  // 0x10
};

struct HTML_OpenLinkInNewTab_t : public SteamCallback_t {
    static HTML_OpenLinkInNewTab_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchURL;  // 0x8
};

struct HTML_ChangedTitle_t : public SteamCallback_t {
    static HTML_ChangedTitle_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchTitle;  // 0x8
};

struct HTML_SearchResults_t : public SteamCallback_t {
    static HTML_SearchResults_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    unsigned int unResults;  // 0x4
    unsigned int unCurrentMatch;  // 0x8
};

struct HTML_CanGoBackAndForward_t : public SteamCallback_t {
    static HTML_CanGoBackAndForward_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    bool bCanGoBack;  // 0x4
    bool bCanGoForward;  // 0x5
};

struct HTML_HorizontalScroll_t : public SteamCallback_t {
    static HTML_HorizontalScroll_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_3(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_4(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_5(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    unsigned int unScrollMax;  // 0x4
    unsigned int unScrollCurrent;  // 0x8
    float flPageScale;  // 0xc
    bool bVisible;  // 0x10
    unsigned int unPageSize;  // 0x14
};

struct HTML_VerticalScroll_t : public SteamCallback_t {
    static HTML_VerticalScroll_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_3(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_4(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_5(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    unsigned int unScrollMax;  // 0x4
    unsigned int unScrollCurrent;  // 0x8
    float flPageScale;  // 0xc
    bool bVisible;  // 0x10
    unsigned int unPageSize;  // 0x14
};

struct HTML_LinkAtPosition_t : public SteamCallback_t {
    static HTML_LinkAtPosition_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_3(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_4(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_5(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    unsigned int x;  // 0x4
    unsigned int y;  // 0x8
    const char * pchURL;  // 0x10
    bool bInput;  // 0x18
    bool bLiveLink;  // 0x19
};

struct HTML_JSAlert_t : public SteamCallback_t {
    static HTML_JSAlert_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchMessage;  // 0x8
};

struct HTML_JSConfirm_t : public SteamCallback_t {
    static HTML_JSConfirm_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchMessage;  // 0x8
};

struct HTML_FileOpenDialog_t : public SteamCallback_t {
    static HTML_FileOpenDialog_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchTitle;  // 0x8
    const char * pchInitialFile;  // 0x10
};

struct HTML_NewWindow_t : public SteamCallback_t {
    static HTML_NewWindow_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_2(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_3(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_4(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_5(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_6(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchURL;  // 0x8
    unsigned int unX;  // 0x10
    unsigned int unY;  // 0x14
    unsigned int unWide;  // 0x18
    unsigned int unTall;  // 0x1c
    unsigned int unNewWindow_BrowserHandle;  // 0x20
};

struct HTML_SetCursor_t : public SteamCallback_t {
    static HTML_SetCursor_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    unsigned int eMouseCursor;  // 0x4
};

struct HTML_StatusText_t : public SteamCallback_t {
    static HTML_StatusText_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchMsg;  // 0x8
};

struct HTML_ShowToolTip_t : public SteamCallback_t {
    static HTML_ShowToolTip_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchMsg;  // 0x8
};

struct HTML_UpdateToolTip_t : public SteamCallback_t {
    static HTML_UpdateToolTip_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static void GetMemberVar_1(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
    const char * pchMsg;  // 0x8
};

struct HTML_HideToolTip_t : public SteamCallback_t {
    static HTML_HideToolTip_t * GetNullPointer();
    static const char * GetCallbackName();
    static unsigned int GetCallbackID();
    static void GetMemberVar_0(unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    static unsigned int GetNumMemberVariables();
    static bool GetMemberVariable(unsigned int, unsigned int &, unsigned int &, unsigned int &, const char **, const char **);
    unsigned int unBrowserHandle;  // 0x0
};
