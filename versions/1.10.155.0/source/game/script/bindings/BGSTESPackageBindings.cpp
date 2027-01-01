#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/tesforms/character/tesquest.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESPackageBindings.cpp"

namespace GameScript { namespace {

const TESPackage *mem_Package_GetTemplate(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESPackage *apSelf) {
    TESCustomPackageData *pCustomPackageData = apSelf->GetCustomPackageData();
    if (pCustomPackageData)
        return pCustomPackageData->QTemplateParent();
    return 0;
}

}}  // namespace GameScript

namespace GameScript {

void BindTESPackageTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESPackage::uiTypeID, "Package");
}

void BindTESPackageToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 49);

    BIND_INLINE_MEM_0(TESPackage, Package, GetOwningQuest, TESQuest *, return apSelf->QOwnerQuest());
    BIND_MEM(0, TESPackage, Package, GetTemplate, const TESPackage *);
}

}  // namespace GameScript
