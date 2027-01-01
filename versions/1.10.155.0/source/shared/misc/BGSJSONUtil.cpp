#include <stdlib.h>
#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bststatichashmap.h"
#include "bscore/memorymanager.h"
#include "bsdiag/bshtmlcallbackhash.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsjsonutil.h"

typedef int (*HPrintF)(const char *, ...);
typedef unsigned int (*HRead)(char *, unsigned int);
typedef const void *(*HTMLCallback)(HPrintF, HRead, const char *);
namespace HTMLCallbackHash { extern const void *const SUCCESS; extern const void *const FAIL; void RegisterHandler(const char *apName, HTMLCallback apFunc); }
namespace BGSJSONUtil { extern const char *const TYPE_JSON_NAME; extern const char *const TYPE_ARRAY_JSON_VALUE; extern const char *const TYPE_ARRAYTYPE_JSON_VALUE; }
namespace BGSJSONUtil { Json::Value &CreateStringType(Json::Value &arValue); Json::Value &AttachHelpData(Json::Value &arValue, const char *apName, const char *apHelp); Json::Value &AddGroup(Json::Value &arValue, const char *apGroup); void MetaDataFromFormType(Json::Value &arValue, ENUM_FORM_ID auiFormType); const void *SendJSONForm(TESForm *apForm, HPrintF hPrintF); bool ApplyFormPush(const char *apBuffer); }
namespace { void ChunkHPrint(HPrintF hPrintF, const char *apThing); }
namespace { 
const char *X_JSON_NAME = "x";
const char *Y_JSON_NAME = "y";
const char *Z_JSON_NAME = "z";
const char *FORM_EDITOR_ID_JSON_NAME = "sFormEditorID";
const char *FORM_NAME_JSON_NAME = "formTypeName";
const char *FORM_TYPE_ID_JSON_NAME = "formTypeID";
const char *FORM_NUMERIC_ID_JSON_NAME = "formNumericID";
const char *TYPE_FORM_JSON_VALUE = "tesform";
const char *TYPE_BOUND_OBJECT_JSON_VALUE = "tesBoundObject";
BGSJSONUtil::Init initializer;
}

namespace {

BSTStaticHashMap<ENUM_FORM_ID, IJSONSerializer *, 64> &QMap() {
    static BSTStaticHashMap<ENUM_FORM_ID, IJSONSerializer *, 64> SerialFuncs;
    return SerialFuncs;
}

BSFixedString formIDTag("iFormID");

BSFixedString formSourceTag("FormSourceFile");

bool CorrectFormIDForSourceFile(unsigned int &arInOutID, const char *apSourceFile) {
    TESFile *pfile = TESDataHandler::QInstance().GetListFile(apSourceFile);
    if (pfile && pfile->IsCompiledFile()) {
        pfile->AdjustFormIDFileIndex(arInOutID);
        return true;
    }
    return false;
}

const char *ExtractFilenameFromForm(const TESForm *apForm) {
    const char *presult = nullptr;
    TESFile *pfile = TESDataHandler::QInstance().QCompiledFiles().GetFileForID(apForm->GetFormID());
    if (pfile)
        presult = pfile->GetFilename();
    return presult ? presult : "";
}

}  // namespace

BGSJSONUtil::Init::Init() : pMessageHandler(nullptr) {}

namespace BGSJSONUtil {

void InitSDM(const Init &arInit) {
    initializer = arInit;
}

void KillSDM() {
    initializer.pMessageHandler = nullptr;
}

}  // namespace BGSJSONUtil

void IJSONSerializer::Register(ENUM_FORM_ID aFormType, IJSONSerializer *apFunc) {
    QMap().SetAt(aFormType, apFunc);
}

void IJSONSerializer::UnRegisterForType(ENUM_FORM_ID aFormType) {
    QMap().SetAt(aFormType, nullptr);
}

void IJSONSerializer::CollectMetaData(Json::Value &) {}

IJSONSerializer::~IJSONSerializer() {
}

namespace {

bool EncodeFormUtil(std::string &arIntoResult, TESForm *apForm) {
    bool bresult = false;
    Json::Value root;
    Json::FastWriter writer;
    IJSONSerializer *pfunc;
    if (apForm && QMap().GetAt(apForm->GetFormType(), pfunc)) {
        pfunc->CollectValues(apForm, root);
        PackFormDetails(apForm, root);
        arIntoResult = writer.write(root);
        bresult = true;
    }
    return bresult;
}

}  // namespace

namespace BGSJSONUtil {

bool FormTypeSupported(ENUM_FORM_ID auiType) {
    return QMap().QContainsKey(auiType);
}

bool FormTypeSupportsMetaData(ENUM_FORM_ID auiType) {
    IJSONSerializer *pfunc;
    return QMap().GetAt(auiType, pfunc) && pfunc->QSupportsMetaData();
}

bool EncodeForm(char *apDestBuffer, unsigned int auiBufferSize, TESForm *apForm) {
    bool bresult = false;
    if (auiBufferSize <= 0x2000) {
        std::string result;
        bresult = EncodeFormUtil(result, apForm);
        if (bresult && result.size() < auiBufferSize)
            BSstrcpy(apDestBuffer, auiBufferSize, result.c_str());
    }
    return bresult;
}

bool ApplyFormPush(const char *apBuffer) {
    bool bapplied = false;
    Json::Value root;
    Json::Reader reader;
    const char *pend = strrchr(apBuffer, '}');
    if (pend) {
        ++pend;
        if (reader.parse(apBuffer, pend, root, false)) {
            TESForm *pform = ExtractFormFromValue(root, NO_FORM);
            IJSONSerializer *pfunc;
            if (pform && QMap().GetAt(pform->GetFormType(), pfunc)) {
                pfunc->ApplyValues(pform, root);
                bapplied = true;
            }
        }
    }
    return bapplied;
}

TESForm *FormFromValue(const Json::Value &arValue, ENUM_FORM_ID aeCheckType) { return ExtractFormFromValue(arValue, aeCheckType); }

void ValueFromForm(Json::Value &arValue, const TESForm *apForm) {
    PackFormDetails(apForm, arValue);
}

void NiPoint3FromValue(const Json::Value &arValue, NiPoint3 &arOut) {
    arOut.x = arValue[X_JSON_NAME].asFloat();
    arOut.y = arValue[Y_JSON_NAME].asFloat();
    arOut.z = arValue[Z_JSON_NAME].asFloat();
}

void ValueFromNiPoint3(Json::Value &arValue, const NiPoint3 &arIn) {
    arValue[X_JSON_NAME] = Json::Value(arIn.x);
    arValue[Y_JSON_NAME] = Json::Value(arIn.y);
    arValue[Z_JSON_NAME] = Json::Value(arIn.z);
}

void MetaDataFromFormType(Json::Value &arValue, ENUM_FORM_ID auiFormType) {
    IJSONSerializer *pfunc;
    if (QMap().GetAt(auiFormType, pfunc)) {
        Json::Value wip;
        arValue[FORM_EDITOR_ID_JSON_NAME] =
            Json::Value(AddGroup(AttachHelpData(CreateStringType(wip), "Editor ID", "The reference's editor ID"), "Base Data"));
        wip.clear();
        pfunc->CollectMetaData(arValue);
    }
}

void ApplyValuesToForm(Json::Value &arValue, TESForm *apForm) {
    IJSONSerializer *pfunc;
    if (QMap().GetAt(apForm->GetFormType(), pfunc))
        pfunc->ApplyValues(apForm, arValue);
}

const char *GetFormEditorIDJSONName() {
    return FORM_EDITOR_ID_JSON_NAME;
}

const void *SendJSONForm(TESForm *apForm, HPrintF hPrintF) {
    const void *presult = HTMLCallbackHash::FAIL;
    if (apForm) {
        std::string result;
        bool bresult = EncodeFormUtil(result, apForm);
        if (bresult) {
            ChunkHPrint(hPrintF, result.c_str());
            presult = HTMLCallbackHash::SUCCESS;
        }
    }
    return presult;
}

const void *SendJSONFormMetaData(ENUM_FORM_ID auiID, HPrintF hPrintF) {
    Json::Value root;
    Json::FastWriter writer;
    MetaDataFromFormType(root, auiID);
    std::string result = writer.write(root);
    ChunkHPrint(hPrintF, result.c_str());
    return HTMLCallbackHash::SUCCESS;
}

}  // namespace BGSJSONUtil

namespace {

unsigned int ParseNumericID(const char *apStartingHere) {
    unsigned int uiresult = 0;
    while (*apStartingHere >= '0' && *apStartingHere <= '9') {
        uiresult = uiresult * 10 + *apStartingHere - '0';
        ++apStartingHere;
    }
    return uiresult;
}

const void *FormPushCallback(HPrintF, HRead hRead, const char *) {
    MemoryManager::AutoScrapBuffer buffer(0x2001, 8);
    char *preadString = static_cast<char *>(buffer.QPtr());
    unsigned int uiread = hRead(preadString, 0x2000);
    preadString[uiread] = '\0';
    if (BGSJSONUtil::ApplyFormPush(preadString) && initializer.pMessageHandler)
        initializer.pMessageHandler("Form Update Received");
    return HTMLCallbackHash::SUCCESS;
}

const void *FormRequestCallback(HPrintF hPrintF, HRead, const char *apAdditionalRequest) {
    if (apAdditionalRequest) {
        TESForm *pform = nullptr;
        const char *pnameStart = BSstristr(apAdditionalRequest, "name=");
        if (pnameStart) {
            char formName[260];
            formName[0] = '\0';
            char *pformname = formName;
            pnameStart += 5;
            while (*pnameStart && *pnameStart != '&' && pformname - formName < 259)
                *pformname++ = *pnameStart++;
            *pformname = '\0';
            pform = TESForm::GetFormByEditorID(formName);
        } else {
            const char *pidStart = BSstristr(apAdditionalRequest, "id=");
            if (pidStart)
                pform = TESForm::GetFormByNumericID(ParseNumericID(pidStart + 3));
        }
        BGSJSONUtil::SendJSONForm(pform, hPrintF);
    }
    return HTMLCallbackHash::SUCCESS;
}

const void *QueuedPushRequestCallback(HPrintF, HRead, const char *) {
    return HTMLCallbackHash::SUCCESS;
}

void JSONRegisterCallbacks() {
    HTMLCallbackHash::RegisterHandler("FormPush", FormPushCallback);
    HTMLCallbackHash::RegisterHandler("FormRequest", FormRequestCallback);
    HTMLCallbackHash::RegisterHandler("QueuedPushRequest", QueuedPushRequestCallback);
}

HTMLCallbackHash::HandlerNode registerJSONCallbacks(JSONRegisterCallbacks);

}  // namespace

namespace BGSJSONUtil {

Json::Value &CreateBoundObjectType(Json::Value &arValue) {
    arValue[TYPE_JSON_NAME] = Json::Value(TYPE_BOUND_OBJECT_JSON_VALUE);
    return arValue;
}

Json::Value &CreateFormType(Json::Value &arValue, ENUM_FORM_ID auiFormType) {
    arValue[TYPE_JSON_NAME] = Json::Value(TYPE_FORM_JSON_VALUE);
    IFormFactory *pformFactory = IFormFactory::GetFormFactory(auiFormType);
    if (pformFactory) {
        arValue[FORM_NAME_JSON_NAME] = Json::Value(pformFactory->GetFormName());
        arValue[FORM_TYPE_ID_JSON_NAME] = Json::Value(auiFormType);
    } else {
        arValue[FORM_NAME_JSON_NAME] = Json::Value("unknown");
        arValue[FORM_TYPE_ID_JSON_NAME] = Json::Value(auiFormType);
    }
    return arValue;
}

Json::Value &CreateFormIDArrayType(Json::Value &arValue, ENUM_FORM_ID auiFormType) {
    arValue[TYPE_JSON_NAME] = Json::Value(TYPE_ARRAY_JSON_VALUE);
    arValue[TYPE_ARRAYTYPE_JSON_VALUE] = Json::Value(TYPE_FORM_JSON_VALUE);
    IFormFactory *pformFactory = IFormFactory::GetFormFactory(auiFormType);
    if (pformFactory) {
        arValue[FORM_NAME_JSON_NAME] = Json::Value(pformFactory->GetFormName());
        arValue[FORM_TYPE_ID_JSON_NAME] = Json::Value(auiFormType);
    } else {
        arValue[FORM_NAME_JSON_NAME] = Json::Value("unknown");
        arValue[FORM_TYPE_ID_JSON_NAME] = Json::Value(auiFormType);
    }
    return arValue;
}

bool GetIsBoundObjectType(Json::Value &arHelpData) {
    bool bret = false;
    if (arHelpData.isMember(TYPE_JSON_NAME)) {
        const char *ptype = arHelpData[TYPE_JSON_NAME].asCString();
        if (ptype)
            bret = BSstricmp(ptype, TYPE_BOUND_OBJECT_JSON_VALUE) == 0;
    }
    return bret;
}

ENUM_FORM_ID GetFormTypeFromHelpData(Json::Value &arHelpData) {
    if (arHelpData.isMember(TYPE_JSON_NAME)) {
        const char *ptype = arHelpData[TYPE_JSON_NAME].asCString();
        if (ptype && BSstricmp(ptype, TYPE_FORM_JSON_VALUE) == 0)
            return static_cast<ENUM_FORM_ID>(arHelpData[FORM_TYPE_ID_JSON_NAME].asUInt());
    }
    return NO_FORM;
}

void BuildStringArray(Json::Value &arValue, BSScrapArray<const char *> &arStringsA) {
    QuickSort(arStringsA, [](const char *apString1, const char *apString2) -> int {
        if (BSstrempty(apString1))
            return BSstrempty(apString2) ? 0 : -1;
        if (BSstrempty(apString2))
            return 1;
        return BSstricmp(apString1, apString2);
    });
    unsigned int uicur = 0;
    for (const char *pstring : arStringsA)
        arValue[uicur++] = Json::Value(pstring);
}

}  // namespace BGSJSONUtil
