#pragma once
#include "bscore/bscoremessage.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/uidefs.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/promptmenu.h"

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
    HUDDataBase(HUDDataClass aeClass) : MessageType(nullptr), eClassType(aeClass) {}
    void SetType(const BSFixedString &aType) { MessageType = aType; }
    bool IsType(const BSFixedString &aType) const { return MessageType == aType; }
    const BSFixedString &QType() const { return MessageType; }
    HUDDataClass QClass() const { return eClassType; }
private:
    BSFixedString MessageType;
    HUDDataClass eClassType;
};

class HUDData : public HUDDataBase {
public:
    HUDData() : HUDDataBase(HUD_DATA), bFlag(false), uiValue(0), uiValue2(0), fValue(0.0f) {}
    virtual ~HUDData() {}
    BSFixedStringCS String;
    BSFixedString FixedStringData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPickRefFar;
    bool bFlag;
    unsigned int uiValue;
    unsigned int uiValue2;
    float fValue;
};

class HUDActionPointData : public HUDDataBase {
public:
    typedef BSTSmallArray<float, 16> SegmentArray;
    HUDActionPointData() : HUDDataBase(ACTION_POINT) {}

    void AddSegment(float afWidth) {
        if (SegmentWidths.QSize() < SegmentArray::InternalItemCount)
            SegmentWidths.Add(afWidth);
    }

    const BSTSmallArray<float, 16> &QSegments() const { return SegmentWidths; }
private:
    BSTSmallArray<float, 16> SegmentWidths;
};

class PromptMenuData : public IUIMessageData {
public:
    PromptMenuData(IPromptMenuRequest *apRequestObj) : spRequestObj(apRequestObj) {}
    IPromptMenuRequest *QRequestObj() const { return spRequestObj.GetPtr(); }
private:
    BSTSmartPointer<IPromptMenuRequest, BSTSmartPointerIntrusiveRefCount> spRequestObj;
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
    ConsoleData() : Type(None), pString(nullptr), pFile(nullptr) {}
    virtual ~ConsoleData();
    ConsoleData::DataType Type;
    BSStringT<char, -1, DynamicMemoryManagementPol> *pString;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPickRef;
    NiBinaryStream *pFile;
};

class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
    virtual void operator()(char) = 0;
private:
    IMessageBoxCallback(const IMessageBoxCallback &);
public:
    IMessageBoxCallback() {}
private:
    IMessageBoxCallback &operator=(const IMessageBoxCallback &);
};

class MessageBoxData : public IUIMessageData {
    MessageBoxData(const MessageBoxData &);
public:
    MessageBoxData(BSStringT<char, -1, DynamicMemoryManagementPol> &arHeader, BSStringT<char, -1, DynamicMemoryManagementPol> &arBody,
                   const BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol> > &arButtonText,
                   const BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount> &arCallback, WARNING_TYPES aWarningContext,
                   UI_DEPTH_PRIORITY aeDepth, bool abModal, bool abEnsureUnique)
        : strHeaderText(arHeader), strBodyText(arBody), kButtonText(arButtonText), _WarningContext(aWarningContext), pCallback(arCallback),
          eMenuDepth(aeDepth), bModal(abModal), bEnsureUnique(abEnsureUnique) {}

    MessageBoxData();
private:
    MessageBoxData &operator=(const MessageBoxData &);
public:
    BSStringT<char, -1, DynamicMemoryManagementPol> strHeaderText;
    BSStringT<char, -1, DynamicMemoryManagementPol> strBodyText;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> kButtonText;
    WARNING_TYPES _WarningContext;
    BSTSmartPointer<IMessageBoxCallback, BSTSmartPointerIntrusiveRefCount> pCallback;
    UI_DEPTH_PRIORITY eMenuDepth;
    bool bModal;
    bool bEnsureUnique;
};

class DefaultMessageBoxCallback : public IMessageBoxCallback {
public:
    DefaultMessageBoxCallback(void (*afpCallback)(char)) : fpCallback(afpCallback) {}

    virtual void operator()(char acButtonPressed) {
        if (fpCallback)
            fpCallback(acButtonPressed);
    }

private:
    void (*fpCallback)(char);
};

class IFadeDoneCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IFadeDoneCallback() {}
    virtual void OnFadeComplete() = 0;
private:
    IFadeDoneCallback(const IFadeDoneCallback &);
public:
    IFadeDoneCallback() {}
private:
    IFadeDoneCallback &operator=(const IFadeDoneCallback &);
};

struct FaderData : public IUIMessageData {
    enum FaderMenuFlags : unsigned int {
        FMF_ForceSuppressLoadingIcon = 1,
        FMF_SetImmediateWhiteFullFade,
    };

    FaderData()
        : DataFlags(0), fMinSeconds(0.0f), fFadeDurationSecs(1.0f), ucFaderDepth(UIDP_STANDARD), bFadeOut(true), bBlackFade(true),
          bRemainVisible(false), bFreezeFrame(false), bBlockPlayerInput(true) {}

    void Init() {
        spCallback = nullptr;
        DataFlags = 0;
        fFadeDurationSecs = 1.0f;
        ucFaderDepth = UIDP_STANDARD;
        bFadeOut = true;
        bBlackFade = true;
        bRemainVisible = false;
        bFreezeFrame = false;
        bBlockPlayerInput = true;
    }

    bool CheckFlag(unsigned int aFlag) const { return (DataFlags &aFlag) != 0; }

    void SetFlag(unsigned int aFlag, bool aFlagOn) {
        if (aFlagOn)
            DataFlags |= aFlag;
        else
            DataFlags &= ~aFlag;
    }

    BSTSmartPointer<IFadeDoneCallback, BSTSmartPointerIntrusiveRefCount> spCallback;
    unsigned int DataFlags;
    float fMinSeconds;
    float fFadeDurationSecs;
    unsigned char ucFaderDepth;
    bool bFadeOut;
    bool bBlackFade;
    bool bRemainVisible;
    bool bFreezeFrame;
    bool bBlockPlayerInput;
};

class InventoryUpdateData : public IUIMessageData {
public:
    InventoryUpdateData() : hInventoryRef(BSUntypedPointerHandle<21, 5>::hNull), pUpdateObj(nullptr) {}
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QInventoryRef() const;
    const TESBoundObject *QUpdateObj() const { return pUpdateObj; }
    void SetInventoryRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahRef) { hInventoryRef = ahRef; }
    void SetUpdateObj(const TESBoundObject *apObj) { pUpdateObj = apObj; }
    static bool QSuppressInventoryUpdateMessages() { return bSuppressInventoryUpdateMessages; }
    static void SetSuppressInventoryUpdateMessages(bool abFlag) { bSuppressInventoryUpdateMessages = abFlag; }
protected:
    static bool bSuppressInventoryUpdateMessages;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventoryRef;
    const TESBoundObject *pUpdateObj;
};

class RefHandleUIData : public IUIMessageData {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

class TESFormUIData : public IUIMessageData {
public:
    TESForm *pForm;
};

class LoadingMenuData : public IUIMessageData {
public:
    BSFixedString strAction;
    BGSLocation *pLocation;
    bool bInterior;
};

namespace DialogueMenuUtils {

class DialogueMessageData : public IUIMessageData {
public:
    DialogueMessageData() : byButtonID(0), byChallengeDifficulty(0), bFlag(false) {}
    unsigned char byButtonID;
    BSStringT<char, -1, DynamicMemoryManagementPol> strInfoText;
    BSFixedString strAction;
    unsigned char byChallengeDifficulty;
    bool bFlag;
};

}  // namespace DialogueMenuUtils
