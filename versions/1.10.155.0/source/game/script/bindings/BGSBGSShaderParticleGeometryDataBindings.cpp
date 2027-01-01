#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tempeffects/bstempeffectspg.h"
#include "shared/tesforms/world/bgsshaderparticlegeometrydata.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSShaderParticleGeometryDataBindings.cpp"

namespace GameScript { namespace {

void mem_ShaderParticleGeometry_Apply(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSShaderParticleGeometryData *apSelf,
                                      float arg1) {
    BSTempEffectSPG::FadeInSPG(apSelf, arg1);
}

void mem_ShaderParticleGeometry_Remove(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSShaderParticleGeometryData *apSelf,
                                       float arg1) {
    BSTempEffectSPG::FadeOutSPG(apSelf, arg1);
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSShaderParticleGeometryDataTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSShaderParticleGeometryData::uiTypeID, "ShaderParticleGeometry");
}

void BindBGSShaderParticleGeometryDataToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 55);

    BIND_MEM(1, BGSShaderParticleGeometryData, ShaderParticleGeometry, Apply, void, float);
    BIND_MEM(1, BGSShaderParticleGeometryData, ShaderParticleGeometry, Remove, void, float);
}

}  // namespace GameScript
