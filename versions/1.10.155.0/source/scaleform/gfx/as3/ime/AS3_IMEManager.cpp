#include "scaleform/gfx/as3/ime/as3_imemanager.h"
#include "scaleform/gfx/as3/ime/as3_imemanager.local.h"
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_refcount.h"

bool Scaleform::GFx::AS3::IMEManager::IsTextFieldFocused() const {
    if (pMovie) {
        Scaleform::Ptr<InteractiveObject> pfocusedCh = static_cast<MovieImpl *>(pMovie)->GetFocusedCharacter(0);
        return IsTextFieldFocused(pfocusedCh);
    }
    return false;
}

namespace Scaleform { namespace GFx { namespace AS3 {

void NotifyLoadInitCandidateList::OpenEventCallback() {}

void IMEManager::BroadcastSetSupportedLanguages(const char *apString) {
    DispatchEvent(apString, "SetSupportedLanguages", "LangBar");
}

void IMEManager::BroadcastSetSupportedIMEs(const char *apString) {
    DispatchEvent(apString, "SetSupportedIMENames", "LangBar");
}

void IMEManager::BroadcastSetCurrentInputLanguage(const char *apString) {
    DispatchEvent(apString, "SetCurrentInputLanguage", "LangBar");
}

void IMEManager::BroadcastSetIMEName(const char *apString) {
    DispatchEvent(apString, "SetIMEName", "LangBar");
}

void IMEManager::BroadcastSwitchLanguage(const char *apString) {
    DispatchEvent(apString, "SetCurrentLanguage", "StatusWindow");
}

void IMEManager::BroadcastSetConversionStatus(const char *apString) {
    DispatchEvent(apString, "SetConversionStatus", "StatusWindow");
}

void IMEManager::BroadcastRemoveStatusWindow(const char *apString) {
    DispatchEvent(apString, "RemoveStatusWindow", "StatusWindow");
}

void IMEManager::BroadcastDisplayStatusWindow(const char *apString) {
    DispatchEvent(apString, "DisplayStatusWindow", "StatusWindow");
}

void IMEManager::BroadcastIMEConversion(const wchar_t *apValue) {}

}}}  // namespace Scaleform::GFx::AS3
