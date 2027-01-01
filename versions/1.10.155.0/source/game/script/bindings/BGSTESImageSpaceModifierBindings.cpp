#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESImageSpaceModifierBindings.cpp"
namespace GameScript { namespace { void mem_ImageSpaceModifier_Apply(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *, float); }}
namespace GameScript { namespace { void mem_ImageSpaceModifier_ApplyCrossFade(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *, float); }}
namespace GameScript { namespace { void mem_ImageSpaceModifier_PopTo(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *, TESImageSpaceModifier *, float); }}
namespace GameScript { namespace { void mem_ImageSpaceModifier_Remove(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *); }}

namespace GameScript { namespace {

void mem_ImageSpaceModifier_Apply(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESImageSpaceModifier *apSelf, float arg1) {
    ImageSpaceModifierInstanceForm::Trigger(apSelf, arg1, 0);
}

void mem_ImageSpaceModifier_ApplyCrossFade(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESImageSpaceModifier *apSelf,
                                           float arg1) {
    ImageSpaceModifierInstanceForm::TriggerCrossFade(apSelf, arg1);
}

void mem_ImageSpaceModifier_PopTo(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESImageSpaceModifier *apSelf,
                                  TESImageSpaceModifier *arg1, float arg2) {
    ImageSpaceModifierInstanceForm::Stop(apSelf);
    ImageSpaceModifierInstanceForm::Trigger(arg1, arg2, 0);
}

void mem_ImageSpaceModifier_Remove(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESImageSpaceModifier *apSelf) {
    ImageSpaceModifierInstanceForm::Stop(apSelf);
}

}}  // namespace GameScript

namespace GameScript {

void BindTESImageSpaceModifierTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESImageSpaceModifier::uiTypeID, "ImageSpaceModifier");
}

void BindTESImageSpaceModifierToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 81);

    BIND_MEM(1, TESImageSpaceModifier, ImageSpaceModifier, Apply, void, float);
    BIND_MEM(1, TESImageSpaceModifier, ImageSpaceModifier, ApplyCrossFade, void, float);
    BIND_MEM(2, TESImageSpaceModifier, ImageSpaceModifier, PopTo, void, TESImageSpaceModifier *, float);
    BIND_MEM(0, TESImageSpaceModifier, ImageSpaceModifier, Remove, void);
    BIND_INLINE_STATIC_1(ImageSpaceModifier, RemoveCrossFade, void, float, ImageSpaceModifierInstanceForm::StopCrossFade(arg1));
}

}  // namespace GameScript
