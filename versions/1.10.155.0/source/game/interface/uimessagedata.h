#pragma once
#include "bscore/bscoremessage.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uidefs.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BGSLocation;
class BSTArrayHeapAllocator;
class IFadeDoneCallback;
class IMessageBoxCallback;
class IPromptMenuRequest;
class MessageBoxData;
class NiBinaryStream;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

enum HUDDataClass {
    INVALID,
    HUD_DATA,
    ACTION_POINT,
    XP_UPDATE,
    PICK_REF_DATA,
};

class HUDDataBase : public IUIMessageData {
public:
    HUDDataBase(HUDDataClass aeClass);
    void SetType(const BSFixedString & aType);
    bool IsType(const BSFixedString & aType) const;
    const BSFixedString & QType() const;
    HUDDataClass QClass() const;
private:
    BSFixedString MessageType;  // 0x18
    HUDDataClass eClassType;  // 0x20
};

class HUDData : public HUDDataBase {
public:
    HUDData();
    virtual ~HUDData();
    BSFixedStringCS String;  // 0x28
    BSFixedString FixedStringData;  // 0x30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPickRefFar;  // 0x38
    bool bFlag;  // 0x3c
    unsigned int uiValue;  // 0x40
    unsigned int uiValue2;  // 0x44
    float fValue;  // 0x48
};

class HUDActionPointData : public HUDDataBase {
public:
    typedef BSTSmallArray<float, 16> SegmentArray;
    HUDActionPointData();
    void AddSegment(float afWidth);
    const BSTSmallArray<float, 16> & QSegments() const;
private:
    BSTSmallArray<float, 16> SegmentWidths;  // 0x28
};

class PromptMenuData : public IUIMessageData {
public:
    PromptMenuData(IPromptMenuRequest * apRequestObj);
    IPromptMenuRequest * QRequestObj() const;
private:
    BSTSmartPointer<IPromptMenuRequest, BSTSmartPointerIntrusiveRefCount> spRequestObj;  // 0x18
};

class ConsoleData : public IUIMessageData {
public:
    enum DataType {
        HistoryLine,
        PickRef,
        BatchFile,
        ClearConsole,
        ActiveOverlay,
        None,
    };
    ConsoleData(ConsoleData::DataType aeType);
    ConsoleData();
    virtual ~ConsoleData();
    ConsoleData::DataType Type;  // 0x18
    BSStringT<char, -1, DynamicMemoryManagementPol> * pString;  // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPickRef;  // 0x28
    NiBinaryStream * pFile;  // 0x30
};

class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char) = 0;
private:
    IMessageBoxCallback(const IMessageBoxCallback &);
public:
    IMessageBoxCallback();
private:
    IMessageBoxCallback & operator=(const IMessageBoxCallback &);
};

class MessageBoxData : public IUIMessageData {
    MessageBoxData(const MessageBoxData &);
public:
    MessageBoxData(BSStringT<char, -1, DynamicMemoryManagementPol> & arHeader, BSStringT<char, -1, DynamicMemoryManagementPol> & arBody, const BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol> > & arButtonText, const BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount> & arCallback, WARNING_TYPES aWarningContext, UI_DEPTH_PRIORITY aeDepth, bool abModal, bool abEnsureUnique);
    MessageBoxData();
private:
    MessageBoxData & operator=(const MessageBoxData &);
public:
    BSStringT<char, -1, DynamicMemoryManagementPol> strHeaderText;  // 0x18
    BSStringT<char, -1, DynamicMemoryManagementPol> strBodyText;  // 0x28
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> kButtonText;  // 0x38
    WARNING_TYPES _WarningContext;  // 0x50
    BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount> pCallback;  // 0x58
    UI_DEPTH_PRIORITY eMenuDepth;  // 0x60
    bool bModal;  // 0x64
    bool bEnsureUnique;  // 0x65
};

class DefaultMessageBoxCallback : public IMessageBoxCallback {
public:
    DefaultMessageBoxCallback(void (*afpCallback)(char));
    virtual void operator()(char acButtonPressed);
private:
    void (*fpCallback)(char);  // 0x10
};

class IFadeDoneCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IFadeDoneCallback();
    virtual void OnFadeComplete() = 0;
private:
    IFadeDoneCallback(const IFadeDoneCallback &);
public:
    IFadeDoneCallback();
private:
    IFadeDoneCallback & operator=(const IFadeDoneCallback &);
};

struct FaderData : public IUIMessageData {
    enum FaderMenuFlags : unsigned int {
        FMF_ForceSuppressLoadingIcon = 1,
        FMF_SetImmediateWhiteFullFade,
    };
    FaderData();
    void Init();
    bool CheckFlag(unsigned int aFlag) const;
    void SetFlag(unsigned int aFlag, bool aFlagOn);
    BSTSmartPointer<IFadeDoneCallback, BSTSmartPointerIntrusiveRefCount> spCallback;  // 0x18
    unsigned int DataFlags;  // 0x20
    float fMinSeconds;  // 0x24
    float fFadeDurationSecs;  // 0x28
    unsigned char ucFaderDepth;  // 0x2c
    bool bFadeOut;  // 0x2d
    bool bBlackFade;  // 0x2e
    bool bRemainVisible;  // 0x2f
    bool bFreezeFrame;  // 0x30
    bool bBlockPlayerInput;  // 0x31
};

class InventoryUpdateData : public IUIMessageData {
public:
    InventoryUpdateData();
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QInventoryRef() const;
    const TESBoundObject * QUpdateObj() const;
    void SetInventoryRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & ahRef);
    void SetUpdateObj(const TESBoundObject * apObj);
    static bool QSuppressInventoryUpdateMessages();
    static void SetSuppressInventoryUpdateMessages(bool abFlag);
protected:
    static bool bSuppressInventoryUpdateMessages;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventoryRef;  // 0x18
    const TESBoundObject * pUpdateObj;  // 0x20
};

class RefHandleUIData : public IUIMessageData {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x18
};

class TESFormUIData : public IUIMessageData {
public:
    TESForm * pForm;  // 0x18
};

class LoadingMenuData : public IUIMessageData {
public:
    BSFixedString strAction;  // 0x18
    BGSLocation * pLocation;  // 0x20
    bool bInterior;  // 0x28
};

namespace DialogueMenuUtils {

class DialogueMessageData : public IUIMessageData {
public:
    DialogueMessageData();
    unsigned char byButtonID;  // 0x18
    BSStringT<char, -1, DynamicMemoryManagementPol> strInfoText;  // 0x20
    BSFixedString strAction;  // 0x30
    unsigned char byChallengeDifficulty;  // 0x38
    bool bFlag;  // 0x39
};

}  // namespace DialogueMenuUtils
