#include "bsmain/xinisetting.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

namespace GameScript { namespace {

SettingT<INISettingCollection> bScriptSoundsEnabled("bScriptSoundsEnabled:Audio", true);

}}  // namespace GameScript

namespace GameScript {

void BindBGSSoundDescriptorFormTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSSoundDescriptorForm::uiTypeID, "Sound");
}

}  // namespace GameScript
