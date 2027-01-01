#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14289c370
// BSShaderSDM::KillSDM   bsshadersdm.cpp:82
namespace f4m_14289c380 {
extern uint8_t bShaderInitialized;

void BSMaterialDB_KillSDM();
void BSPrecomputedVisibility_KillSDM();
void BSFadeNode_KillSDM();
void BSShaderUtil_KillSDM();
void BSLightingShaderMaterial_DestroyDefault();
void BSShaderMaterial_DestroyDefault();
void BSDFPrePassShader_KillSDM();
void BSRenderPass_KillSDM();
void BSEffectShaderMaterial_DestroyDefault();
void BSDFCompositeShaderEnvmapAccumulator_Kill();

void BSShaderSDM_KillSDM()
{
    if (bShaderInitialized != 0) {
        BSMaterialDB_KillSDM();
        BSPrecomputedVisibility_KillSDM();
        BSDFCompositeShaderEnvmapAccumulator_Kill();
        BSFadeNode_KillSDM();
        BSShaderUtil_KillSDM();
        BSRenderPass_KillSDM();
        bShaderInitialized = 0;
        BSShaderMaterial_DestroyDefault();
        BSEffectShaderMaterial_DestroyDefault();
        BSLightingShaderMaterial_DestroyDefault();
        BSDFPrePassShader_KillSDM();
    }
}
}   // namespace f4m_14289c380

// @f4 0x14289c3e0
// <lambda_90573464b7c22a46d81968915f033c66>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14289c3f0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_90573464_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14289c3f0

// @f4 0x14289c460
// <lambda_08f350f0e3714ed94f34707592ba505f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14289c470 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_08f350f0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14289c470

// @f4 0x14289c4f0
// <lambda_d7568ef41f5131077429f0343813e246>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14289c500 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d7568ef4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14289c500

// @f4 0x14289c510
// <lambda_d7568ef41f5131077429f0343813e246>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14289c520 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d7568ef4(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14289c520

// @f4 0x14289c560
// <lambda_27d05ea5784965ac467b473d7facc016>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14289c570 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_27d05ea5_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14289c570

// @f4 0x14289c580
// <lambda_27d05ea5784965ac467b473d7facc016>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14289c590 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_2(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_27d05ea5(void* item)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_14289c590

// @f4 0x14289c5c0
// BSTSingletonSDM<BSMaterialManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14289c5d0 {
extern unsigned char DAT_1467330b0[];
extern void* DAT_1459d96a0;
void* BSMaterialManager_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1459d96a0 == 0)
    {
        DAT_1459d96a0 = BSMaterialManager_ctor(DAT_1467330b0);
    }
}
}   // namespace f4m_14289c5d0

// @f4 0x14289c5f0
// BSTSingletonSDMBase<BSTSDMTraits<BSMaterialManager,BSTSingletonSDMOpStaticBuffer<BSMaterialManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_14289c600 {
extern unsigned char DAT_1467330b0[];
extern void* DAT_1459d96a0;
void* BSMaterialManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1459d96a0 == 0)
    {
        DAT_1459d96a0 = BSMaterialManager_ctor(DAT_1467330b0);
    }
}
}   // namespace f4m_14289c600
