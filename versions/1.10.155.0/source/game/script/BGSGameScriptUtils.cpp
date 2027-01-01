#include "bsmain/xinisetting.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsstorage.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/script/bgsgamescriptinventoryobj.h"
#include "game/script/bgsgamescriptutils.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
namespace GameScript { void LogFormError(const TESForm *, unsigned short, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }

SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");

namespace GameScript { namespace {

SaveSuspendedScriptArrayFunctor::SaveSuspendedScriptArrayFunctor(BSStorage &arStorage) : bSuccess(true), rStorage(arStorage) {}

bool SaveSuspendedScriptArrayFunctor::QSuccess() const {
    return bSuccess;
}

EmptyStoryEventArgConverter::EmptyStoryEventArgConverter(unsigned int auiValue, const char *apString) {}

bool EmptyStoryEventArgConverter::QExists() const {
    return false;
}

bool StoryEventArgConverterBase::QExists() const {
    return true;
}

}}  // namespace GameScript

namespace GameScript {

void LogFormError(const RefrOrInventoryObj &aObj, const char *asError, BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity) {
    if (aObj.QReference())
        LogFormError(aObj.QReference(), asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError(aObj.QContainer(), aObj.QUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

void LogFormError(const FormOrInventoryObj &aObj, const char *asError, BSScript::IVirtualMachine *apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity) {
    TESForm *pForm = aObj.GetForm();
    if (pForm)
        LogFormError(pForm, asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError(aObj.GetContainer(), aObj.GetUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

bool WriteFormIDToSave(BSStorage &arkStorage, unsigned int auiFormID) {
    BGSNumericIDIndex kNumericIDIndex;
    kNumericIDIndex.SetNumericID(auiFormID);
    return arkStorage.Write(3, &kNumericIDIndex.cData1) == BSStorageDefs::NONE;
}

}  // namespace GameScript
